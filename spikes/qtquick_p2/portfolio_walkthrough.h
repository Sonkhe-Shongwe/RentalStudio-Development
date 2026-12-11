#ifndef RENTAL_STUDIO_PORTFOLIO_WALKTHROUGH_H
#define RENTAL_STUDIO_PORTFOLIO_WALKTHROUGH_H

class QQuickWindow;
class FleetController;
class RentalListModel;
class RentalBookingController;
class RentalSystem;

// Explicit fictional walkthrough only; the caller owns fixture isolation.
bool capturePortfolioDemo(QQuickWindow *window, FleetController &fleet,
                                 RentalListModel &rentals, RentalBookingController &booking,
                                 const RentalSystem &system);

#endif
