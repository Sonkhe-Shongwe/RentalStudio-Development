#pragma once
#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <functional>
#include <utility>
#include "src/application/e2/application_repository.h"

class OperationsController final : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool supported READ supported CONSTANT)
    Q_PROPERTY(bool available READ available NOTIFY changed)
    Q_PROPERTY(QString todayText READ todayText CONSTANT)
    Q_PROPERTY(QString message READ message NOTIFY changed)
    Q_PROPERTY(QString quoteText READ quoteText NOTIFY changed)
    Q_PROPERTY(bool canConfirm READ canConfirm NOTIFY changed)
    Q_PROPERTY(QVariantList maintenance READ maintenance NOTIFY changed)
    Q_PROPERTY(QVariantList extensions READ extensions NOTIFY changed)
    Q_PROPERTY(QVariantList inspections READ inspections NOTIFY changed)
    Q_PROPERTY(QVariantList activeRentals READ activeRentals NOTIFY changed)
public:
    explicit OperationsController(ApplicationRepository *repo,std::function<void()> committed,QObject *parent=nullptr)
        :QObject(parent),m_repo(repo),m_supported(repo&&repo->supportsOperations()),m_committed(std::move(committed)){}
    bool supported()const{return m_supported;}
    bool available()const{return m_available;}
    QString todayText()const{return m_repo?m_repo->today().toString(Qt::ISODate):QString();}
    QString message()const{return m_message;}
    bool canConfirm()const{return m_available&&m_review.has_value();}
    QString quoteText()const{
        if(!m_review)return {};
        const auto &e=*m_review;
        return QString("%1: %2 to %3 | Previous R %4 + R %5 = R %6")
            .arg(e.rentalId,e.previousEnd.toString(Qt::ISODate),e.newEnd.toString(Qt::ISODate),
                 formatBookingCents(e.previousTotalCents),formatBookingCents(e.additionalCents),
                 formatBookingCents(e.previousTotalCents+e.additionalCents));
    }
    QVariantList maintenance()const{return m_maintenance;}
    QVariantList extensions()const{return m_extensions;}
    QVariantList inspections()const{return m_inspections;}
    QVariantList activeRentals()const{return m_activeRentals;}
    Q_INVOKABLE void refresh(){
        m_review.reset();m_maintenance.clear();m_extensions.clear();m_inspections.clear();m_activeRentals.clear();m_available=false;
        if(m_supported){
            const auto ms=m_repo->maintenance();const auto es=m_repo->extensions();
            const auto is=m_repo->inspections();const auto rs=m_repo->rentals();
            if(ms&&es&&is&&rs){
                const auto today=m_repo->today();
                for(const auto &m:*ms)m_maintenance.append(QVariantMap{
                    {"id",QString::number(m.id)},{"vehicle",m.vehicleId},{"reason",m.reason},{"status",m.status},
                    {"start",m.start.toString(Qt::ISODate)},{"end",m.end.toString(Qt::ISODate)},
                    {"canCancel",m.status=="SCHEDULED"},{"canComplete",m.status=="SCHEDULED"&&today>=m.start}});
                for(const auto &e:*es)m_extensions.append(QVariantMap{
                    {"rental",e.rentalId},{"from",e.previousEnd.toString(Qt::ISODate)},{"to",e.newEnd.toString(Qt::ISODate)},
                    {"previous",formatBookingCents(e.previousTotalCents)},{"additional",formatBookingCents(e.additionalCents)}});
                for(const auto &i:*is)m_inspections.append(QVariantMap{
                    {"rental",i.rentalId},{"phase",i.phase},{"condition",i.condition},{"date",i.date.toString(Qt::ISODate)}});
                for(const auto &r:*rs)if(r.status==RentalRecordStatus::Active&&r.expectedReturnDate>=today)
                    m_activeRentals.append(QVariantMap{{"id",r.rentalId},{"label",r.rentalId+" | "+r.vehicleId+" | "+r.expectedReturnDate.toString(Qt::ISODate)}});
                m_available=true;
            }else m_message="Operations records unavailable. Refresh to retry.";
        }
        emit changed();
    }
    Q_INVOKABLE void discardReview(){if(m_review){m_review.reset();emit changed();}}
    Q_INVOKABLE bool previewExtension(const QString &id,const QString &end){
        m_review.reset();if(!m_available)return report("Refresh operations first.");
        const auto date=parseDate(end);
        if(!date.isValid())return report("Use a valid YYYY-MM-DD return date.");
        m_review=m_repo->previewExtension(id,date);
        return report(m_review?"Review the additional commitment before confirming.":"Extension unavailable. Check the contract and commitments.",m_review.has_value());
    }
    Q_INVOKABLE bool confirmExtension(){
        if(!canConfirm())return report("Review a fresh extension.");
        const auto review=*m_review;m_review.reset();
        return finish(m_repo->confirmExtension(review),"Extension saved. Previous commitment retained.");
    }
    Q_INVOKABLE bool schedule(const QString &id,const QString &reason,const QString &start,const QString &end){
        if(!m_available)return report("Refresh operations first.");
        const auto a=parseDate(start),b=parseDate(end);
        if(!a.isValid()||!b.isValid())return report("Use valid YYYY-MM-DD dates.");
        const auto result=m_repo->scheduleMaintenance(id,reason,a,b);
        return finish(result.status,QString("Maintenance %1 scheduled.").arg(result.id));
    }
    Q_INVOKABLE bool resolve(const QString &id,bool complete){
        bool ok=false;const auto n=id.toLongLong(&ok);
        if(!m_available||!ok||n<=0||QString::number(n)!=id)return report("Select a maintenance record.");
        return finish(m_repo->resolveMaintenance(n,complete),complete?"Maintenance completed.":"Maintenance cancelled.");
    }
signals:
    void changed();
private:
    static QDate parseDate(const QString &text){
        const auto value=text.trimmed();const auto date=QDate::fromString(value,Qt::ISODate);
        return date.isValid()&&date.toString(Qt::ISODate)==value?date:QDate{};
    }
    bool report(const QString &text,bool ok=false){m_message=text;emit changed();return ok;}
    bool finish(FleetLifecycleResult result,const QString &success){
        if(result==FleetLifecycleResult::Saved){if(m_committed)m_committed();refresh();return report(m_available?success:success+" Refresh to retry reading.",true);}
        refresh();return report(result==FleetLifecycleResult::Stale?"Review changed. Review again.":
            result==FleetLifecycleResult::Unavailable?"Vehicle or contract unavailable for this operation. Check dates and commitments.":
            "No change confirmed. Check inputs and retry.");
    }
    ApplicationRepository *m_repo=nullptr;
    bool m_supported=false,m_available=false;
    std::function<void()> m_committed;
    QVariantList m_maintenance,m_extensions,m_inspections,m_activeRentals;
    QString m_message;
    std::optional<ExtensionReview> m_review;
};
