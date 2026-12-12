#pragma once
// E3-04: reports are read-only projections of one validated fictional SQL snapshot.
#include "src/application/p7_sandbox/sqlite_repository.h"
#include <algorithm>
#include <QSaveFile>
#include <QJsonDocument>
#include <QJsonObject>

namespace e2 {
struct ReportFilter {
    QString kind="RENTALS",status="ALL";
    QDate from,to; // Inclusive start-date filter; invalid means omitted.
};
struct ReportRow {
    QString id,vehicleId,status,relatedId,detail;
    QDate start,end,actual;
    qint64 dailyCents=0,commitmentCents=0;
};
struct OperationsReport {
    ReportFilter filter;
    QList<ReportRow> rows;
    qint64 bookedCents=0; // Rental effective commitments only.
    qint64 reservedCents=0; // Outstanding reservations only, never converted twice.
    int active=0,returned=0,archived=0,reserved=0,cancelled=0,converted=0,scheduled=0,completed=0;
};
class ReportService final {
    const p7fiction::Repository &m_repo;
    static bool add(qint64 &total,qint64 amount){
        if(amount<0||total>std::numeric_limits<qint64>::max()-amount)return false;
        total+=amount;return true;
    }
    static QByteArray csvCell(const QString &value){
        QByteArray bytes=value.toUtf8();
        bytes.replace("\"","\"\"");
        return QByteArray("\"")+bytes+"\"";
    }
public:
    explicit ReportService(const p7fiction::Repository &repo):m_repo(repo){}
    static QStringList statuses(const QString &kind){
        if(kind=="RENTALS")return {"ALL","ACTIVE","RETURNED","ARCHIVED"};
        if(kind=="RESERVATIONS")return {"ALL","RESERVED","CANCELLED","CONVERTED"};
        if(kind=="MAINTENANCE")return {"ALL","SCHEDULED","CANCELLED","COMPLETED"};
        return {};
    }
    static bool valid(const ReportFilter &f){
        return statuses(f.kind).contains(f.status)&&(!f.from.isValid()||!f.to.isValid()||f.from<=f.to);
    }
    std::optional<OperationsReport> read(const ReportFilter &filter)const{
        if(!valid(filter)||!m_repo.ready()||m_repo.schemaVersion()!=3)return {};
        const auto snapshot=m_repo.fleetRows();
        if(!snapshot)return {};
        OperationsReport out;out.filter=filter;
        const auto matches=[&](const QString &status,const QDate &start){
            return (filter.status=="ALL"||filter.status==status)&&
                (!filter.from.isValid()||start>=filter.from)&&(!filter.to.isValid()||start<=filter.to);
        };
        if(filter.kind=="RENTALS"){
            for(const auto &r:snapshot->rentals)if(matches(r.status,r.start)){
                if(!add(out.bookedCents,r.totalCents))return {};
                out.active+=r.status=="ACTIVE";out.returned+=r.status=="RETURNED";out.archived+=r.status=="ARCHIVED";
                out.rows.append({r.id,r.vehicleId,r.status,{}, {},r.start,r.expected,r.actual,r.dailyCents,r.totalCents});
            }
        }else if(filter.kind=="RESERVATIONS"){
            for(const auto &r:snapshot->reservations)if(matches(r.status,r.start)){
                if(r.status=="RESERVED"&&!add(out.reservedCents,r.totalCents))return {};
                out.reserved+=r.status=="RESERVED";out.cancelled+=r.status=="CANCELLED";out.converted+=r.status=="CONVERTED";
                out.rows.append({QString::number(r.id),r.vehicleId,r.status,r.rentalId,{},r.start,r.end,{},r.dailyCents,r.totalCents});
            }
        }else{
            for(const auto &r:snapshot->maintenance)if(matches(r.status,r.start)){
                out.scheduled+=r.status=="SCHEDULED";out.cancelled+=r.status=="CANCELLED";out.completed+=r.status=="COMPLETED";
                out.rows.append({QString::number(r.id),r.vehicleId,r.status,{},r.reason,r.start,r.end,{},0,0});
            }
        }
        std::sort(out.rows.begin(),out.rows.end(),[](const ReportRow &a,const ReportRow &b){
            return a.start==b.start?a.id<b.id:a.start<b.start;
        });
        return out;
    }
    static QByteArray csv(const OperationsReport &report){
        // Fixed fields only. Never export customer names, contacts, free-text
        // vehicle labels or paths. Integer cents are the canonical amount.
        QByteArray bytes="dataset,id,vehicle_id,status,linked_rental_id,maintenance_reason,start_date,end_date,actual_return_date,daily_cents,booked_commitment_cents\r\n";
        for(const auto &r:report.rows){
            const bool money=report.filter.kind!="MAINTENANCE";
            const QStringList cells={report.filter.kind,r.id,r.vehicleId,r.status,r.relatedId,r.detail,
                r.start.toString(Qt::ISODate),r.end.toString(Qt::ISODate),r.actual.toString(Qt::ISODate),
                money?QString::number(r.dailyCents):QString(),money?QString::number(r.commitmentCents):QString()};
            for(qsizetype i=0;i<cells.size();++i){if(i)bytes+=',';bytes+=csvCell(cells[i]);}
            bytes+="\r\n";
        }
        return bytes;
    }
    // The operator selects an explicit local .csv destination; never overwrite
    // any file. Export the reviewed snapshot, not a newly changed data set.
    static bool exportNew(const OperationsReport &report,const QString &path){
        const QFileInfo info(path);
        if(!info.isAbsolute()||info.suffix().compare("csv",Qt::CaseInsensitive)!=0||
           info.exists()||info.isSymLink()||!info.dir().exists())return false;
        QFile output(info.absoluteFilePath());
        if(!output.open(QIODevice::WriteOnly|QIODevice::NewOnly))return false;
        const QByteArray bytes=csv(report);
        const bool ok=output.write(bytes)==bytes.size()&&output.flush();
        output.close();
        if(!ok)output.remove(); // Only the newly created export, never source data.
        return ok;
    }
};
// Small preferences file outside the ledger. No user data or arbitrary paths.
// Persist report type/status and Fleet view preference only when explicitly saved.
struct WorkspacePreferences {
    QString reportKind="RENTALS",reportStatus="ALL",fleetView="Gallery";
};
class PreferencesStore final {
    QString m_parent;
    QString path()const{return QDir(m_parent).filePath("e3-workspace-preferences.json");}
    static bool valid(const WorkspacePreferences &p){
        return ReportService::statuses(p.reportKind).contains(p.reportStatus)&&
            (p.fleetView=="Gallery"||p.fleetView=="Table");
    }
public:
    explicit PreferencesStore(QString parent):m_parent(std::move(parent)){}
    std::optional<WorkspacePreferences> load()const{
        const QFileInfo root(m_parent),info(path());
        if(!root.isDir()||root.isSymLink()||info.isSymLink())return {};
        if(!info.exists())return WorkspacePreferences{};
        if(!info.isFile()||info.size()>4096)return {};
        QFile f(path());if(!f.open(QIODevice::ReadOnly))return {};
        QJsonParseError error;
        const auto doc=QJsonDocument::fromJson(f.readAll(),&error);
        if(error.error!=QJsonParseError::NoError||!doc.isObject())return {};
        const auto o=doc.object();
        if(o.size()!=4||o.value("version").toInt()!=1)return {};
        WorkspacePreferences p{o.value("reportKind").toString(),o.value("reportStatus").toString(),o.value("fleetView").toString()};
        return valid(p)?std::optional<WorkspacePreferences>(p):std::nullopt;
    }
    bool save(const WorkspacePreferences &p)const{
        const QFileInfo root(m_parent),info(path());
        if(!valid(p)||!root.isDir()||root.isSymLink()||info.isSymLink()||
           (info.exists()&&!info.isFile()))return false;
        const auto bytes=QJsonDocument(QJsonObject{{"version",1},{"reportKind",p.reportKind},
            {"reportStatus",p.reportStatus},{"fleetView",p.fleetView}}).toJson(QJsonDocument::Compact);
        QSaveFile f(path());f.setDirectWriteFallback(false);
        return f.open(QIODevice::WriteOnly)&&f.write(bytes)==bytes.size()&&f.commit();
    }
};
}
