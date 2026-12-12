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
        return p7fiction::ReadProjection(m_repo).fleet();
    }
    std::optional<QList<RentalRecordSummary>> rentals() const override {
        return p7fiction::ReadProjection(m_repo).rentals(today());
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
        const auto booked=m_repo.book({q.vehicleId,date,q.days,q.dailyCents,q.totalCents},date);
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
