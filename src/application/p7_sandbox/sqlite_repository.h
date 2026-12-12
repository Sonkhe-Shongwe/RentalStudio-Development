#pragma once
// P7-H candidate typed SQLite repository. Not linked to Rental Studio runtime.
// Compile ONLY in the OFF-by-default fictional-only P7 CTest target.
#include <QDate>
#include <QDir>
#include <QFile>
#include <QHash>
#include <QList>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QUuid>
#include <QVariant>
#include <limits>
#include <optional>
#include <functional>
#include <utility>

namespace e2 { class SeedWorkspace; class WorkspaceRecovery; }
namespace p7fiction {
enum class Status { Ok, Invalid, Unavailable, Stale, Failed };
struct Quote {
    QString vehicleId;
    QDate date;
    int days=0;
    qint64 dailyCents=0;
    qint64 totalCents=0;
};
struct Booking { Status status=Status::Invalid; QString id; };
struct RentalView { QString id, vehicleId, status; qint64 totalCents=0; };
// Read-only P7-J projection DTOs: integer cents stay canonical.
// Both collections fail closed (nullopt) if any SQL field is invalid.
struct VehicleRow {
    QString id, kind, brand, model, state;
    int spec=0;
    qint64 rateCents=0;
};
struct RentalRow {
    QString id, vehicleId, status;
    QDate start, expected, actual;
    int days=0;
    qint64 dailyCents=0, totalCents=0;
};
// Fleet occupancy must be built from one consistent SQLite read transaction,
// not vehicle rows and rental rows observed across separate commits.
struct ReservationRow {
    qint64 id=0;
    int profileId=0;
    QString vehicleId,status,rentalId;
    QDate start,end;
    qint64 dailyCents=0,totalCents=0;
};
struct ReservationResult {Status status=Status::Invalid;qint64 id=0;};
// An immutable audit row preserves the previous contract and the added cents.
struct ExtensionRow {
    QString rentalId;
    QDate previousEnd,newEnd;
    qint64 previousTotalCents=0,dailyCents=0,additionalCents=0;
};
struct MaintenanceRow {
    qint64 id=0;
    QString vehicleId,reason,status;
    QDate start,end;
};
struct InspectionRow {
    QString rentalId,phase,condition;
    QDate date;
};
struct FleetRows {
    QList<VehicleRow> vehicles;
    QList<RentalRow> rentals;
    QList<ReservationRow> reservations;
    QList<ExtensionRow> extensions;
    QList<MaintenanceRow> maintenance;
    QList<InspectionRow> inspections;
};
class Repository final {
    friend class e2::SeedWorkspace;
    friend class e2::WorkspaceRecovery;
    // SQLite itself produces a consistent independent snapshot; never copy a live DB file.
    bool snapshotTo(const QString &path) const {
        const QFileInfo dest(path);
        if(!live||dest.exists()||dest.isSymLink())return false;
        QSqlQuery q(db);
        if(!q.prepare("VACUUM INTO ?"))return false;
        q.addBindValue(path);
        return q.exec();
    }
    QString m_root, m_connection;
    QSqlDatabase db;
    bool live=false, rejectNext=false;
    bool m_allowV2=false; // Explicit opt-in; original P7 laboratory remains strict v1.
    bool m_allowV3=false; // Disposable operations candidate only until native acceptance.
    // P7-AC: one authoritative, fixed fictional v1 table contract is used
    // for both schema creation and read-only reopen verification.
    static QString countersDdl(){
        return QStringLiteral(
            "CREATE TABLE counters(kind TEXT PRIMARY KEY CHECK(kind IN ('C','M','R')),"
            "next_id INTEGER NOT NULL CHECK(next_id>0))");
    }
    static QString vehiclesDdl(){
        return QStringLiteral(
            "CREATE TABLE vehicles(id TEXT PRIMARY KEY COLLATE NOCASE,"
            "kind TEXT NOT NULL CHECK(kind IN ('Car','Motorcycle')),"
            "brand TEXT NOT NULL,model TEXT NOT NULL,"
            "spec INTEGER NOT NULL CHECK(spec>0),"
            "rate_cents INTEGER NOT NULL CHECK(rate_cents>0),"
            "state TEXT NOT NULL DEFAULT 'ACTIVE' CHECK(state IN ('ACTIVE','RETIRED')))");
    }
    static QString rentalsDdl(){
        return QStringLiteral(
            "CREATE TABLE rentals(id TEXT PRIMARY KEY COLLATE NOCASE,"
            "vehicle_id TEXT NOT NULL REFERENCES vehicles(id) ON DELETE RESTRICT,"
            "start_date TEXT NOT NULL,expected_date TEXT NOT NULL,actual_date TEXT,"
            "days INTEGER NOT NULL CHECK(days BETWEEN 1 AND 365),"
            "daily_cents INTEGER NOT NULL CHECK(daily_cents>0),"
            "total_cents INTEGER NOT NULL CHECK(total_cents>0),"
            "status TEXT NOT NULL CHECK(status IN ('ACTIVE','RETURNED','ARCHIVED')),"
            "CHECK((status='ACTIVE' AND actual_date IS NULL) OR "
            "(status!='ACTIVE' AND actual_date IS NOT NULL)))");
    }
    static QString profilesDdl(){
        return QStringLiteral("CREATE TABLE fictional_profiles(id INTEGER PRIMARY KEY CHECK(id BETWEEN 1 AND 8),"
            "name TEXT NOT NULL UNIQUE CHECK(length(name)>0))");
    }
    static QString reservationsDdl(){
        return QStringLiteral("CREATE TABLE reservations(id INTEGER PRIMARY KEY CHECK(id>0),"
            "profile_id INTEGER NOT NULL REFERENCES fictional_profiles(id) ON DELETE RESTRICT,"
            "vehicle_id TEXT NOT NULL REFERENCES vehicles(id) ON DELETE RESTRICT,"
            "start_date TEXT NOT NULL,end_date TEXT NOT NULL,"
            "daily_cents INTEGER NOT NULL CHECK(daily_cents>0),"
            "total_cents INTEGER NOT NULL CHECK(total_cents>0),"
            "status TEXT NOT NULL CHECK(status IN ('RESERVED','CANCELLED','CONVERTED')),"
            "rental_id TEXT UNIQUE REFERENCES rentals(id) ON DELETE RESTRICT,"
            "CHECK(start_date<end_date),CHECK((status='CONVERTED' AND rental_id IS NOT NULL) OR "
            "(status!='CONVERTED' AND rental_id IS NULL)))");
    }
    static QString extensionsDdl(){
        return QStringLiteral("CREATE TABLE rental_extensions(rental_id TEXT NOT NULL REFERENCES rentals(id) ON DELETE RESTRICT,"
            "previous_end TEXT NOT NULL,new_end TEXT NOT NULL,"
            "previous_total_cents INTEGER NOT NULL CHECK(previous_total_cents>0),"
            "daily_cents INTEGER NOT NULL CHECK(daily_cents>0),"
            "additional_cents INTEGER NOT NULL CHECK(additional_cents>0),"
            "PRIMARY KEY(rental_id,previous_end),CHECK(previous_end<new_end))");
    }
    static QString maintenanceDdl(){
        return QStringLiteral("CREATE TABLE maintenance(id INTEGER PRIMARY KEY CHECK(id>0),"
            "vehicle_id TEXT NOT NULL REFERENCES vehicles(id) ON DELETE RESTRICT,"
            "start_date TEXT NOT NULL,end_date TEXT NOT NULL,"
            "reason TEXT NOT NULL CHECK(reason IN ('SERVICE','TYRES','REPAIR')),"
            "status TEXT NOT NULL CHECK(status IN ('SCHEDULED','CANCELLED','COMPLETED')),"
            "CHECK(start_date<end_date))");
    }
    static QString inspectionsDdl(){
        return QStringLiteral("CREATE TABLE rental_inspections(rental_id TEXT NOT NULL REFERENCES rentals(id) ON DELETE RESTRICT,"
            "phase TEXT NOT NULL CHECK(phase IN ('CHECKOUT','RETURN')),"
            "condition TEXT NOT NULL CHECK(condition IN ('GOOD','MINOR_WEAR','NEEDS_ATTENTION')),"
            "inspection_date TEXT NOT NULL,PRIMARY KEY(rental_id,phase))");
    }
    static bool validCondition(const QString &condition){
        return condition=="GOOD"||condition=="MINOR_WEAR"||condition=="NEEDS_ATTENTION";
    }
    static bool validReason(const QString &reason){
        return reason=="SERVICE"||reason=="TYRES"||reason=="REPAIR";
    }
    bool inspectionAllowed(const QString &condition)const{
        return condition.isEmpty()||(m_allowV3&&schemaVersion()==3&&validCondition(condition));
    }
    // Called only within the same booking or return transaction.
    bool insertInspection(const QString &id,const QString &phase,const QString &condition,const QDate &date){
        return condition.isEmpty()||run("INSERT INTO rental_inspections VALUES(?,?,?,?)",
            {id,phase,condition,date.toString(Qt::ISODate)});
    }
    static QString occupancyIndexDdl(){
        return QStringLiteral(
            "CREATE UNIQUE INDEX one_active ON rentals(vehicle_id COLLATE NOCASE)"
            " WHERE status='ACTIVE'");
    }
    bool sql(const QString &statement) {
        QSqlQuery q(db); return q.exec(statement);
    }
    bool run(const QString &statement,const QVariantList &values={}) {
        QSqlQuery q(db);
        if(!q.prepare(statement))return false;
        for(const auto &value:values)q.addBindValue(value);
        return q.exec();
    }
    QVariant one(const QString &statement,const QVariantList &values={}) const {
        QSqlQuery q(db);
        if(!q.prepare(statement))return {};
        for(const auto &value:values)q.addBindValue(value);
        return q.exec()&&q.next()?q.value(0):QVariant();
    }
    // A failed query is not evidence of zero conflicts.
    bool noRows(const QString &statement,const QVariantList &values) const {
        const auto value=one(statement,values);
        return value.isValid()&&value.toLongLong()==0;
    }
    bool noReservationReferences(const QString &id,bool unresolvedOnly) const {
        if(!m_allowV2)return true;
        const int version=schemaVersion();
        if(version==1)return true;
        if(version!=2&&version!=3)return false;
        return unresolvedOnly?noRows("SELECT count(*) FROM reservations WHERE vehicle_id=? COLLATE NOCASE AND status='RESERVED'",{id}):
            noRows("SELECT count(*) FROM reservations WHERE vehicle_id=? COLLATE NOCASE",{id});
    }
    bool noReservationOverlap(const QString &id,const QDate &start,const QDate &end,qint64 except=0) const {
        if(!m_allowV2)return true;
        const int version=schemaVersion();
        if(version==1)return true;
        if(version!=2&&version!=3)return false;
        return noRows("SELECT count(*) FROM reservations WHERE vehicle_id=? COLLATE NOCASE AND status='RESERVED' AND id<>?"
            " AND start_date<? AND end_date>?",{id,except,end.toString(Qt::ISODate),start.toString(Qt::ISODate)});
    }
    bool noMaintenanceReferences(const QString &id,bool unresolvedOnly) const {
        if(!m_allowV3)return true;
        const auto version=schemaVersion();
        if(version==1||version==2)return true;
        if(version!=3)return false;
        return unresolvedOnly?noRows("SELECT count(*) FROM maintenance WHERE vehicle_id=? COLLATE NOCASE AND status='SCHEDULED'",{id}):
            noRows("SELECT count(*) FROM maintenance WHERE vehicle_id=? COLLATE NOCASE",{id});
    }
    bool noMaintenanceOverlap(const QString &id,const QDate &start,const QDate &end) const {
        if(!m_allowV3)return true;
        const auto version=schemaVersion();
        if(version==1||version==2)return true;
        if(version!=3||!start.isValid()||!end.isValid())return false;
        return noRows("SELECT count(*) FROM maintenance WHERE vehicle_id=? COLLATE NOCASE AND status='SCHEDULED'"
            " AND start_date<? AND end_date>?",{id,end.toString(Qt::ISODate),start.toString(Qt::ISODate)});
    }
    bool begin() { return sql("BEGIN IMMEDIATE"); }
    void rollback() { sql("ROLLBACK"); }
    bool commit() {
        if(rejectNext){rejectNext=false;rollback();return false;}
        if(sql("COMMIT"))return true;
        rollback();return false;
    }
    std::optional<QString> issue(const QString &kind) {
        if(kind!="C"&&kind!="M"&&kind!="R")return {};
        auto value=one("SELECT next_id FROM counters WHERE kind=?",{kind});
        if(!value.isValid()||value.toLongLong()<1||
           value.toLongLong()==std::numeric_limits<qint64>::max())return {};
        if(!run("UPDATE counters SET next_id=next_id+1 WHERE kind=?",{kind}))return {};
        return kind+QString("%1").arg(value.toLongLong(),3,10,QChar('0'));
    }
    // E2 seed insertion is deliberately private; only the bundled-seed
    // workspace can call it after validating exact fictional resource bytes.
    bool importSeed(const FleetRows &seed) {
        if(!live || count("vehicles")!=0 || count("rentals")!=0 ||
           next("C")!=1 || next("M")!=1 || next("R")!=1 || !begin())return false;
        QHash<QString,qint64> high{{"C",0},{"M",0},{"R",0}};
        const auto observe=[&](const QString &id,const QString &prefix){
            bool ok=false;const qint64 n=id.mid(1).toLongLong(&ok);
            if(!ok || n<1 || n==std::numeric_limits<qint64>::max() ||
               id!=prefix+QString("%1").arg(n,3,10,QChar('0')))return false;
            high[prefix]=qMax(high.value(prefix),n);return true;
        };
        for(const auto &v:seed.vehicles) {
            const QString prefix=v.kind=="Car"?"C":"M";
            if(!observe(v.id,prefix)||!run("INSERT INTO vehicles VALUES(?,?,?,?,?,?,?)",
                  {v.id,v.kind,v.brand,v.model,v.spec,v.rateCents,v.state})) {
                rollback();return false;
            }
        }
        for(const auto &r:seed.rentals) {
            const QVariant actual=r.actual.isValid()?QVariant(r.actual.toString(Qt::ISODate)):QVariant();
            if(!observe(r.id,"R")||!run("INSERT INTO rentals VALUES(?,?,?,?,?,?,?,?,?)",
                  {r.id,r.vehicleId,r.start.toString(Qt::ISODate),r.expected.toString(Qt::ISODate),
                   actual,r.days,r.dailyCents,r.totalCents,r.status})) {
                rollback();return false;
            }
        }
        for(auto i=high.cbegin();i!=high.cend();++i)if(!run("UPDATE counters SET next_id=? WHERE kind=?",
            {i.value()+1,i.key()})){rollback();return false;}
        if(!integrity() || !vehicleRows() || !rentalRows()){rollback();return false;}
        return commit();
    }
public:
    explicit Repository(const QString &root,bool allowV2=false,bool allowV3=false)
       : m_root(QDir::cleanPath(root)),
         m_connection("p7h-"+QUuid::createUuid().toString(QUuid::WithoutBraces)),
         m_allowV2(allowV2||allowV3),m_allowV3(allowV3) {
        QFileInfo folder(m_root),flag(QDir(m_root).filePath(".fictional-only"));
        if(!folder.isDir()||folder.isSymLink()||flag.isSymLink())return;
        QFile file(flag.filePath());
        if(!file.open(QIODevice::ReadOnly)||
           file.readAll()!="P7-H GENERATED FICTIONAL ONLY\n"||
           !QSqlDatabase::isDriverAvailable("QSQLITE"))return;
        QFileInfo path(QDir(m_root).filePath("fictional.sqlite"));
        if(path.isSymLink())return;
        db=QSqlDatabase::addDatabase("QSQLITE",m_connection);
        db.setDatabaseName(path.filePath());
        if(!db.open()||!sql("PRAGMA foreign_keys=ON")||
           !sql("PRAGMA busy_timeout=0")||!sql("PRAGMA synchronous=FULL"))return;
        if(integrity())live=true;
    }
    ~Repository() {
        db.close();db=QSqlDatabase();
        if(QSqlDatabase::contains(m_connection))QSqlDatabase::removeDatabase(m_connection);
    }
    Repository(const Repository&)=delete;
    Repository& operator=(const Repository&)=delete;
    bool ready()const{return live;}
    int schemaVersion()const{return db.isOpen()?one("PRAGMA user_version").toInt():0;}
    bool integrity()const {
        const int version=schemaVersion();
        if(!db.isOpen()||(version!=1&&!(m_allowV2&&version==2)&&!(m_allowV3&&version==3))||
           one("PRAGMA foreign_keys").toInt()!=1||
           one("PRAGMA integrity_check").toString()!="ok")return false;
        // P7-AC: an unchanged user_version and SQLite integrity_check=ok
        // do not prove that the v1 CHECK, PK, FK and NOT NULL constraints
        // still exist. Reject a mutated DDL contract, without migrating it.
        const auto exactTable=[&](const QString &name,const QString &expected){
            const QVariant stored=one(
                "SELECT sql FROM sqlite_master WHERE type='table' AND name=?",
                {name});
            return stored.isValid()&&stored.toString()==expected;
        };
        if(!exactTable("counters",countersDdl())||
           !exactTable("vehicles",vehiclesDdl())||
           !exactTable("rentals",rentalsDdl()))return false;
        if(version>=2) {
            if(!exactTable("fictional_profiles",profilesDdl())||
               !exactTable("reservations",reservationsDdl())||
               one("SELECT count(*) FROM fictional_profiles").toInt()!=8)return false;
            for(int i=1;i<=8;++i)
                if(one("SELECT name FROM fictional_profiles WHERE id=?",{i}).toString()!=
                    QString("Fictional Customer %1").arg(i,2,10,QChar('0')))return false;
        }
        if(version==3&&(!exactTable("rental_extensions",extensionsDdl())||
           !exactTable("maintenance",maintenanceDdl())||!exactTable("rental_inspections",inspectionsDdl())))return false;
        // P7-V: also require the exact v1 partial UNIQUE occupancy index.
        const QVariant activeIndex=one(
            "SELECT sql FROM sqlite_master WHERE type='index' AND name='one_active'"
        );
        if(!activeIndex.isValid()||
           activeIndex.toString()!=occupancyIndexDdl())return false;
        // All three issued-ID sequences must be present and usable.
        // PRAGMA integrity_check does not validate these business invariants.
        const QVariant all=one("SELECT count(*) FROM counters");
        const QVariant valid=one(
            "SELECT count(*) FROM counters WHERE kind IN ('C','M','R') AND next_id>0");
        if(!all.isValid()||!valid.isValid()||
           all.toInt()!=3||valid.toInt()!=3)return false;
        // P7-AA: require already-issued IDs below their C/M/R counters.
        // Page integrity does not detect a maliciously rewound sequence.
        QHash<QString,qint64> nextIds;
        QSqlQuery sequences(db);
        if(!sequences.exec("SELECT kind,next_id FROM counters"))return false;
        while(sequences.next()){
            const QString kind=sequences.value(0).toString();
            bool numeric=false;
            const qint64 nextId=sequences.value(1).toLongLong(&numeric);
            if((kind!="C"&&kind!="M"&&kind!="R")||
               !numeric||nextId<1||nextIds.contains(kind))return false;
            nextIds.insert(kind,nextId);
        }
        if(nextIds.size()!=3)return false;
        const auto validIssuedId=[&](const QString &id,const QString &prefix){
            if(!id.startsWith(prefix))return false;
            bool numeric=false;
            const qint64 number=id.mid(1).toLongLong(&numeric);
            return numeric&&number>0&&number<nextIds.value(prefix)&&
                id==prefix+QString("%1").arg(number,3,10,QChar('0'));
        };
        QSqlQuery vehicleIds(db);
        if(!vehicleIds.exec("SELECT id,kind FROM vehicles"))return false;
        while(vehicleIds.next()){
            const QString kind=vehicleIds.value(1).toString();
            const QString prefix=kind=="Car"?"C":kind=="Motorcycle"?"M":"";
            if(prefix.isEmpty()||
               !validIssuedId(vehicleIds.value(0).toString(),prefix))return false;
        }
        QSqlQuery rentalIds(db);
        if(!rentalIds.exec("SELECT id FROM rentals"))return false;
        while(rentalIds.next()){
            if(!validIssuedId(rentalIds.value(0).toString(),"R"))return false;
        }
        QSqlQuery q(db);
        return q.exec("PRAGMA foreign_key_check")&&!q.next()&&
            one("SELECT count(*) FROM vehicles").isValid()&&
            one("SELECT count(*) FROM rentals").isValid();
    }
    // Additive migration on a verified disposable candidate only at this stage.
    bool upgradeToV2() {
        if(!m_allowV2||!live||schemaVersion()!=1||!integrity()||!fleetRows()||!begin())return false;
        if(!sql(profilesDdl())||!sql(reservationsDdl())){rollback();return false;}
        for(int i=1;i<=8;++i)
            if(!run("INSERT INTO fictional_profiles VALUES(?,?)",
                {i,QString("Fictional Customer %1").arg(i,2,10,QChar('0'))})){
                rollback();return false;
            }
        if(!sql("PRAGMA user_version=2")||!integrity()){rollback();return false;}
        return commit();
    }
    // Candidate-only additive upgrade; no automatic normal startup migration.
    bool upgradeToV3() {
        if(!m_allowV3||!live||schemaVersion()!=2||!integrity()||!fleetRows()||!begin())return false;
        if(!sql(extensionsDdl())||!sql(maintenanceDdl())||!sql(inspectionsDdl())||
           !sql("PRAGMA user_version=3")||!integrity()){
            rollback();return false;
        }
        return commit();
    }
    std::optional<QList<ExtensionRow>> extensionRows() const {
        if(!live||!m_allowV3||schemaVersion()!=3)return {};
        QSqlQuery q(db);
        if(!q.exec("SELECT rental_id,previous_end,new_end,previous_total_cents,daily_cents,additional_cents"
                   " FROM rental_extensions ORDER BY rental_id,previous_end"))return {};
        QList<ExtensionRow> rows;
        while(q.next()){
            ExtensionRow row{q.value(0).toString(),QDate::fromString(q.value(1).toString(),Qt::ISODate),
                QDate::fromString(q.value(2).toString(),Qt::ISODate),q.value(3).toLongLong(),
                q.value(4).toLongLong(),q.value(5).toLongLong()};
            const auto days=row.previousEnd.daysTo(row.newEnd);
            if(row.rentalId.isEmpty()||!row.previousEnd.isValid()||!row.newEnd.isValid()||
               row.previousEnd.toString(Qt::ISODate)!=q.value(1).toString()||
               row.newEnd.toString(Qt::ISODate)!=q.value(2).toString()||days<1||days>365||
               row.previousTotalCents<=0||row.dailyCents<=0||
               row.dailyCents>std::numeric_limits<qint64>::max()/days||
               row.additionalCents!=row.dailyCents*days||
               row.previousTotalCents>std::numeric_limits<qint64>::max()-row.additionalCents)return {};
            rows.append(row);
        }
        if(q.lastError().isValid())return {};
        return rows;
    }
    std::optional<QList<MaintenanceRow>> maintenanceRows() const {
        if(!live||!m_allowV3||schemaVersion()!=3)return {};
        QSqlQuery q(db);
        if(!q.exec("SELECT id,vehicle_id,reason,status,start_date,end_date FROM maintenance ORDER BY id"))return {};
        QList<MaintenanceRow> rows;
        qint64 last=0;
        while(q.next()){
            MaintenanceRow r{q.value(0).toLongLong(),q.value(1).toString(),q.value(2).toString(),
                q.value(3).toString(),QDate::fromString(q.value(4).toString(),Qt::ISODate),
                QDate::fromString(q.value(5).toString(),Qt::ISODate)};
            if(r.id<=last||r.vehicleId.isEmpty()||!validReason(r.reason)||
               (r.status!="SCHEDULED"&&r.status!="CANCELLED"&&r.status!="COMPLETED")||
               !r.start.isValid()||!r.end.isValid()||r.start.daysTo(r.end)<1||r.start.daysTo(r.end)>365||
               r.start.toString(Qt::ISODate)!=q.value(4).toString()||
               r.end.toString(Qt::ISODate)!=q.value(5).toString())return {};
            last=r.id;rows.append(r);
        }
        if(q.lastError().isValid())return {};
        return rows;
    }
    std::optional<QList<InspectionRow>> inspectionRows() const {
        if(!live||!m_allowV3||schemaVersion()!=3)return {};
        QSqlQuery q(db);
        if(!q.exec("SELECT rental_id,phase,condition,inspection_date FROM rental_inspections ORDER BY rental_id,phase"))return {};
        QList<InspectionRow> rows;
        while(q.next()){
            InspectionRow r{q.value(0).toString(),q.value(1).toString(),q.value(2).toString(),
                QDate::fromString(q.value(3).toString(),Qt::ISODate)};
            if(r.rentalId.isEmpty()||(r.phase!="CHECKOUT"&&r.phase!="RETURN")||!validCondition(r.condition)||
               !r.date.isValid()||r.date.toString(Qt::ISODate)!=q.value(3).toString())return {};
            rows.append(r);
        }
        if(q.lastError().isValid())return {};
        return rows;
    }
    ReservationResult scheduleMaintenance(const QString &vehicleId,const QString &reason,
                                           const QDate &start,const QDate &end,const QDate &today){
        if(!live||!m_allowV3||schemaVersion()!=3||!validReason(reason)||!today.isValid()||
           !start.isValid()||!end.isValid()||start<today||start.daysTo(end)<1||start.daysTo(end)>365)
            return {Status::Invalid,0};
        if(!begin())return {Status::Failed,0};
        const auto id=one("SELECT id FROM vehicles WHERE id=? AND state='ACTIVE'",{vehicleId.trimmed()}).toString();
        if(id.isEmpty()||!noMaintenanceOverlap(id,start,end)||!noReservationOverlap(id,start,end)||
           !noRows("SELECT count(*) FROM rentals WHERE vehicle_id=? AND status='ACTIVE'"
                   " AND (expected_date<=? OR (start_date<? AND expected_date>?))",
                   {id,today.toString(Qt::ISODate),end.toString(Qt::ISODate),start.toString(Qt::ISODate)})){
            rollback();return {Status::Unavailable,0};
        }
        const auto max=one("SELECT coalesce(max(id),0) FROM maintenance");
        if(!max.isValid()||max.toLongLong()==std::numeric_limits<qint64>::max()){
            rollback();return {Status::Failed,0};
        }
        const qint64 next=max.toLongLong()+1;
        if(!run("INSERT INTO maintenance VALUES(?,?,?,?,?,'SCHEDULED')",
                {next,id,start.toString(Qt::ISODate),end.toString(Qt::ISODate),reason})){
            rollback();return {Status::Failed,0};
        }
        return commit()?ReservationResult{Status::Ok,next}:ReservationResult{Status::Failed,0};
    }
    Status resolveMaintenance(qint64 id,bool complete,const QDate &today){
        if(!live||!m_allowV3||schemaVersion()!=3||id<=0||!today.isValid())return Status::Invalid;
        if(!begin())return Status::Failed;
        const auto rows=maintenanceRows();
        if(!rows){rollback();return Status::Failed;}
        for(const auto &r:*rows)if(r.id==id){
            if(r.status!="SCHEDULED"||(complete&&(today<r.start||
                !noRows("SELECT count(*) FROM rentals WHERE vehicle_id=? AND status='ACTIVE'",{r.vehicleId})))){
                rollback();return Status::Unavailable;
            }
            if(!run("UPDATE maintenance SET status=? WHERE id=?",
                    {complete?QString("COMPLETED"):QString("CANCELLED"),id})){
                rollback();return Status::Failed;
            }
            return commit()?Status::Ok:Status::Failed;
        }
        rollback();return Status::Unavailable;
    }
    std::optional<ExtensionRow> extensionQuote(const QString &id,const QDate &newEnd,const QDate &today) const {
        if(!live||!m_allowV3||schemaVersion()!=3||!today.isValid()||!newEnd.isValid())return {};
        const auto rentals=rentalRows();
        if(!rentals)return {};
        for(const auto &r:*rentals)if(r.id.compare(id.trimmed(),Qt::CaseInsensitive)==0){
            // Overdue contracts must be returned rather than retroactively extended.
            const auto extra=r.expected.daysTo(newEnd);
            if(r.status!="ACTIVE"||r.expected<today||extra<1||extra>365-r.days||
               r.dailyCents>std::numeric_limits<qint64>::max()/extra||
               (!noReservationOverlap(r.vehicleId,r.expected,newEnd)||!noMaintenanceOverlap(r.vehicleId,r.expected,newEnd)))return {};
            const auto amount=r.dailyCents*extra;
            if(r.totalCents>std::numeric_limits<qint64>::max()-amount)return {};
            return ExtensionRow{r.id,r.expected,newEnd,r.totalCents,r.dailyCents,amount};
        }
        return {};
    }
    Status extendRental(const ExtensionRow &review,const QDate &today) {
        if(!live||!m_allowV3||schemaVersion()!=3||!today.isValid()||!review.newEnd.isValid())return Status::Invalid;
        if(!begin())return Status::Failed;
        const auto fresh=extensionQuote(review.rentalId,review.newEnd,today);
        if(!fresh){rollback();return Status::Unavailable;}
        if(fresh->previousEnd!=review.previousEnd||fresh->previousTotalCents!=review.previousTotalCents||
           fresh->dailyCents!=review.dailyCents||fresh->additionalCents!=review.additionalCents){
            rollback();return Status::Stale;
        }
        const auto extra=fresh->previousEnd.daysTo(fresh->newEnd);
        if(!run("INSERT INTO rental_extensions VALUES(?,?,?,?,?,?)",
                {fresh->rentalId,fresh->previousEnd.toString(Qt::ISODate),fresh->newEnd.toString(Qt::ISODate),
                 fresh->previousTotalCents,fresh->dailyCents,fresh->additionalCents})||
           !run("UPDATE rentals SET expected_date=?,days=days+?,total_cents=total_cents+? WHERE id=? AND status='ACTIVE'",
                {fresh->newEnd.toString(Qt::ISODate),extra,fresh->additionalCents,fresh->rentalId})){
            rollback();return Status::Failed;
        }
        return commit()?Status::Ok:Status::Failed;
    }
    std::optional<QList<QPair<int,QString>>> fictionalProfiles() const {
        if(!live||schemaVersion()<2)return {};
        QSqlQuery q(db);
        if(!q.exec("SELECT id,name FROM fictional_profiles ORDER BY id"))return {};
        QList<QPair<int,QString>> rows;
        while(q.next()){
            const int id=q.value(0).toInt();
            const auto name=q.value(1).toString();
            if(id!=rows.size()+1||id>8||name!=QString("Fictional Customer %1").arg(id,2,10,QChar('0')))return {};
            rows.append({id,name});
        }
        if(rows.size()!=8)return {};
        return rows;
    }
    std::optional<QList<ReservationRow>> reservationRows() const {
        if(!live||!m_allowV2||schemaVersion()<2)return {};
        QSqlQuery q(db);
        if(!q.exec("SELECT id,profile_id,vehicle_id,status,rental_id,start_date,end_date,daily_cents,total_cents"
                   " FROM reservations ORDER BY id"))return {};
        QList<ReservationRow> rows;
        qint64 last=0;
        while(q.next()){
            ReservationRow r{q.value(0).toLongLong(),q.value(1).toInt(),
                q.value(2).toString(),q.value(3).toString(),q.value(4).toString(),
                QDate::fromString(q.value(5).toString(),Qt::ISODate),
                QDate::fromString(q.value(6).toString(),Qt::ISODate),
                q.value(7).toLongLong(),q.value(8).toLongLong()};
            const auto days=r.start.daysTo(r.end);
            if(r.id<=last||r.profileId<1||r.profileId>8||r.vehicleId.isEmpty()||
               !r.start.isValid()||!r.end.isValid()||days<1||days>365||
               r.start.toString(Qt::ISODate)!=q.value(5).toString()||
               r.end.toString(Qt::ISODate)!=q.value(6).toString()||
               r.dailyCents<=0||r.dailyCents>std::numeric_limits<qint64>::max()/days||
               r.totalCents!=r.dailyCents*days||
               (r.status!="RESERVED"&&r.status!="CANCELLED"&&r.status!="CONVERTED")||
               (r.status=="CONVERTED")!=!r.rentalId.isEmpty())return {};
            last=r.id;rows.append(r);
        }
        if(q.lastError().isValid())return {};
        return rows;
    }
    std::optional<Quote> reservationQuote(const QString &id,int profile,const QDate &start,
                                           const QDate &end,const QDate &today)const {
        const auto days=start.daysTo(end);
        if(!live||!m_allowV2||schemaVersion()<2||profile<1||profile>8||
           !today.isValid()||!start.isValid()||!end.isValid()||start<today||
           days<1||days>365||!noReservationOverlap(id,start,end)||!noMaintenanceOverlap(id,start,end))return {};
        // Future non-overlapping reservations are allowed, but overdue
        // active rentals must be actually returned before new commitments.
        if(!noRows("SELECT count(*) FROM rentals WHERE vehicle_id=? AND status='ACTIVE'"
            " AND (expected_date<=? OR (start_date<? AND expected_date>?))",
            {id,today.toString(Qt::ISODate),end.toString(Qt::ISODate),start.toString(Qt::ISODate)}))return {};
        QSqlQuery q(db);
        if(!q.prepare("SELECT id,rate_cents FROM vehicles WHERE id=? AND state='ACTIVE'"))return {};
        q.addBindValue(id);
        if(!q.exec()||!q.next())return {};
        const qint64 rate=q.value(1).toLongLong();
        if(rate<=0||rate>std::numeric_limits<qint64>::max()/days)return {};
        return Quote{q.value(0).toString(),start,int(days),rate,rate*days};
    }
    ReservationResult reserve(int profile,const Quote &review,const QDate &today) {
        if(!live||!m_allowV2||schemaVersion()<2||profile<1||profile>8||
           review.days<1||review.days>365||!review.date.isValid()||!today.isValid()||review.date<today)
            return {Status::Invalid,0};
        if(!begin())return {Status::Failed,0};
        const auto end=review.date.addDays(review.days);
        const auto fresh=reservationQuote(review.vehicleId,profile,review.date,end,today);
        if(!fresh){rollback();return {Status::Unavailable,0};}
        if(fresh->dailyCents!=review.dailyCents||fresh->totalCents!=review.totalCents){
            rollback();return {Status::Stale,0};
        }
        const auto max=one("SELECT coalesce(max(id),0) FROM reservations");
        if(!max.isValid()||max.toLongLong()==std::numeric_limits<qint64>::max()){
            rollback();return {Status::Failed,0};
        }
        const qint64 id=max.toLongLong()+1;
        if(!run("INSERT INTO reservations VALUES(?,?,?,?,?,?,?,'RESERVED',NULL)",
                {id,profile,fresh->vehicleId,review.date.toString(Qt::ISODate),
                 end.toString(Qt::ISODate),fresh->dailyCents,fresh->totalCents})){
            rollback();return {Status::Failed,0};
        }
        return commit()?ReservationResult{Status::Ok,id}:ReservationResult{Status::Failed,0};
    }
    Status cancelReservation(qint64 id) {
        if(!live||!m_allowV2||schemaVersion()<2||id<=0)return Status::Invalid;
        if(!begin())return Status::Failed;
        if(one("SELECT status FROM reservations WHERE id=?",{id}).toString()!="RESERVED"){
            rollback();return Status::Unavailable;
        }
        if(!run("UPDATE reservations SET status='CANCELLED' WHERE id=?",{id})){
            rollback();return Status::Failed;
        }
        return commit()?Status::Ok:Status::Failed;
    }
    Booking convertReservation(qint64 id,const QDate &today,const QString &condition={}) {
        if(!live||!m_allowV2||schemaVersion()<2||id<=0||!today.isValid()||!inspectionAllowed(condition))return {Status::Invalid,{}};
        if(!begin())return {Status::Failed,{}};
        const auto rows=reservationRows();
        if(!rows){rollback();return {Status::Failed,{}};}
        for(const auto &r:*rows)if(r.id==id){
            if(r.status!="RESERVED"||r.start!=today||state(r.vehicleId)!="ACTIVE"||
               !noRows("SELECT count(*) FROM rentals WHERE vehicle_id=? AND status='ACTIVE'",{r.vehicleId})||
               (!noReservationOverlap(r.vehicleId,r.start,r.end,id)||!noMaintenanceOverlap(r.vehicleId,r.start,r.end))){
                rollback();return {Status::Unavailable,{}};
            }
            const auto issued=issue("R");
            if(!issued||!run("INSERT INTO rentals VALUES(?,?,?,?,NULL,?,?,?,'ACTIVE')",
               {*issued,r.vehicleId,r.start.toString(Qt::ISODate),r.end.toString(Qt::ISODate),
                int(r.start.daysTo(r.end)),r.dailyCents,r.totalCents})||
               !run("UPDATE reservations SET status='CONVERTED',rental_id=? WHERE id=?",{*issued,id})||
               !insertInspection(*issued,"CHECKOUT",condition,today)){
                rollback();return {Status::Failed,{}};
            }
            return commit()?Booking{Status::Ok,*issued}:Booking{Status::Failed,{}};
        }
        rollback();return {Status::Unavailable,{}};
    }
    bool createNew() {
        if(live||!db.isOpen()||one("PRAGMA user_version").toInt()!=0||
           one("SELECT count(*) FROM sqlite_master WHERE type='table' AND name NOT LIKE 'sqlite_%'").toInt()!=0)return false;
        const QStringList schema={
            countersDdl(),
            "INSERT INTO counters VALUES('C',1),('M',1),('R',1)",
            vehiclesDdl(),
            rentalsDdl(),
            occupancyIndexDdl(),
            "PRAGMA user_version=1"
        };
        if(!begin())return false;
        for(const auto &s:schema)if(!sql(s)){rollback();return false;}
        if(!commit())return false;
        live=integrity();return live;
    }
    static std::optional<qint64> cents(const QString &input) {
        static const QRegularExpression re("^[0-9]+\\.[0-9]{2}$");
        if(!re.match(input).hasMatch())return {};
        bool ok=false;const auto pos=input.indexOf('.');
        auto major=input.left(pos).toLongLong(&ok);
        if(!ok||major<0)return {};
        auto minor=input.mid(pos+1).toInt(&ok);
        if(!ok)return {};
        // P7-AB: reserve only the actual remaining cents in the last
        // representable whole unit. Reject .08+ after 92233720368547758,
        // but do not reject valid .00-.07 within the signed qint64 ceiling.
        const qint64 maxCents=std::numeric_limits<qint64>::max();
        if(major>maxCents/100||
           (major==maxCents/100&&minor>maxCents%100))return {};
        auto value=major*100+minor;
        return value>0?std::optional<qint64>(value):std::nullopt;
    }
    Status vehicle(const QString &kind,const QString &brand,
                   const QString &model,const QString &price,int spec,
                   QString *id=nullptr) {
        if(id)id->clear();
        auto value=cents(price);
        QString prefix=kind=="Car"?"C":kind=="Motorcycle"?"M":"";
        if(!live||prefix.isEmpty()||brand.trimmed().isEmpty()||
           model.trimmed().isEmpty()||brand.contains('|')||model.contains('|')||
           brand.contains('\n')||model.contains('\n')||
           brand.contains('\r')||model.contains('\r')||spec<=0||!value)return Status::Invalid;
        if(!begin())return Status::Failed;
        auto next=issue(prefix);
        if(!next||!run("INSERT INTO vehicles(id,kind,brand,model,spec,rate_cents,state)"
             " VALUES(?,?,?,?,?,?,'ACTIVE')",
             {*next,kind,brand.trimmed(),model.trimmed(),spec,*value})){
            rollback();return Status::Failed;
        }
        if(!commit())return Status::Failed;
        if(id)*id=*next;
        return Status::Ok;
    }
    std::optional<Quote> quote(const QString &id,int days,const QDate &date)const{
        if(!live||days<1||days>365||!date.isValid()||!date.addDays(days).isValid())return {};
        if(!noReservationOverlap(id,date,date.addDays(days))||!noMaintenanceOverlap(id,date,date.addDays(days)))return {};
        QSqlQuery q(db);
        q.prepare("SELECT id,rate_cents FROM vehicles v WHERE id=? AND state='ACTIVE'"
                  " AND NOT EXISTS(SELECT 1 FROM rentals r WHERE r.vehicle_id=v.id"
                  " AND r.status='ACTIVE')");
        q.addBindValue(id);
        if(!q.exec()||!q.next())return {};
        auto rate=q.value(1).toLongLong();
        if(rate<=0||rate>std::numeric_limits<qint64>::max()/days)return {};
        return Quote{q.value(0).toString(),date,days,rate,rate*days};
    }
    Booking book(const Quote &review,const QDate &today,const QString &condition={}) {
        if(!live||!today.isValid()||review.date!=today||review.days<1||
           review.days>365||!inspectionAllowed(condition))return {Status::Invalid,{}};
        if(!begin())return {Status::Failed,{}};
        auto fresh=quote(review.vehicleId,review.days,today);
        if(!fresh){rollback();return {Status::Unavailable,{}};}
        if(fresh->dailyCents!=review.dailyCents||
           fresh->totalCents!=review.totalCents){
            rollback();return {Status::Stale,{}};
        }
        auto id=issue("R");
        if(!id||!run("INSERT INTO rentals(id,vehicle_id,start_date,expected_date,"
            "actual_date,days,daily_cents,total_cents,status)"
            " VALUES(?,?,?,?,NULL,?,?,?,'ACTIVE')",
            {*id,fresh->vehicleId,today.toString(Qt::ISODate),
             today.addDays(review.days).toString(Qt::ISODate),
             review.days,fresh->dailyCents,fresh->totalCents})||!insertInspection(*id,"CHECKOUT",condition,today)){
            rollback();return {Status::Failed,{}};
        }
        if(!commit())return {Status::Failed,{}};
        return {Status::Ok,*id};
    }
    Status returnRental(const QString &id,const QDate &actual,const QDate &today,const QString &condition={}) {
        if(!live||!actual.isValid()||!today.isValid()||actual>today||!inspectionAllowed(condition))return Status::Invalid;
        if(!begin())return Status::Failed;
        const auto canonical=one("SELECT id FROM rentals WHERE id=? AND status='ACTIVE'",{id}).toString();
        auto start=one("SELECT start_date FROM rentals WHERE id=? AND status='ACTIVE'",{canonical});
        if(!start.isValid()){rollback();return Status::Unavailable;}
        if(actual<QDate::fromString(start.toString(),Qt::ISODate)){
            rollback();return Status::Invalid;
        }
        if(!run("UPDATE rentals SET status='RETURNED',actual_date=? WHERE id=? AND status='ACTIVE'",
                 {actual.toString(Qt::ISODate),canonical})||!insertInspection(canonical,"RETURN",condition,actual)){
            rollback();return Status::Failed;
        }
        return commit()?Status::Ok:Status::Failed;
    }
    Status archive(const QString &id) {
        if(!live)return Status::Invalid;
        if(!begin())return Status::Failed;
        if(one("SELECT status FROM rentals WHERE id=?",{id}).toString()!="RETURNED"){
            rollback();return Status::Unavailable;
        }
        if(!run("UPDATE rentals SET status='ARCHIVED' WHERE id=? AND status='RETURNED'",{id})){
            rollback();return Status::Failed;
        }
        return commit()?Status::Ok:Status::Failed;
    }
    // Preserve existing unreferenced removal, not retirement-by-default.
    // All historical references block removal and issued IDs stay consumed.
    Status removeUnreferenced(const QString &id) {
        if(!live)return Status::Invalid;
        if(!begin())return Status::Failed;
        if(!one("SELECT id FROM vehicles WHERE id=?",{id}).isValid() ||
           one("SELECT 1 FROM rentals WHERE vehicle_id=? COLLATE NOCASE",{id}).isValid() ||
           (!noReservationReferences(id,false)||!noMaintenanceReferences(id,false))) {
            rollback();return Status::Unavailable;
        }
        if(!run("DELETE FROM vehicles WHERE id=?",{id})){rollback();return Status::Failed;}
        return commit()?Status::Ok:Status::Failed;
    }
    Status retire(const QString &id) {
        if(!live)return Status::Invalid;
        if(!begin())return Status::Failed;
        if(!noReservationReferences(id,true)||!noMaintenanceReferences(id,true)||one("SELECT state FROM vehicles WHERE id=?",{id}).toString()!="ACTIVE"||
           one("SELECT 1 FROM rentals WHERE vehicle_id=? AND status='ACTIVE'",{id}).isValid()){
            rollback();return Status::Unavailable;
        }
        if(!run("UPDATE vehicles SET state='RETIRED' WHERE id=? AND state='ACTIVE'",{id})){
            rollback();return Status::Failed;
        }
        return commit()?Status::Ok:Status::Failed;
    }
    // E3-01: immutable ID/kind and booked rental amounts. The reviewed
    // record must still match inside the same writer transaction.
    Status editVehicle(const VehicleRow &reviewed,const QString &brand,
                       const QString &model,int spec,qint64 rateCents) {
        if(!live||reviewed.id.trimmed().isEmpty()||brand.trimmed().isEmpty()||
           model.trimmed().isEmpty()||brand.contains('|')||model.contains('|')||
           brand.contains('\n')||model.contains('\n')||brand.contains('\r')||model.contains('\r')||
           rateCents<=0||rateCents>100000000||
           (reviewed.kind=="Car"?(spec<2||spec>8):
            reviewed.kind=="Motorcycle"?(spec<50||spec>3000):true))return Status::Invalid;
        if(!begin())return Status::Failed;
        QSqlQuery current(db);
        if(!current.prepare("SELECT kind,brand,model,state,spec,rate_cents FROM vehicles WHERE id=?")) {
            rollback();return Status::Failed;
        }
        current.addBindValue(reviewed.id);
        if(!current.exec()){rollback();return Status::Failed;}
        if(!current.next()){current.finish();rollback();return Status::Unavailable;}
        const bool matches=current.value(0).toString()==reviewed.kind&&
            current.value(1).toString()==reviewed.brand&&current.value(2).toString()==reviewed.model&&
            current.value(3).toString()==reviewed.state&&current.value(4).toInt()==reviewed.spec&&
            current.value(5).toLongLong()==reviewed.rateCents;
        current.finish();
        if(!matches){rollback();return Status::Stale;}
        if(one("SELECT 1 FROM rentals WHERE vehicle_id=? AND status='ACTIVE'",{reviewed.id}).isValid()){
            rollback();return Status::Unavailable;
        }
        if((reviewed.brand!=brand.trimmed()||reviewed.model!=model.trimmed()||reviewed.spec!=spec)&&
           (!noReservationReferences(reviewed.id,true)||!noMaintenanceReferences(reviewed.id,true))){rollback();return Status::Unavailable;}
        if(!run("UPDATE vehicles SET brand=?,model=?,spec=?,rate_cents=? WHERE id=?",
                {brand.trimmed(),model.trimmed(),spec,rateCents,reviewed.id})){
            rollback();return Status::Failed;
        }
        return commit()?Status::Ok:Status::Failed;
    }
    Status reactivate(const QString &id) {
        if(!live)return Status::Invalid;
        if(!begin())return Status::Failed;
        if(one("SELECT state FROM vehicles WHERE id=?",{id}).toString()!="RETIRED"||
           one("SELECT 1 FROM rentals WHERE vehicle_id=? AND status='ACTIVE'",{id}).isValid()){
            rollback();return Status::Unavailable;
        }
        if(!run("UPDATE vehicles SET state='ACTIVE' WHERE id=? AND state='RETIRED'",{id})){
            rollback();return Status::Failed;
        }
        return commit()?Status::Ok:Status::Failed;
    }
    std::optional<RentalView> rental(const QString &id)const {
        if(!live)return {};
        QSqlQuery q(db);q.prepare("SELECT id,vehicle_id,status,total_cents FROM rentals WHERE id=?");
        q.addBindValue(id);if(!q.exec()||!q.next())return {};
        return RentalView{q.value(0).toString(),q.value(1).toString(),
                          q.value(2).toString(),q.value(3).toLongLong()};
    }
    QString state(const QString &id)const{
        return live?one("SELECT state FROM vehicles WHERE id=?",{id}).toString():QString();
    }
    int count(const QString &which)const{
        if(!live||(which!="rentals"&&which!="vehicles"))return -1;
        return one("SELECT count(*) FROM "+which).toInt();
    }
    qint64 next(const QString &kind)const{
        if(!live)return -1;
        auto v=one("SELECT next_id FROM counters WHERE kind=?",{kind});
        return v.isValid()?v.toLongLong():-1;
    }
    std::optional<QList<VehicleRow>> vehicleRows() const {
        if(!live)return {};
        QSqlQuery q(db);
        if(!q.exec("SELECT id,kind,brand,model,state,spec,rate_cents "
                   "FROM vehicles ORDER BY id COLLATE NOCASE"))return {};
        QList<VehicleRow> rows;
        while(q.next()) {
            VehicleRow v{q.value(0).toString(),q.value(1).toString(),
                q.value(2).toString(),q.value(3).toString(),
                q.value(4).toString(),q.value(5).toInt(),q.value(6).toLongLong()};
            if(v.id.isEmpty() || (v.kind!="Car"&&v.kind!="Motorcycle") ||
               v.brand.trimmed().isEmpty() || v.model.trimmed().isEmpty() ||
               (v.state!="ACTIVE"&&v.state!="RETIRED") ||
               v.spec<=0 || v.rateCents<=0)return {};
            rows.append(v);
        }
        return rows;
    }
    std::optional<QList<RentalRow>> rentalRows() const {
        if(!live)return {};
        QSqlQuery q(db);
        if(!q.exec("SELECT id,vehicle_id,status,start_date,expected_date,actual_date,"
                   "days,daily_cents,total_cents FROM rentals ORDER BY id COLLATE NOCASE"))
            return {};
        QList<RentalRow> rows;
        while(q.next()) {
            RentalRow r;
            r.id=q.value(0).toString();
            r.vehicleId=q.value(1).toString();
            r.status=q.value(2).toString();
            r.start=QDate::fromString(q.value(3).toString(),Qt::ISODate);
            r.expected=QDate::fromString(q.value(4).toString(),Qt::ISODate);
            r.actual=QDate::fromString(q.value(5).toString(),Qt::ISODate);
            r.days=q.value(6).toInt();
            r.dailyCents=q.value(7).toLongLong();
            r.totalCents=q.value(8).toLongLong();
            if(r.id.isEmpty() || r.vehicleId.isEmpty() ||
               (r.status!="ACTIVE"&&r.status!="RETURNED"&&r.status!="ARCHIVED") ||
               !r.start.isValid() || !r.expected.isValid() ||
               r.expected!=r.start.addDays(r.days) ||
               r.days<1 || r.days>365 ||
               (r.status=="ACTIVE"?r.actual.isValid():!r.actual.isValid()) ||
               (r.actual.isValid() && r.actual<r.start) ||
               r.dailyCents<=0 || r.totalCents<=0 ||
               r.dailyCents>std::numeric_limits<qint64>::max()/r.days ||
               r.dailyCents*r.days!=r.totalCents)return {};
            rows.append(r);
        }
        return rows;
    }
    std::optional<FleetRows> fleetRows(
        const std::function<void()> &betweenReadsForTest = {}) const {
        if(!live)return {};
        // BEGIN DEFERRED takes one snapshot on the first SELECT. This is a
        // read-only transaction and never reserves the database writer slot.
        QSqlQuery transaction(db);
        if(!transaction.exec("BEGIN"))return {};
        auto vehicles=vehicleRows();
        if(vehicles && betweenReadsForTest)
            betweenReadsForTest(); // Fixed sandbox regression hook only.
        auto rentals=vehicles ? rentalRows() : std::optional<QList<RentalRow>>{};
        if(!vehicles || !rentals) {
            transaction.exec("ROLLBACK");
            return {};
        }
        // P7-U: structural SQLite integrity does not necessarily guarantee
        // valid business relationships after external fixture tampering.
        // Refuse whole snapshot rather than publishing misleading KPIs.
        QSet<QString> vehicleIds, activeVehicles, occupied;
        for(const auto &v:*vehicles) {
            const QString id=v.id.toUpper();
            if(vehicleIds.contains(id)) {
                transaction.exec("ROLLBACK");
                return {};
            }
            vehicleIds.insert(id);
            if(v.state=="ACTIVE")activeVehicles.insert(id);
        }
        for(const auto &r:*rentals) {
            const QString id=r.vehicleId.toUpper();
            if(!vehicleIds.contains(id) ||
               (r.status=="ACTIVE" &&
                (!activeVehicles.contains(id) || occupied.contains(id)))) {
                transaction.exec("ROLLBACK");
                return {};
            }
            if(r.status=="ACTIVE")occupied.insert(id);
        }
        QList<ReservationRow> reservations;
        QList<ExtensionRow> extensions;
        QHash<QString,ExtensionRow> firstExtension,lastExtension;
        if(m_allowV3&&schemaVersion()==3){
            const auto source=extensionRows();
            if(!source){transaction.exec("ROLLBACK");return {};}
            extensions=*source;
            QHash<QString,RentalRow> byId;
            for(const auto &r:*rentals)byId.insert(r.id,r);
            for(const auto &e:extensions){
                const auto r=byId.value(e.rentalId);
                const auto previousDays=r.start.daysTo(e.previousEnd);
                bool valid=!r.id.isEmpty()&&previousDays>0&&previousDays<=365&&
                    e.newEnd<=r.expected&&e.dailyCents==r.dailyCents&&
                    e.dailyCents<=std::numeric_limits<qint64>::max()/previousDays&&
                    e.previousTotalCents==e.dailyCents*previousDays;
                if(lastExtension.contains(e.rentalId)){
                    const auto prior=lastExtension.value(e.rentalId);
                    valid=valid&&prior.newEnd==e.previousEnd&&
                        prior.previousTotalCents+prior.additionalCents==e.previousTotalCents;
                }else firstExtension.insert(e.rentalId,e);
                if(!valid){transaction.exec("ROLLBACK");return {};}
                lastExtension.insert(e.rentalId,e);
            }
            for(auto i=lastExtension.cbegin();i!=lastExtension.cend();++i){
                const auto r=byId.value(i.key());
                if(i.value().newEnd!=r.expected||
                   i.value().previousTotalCents+i.value().additionalCents!=r.totalCents){
                    transaction.exec("ROLLBACK");return {};
                }
            }
        }
        if(m_allowV2&&schemaVersion()>=2) {
            const auto source=reservationRows();
            if(!source||!fictionalProfiles()){transaction.exec("ROLLBACK");return {};}
            reservations=*source;
            QHash<QString,RentalRow> rentalById;
            for(const auto &r:*rentals)rentalById.insert(r.id,r);
            for(qsizetype i=0;i<reservations.size();++i){
                const auto &r=reservations[i];
                bool valid=vehicleIds.contains(r.vehicleId.toUpper());
                if(r.status=="CONVERTED"){
                    const auto linked=rentalById.value(r.rentalId);
                    const auto first=firstExtension.value(r.rentalId);
                    const auto bookedEnd=firstExtension.contains(r.rentalId)?first.previousEnd:linked.expected;
                    const auto bookedTotal=firstExtension.contains(r.rentalId)?first.previousTotalCents:linked.totalCents;
                    valid=valid&&linked.vehicleId==r.vehicleId&&linked.start==r.start&&
                        bookedEnd==r.end&&linked.dailyCents==r.dailyCents&&bookedTotal==r.totalCents;
                }
                if(r.status=="RESERVED"){
                    valid=valid&&activeVehicles.contains(r.vehicleId.toUpper());
                    for(qsizetype k=0;k<i;++k){
                        const auto &other=reservations[k];
                        if(other.status=="RESERVED"&&other.vehicleId==r.vehicleId&&other.start<r.end&&r.start<other.end)
                            valid=false;
                    }
                    for(const auto &contract:*rentals)
                        if(contract.status=="ACTIVE"&&contract.vehicleId==r.vehicleId&&contract.start<r.end&&r.start<contract.expected)
                            valid=false;
                }
                if(!valid){transaction.exec("ROLLBACK");return {};}
            }
        }
        QList<MaintenanceRow> maintenance;
        QList<InspectionRow> inspections;
        if(m_allowV3&&schemaVersion()==3){
            const auto m=maintenanceRows();const auto in=inspectionRows();
            if(!m||!in){transaction.exec("ROLLBACK");return {};}
            maintenance=*m;inspections=*in;
            QHash<QString,RentalRow> byId;
            for(const auto &r:*rentals)byId.insert(r.id,r);
            for(const auto &i:inspections){
                const auto r=byId.value(i.rentalId);
                if(r.id.isEmpty()||(i.phase=="CHECKOUT"?i.date!=r.start:
                   r.status=="ACTIVE"||i.date!=r.actual)){
                    transaction.exec("ROLLBACK");return {};
                }
            }
            for(qsizetype i=0;i<maintenance.size();++i){
                const auto &m=maintenance[i];
                bool valid=vehicleIds.contains(m.vehicleId.toUpper());
                if(m.status=="SCHEDULED"){
                    valid=valid&&activeVehicles.contains(m.vehicleId.toUpper());
                    for(qsizetype j=0;j<i;++j){
                        const auto &other=maintenance[j];
                        if(other.status=="SCHEDULED"&&other.vehicleId==m.vehicleId&&other.start<m.end&&m.start<other.end)valid=false;
                    }
                    for(const auto &r:reservations)
                        if(r.status=="RESERVED"&&r.vehicleId==m.vehicleId&&r.start<m.end&&m.start<r.end)valid=false;
                    for(const auto &r:*rentals)
                        if(r.status=="ACTIVE"&&r.vehicleId==m.vehicleId&&r.start<m.end&&m.start<r.expected)valid=false;
                }
                if(!valid){transaction.exec("ROLLBACK");return {};}
            }
        }
        if(!transaction.exec("COMMIT")) {
            transaction.exec("ROLLBACK");
            return {};
        }
        return FleetRows{std::move(*vehicles),std::move(*rentals),std::move(reservations),std::move(extensions),std::move(maintenance),std::move(inspections)};
    }
    void failNextCommitForTest(){rejectNext=true;}
};
}
