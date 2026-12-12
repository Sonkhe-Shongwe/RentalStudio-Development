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
        if(repo.schemaVersion()==2){
            const auto profiles=repo.fictionalProfiles();
            if(!profiles)return {};
            out<<qint64(profiles->size());
            for(const auto &profile:*profiles)out<<profile.first<<profile.second;
            out<<qint64(rows->reservations.size());
            for(const auto &r:rows->reservations)
                out<<r.id<<r.profileId<<r.vehicleId<<r.status<<r.rentalId<<r.start<<r.end<<r.dailyCents<<r.totalCents;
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
            p7fiction::Repository original(source,true);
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
                p7fiction::Repository candidate(stage.path(),true);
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
