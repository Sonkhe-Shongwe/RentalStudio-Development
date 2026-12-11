#include <QAccessible>
#include <QAbstractListModel>
#include <QCommandLineParser>
#include <QCryptographicHash>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QFontDatabase>
#include <QFontInfo>
#include <QScreen>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QQuickItem>
#include <QTimer>
#include <QImage>
#include <QColor>
#include <QTest>
#include <QPointF>
#include <QProcess>
#include <QSortFilterProxyModel>
#include <QTemporaryDir>
#include <QStandardPaths>
#include <QSaveFile>
#include "p5_synthetic_session.h"
#include <QVariant>
#include <QVariantList>
#include <QVariantMap>
#include <cmath>
#include <algorithm>
#include "rentalsystem.h"
#include "src/application/fleet_read_service.h"
#include "src/application/rental_read_service.h"
#include "src/application/rental_list_model.h"
#include "src/application/rental_quote_service.h"
#include "src/application/rental_confirm_service.h"
#include "src/application/rental_return_controller.h"
#include "src/application/rental_booking_controller.h"
#include "src/application/rental_archive_controller.h"
#include "p6_archived_delete_controller.h"
#include "fleet_add_controller.h"
#include "fleet_photo_store.h"
#include "fleet_remove_controller.h"
#include "motion_policy.h"
#ifdef RENTAL_STUDIO_P7_SQL_LAB
#include "src/application/p7_sandbox/repository_preview_controller.h"
#include "src/application/p7_sandbox/sqlite_read_projection.h"
#include "src/application/p7_sandbox/fictional_fleet_snapshot.h"
#include "src/application/p7_sandbox/fictional_operations_snapshot.h"
#endif

#include "fleet_presentation.h"

static bool readFile(const QString &path, QByteArray *bytes) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;
    *bytes = f.readAll();
    return f.error() == QFile::NoError;
}

#include "native_smoke.h"
#include "reject_write_storage.h"

std::optional<int> runNativePreflightTests(
    const QCommandLineParser &parser,
    bool sessionTest, bool seedTest, bool tamperTest, bool reopenTest,
    const QString &dataDirectory, const QByteArray &marker,
    const QString &vehicles, const QString &rentals,
    const QByteArray &beforeVehicles, const QByteArray &beforeRentals,
    RentalSystem &system, FleetController &fleet,
    RentalListModel &rentalModel, RentalBookingController &bookingActions) {
    if(sessionTest) {
        const QString ledger=QDir(dataDirectory).filePath("rentals.txt");
        if(seedTest) {
            if(rentalModel.activeCount()!=1 ||
               fleet.availableCount()!=4 ||
               system.findRentalById("R003") ||
               !bookingActions.preview("C001",3) ||
               !bookingActions.confirm("Fictional Demo Session","0000000000") ||
               bookingActions.lastRentalId()!="R003" ||
               rentalModel.activeCount()!=2 ||
               fleet.availableCount()!=3) {
                qCritical()<<"P5 first native process did not save fictional rental";
                return 312;
            }
            QByteArray changed;
            if(!readFile(ledger,&changed)||changed==beforeRentals) return 313;
            qInfo()<<"P5 actual process one saved fictional rental PASS";
            return 0;
        }
        if(tamperTest) {
            // A second real executable must not load and write from the same
            // in-memory rental snapshot while this first instance is running.
            // The lock must remain held beyond initial fixture verification.
            QProcess contender;
            contender.setProgram(QCoreApplication::applicationFilePath());
            contender.setArguments({QStringLiteral("--p5-session-lock-probe-test")});
            contender.start();
            if(!contender.waitForStarted(5000)) {
                qCritical()<<"P5 second process could not start";
                return 381;
            }
            if(!contender.waitForFinished(10000)) {
                contender.kill();
                contender.waitForFinished(5000);
                qCritical()<<"P5 contention probe timed out";
                return 382;
            }
            if(contender.exitStatus()!=QProcess::NormalExit ||
               contender.exitCode()!=0) {
                qCritical()<<"P5 concurrent process did not refuse held session"
                           <<contender.readAllStandardError()
                           <<contender.readAllStandardOutput();
                return 383;
            }
            const QString extra=QDir(dataDirectory).filePath("UNTRUSTED_RECORD.txt");
            QFile unknown(extra);
            if(!unknown.open(QIODevice::WriteOnly) ||
               unknown.write("not fixture data")<0) {
                qCritical()<<"P5 couldn't stage disposable foreign-file negative test";
                return 318;
            }
            unknown.close();
            QString reason;
            const bool acceptedForeign=P5SyntheticSession::open(
                beforeVehicles,beforeRentals,marker,&reason);
            if(!QFile::remove(extra) || acceptedForeign) {
                qCritical()<<"P5 unrecognized persistent directory file accepted";
                return 319;
            }
            QByteArray beforeTamper;
            if(!readFile(ledger,&beforeTamper))return 320;
            const QByteArray foreignRecord=
                "Rental|R999|UNTRUSTED NONFICTIONAL|0000000000|C003|"
                "2026-11-01|2026-11-04||3|400.00|1200.00|0|0\\n";
            QSaveFile poisoned(ledger);
            if(!poisoned.open(QIODevice::WriteOnly) ||
               poisoned.write(beforeTamper+foreignRecord)!=
                   beforeTamper.size()+foreignRecord.size() ||
               !poisoned.commit())return 321;
            const bool acceptedContact=P5SyntheticSession::open(
                beforeVehicles,beforeRentals,marker,&reason);
            QSaveFile restored(ledger);
            if(!restored.open(QIODevice::WriteOnly) ||
               restored.write(beforeTamper)!=beforeTamper.size() ||
               !restored.commit() ||
               acceptedContact ||
               !P5SyntheticSession::open(
                   beforeVehicles,beforeRentals,marker,&reason)) {
                qCritical()<<"P5 foreign contact or restore guard failed"<<reason;
                return 322;
            }
            // A second active contract on the already-rented fictional
            // Ranger C002 is individually well-formed but impossible for
            // the domain to load without silently dropping an active row.
            // Reject the entire session instead of showing a partial ledger.
            const QByteArray conflictingActive =
                "Rental|R998|Fictional Demo Session|0000000000|C002|"
                "2026-11-01|2026-11-04||3|700.00|2100.00|0|0\n";
            QSaveFile conflicting(ledger);
            if(!conflicting.open(QIODevice::WriteOnly) ||
               conflicting.write(beforeTamper+conflictingActive)!=
                   beforeTamper.size()+conflictingActive.size() ||
               !conflicting.commit())return 377;
            const bool acceptedConflict=P5SyntheticSession::open(
                beforeVehicles,beforeRentals,marker,&reason);
            QSaveFile unconflicted(ledger);
            if(!unconflicted.open(QIODevice::WriteOnly) ||
               unconflicted.write(beforeTamper)!=beforeTamper.size() ||
               !unconflicted.commit())return 378;
            QByteArray recovered;
            if(acceptedConflict ||
               !P5SyntheticSession::open(beforeVehicles,beforeRentals,marker,&reason) ||
               !readFile(ledger,&recovered) || recovered!=beforeTamper) {
                qCritical()<<"P5 conflicting active contract was accepted or restore failed"
                           <<reason;
                return 379;
            }
            qInfo()<<"P5 synthetic session refused foreign file/contact and"
                     " conflicting active vehicle while restoring exact bytes PASS";
            return 0;
        }
        if(reopenTest) {
            QByteArray beforeDuplicate,afterDuplicate;
            if(!readFile(ledger,&beforeDuplicate) ||
               rentalModel.activeCount()!=2 ||
               std::abs(rentalModel.activeBookedValue()-2750.0)>0.01 ||
               fleet.availableCount()!=3 || !system.findRentalById("R003") ||
               !system.findVehicleById("C001") ||
               !system.findVehicleById("C001")->getIsRented()) {
                qCritical()<<"P5 new process did not reconstruct ledger/occupancy";
                return 314;
            }
            if(bookingActions.preview("C001",3) ||
               bookingActions.confirm("Real Person","0712345678") ||
               !readFile(ledger,&afterDuplicate) ||
               beforeDuplicate!=afterDuplicate ||
               rentalModel.activeCount()!=2) {
                qCritical()<<"P5 duplicate or non-fictional booking was not refused";
                return 315;
            }
            qInfo()<<"P5 real second executable process recovered R003 and refused duplicate PASS";
            return 0;
        }
    }
    if (parser.isSet("self-test")) {
    const Vehicle *corolla = system.findVehicleById("C001");
    if (!corolla) {
        qCritical() << "Expected fictional Corolla C001 missing";
        return 4;
    }
        bool ok = fleet.totalCount() == 5 && fleet.availableCount() == 4
               && fleet.carCount() == 3 && fleet.motorcycleCount() == 2
               && fleet.rentedCount() == 1
               && qFuzzyCompare(1.0 + corolla->getPricePerDay(), 451.0);
        fleet.setQuery("Honda");
        ok = ok && static_cast<FleetProxy*>(fleet.visibleModel())->rowCount() == 1
                && fleet.carCount() == 3 && fleet.motorcycleCount() == 2
                && fleet.rentedCount() == 1;
        fleet.selectById("M001");
        ok = ok && fleet.selectedId() == "M001";
        fleet.setQuery("");
        fleet.setStatus("Rented");
        // A hidden vehicle must no longer remain in the visible Inspector.
        ok = ok && static_cast<FleetProxy*>(fleet.visibleModel())->rowCount() == 1
                && fleet.selectedId().isEmpty()
                && fleet.carCount() == 3 && fleet.motorcycleCount() == 2
                && fleet.rentedCount() == 1;
        fleet.setSortBy("Rate");
        fleet.setStatus("All");
        fleet.selectById("M001");
        ok = ok && static_cast<FleetProxy*>(fleet.visibleModel())->rowCount() == 5
                && fleet.selectedId() == "M001"
                && fleet.selectedVisibleIndex() >= 0;
        fleet.selectById("C002");
        ok = ok && !fleet.selectedAvailable();
        fleet.clearSelection();
        ok = ok && fleet.selectedId().isEmpty();
        QByteArray afterVehicles, afterRentals;
        ok = ok && readFile(vehicles, &afterVehicles) && readFile(rentals, &afterRentals)
                && beforeVehicles == afterVehicles && beforeRentals == afterRentals;
        if (!ok) {
            qCritical() << "P2 C++ model self-test FAILED";
            return 4;
        }
        qInfo() << "P2 C++ model self-test PASS: 5 fleet, search/status/sort/selection, read-only demo";
        return 0;
    }
    return std::nullopt;
}
