#include "src/application/fleet_read_service.h"
#include "rentalsystem.h"
#include "src/application/e2/application_repository.h"
#include "vehicle.h"

namespace {
FleetVehicleSummary makeSummary(const Vehicle &vehicle) {
    FleetVehicleSummary summary;
    summary.id = vehicle.getId();
    summary.brand = vehicle.getBrand();
    summary.model = vehicle.getModel();
    summary.type = vehicle.typeName();
    summary.details = vehicle.extraDetails();
    summary.legacyDailyRate = vehicle.getPricePerDay();
    summary.available = !vehicle.getIsRented();
    return summary;
}
}

FleetReadService::FleetReadService(const RentalSystem &system)
    : m_system(&system) {}

FleetReadService::FleetReadService(const ApplicationRepository &repository):m_repository(&repository) {}

std::optional<QList<FleetVehicleSummary>> FleetReadService::snapshot() const {
    if(m_repository)return m_repository->fleet();
    return vehicles();
}

QList<FleetVehicleSummary> FleetReadService::vehicles() const {
    if(m_repository)return snapshot().value_or(QList<FleetVehicleSummary>{});
    const QList<Vehicle*> domainVehicles = m_system->getVehicles();
    QList<FleetVehicleSummary> result;
    result.reserve(domainVehicles.size());
    for (const Vehicle *vehicle : domainVehicles) {
        if (vehicle != nullptr)
            result.append(makeSummary(*vehicle));
    }
    return result;
}

std::optional<FleetVehicleSummary> FleetReadService::vehicleById(const QString &id) const {
    if(m_repository) {
        auto rows=snapshot(); if(!rows)return {};
        for(const auto &row:*rows)if(row.id.compare(id.trimmed(),Qt::CaseInsensitive)==0)return row;
        return {};
    }
    // Retain the domain's case-insensitive / whitespace-trimmed ID semantics.
    const Vehicle *vehicle = m_system->findVehicleById(id);
    if (vehicle == nullptr)
        return std::nullopt;
    return makeSummary(*vehicle);
}
