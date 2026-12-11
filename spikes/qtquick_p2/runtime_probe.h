#ifndef RENTAL_STUDIO_RUNTIME_PROBE_H
#define RENTAL_STUDIO_RUNTIME_PROBE_H
class QQuickWindow;
class QElapsedTimer;
class FleetController;
class RentalListModel;
class RentalBookingController;
class RentalReturnController;

// Explicit disposable portfolio mode only. Timing notifications are diagnostic,
// not proof of physical presentation or input-to-photon latency.
int runRuntimeProbe(QQuickWindow &window, const QElapsedTimer &startup,
                    bool startupOnly, FleetController &fleet,
                    RentalListModel &rentals, RentalBookingController &booking,
                    RentalReturnController &returns);
#endif
