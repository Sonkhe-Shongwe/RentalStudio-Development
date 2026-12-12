#ifndef RENTAL_STUDIO_FLEET_READ_SERVICE_H
#define RENTAL_STUDIO_FLEET_READ_SERVICE_H

#include <QList>
#include <QString>
#include <optional>

class RentalSystem;
class ApplicationRepository;

// A value-only view of legacy Fleet data. Qt/QML consumers do not own
// Vehicle objects or receive pointers to mutable domain entities.
struct FleetVehicleSummary {
    QString id;
    QString brand;
    QString model;
    QString type;
    QString details;
    // Preserve the legacy domain's double in this *read-only* adapter.
    // Exact monetary types are a separate approved P7 change, not P3-A.
    double legacyDailyRate = 0.0;
    bool available = false;
    qint64 dailyCents = 0; // Exact SQL amount; zero means legacy-only projection.
    bool retired = false; // Distinct from occupied; legacy rows remain in service.
    int specification = 0; // Typed SQL spec for reviewed edits.
    bool maintenance = false; // Current scheduled maintenance, distinct from occupancy.

    QString displayName() const { return brand + QLatin1Char(' ') + model; }
};

// Thin, read-only application boundary. Fleet is captured as *values* on
// request, so returned snapshots remain valid after domain objects are
// mutated or destroyed. Future refresh/commands will need explicit contracts.
class FleetReadService final {
public:
    explicit FleetReadService(const RentalSystem &system);

    explicit FleetReadService(const ApplicationRepository &repository);
    std::optional<QList<FleetVehicleSummary>> snapshot() const;
    QList<FleetVehicleSummary> vehicles() const;
    std::optional<FleetVehicleSummary> vehicleById(const QString &id) const;

private:
    const RentalSystem *m_system = nullptr;
    const ApplicationRepository *m_repository = nullptr;
};

#endif
