#include "portfolio_walkthrough.h"
#include "fleet_presentation.h"
#include "rentalsystem.h"
#include "src/application/rental_list_model.h"
#include "src/application/rental_booking_controller.h"
#include <QDir>
#include <QDebug>
#include <QImage>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTest>

bool capturePortfolioDemo(QQuickWindow *window, FleetController &fleet,
                                 RentalListModel &rentals, RentalBookingController &booking,
                                 const RentalSystem &system) {
    const QSize size(1280, 720);
    window->resize(size);
    if (!QDir::current().mkdir(QStringLiteral("portfolio-demo-frames"))) {
        qCritical() << "Use a working directory without portfolio-demo-frames";
        return false;
    }
    const QDir output(QDir::current().filePath(QStringLiteral("portfolio-demo-frames")));
    const auto findItem=[](const auto &self, QQuickItem *item,
                           const QString &name) -> QQuickItem * {
        if (item->isVisible() && item->objectName() == name)
            return item;
        for (auto *child : item->childItems()) {
            if (auto *found = self(self, child, name))
                return found;
        }
        return nullptr;
    };
    const auto control=[&](const QString &name) {
        return findItem(findItem, window->contentItem(), name);
    };
    const auto press=[&](const QString &name) {
        auto *item = control(name);
        if (!item || !item->isEnabled()) {
            qCritical() << "Portfolio demo control unavailable:" << name;
            return false;
        }
        item->forceActiveFocus(Qt::TabFocusReason);
        QTest::keyClick(window, Qt::Key_Space);
        return true;
    };
    const auto frames=[&](const QString &stage) {
        for (int frame = 0; frame < 6; ++frame) {
            QTest::qWait(100);
            const auto image = window->grabWindow();
            const auto name = QStringLiteral("%1-%2.jpg").arg(stage).arg(frame);
            if (image.size() != size || !image.save(output.filePath(name), "JPEG", 95)) {
                qCritical() << "Portfolio demo frame failed:" << name << image.size();
                return false;
            }
        }
        return true;
    };

    if (fleet.totalCount() != 131 || !frames("01-overview") ||
        !press("workspaceNavFleet") || !frames("02-vehicles"))
        return false;

    auto *search = control("fleetSearchField");
    if (!search)
        return false;
    search->forceActiveFocus(Qt::TabFocusReason);
    for (const auto key : {Qt::Key_C, Qt::Key_0, Qt::Key_0, Qt::Key_1})
        QTest::keyClick(window, key);
    fleet.selectById("C001");
    if (fleet.selectedId() != "C001" || !fleet.selectedAvailable() ||
        !frames("03-available") || !press("fleetBookSelectedButton"))
        return false;

    QTest::qWait(180);
    auto *days = control("bookingDays");
    auto *name = control("bookingCustomer");
    auto *phone = control("bookingPhone");
    if (!days || !name || !phone)
        return false;
    days->setProperty("value", 3);
    if (!press("bookingPreviewButton") || !frames("04-quote") ||
        !booking.canConfirm() || !booking.quoteSummary().contains("Total R 1350.00"))
        return false;
    name->setProperty("text", "Demo Customer");
    phone->setProperty("text", "0000000000");
    if (!press("bookingConfirmButton"))
        return false;

    QTest::qWait(180);
    const auto rentalId = booking.lastRentalId();
    const auto *vehicle = system.findVehicleById("C001");
    if (rentalId.isEmpty() || !vehicle || !vehicle->getIsRented() ||
        !rentals.locateById(rentalId) || rentals.selectedContract().value("status").toString() != "Active" ||
        !frames("05-booked") || !press("rentalReturnButton") || !frames("06-return"))
        return false;

    if (!press("rentalReturnConfirm") || !frames("07-returned") ||
        vehicle->getIsRented() || rentals.selectedContract().value("status").toString() != "Returned" ||
        !press("rentalFilterHistory") || !frames("08-history") ||
        rentals.statusFilter() != "History" || rentals.selectedRentalId() != rentalId)
        return false;

    if (!press("workspaceNavFleet"))
        return false;
    QTest::qWait(150);
    fleet.selectById("C001");
    return fleet.selectedId() == "C001" && fleet.selectedAvailable() && frames("09-available-again");
}

