#pragma once
#include "src/application/e2/application_repository.h"
#include "src/application/p7_sandbox/sqlite_read_projection.h"
#include <limits>
#include <utility>

namespace e2 {
// Only constructed with an explicitly opened fictional repository. Never
// creates a database, migrates contacts or falls back to text on failure.
class SqliteApplicationRepository final : public ApplicationRepository {
    p7fiction::Repository &m_repo;
    RentalQuoteService::Today m_today;
public:
    explicit SqliteApplicationRepository(p7fiction::Repository &repo,
        RentalQuoteService::Today clock = {}):m_repo(repo),m_today(std::move(clock)){}
    QDate today() const override {return m_today?m_today():QDate::currentDate();}
    std::optional<QList<FleetVehicleSummary>> fleet() const override {
        return p7fiction::ReadProjection(m_repo).fleet(today());
    }
    std::optional<QList<RentalRecordSummary>> rentals() const override {
        return p7fiction::ReadProjection(m_repo).rentals(today());
    }
    FleetWriteResult add(const FleetAddRequest &req) override {
        if(!req.id.isEmpty()||req.dailyCents<=0||req.dailyCents>100000000||
           (req.kind==FleetVehicleKind::Car?(req.extra<2||req.extra>8):(req.extra<50||req.extra>3000)))
            return {FleetWriteError::InvalidDetails,{}};
        QString id;
        const auto status=m_repo.vehicle(req.kind==FleetVehicleKind::Car?"Car":"Motorcycle",
            req.brand,req.model,formatBookingCents(req.dailyCents),req.extra,&id);
        if(status==p7fiction::Status::Ok)return {FleetWriteError::None,id};
        return {status==p7fiction::Status::Invalid?FleetWriteError::InvalidDetails:FleetWriteError::CommitRejected,{}};
    }
    FleetWriteResult remove(const QString &id) override {
        auto rows=m_repo.fleetRows();
        if(!rows)return {FleetWriteError::CommitRejected,{}};
        for(const auto &v:rows->vehicles) {
            if(v.id.compare(id.trimmed(),Qt::CaseInsensitive)!=0)continue;
            bool history=false;
            for(const auto &r:rows->rentals) {
                if(r.vehicleId.compare(v.id,Qt::CaseInsensitive)!=0)continue;
                if(r.status=="ACTIVE")return {FleetWriteError::VehicleInUse,{}};
                history=true;
            }
            for(const auto &r:rows->reservations)if(r.vehicleId==v.id)history=true;
            for(const auto &m:rows->maintenance)if(m.vehicleId==v.id)history=true;
            if(history)return {FleetWriteError::VehicleReferencedByRental,{}};
            if(v.state!="ACTIVE")return {FleetWriteError::VehicleInUse,{}};
            return m_repo.removeUnreferenced(v.id)==p7fiction::Status::Ok
                ?FleetWriteResult{FleetWriteError::None,v.id}:FleetWriteResult{FleetWriteError::CommitRejected,{}};
        }
        return {FleetWriteError::VehicleNotFound,{}};
    }
    static FleetLifecycleResult lifecycleResult(p7fiction::Status status) {
        switch(status) {
        case p7fiction::Status::Ok:return FleetLifecycleResult::Saved;
        case p7fiction::Status::Invalid:return FleetLifecycleResult::Invalid;
        case p7fiction::Status::Unavailable:return FleetLifecycleResult::Unavailable;
        case p7fiction::Status::Stale:return FleetLifecycleResult::Stale;
        case p7fiction::Status::Failed:return FleetLifecycleResult::Failed;
        }
        return FleetLifecycleResult::Failed;
    }
    FleetLifecycleResult editVehicle(const FleetEditRequest &req) override {
        const auto &v=req.reviewed;
        const p7fiction::VehicleRow row{v.id,v.type,v.brand,v.model,
            v.retired?QString("RETIRED"):QString("ACTIVE"),v.specification,v.dailyCents};
        return lifecycleResult(m_repo.editVehicle(row,req.brand,req.model,req.specification,req.dailyCents));
    }
    FleetLifecycleResult setRetired(const QString &id,bool retired) override {
        const auto canonical=id.trimmed().toUpper();
        return lifecycleResult(retired?m_repo.retire(canonical):m_repo.reactivate(canonical));
    }
    bool supportsReservations() const override {return m_repo.ready()&&m_repo.schemaVersion()>=2;}
    std::optional<QList<FictionalProfile>> profiles()const override {
        const auto rows=m_repo.fictionalProfiles();
        if(!rows)return {};
        QList<FictionalProfile> out;
        for(const auto &r:*rows)out.append({r.first,r.second});
        return out;
    }
    std::optional<QList<ReservationSummary>> reservations()const override {
        if(!supportsReservations())return {};
        const auto rows=m_repo.fleetRows();
        if(!rows)return {};
        QList<ReservationSummary> out;
        for(const auto &r:rows->reservations)out.append({r.id,r.profileId,r.vehicleId,r.status,
            r.rentalId,r.start,r.end,r.dailyCents,r.totalCents});
        return out;
    }
    std::optional<ReservationReview> previewReservation(int profile,const QString &id,
        const QDate &start,const QDate &end)const override {
        const auto rows=fleet();
        if(!rows)return {};
        const auto quote=m_repo.reservationQuote(id.trimmed().toUpper(),profile,start,end,today());
        if(!quote)return {};
        for(const auto &v:*rows)if(v.id==quote->vehicleId)
            return ReservationReview{profile,v.id,v.displayName(),start,end,quote->dailyCents,quote->totalCents};
        return {};
    }
    ReservationCommandResult confirmReservation(const ReservationReview &review)override {
        if(!supportsReservations())return {};
        const auto fresh=previewReservation(review.profileId,review.vehicleId,review.start,review.end);
        if(!fresh)return {FleetLifecycleResult::Unavailable,0,{}};
        if(fresh->vehicleName!=review.vehicleName||fresh->dailyCents!=review.dailyCents||
           fresh->totalCents!=review.totalCents)return {FleetLifecycleResult::Stale,0,{}};
        const auto saved=m_repo.reserve(review.profileId,
            {fresh->vehicleId,review.start,int(review.start.daysTo(review.end)),review.dailyCents,review.totalCents},today());
        return {lifecycleResult(saved.status),saved.id,{}};
    }
    ReservationCommandResult cancelReservation(qint64 id)override {
        if(!supportsReservations())return {};
        return {lifecycleResult(m_repo.cancelReservation(id)),id,{}};
    }
    ReservationCommandResult convertReservation(qint64 id)override {
        if(!supportsReservations())return {};
        const auto booked=m_repo.convertReservation(id,today());
        return {lifecycleResult(booked.status),id,booked.id};
    }
    bool supportsOperations()const override {return m_repo.ready()&&m_repo.schemaVersion()==3;}
    std::optional<QList<ExtensionReview>> extensions()const override {
        if(!supportsOperations())return {};
        const auto rows=m_repo.fleetRows();if(!rows)return {};
        QList<ExtensionReview> out;
        for(const auto &e:rows->extensions)out.append({e.rentalId,e.previousEnd,e.newEnd,e.previousTotalCents,e.dailyCents,e.additionalCents});
        return out;
    }
    std::optional<ExtensionReview> previewExtension(const QString &id,const QDate &end)const override {
        const auto e=m_repo.extensionQuote(id,end,today());
        if(!e)return {};
        return ExtensionReview{e->rentalId,e->previousEnd,e->newEnd,e->previousTotalCents,e->dailyCents,e->additionalCents};
    }
    FleetLifecycleResult confirmExtension(const ExtensionReview &e)override {
        return lifecycleResult(m_repo.extendRental({e.rentalId,e.previousEnd,e.newEnd,e.previousTotalCents,e.dailyCents,e.additionalCents},today()));
    }
    std::optional<QList<MaintenanceSummary>> maintenance()const override {
        if(!supportsOperations())return {};
        const auto rows=m_repo.fleetRows();if(!rows)return {};
        QList<MaintenanceSummary> out;
        for(const auto &m:rows->maintenance)out.append({m.id,m.vehicleId,m.reason,m.status,m.start,m.end});
        return out;
    }
    ReservationCommandResult scheduleMaintenance(const QString &id,const QString &reason,const QDate &start,const QDate &end)override {
        const auto saved=m_repo.scheduleMaintenance(id,reason,start,end,today());
        return {lifecycleResult(saved.status),saved.id,{}};
    }
    FleetLifecycleResult resolveMaintenance(qint64 id,bool complete)override {
        return lifecycleResult(m_repo.resolveMaintenance(id,complete,today()));
    }
    std::optional<QList<InspectionSummary>> inspections()const override {
        if(!supportsOperations())return {};
        const auto rows=m_repo.fleetRows();if(!rows)return {};
        QList<InspectionSummary> out;
        for(const auto &i:rows->inspections)out.append({i.rentalId,i.phase,i.condition,i.date});
        return out;
    }
    ReservationCommandResult convertInspected(qint64 id,const QString &condition)override {
        if(!supportsOperations()||condition.isEmpty())return {};
        const auto booked=m_repo.convertReservation(id,today(),condition);
        return {lifecycleResult(booked.status),id,booked.id};
    }
    bool completeInspected(const QString &id,const QDate &date,const QString &condition)override {
        return supportsOperations()&&!condition.isEmpty()&&m_repo.returnRental(id,date,today(),condition)==p7fiction::Status::Ok;
    }
    bool completeRental(const QString &id,const QDate &date) override {
        return m_repo.returnRental(id,date,today())==p7fiction::Status::Ok;
    }
    bool archiveRental(const QString &id) override {
        return m_repo.archive(id)==p7fiction::Status::Ok;
    }
    RentalQuoteResult preview(const QString &id,int days,const QDate &date) const override {
        if(days<1||days>365) return {RentalQuoteError::InvalidDuration,{}};
        auto rows=fleet();
        if(!rows) return {RentalQuoteError::InvalidPrice,{}};
        for(const auto &row:*rows) {
            if(row.id.compare(id.trimmed(),Qt::CaseInsensitive)!=0)continue;
            if(!row.available)return {RentalQuoteError::VehicleUnavailable,{}};
            if(row.dailyCents<=0||row.dailyCents>std::numeric_limits<qint64>::max()/days)
                return {RentalQuoteError::InvalidPrice,{}};
            if(!date.isValid()||!date.addDays(days).isValid())
                return {RentalQuoteError::InvalidDate,{}};
            if(!m_repo.quote(row.id,days,date))return {RentalQuoteError::VehicleUnavailable,{}};
            RentalQuotePreview quote;
            quote.vehicleId=row.id;quote.vehicleName=row.displayName();
            quote.startDate=date;quote.expectedReturnDate=date.addDays(days);
            quote.days=days;quote.dailyCents=row.dailyCents;
            quote.totalCents=row.dailyCents*days;
            quote.legacyDailyRate=static_cast<double>(quote.dailyCents)/100.0;
            quote.legacyTotal=static_cast<double>(quote.totalCents)/100.0;
            return {RentalQuoteError::None,quote};
        }
        return {RentalQuoteError::VehicleNotFound,{}};
    }
    RentalConfirmationResult confirm(const RentalConfirmationRequest &request) override {
        return confirmWithCondition(request,{});
    }
    RentalConfirmationResult confirmInspected(const RentalConfirmationRequest &request,const QString &condition)override {
        if(!supportsOperations()||condition.isEmpty())return {RentalConfirmationError::InvalidQuote,{}};
        return confirmWithCondition(request,condition);
    }
private:
    RentalConfirmationResult confirmWithCondition(const RentalConfirmationRequest &request,const QString &condition) {
        using Error=RentalConfirmationError;
        // Contact data must not be accepted or stored in this workspace.
        if(request.customerName!=QStringLiteral("Fictional Demo Session"))
            return {Error::InvalidCustomerName,{}};
        if(request.phoneNumber!=QStringLiteral("0000000000"))
            return {Error::InvalidPhoneNumber,{}};
        const auto &review=request.reviewedQuote;
        if(review.vehicleId.trimmed().isEmpty()||review.days<1||review.days>365||
           !review.startDate.isValid()||!review.expectedReturnDate.isValid()||
           review.dailyCents<=0||review.totalCents<=0)
            return {Error::InvalidQuote,{}};
        const QDate date=today();
        const auto fresh=preview(review.vehicleId,review.days,date);
        if(!fresh.ok()) {
            if(fresh.error==RentalQuoteError::VehicleNotFound)return {Error::VehicleNotFound,{}};
            if(fresh.error==RentalQuoteError::VehicleUnavailable)return {Error::VehicleUnavailable,{}};
            return {Error::InvalidQuote,{}};
        }
        const auto &q=*fresh.quote;
        if(review.vehicleName!=q.vehicleName||review.startDate!=q.startDate||
           review.expectedReturnDate!=q.expectedReturnDate||
           review.dailyCents!=q.dailyCents||review.totalCents!=q.totalCents)
            return {Error::QuoteStale,{}};
        // Repository repeats availability and price validation atomically.
        const auto booked=m_repo.book({q.vehicleId,date,q.days,q.dailyCents,q.totalCents},date,condition);
        switch(booked.status) {
        case p7fiction::Status::Unavailable:return {Error::VehicleUnavailable,{}};
        case p7fiction::Status::Stale:return {Error::QuoteStale,{}};
        case p7fiction::Status::Invalid:return {Error::InvalidQuote,{}};
        case p7fiction::Status::Failed:return {Error::CommitFailed,{}};
        case p7fiction::Status::Ok:break;
        }
        RentalConfirmationReceipt receipt;
        receipt.rentalId=booked.id;receipt.vehicleId=q.vehicleId;
        receipt.startDate=q.startDate;receipt.expectedReturnDate=q.expectedReturnDate;
        receipt.days=q.days;receipt.totalCents=q.totalCents;receipt.legacyTotal=q.legacyTotal;
        return {Error::None,receipt};
    }
};
}
