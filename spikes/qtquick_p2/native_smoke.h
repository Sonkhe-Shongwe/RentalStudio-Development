#ifndef RENTAL_STUDIO_NATIVE_SMOKE_H
#define RENTAL_STUDIO_NATIVE_SMOKE_H

#include <optional>
#include "fleet_photo_store.h"

class QCommandLineParser;
class QGuiApplication;
class QQmlApplicationEngine;
class QQuickWindow;
class QRect;
class QTemporaryDir;
class QString;
class QByteArray;
class RentalSystem;
class FleetController;
class FleetAddController;
class FleetRemoveController;
class RentalReadService;
class RentalListModel;
class RentalReturnController;
class RentalBookingController;
class RentalArchiveController;
class P6ArchivedDeleteController;
class MotionPolicy;
#ifdef RENTAL_STUDIO_P7_SQL_LAB
namespace p7fiction {
class PreviewController;
class FictionalOperationsSnapshot;
class FictionalFleetSnapshot;
}
#endif

// Return a terminal status only for the selected pre-QML test.
std::optional<int> runNativePreflightTests(
    const QCommandLineParser &parser,
    bool sessionTest, bool seedTest, bool tamperTest, bool reopenTest,
    const QString &dataDirectory, const QByteArray &marker,
    const QString &vehicles, const QString &rentals,
    const QByteArray &beforeVehicles, const QByteArray &beforeRentals,
    RentalSystem &system, FleetController &fleet,
    RentalListModel &rentalModel, RentalBookingController &bookingActions);

// Keep the event loop inside the dispatcher so timer captures of parameters
// remain alive. Runtime domain objects and temporary fixtures outlive this call.
int runNativeUiSmoke(
    QGuiApplication &app, const QCommandLineParser &parser,
    QQmlApplicationEngine &engine, QQuickWindow *startupWindow,
    const QRect &startupArea, int startupW, int startupH,
    const QTemporaryDir &disposable, const QString &dataDirectory,
    const QString &vehicles, const QString &rentals,
    const QByteArray &beforeVehicles, const QByteArray &beforeRentals,
    const QString &r2FontTrialFamily,
    bool persistentDemo, bool uiSeedTest, bool uiReopenTest, bool failureTest,
    bool p6JourneyChild, bool p6JourneySeed, bool p6JourneyFinish, bool p6JourneyVerify,
    bool p6Child, bool p6Seed, bool p6Update, bool p6Final,
    RentalSystem &system, FleetController &fleet, FleetPhotoStore &fleetPhotos,
    const FleetPhotoStore::IdentityLookup &livePhotoIdentity,
    FleetAddController &fleetAdmin, FleetRemoveController &fleetRemove,
    RentalReadService &rentalRead, RentalListModel &rentalModel,
    RentalReturnController &rentalActions, RentalBookingController &bookingActions,
    RentalArchiveController &archiveActions, P6ArchivedDeleteController &archivedDelete,
    MotionPolicy &motion
#ifdef RENTAL_STUDIO_P7_SQL_LAB
    , bool p7SqlLabSmoke, p7fiction::PreviewController *p7SqlController,
    p7fiction::FictionalOperationsSnapshot *p7SqlOverview,
    p7fiction::FictionalFleetSnapshot *p7SqlFleet, RentalListModel *p7SqlRentals,
    bool &p7RefuseFleetReads, bool &p7RefuseRentalReads, bool &p7RefuseOperationsReads
#endif
);

#endif
