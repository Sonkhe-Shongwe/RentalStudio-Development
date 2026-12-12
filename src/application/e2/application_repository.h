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
    virtual bool completeRental(const QString &, const QDate &) = 0;
    virtual bool archiveRental(const QString &) = 0;
};

// Integer formatting never passes through a floating point value.
inline QString formatBookingCents(qint64 cents) {
    if (cents < 0) return {};
    return QString::number(cents / 100) + QLatin1Char('.') +
           QString("%1").arg(cents % 100, 2, 10, QChar('0'));
}
