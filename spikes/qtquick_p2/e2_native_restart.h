#pragma once
// CI-only orchestration of the actual Cobalt executable. No real workspace path.
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QTemporaryDir>
#include <QDebug>
#include <QTest>
#include <QQuickWindow>
#include <QImage>
#include "fleet_presentation.h"
#include "fleet_add_controller.h"
#include "fleet_remove_controller.h"
#include "fleet_photo_store.h"
#include "p6_archived_delete_controller.h"
#include "src/application/rental_list_model.h"
#include "src/application/rental_booking_controller.h"
#include "src/application/rental_return_controller.h"
#include "src/application/rental_archive_controller.h"
#include "src/application/e2/workspace_recovery.h"

namespace e2 {
inline QString nativeTestRoot(const QString &path=QDir::currentPath()) {
    const QDir root(path);
    const QFileInfo info(root.absolutePath()), marker(root.filePath("e2-native.marker"));
    const QFileInfo temp(QDir::tempPath());
    QFile file(marker.filePath());
    if(!info.isDir()||info.isSymLink()||
       !info.fileName().startsWith("rental-studio-e2-native-")||
       info.dir().canonicalPath()!=temp.canonicalFilePath()||
       !marker.isFile()||marker.isSymLink()||!file.open(QIODevice::ReadOnly)||
       file.readAll()!="E2 NATIVE FICTIONAL TEST ONLY\n") {
        qCritical()<<"E2 root refused: expected marked direct child of temporary directory";return {};
    }
    return root.absolutePath();
}
inline int nativeRestartParent() {
    QTemporaryDir root(QDir(QDir::tempPath()).filePath("rental-studio-e2-native-XXXXXX"));
    if(!root.isValid())return 820;
    QFile marker(root.filePath("e2-native.marker"));
    const QByteArray token="E2 NATIVE FICTIONAL TEST ONLY\n";
    if(!marker.open(QIODevice::WriteOnly|QIODevice::NewOnly)||
       marker.write(token)!=token.size()||!marker.flush())return 821;
    marker.close();
    if(nativeTestRoot(root.path()).isEmpty())return 825;
    for(const QString &stage:{QString("seed"),QString("finish"),QString("verify")}) {
        QProcess child;
        child.setProgram(QCoreApplication::applicationFilePath());
        child.setWorkingDirectory(root.path());
        child.setArguments({"--e2-native-child-"+stage});
        child.start();
        if(!child.waitForStarted(10000)||!child.waitForFinished(45000)||
           child.exitStatus()!=QProcess::NormalExit||child.exitCode()!=0) {
            if(child.state()!=QProcess::NotRunning){child.kill();child.waitForFinished(3000);}
            qCritical()<<"E2 native stage failed"<<stage<<child.exitCode()
                       <<child.exitStatus()<<child.errorString()
                       <<child.readAllStandardError()<<child.readAllStandardOutput();
            return 822;
        }
        qInfo()<<"E2 separate native stage PASS"<<stage
               <<child.readAllStandardOutput()<<child.readAllStandardError();
    }
    QString reason;
    if(!WorkspaceRecovery::backup(root.path(),&reason)||
       !WorkspaceRecovery::restoreCandidate(root.path(),&reason)) {
        qCritical()<<"E2 native image recovery failed"<<reason;return 823;
    }
    const auto path=WorkspaceRecovery::restoreLocation(root.path());
    p7fiction::Repository restored(path);
    FleetPhotoStore restoredPhotos(path);
    restoredPhotos.setVehicleIdentityLookup([&restored](const QString &id)->QPair<QString,QString>{
        const auto rows=restored.fleetRows();
        if(rows)for(const auto &v:rows->vehicles)if(v.id==id)return {v.brand,v.model};
        return {};
    });
    const QImage image=restoredPhotos.imageFor("C122");
    const auto rental=restored.rental("R003");
    if(!restored.ready()||!rental||rental->status!="ARCHIVED"||
       rental->totalCents!=37035||restored.next("C")!=123||restored.next("R")!=4||
       !restoredPhotos.hasCustomPhoto("C122")||image.isNull()||
       image.pixelColor(0,0)!=QColor(24,67,109))return 824;
    qInfo()<<"E2 NATIVE RESTART AND PHOTO RECOVERY PASS";
    return 0;
}
inline int nativeRestartStage(const QString &stage,QQuickWindow &window,
    FleetController &fleet,FleetAddController &admin,FleetRemoveController &remove,
    FleetPhotoStore &photos,RentalListModel &rentals,RentalBookingController &booking,
    RentalReturnController &returns,RentalArchiveController &archive,
    P6ArchivedDeleteController &deletion) {
    const auto check=[](bool ok,const char *message){if(!ok)qCritical()<<"E2 native stage:"<<message;return ok;};
    const auto metric=[&](const char *name,const QString &value) {
        QTest::qWait(100);
        auto *item=window.findChild<QObject*>(QString::fromLatin1(name));
        const QString actual=item?item->property("value").toString():QStringLiteral("<missing>");
        if(actual!=value)qCritical()<<"E2 bound metric mismatch"<<name<<actual<<value;
        return actual==value;
    };
    QTest::qWait(350);
    auto *mode=window.findChild<QObject*>("sessionModeNotice");
    if(!check(window.isVisible()&&mode&&mode->property("text").toString().contains("SQLITE")&&
              fleet.snapshotAvailable()&&rentals.snapshotAvailable(),"actual Cobalt window and SQLite disclosure"))return 830;
    if(stage=="seed") {
        if(!check(fleet.totalCount()==131&&fleet.availableCount()==130&&
                  metric("overviewValueCard","R 1400.00")&&photos.hasPhoto("C001"),
                  "initial approved catalogue, image and overview"))return 831;
        QImage sample(40,24,QImage::Format_RGB32);sample.fill(QColor(24,67,109));
        const QString imagePath=QDir(QDir::currentPath()).filePath("fictional-test.png");
        if(!check(sample.save(imagePath,"PNG")&&photos.chooseFile(QUrl::fromLocalFile(imagePath))&&
                  !admin.addVehicleText("Car","Fictional","Restart Test","123.456",4)&&
                  admin.addVehicleText("Car","Fictional","Restart Test","123.45",4)&&
                  fleet.selectedId()=="C122"&&photos.hasCustomPhoto("C122"),
                  "exact decimal fleet addition and scoped image"))return 832;
        fleet.setQuery("C122");
        if(!check(fleet.selectedVisibleIndex()==0&&fleet.selectedRate()=="123.45"&&
                  booking.preview("C122",3)&&booking.quoteSummary().contains("370.35")&&
                  booking.confirm("Fictional Demo Session","0000000000")&&
                  booking.lastRentalId()=="R003"&&fleet.rentedCount()==2&&
                  metric("overviewValueCard","R 1770.35")&&
                  !remove.canRemoveVehicle("C122"),"search, quote, booking, occupancy and overview"))return 833;
    } else if(stage=="finish") {
        if(!check(fleet.totalCount()==132&&fleet.rentedCount()==2&&
                  photos.hasCustomPhoto("C122")&&metric("overviewValueCard","R 1770.35")&&
                  rentals.locateById("R003")&&returns.canReturnSelected()&&
                  returns.returnSelectedFor("R003")&&archive.canArchiveSelected()&&
                  archive.archiveSelectedFor("R003")&&fleet.rentedCount()==1&&
                  metric("overviewValueCard","R 1400.00")&&!deletion.canDeleteSelected()&&
                  !remove.canRemoveVehicle("C122"),"reopen, return, archive, guard history"))return 834;
    } else if(stage=="verify") {
        if(!check(fleet.totalCount()==132&&fleet.rentedCount()==1&&rentals.locateById("R003")&&
                  rentals.selectedContract().value("status").toString()=="Archived"&&
                  rentals.amountText("R003",false)=="370.35"&&
                  photos.hasCustomPhoto("C122")&&!deletion.canDeleteSelected()&&
                  metric("overviewValueCard","R 1400.00"),"independent final restart"))return 835;
    } else return 836;
    qInfo()<<"E2 actual Cobalt controller and bound Overview PASS"<<stage;
    return 0;
}
}
