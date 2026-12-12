#pragma once
#include "src/application/e2/application_repository.h"
#include "rentalsystem.h"

// Preserve the original domain's validation, text commits and compatibility.
class LegacyApplicationRepository final : public ApplicationRepository {
    RentalSystem &m_system;
public:
    explicit LegacyApplicationRepository(RentalSystem &system):m_system(system){}
    QDate today() const override { return m_system.today(); }
    std::optional<QList<FleetVehicleSummary>> fleet() const override {
        return FleetReadService(m_system).vehicles();
    }
    std::optional<QList<RentalRecordSummary>> rentals() const override {
        return RentalReadService(m_system).records();
    }
    RentalQuoteResult preview(const QString &id,int days,const QDate &date) const override {
        return RentalQuoteService(m_system,[date]{return date;}).preview(id,days);
    }
    FleetWriteResult add(const FleetAddRequest &request) override { return FleetWriteService(m_system).add(request); }
    FleetWriteResult remove(const QString &id) override { return FleetWriteService(m_system).remove(id); }
    bool completeRental(const QString &id,const QDate &date) override { return m_system.completeRental(id,date); }
    bool archiveRental(const QString &id) override { return m_system.archiveRental(id); }
    RentalConfirmationResult confirm(const RentalConfirmationRequest &request) override {
        return RentalConfirmService(m_system).confirm(request);
    }
};
