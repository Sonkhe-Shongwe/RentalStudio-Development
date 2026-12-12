#pragma once
#include "src/application/e2/fictional_workspace.h"
#include <QDataStream>
#include <QSaveFile>

namespace e2 {
// The caller holds the fixed app-local workspace lock. No automatic switching,
// overwriting, arbitrary imports or deletion of a previous candidate.
class WorkspaceRecovery final {
    static std::optional<QByteArray> fingerprint(const p7fiction::Repository &repo) {
        if(!repo.ready()||!repo.integrity())return {};
        const auto rows=repo.fleetRows();
        if(!rows)return {};
        QByteArray bytes;
        QDataStream out(&bytes,QIODevice::WriteOnly);
        out.setVersion(QDataStream::Qt_6_0);
        out<<repo.next("C")<<repo.next("M")<<repo.next("R")<<qint64(rows->vehicles.size());
        for(const auto &v:rows->vehicles)
            out<<v.id<<v.kind<<v.brand<<v.model<<v.state<<v.spec<<v.rateCents;
        out<<qint64(rows->rentals.size());
        for(const auto &r:rows->rentals)
            out<<r.id<<r.vehicleId<<r.status<<r.start<<r.expected<<r.actual<<r.days<<r.dailyCents<<r.totalCents;
        out<<repo.schemaVersion();
        if(repo.schemaVersion()>=2){
            const auto profiles=repo.fictionalProfiles();
            if(!profiles)return {};
            out<<qint64(profiles->size());
            for(const auto &profile:*profiles)out<<profile.first<<profile.second;
            out<<qint64(rows->reservations.size());
            for(const auto &r:rows->reservations)
                out<<r.id<<r.profileId<<r.vehicleId<<r.status<<r.rentalId<<r.start<<r.end<<r.dailyCents<<r.totalCents;
        }
        if(repo.schemaVersion()==3){
            out<<qint64(rows->extensions.size());
            for(const auto &e:rows->extensions)
                out<<e.rentalId<<e.previousEnd<<e.newEnd<<e.previousTotalCents<<e.dailyCents<<e.additionalCents;
            out<<qint64(rows->maintenance.size());
            for(const auto &m:rows->maintenance)out<<m.id<<m.vehicleId<<m.reason<<m.status<<m.start<<m.end;
            out<<qint64(rows->inspections.size());
            for(const auto &i:rows->inspections)out<<i.rentalId<<i.phase<<i.condition<<i.date;
        }
        if(out.status()!=QDataStream::Ok)return {};
        return QCryptographicHash::hash(bytes,QCryptographicHash::Sha256);
    }
    static bool copyMedia(const QString &source,const QString &stage,
                          const p7fiction::FleetRows &rows) {
        const QFileInfo folder(QDir(source).filePath("fleet_images"));
        if(folder.isSymLink())return false;
        if(!folder.exists())return true;
        if(!folder.isDir())return false;
        QSet<QString> allowed;
        for(const auto &v:rows.vehicles)allowed.insert(v.id+".png");
        const auto files=QDir(folder.filePath()).entryInfoList(
            QDir::AllEntries|QDir::NoDotAndDotDot|QDir::Hidden|QDir::System);
        if(!QDir(stage).mkdir("fleet_images"))return false;
        for(const auto &info:files) {
            if(!allowed.contains(info.fileName())||!info.isFile()||info.isSymLink()||
               info.size()<=0||info.size()>8*1024*1024)return false;
            QFile original(info.filePath());
            if(!original.open(QIODevice::ReadOnly))return false;
            const QByteArray bytes=original.readAll();
            if(original.error()!=QFile::NoError||bytes.size()!=info.size()||
               !bytes.startsWith(QByteArray::fromHex("89504e470d0a1a0a")))return false;
            const QString dest=QDir(stage).filePath("fleet_images/"+info.fileName());
            QSaveFile output(dest);
            if(!output.open(QIODevice::WriteOnly)||output.write(bytes)!=bytes.size()||
               !output.commit())return false;
            QFile verified(dest);
            if(!verified.open(QIODevice::ReadOnly)||verified.readAll()!=bytes||
               verified.error()!=QFile::NoError)return false;
        }
        return true;
    }
    static bool publish(const QString &parent,const QString &sourceName,
                        const QString &targetName,QString *reason,
                        bool interruptBeforePublishForTest) {
        const auto fail=[&](const QString &s){if(reason)*reason=s;return false;};
        if(reason)reason->clear();
        const QFileInfo parentInfo(parent);
        const QString source=QDir(parent).filePath(sourceName);
        const QFileInfo src(source),dbFile(QDir(source).filePath("fictional.sqlite"));
        const QFileInfo dest(QDir(parent).filePath(targetName));
        if(!parentInfo.isDir()||parentInfo.isSymLink()||!src.isDir()||src.isSymLink()||
           !dbFile.isFile()||dbFile.isSymLink()||dest.exists()||dest.isSymLink())
            return fail("Source unavailable or recovery destination already exists.");
        QTemporaryDir stage(QDir(parent).filePath(".e2-recovery-XXXXXX"));
        if(!stage.isValid())return fail("Cannot stage recovery snapshot.");
        {
            p7fiction::Repository original(source,true,true);
            const auto expected=fingerprint(original);
            const auto rows=original.fleetRows();
            if(!expected||!rows)return fail("Source database verification failed.");
            if(!original.snapshotTo(QDir(stage.path()).filePath("fictional.sqlite")))
                return fail("SQLite snapshot failed; source retained.");
            QFile marker(QDir(stage.path()).filePath(".fictional-only"));
            const QByteArray bytes="P7-H GENERATED FICTIONAL ONLY\n";
            if(!marker.open(QIODevice::WriteOnly|QIODevice::NewOnly)||
               marker.write(bytes)!=bytes.size()||!marker.flush())
                return fail("Cannot mark fictional snapshot.");
            marker.close();
            if(!copyMedia(source,stage.path(),*rows))return fail("Media snapshot verification failed.");
            {
                p7fiction::Repository candidate(stage.path(),true,true);
                if(fingerprint(candidate)!=expected)
                    return fail("Snapshot record or counter reconciliation failed.");
            }
            if(fingerprint(original)!=expected)
                return fail("Source changed during snapshot; retry with workspace closed.");
        }
        if(interruptBeforePublishForTest) {
            stage.setAutoRemove(false);
            return fail("Test interruption before recovery publication.");
        }
        if(!QDir(parent).rename(QFileInfo(stage.path()).fileName(),targetName))
            return fail("Cannot publish verified recovery candidate.");
        stage.setAutoRemove(false);
        return true;
    }
public:
    // Distinct verified v1 copy. Never switch or mutate the active workspace.
    static QString upgradeCandidateLocation(const QString &parent){
        return QDir(parent).filePath("e3-v2-candidate");
    }
    static bool prepareUpgradeCandidate(const QString &parent,QString *reason=nullptr) {
        if(!publish(parent,"e2-fictional-v1","e3-v2-candidate",reason,false))return false;
        p7fiction::Repository candidate(upgradeCandidateLocation(parent),true);
        if(!candidate.ready()||!candidate.upgradeToV2()||!candidate.integrity()){
            if(reason)*reason="Candidate upgrade refused; active v1 retained.";
            return false;
        }
        return true;
    }
    // Independent v2 copy for additive v3 engineering; active v2 is never switched.
    static QString operationsCandidateLocation(const QString &parent){
        return QDir(parent).filePath("e3-v3-candidate");
    }
    static bool prepareOperationsCandidate(const QString &parent,QString *reason=nullptr){
        if(!publish(parent,"e2-fictional-v1","e3-v3-candidate",reason,false))return false;
        p7fiction::Repository candidate(operationsCandidateLocation(parent),true,true);
        if(!candidate.ready()||!candidate.upgradeToV3()||!fingerprint(candidate)){
            if(reason)*reason="Operations candidate upgrade refused; active v2 retained.";
            return false;
        }
        return true;
    }
    // Caller holds the existing primary workspace lock. Retain an independent
    // v1 snapshot (including media) before a single transactional upgrade.
    static QString preUpgradeLocation(const QString &parent){
        return QDir(parent).filePath("e3-preupgrade-v1");
    }
    static bool activateV2(const QString &parent,QString *reason=nullptr,bool interruptForTest=false){
        const auto fail=[&](const QString &message){if(reason)*reason=message;return false;};
        if(reason)reason->clear();
        const auto path=SeedWorkspace::location(parent);
        const QFileInfo parentInfo(parent),source(path),file(QDir(path).filePath("fictional.sqlite"));
        if(!parentInfo.isDir()||parentInfo.isSymLink()||!source.isDir()||source.isSymLink()||
           !file.isFile()||file.isSymLink())return fail("Unsafe or missing primary workspace.");
        p7fiction::Repository active(path,true);
        const auto before=fingerprint(active);
        if(!before)return fail("Primary workspace could not be verified.");
        if(active.schemaVersion()==2)return true;
        if(active.schemaVersion()!=1)return fail("Unsupported schema.");
        QFileInfo backup(preUpgradeLocation(parent));
        if(!backup.exists()&&!backup.isSymLink()){
            if(!publish(parent,"e2-fictional-v1","e3-preupgrade-v1",reason,false))return false;
        }
        backup.refresh(); // Publication may have changed cached existence/type flags.
        // An interrupted upgrade may retry only with a matching intact backup.
        // Never overwrite a conflicting or unsafe backup.
        const QFileInfo backupDb(QDir(backup.filePath()).filePath("fictional.sqlite"));
        if(!backup.isDir()||backup.isSymLink()||!backupDb.isFile()||backupDb.isSymLink())
            return fail("Pre-upgrade backup unavailable or unsafe.");
        {
            p7fiction::Repository saved(backup.filePath());
            if(fingerprint(saved)!=before)return fail("Pre-upgrade backup differs from the current v1 records.");
        }
        const auto rows=active.fleetRows();
        if(!rows)return fail("Cannot verify pre-upgrade media.");
        QTemporaryDir verification(QDir(parent).filePath(".e3-media-check-XXXXXX"));
        if(!verification.isValid()||!copyMedia(path,verification.path(),*rows))
            return fail("Cannot verify pre-upgrade media.");
        const auto mediaNames=[](const QString &root)->std::optional<QStringList>{
            const QFileInfo dir(QDir(root).filePath("fleet_images"));
            if(dir.isSymLink()||(dir.exists()&&!dir.isDir()))return {};
            if(!dir.exists())return QStringList{};
            return QDir(dir.filePath()).entryList(QDir::AllEntries|QDir::NoDotAndDotDot|QDir::Hidden|QDir::System,QDir::Name);
        };
        const auto originals=mediaNames(verification.path()),copies=mediaNames(backup.filePath());
        if(!originals||!copies||*originals!=*copies)return fail("Pre-upgrade backup media inventory differs.");
        for(const auto &name:*originals){
            QFile a(QDir(verification.path()).filePath("fleet_images/"+name));
            QFile b(QDir(backup.filePath()).filePath("fleet_images/"+name));
            const QFileInfo info(b.fileName());
            if(!info.isFile()||info.isSymLink()||info.size()>8*1024*1024||
               !a.open(QIODevice::ReadOnly)||!b.open(QIODevice::ReadOnly)||
               a.readAll()!=b.readAll()||a.error()!=QFile::NoError||b.error()!=QFile::NoError)
                return fail("Pre-upgrade backup image differs.");
        }
        if(interruptForTest)return fail("Test interruption after backup, before upgrade.");
        if(fingerprint(active)!=before||!active.upgradeToV2())return fail("Upgrade refused; v1 retained.");
        // SQL migration is additive and atomic; independently verify reopened records.
        p7fiction::Repository reopened(path,true);
        if(!fingerprint(reopened)||reopened.schemaVersion()!=2||!reopened.fictionalProfiles())
            return fail("Upgraded workspace unavailable; independent v1 backup retained.");
        return true;
    }
    // Retain the existing v2 records and media in an independently verified
    // backup before a single additive v3 migration. Caller holds workspace lock.
    static QString preOperationsLocation(const QString &parent){
        return QDir(parent).filePath("e3-preupgrade-v2");
    }
    static bool activateV3(const QString &parent,QString *reason=nullptr,bool interruptForTest=false){
        const auto fail=[&](const QString &message){if(reason)*reason=message;return false;};
        if(reason)reason->clear();
        const auto path=SeedWorkspace::location(parent);
        const QFileInfo parentInfo(parent),source(path),file(QDir(path).filePath("fictional.sqlite"));
        if(!parentInfo.isDir()||parentInfo.isSymLink()||!source.isDir()||source.isSymLink()||
           !file.isFile()||file.isSymLink())return fail("Unsafe or missing primary workspace.");
        p7fiction::Repository active(path,true,true);
        const auto before=fingerprint(active);
        if(!before)return fail("Primary workspace could not be verified.");
        if(active.schemaVersion()==3)return true;
        if(active.schemaVersion()!=2)return fail("Unsupported schema.");
        QFileInfo backup(preOperationsLocation(parent));
        if(!backup.exists()&&!backup.isSymLink()){
            if(!publish(parent,"e2-fictional-v1","e3-preupgrade-v2",reason,false))return false;
        }
        backup.refresh(); // Publication may have changed cached existence/type flags.
        // An interrupted upgrade may retry only with a matching intact backup.
        // Never overwrite a conflicting or unsafe backup.
        const QFileInfo backupDb(QDir(backup.filePath()).filePath("fictional.sqlite"));
        if(!backup.isDir()||backup.isSymLink()||!backupDb.isFile()||backupDb.isSymLink())
            return fail("Pre-upgrade backup unavailable or unsafe.");
        {
            p7fiction::Repository saved(backup.filePath(),true);
            if(fingerprint(saved)!=before)return fail("Pre-upgrade backup differs from the current v2 records.");
        }
        const auto rows=active.fleetRows();
        if(!rows)return fail("Cannot verify pre-upgrade media.");
        QTemporaryDir verification(QDir(parent).filePath(".e3-media-check-XXXXXX"));
        if(!verification.isValid()||!copyMedia(path,verification.path(),*rows))
            return fail("Cannot verify pre-upgrade media.");
        const auto mediaNames=[](const QString &root)->std::optional<QStringList>{
            const QFileInfo dir(QDir(root).filePath("fleet_images"));
            if(dir.isSymLink()||(dir.exists()&&!dir.isDir()))return {};
            if(!dir.exists())return QStringList{};
            return QDir(dir.filePath()).entryList(QDir::AllEntries|QDir::NoDotAndDotDot|QDir::Hidden|QDir::System,QDir::Name);
        };
        const auto originals=mediaNames(verification.path()),copies=mediaNames(backup.filePath());
        if(!originals||!copies||*originals!=*copies)return fail("Pre-upgrade backup media inventory differs.");
        for(const auto &name:*originals){
            QFile a(QDir(verification.path()).filePath("fleet_images/"+name));
            QFile b(QDir(backup.filePath()).filePath("fleet_images/"+name));
            const QFileInfo info(b.fileName());
            if(!info.isFile()||info.isSymLink()||info.size()>8*1024*1024||
               !a.open(QIODevice::ReadOnly)||!b.open(QIODevice::ReadOnly)||
               a.readAll()!=b.readAll()||a.error()!=QFile::NoError||b.error()!=QFile::NoError)
                return fail("Pre-upgrade backup image differs.");
        }
        if(interruptForTest)return fail("Test interruption after backup, before upgrade.");
        if(fingerprint(active)!=before||!active.upgradeToV3())return fail("Upgrade refused; v2 retained.");
        // SQL migration is additive and atomic; independently verify reopened records.
        p7fiction::Repository reopened(path,true,true);
        if(!fingerprint(reopened)||reopened.schemaVersion()!=3||!reopened.fictionalProfiles()||
           !reopened.extensionRows()||!reopened.maintenanceRows()||!reopened.inspectionRows())
            return fail("Upgraded workspace unavailable; independent v2 backup retained.");
        return true;
    }
    // Shared explicit primary operator startup. Close the inspection
    // connection before migration so no reader holds the schema open.
    // Caller holds the existing workspace lock; recovery-only modes bypass this.
    static bool activatePrimary(const QString &parent,QString *reason=nullptr){
        if(reason)reason->clear();
        const auto path=SeedWorkspace::location(parent);
        const QFileInfo root(parent),folder(path),file(QDir(path).filePath("fictional.sqlite"));
        if(!root.isDir()||root.isSymLink()||!folder.isDir()||folder.isSymLink()||
           !file.isFile()||file.isSymLink()){
            if(reason)*reason="Unsafe or missing primary workspace.";
            return false;
        }
        int version=0;
        {
            p7fiction::Repository current(path,true,true);
            if(!current.ready()||!current.integrity()||!current.fleetRows()){
                if(reason)*reason="Primary workspace could not be verified.";
                return false;
            }
            version=current.schemaVersion();
        }
        if(version==1&&!activateV2(parent,reason))return false;
        // v2 and existing v3 use the same verified activation/reopen path.
        return activateV3(parent,reason);
    }
    static QString backupLocation(const QString &parent){return QDir(parent).filePath("e2-fictional-backup-v1");}
    static QString restoreLocation(const QString &parent){return QDir(parent).filePath("e2-fictional-restore-v1");}
    static bool backup(const QString &parent,QString *reason=nullptr,bool interruptForTest=false) {
        return publish(parent,"e2-fictional-v1","e2-fictional-backup-v1",reason,interruptForTest);
    }
    static bool restoreCandidate(const QString &parent,QString *reason=nullptr) {
        return publish(parent,"e2-fictional-backup-v1","e2-fictional-restore-v1",reason,false);
    }
};
}
