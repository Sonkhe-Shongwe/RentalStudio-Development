#pragma once
// E2 application-facing read/booking seam. Nullopt denotes failed snapshots.
// Legacy and SQL implementations are selected explicitly by the caller.
#include "src/application/fleet_read_service.h"
#include "src/application/rental_read_service.h"
#include "src/application/rental_confirm_service.h"

class ApplicationRepository {
public:
    virtual ~ApplicationRepository() = default;
    virtual QDate today() const = 0;
    virtual std::optional<QList<FleetVehicleSummary>> fleet() const = 0;
    virtual std::optional<QList<RentalRecordSummary>> rentals() const = 0;
    virtual RentalQuoteResult preview(const QString &, int, const QDate &) const = 0;
    virtual RentalConfirmationResult confirm(const RentalConfirmationRequest &) = 0;
};

// Integer formatting never passes through a floating point value.
inline QString formatBookingCents(qint64 cents) {
    if (cents < 0) return {};
    return QString::number(cents / 100) + QLatin1Char('.') +
           QString("%1").arg(cents % 100, 2, 10, QChar('0'));
}
