#pragma once
// E2 application-facing read/booking seam. Nullopt denotes failed snapshots.
// Legacy and SQL implementations are selected explicitly by the caller.
#include "src/application/fleet_read_service.h"
#include "src/application/rental_read_service.h"
#include "src/application/rental_confirm_service.h"
#include "src/application/rental_admin_commands.h"

enum class FleetLifecycleResult { Saved, Invalid, Unavailable, Stale, Failed, Unsupported };
struct FleetEditRequest {
    FleetVehicleSummary reviewed;
    QString brand, model;
    int specification=0;
    qint64 dailyCents=0;
};
struct FictionalProfile {int id=0;QString name;};
struct ReservationSummary {
    qint64 id=0;
    int profileId=0;
    QString vehicleId,status,rentalId;
    QDate start,end;
    qint64 dailyCents=0,totalCents=0;
};
struct ReservationReview {
    int profileId=0;
    QString vehicleId,vehicleName;
    QDate start,end;
    qint64 dailyCents=0,totalCents=0;
};
struct ReservationCommandResult {
    FleetLifecycleResult status=FleetLifecycleResult::Unsupported;
    qint64 id=0;
    QString rentalId;
    bool ok()const{return status==FleetLifecycleResult::Saved;}
};
struct ExtensionReview {
    QString rentalId;
    QDate previousEnd,newEnd;
    qint64 previousTotalCents=0,dailyCents=0,additionalCents=0;
};
struct MaintenanceSummary {
    qint64 id=0;
    QString vehicleId,reason,status;
    QDate start,end;
};
struct InspectionSummary {
    QString rentalId,phase,condition;
    QDate date;
};
class ApplicationRepository {
public:
    virtual ~ApplicationRepository() = default;
    virtual QDate today() const = 0;
    virtual std::optional<QList<FleetVehicleSummary>> fleet() const = 0;
    virtual std::optional<QList<RentalRecordSummary>> rentals() const = 0;
    virtual RentalQuoteResult preview(const QString &, int, const QDate &) const = 0;
    virtual RentalConfirmationResult confirm(const RentalConfirmationRequest &) = 0;
    virtual FleetWriteResult add(const FleetAddRequest &) = 0;
    virtual FleetWriteResult remove(const QString &) = 0;
    // E3 operations are opt-in in the primary SQLite adapter only.
    virtual FleetLifecycleResult editVehicle(const FleetEditRequest &) {return FleetLifecycleResult::Unsupported;}
    virtual FleetLifecycleResult setRetired(const QString &,bool) {return FleetLifecycleResult::Unsupported;}
    virtual bool supportsReservations() const {return false;}
    virtual std::optional<QList<FictionalProfile>> profiles() const {return {};}
    virtual std::optional<QList<ReservationSummary>> reservations() const {return {};}
    virtual std::optional<ReservationReview> previewReservation(
        int,const QString &,const QDate &,const QDate &)const {return {};}
    virtual ReservationCommandResult confirmReservation(const ReservationReview &) {return {};}
    virtual ReservationCommandResult cancelReservation(qint64) {return {};}
    virtual ReservationCommandResult convertReservation(qint64) {return {};}
    virtual bool supportsOperations() const {return false;}
    virtual std::optional<QList<ExtensionReview>> extensions() const {return {};}
    virtual std::optional<ExtensionReview> previewExtension(const QString &,const QDate &) const {return {};}
    virtual FleetLifecycleResult confirmExtension(const ExtensionReview &) {return FleetLifecycleResult::Unsupported;}
    virtual std::optional<QList<MaintenanceSummary>> maintenance() const {return {};}
    virtual ReservationCommandResult scheduleMaintenance(const QString &,const QString &,const QDate &,const QDate &) {return {};}
    virtual FleetLifecycleResult resolveMaintenance(qint64,bool) {return FleetLifecycleResult::Unsupported;}
    virtual std::optional<QList<InspectionSummary>> inspections() const {return {};}
    // Explicit condition selections are carried by the inspected transition.
    virtual RentalConfirmationResult confirmInspected(const RentalConfirmationRequest &,const QString &) {
        return {RentalConfirmationError::CommitFailed,{}};
    }
    virtual ReservationCommandResult convertInspected(qint64,const QString &) {return {};}
    virtual bool completeInspected(const QString &,const QDate &,const QString &) {return false;}
    virtual bool completeRental(const QString &, const QDate &) = 0;
    virtual bool archiveRental(const QString &) = 0;
};

// Integer formatting never passes through a floating point value.
inline QString formatBookingCents(qint64 cents) {
    if (cents < 0) return {};
    return QString::number(cents / 100) + QLatin1Char('.') +
           QString("%1").arg(cents % 100, 2, 10, QChar('0'));
}
