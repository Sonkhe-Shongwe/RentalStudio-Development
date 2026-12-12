# Upstream baseline audit | 2026-12-11

Pinned upstream main: 5a40c597096024e15041d9354e65f659da012eea. Tree: fe64e3c481d41e5db0393c635289e90362fe82db. Original source audit and subsequent evidence. R0 accepted at inventory scope; not exhaustive review or new runtime certification.

- Original Qt Widgets target VehicleRentalSystem_A3 remains separate. Primary Qt Quick target rental_studio_qtquick_spike, rooted at spikes/qtquick_p2. C++17, Qt 6 (CI 6.8.3), QML, CMake/CTest, Qt Test, Windows MSVC/Linux GCC; supporting PowerShell and Python utilities.
- Default demo: embedded 131 fictional fleet records (121 cars, 10 motorcycles), temporary files; gallery/table, search/filter/sort, inspector, photo staging/replacement, add/remove fleet, booking quote/confirmation, active/returned/archived register, lookup, due/overdue, return, archiving and explicit archived deletion. Actual booked value is not payments. No future reservations, extensions or payment processing established.
- Persistent fictional demo: fixed data root, QLockFile, strict fixture checks, synthetic contact only; fleet administration and photo changes restricted.
- Core: abstract Vehicle, Car, Motorcycle, Rental, RentalSystem; typed services and controllers, QAbstractListModel, injected date/storage, QSaveFile atomic ledger writes and rollback, occupancy rebuilt from active records. Main storage is text, NOT SQLite.
- SQLite Lab: opt-in separate temporary database, integer cents, transaction rollback, foreign keys, unique active contract per vehicle, ID counters, retirement, integrity checks and snapshot projections. No real customer schema or primary storage integration.
- UI evidence: Both 1500x860 and 1280x720 Windows captures of Overview, Vehicles, Rentals, SQLite Lab inspected (R0-04). Current teal/light workspace and dark sidebar, small secondary typography, mixed photo composition, inconsistent controls, large sidebar clock, lab-like developer surface. Existing focus, accessibility and reduced-motion foundations must survive.
- Risks: main.cpp ~9236 lines and Main.qml ~4913 lines at baseline; silent skipping of malformed legacy rows, fallback actual return date, potential reuse of highest deleted IDs, floating money, separate storage modes, no published release or clean offline acceptance. Details mapped in R0-03; runtime reproduction and fixes remain pending.

Evidence:
- https://github.com/Sonkhe-Shongwe/VehicleRentalSystem/tree/5a40c597096024e15041d9354e65f659da012eea
- https://github.com/Sonkhe-Shongwe/VehicleRentalSystem/actions/runs/43417462156 (logs independently inspected: 150/150 CTests per platform, 8 screenshots per platform, 8 relocated Windows functional checks)
- https://github.com/Sonkhe-Shongwe/VehicleRentalSystem/tree/main/docs/screenshots
- Source files: rentalsystem.cpp/.h, rental.cpp/.h, vehicle.h, src/application/, src/application/p7_sandbox/sqlite_repository.h, spikes/qtquick_p2/Main.qml, main.cpp, DesignTokens.qml, motion_policy.cpp.

## R0-02 detailed reconciliation
See [CAPABILITY_REGISTER.md](CAPABILITY_REGISTER.md) for the source-verified operating mode distinctions, full flag inventory, capability matrix, legacy target and unresolved boundaries. The 131-vehicle catalogue is the no-argument default, not the persistent or lab fixture. The legacy Widgets target has source-adjacent file storage; the Quick application explicitly isolates fictional data.

## R0-03 architecture and debt map
See [TECHNICAL_DEBT_REGISTER.md](TECHNICAL_DEBT_REGISTER.md) and [baseline test inventory](../qa/BASELINE_TEST_INVENTORY.md). Twelve open findings; write/reopen cap mismatch and fractional-cent persistence mismatch are source-supported but not newly runtime reproduced. Existing baseline CTest suite unchanged.

## R0-04 visual/asset audit
See [visual baseline audit](../design/VISUAL_BASELINE_AUDIT.md): eight actual screenshots, current native motion and accessibility primitives, 29 credited photos, 60/131 records mapped, 28/70 model families mapped; eight open design findings. No external license or native performance acceptance.

## R0-05 consolidated acceptance
[RECONCILIATION_ACCEPTANCE.md](RECONCILIATION_ACCEPTANCE.md) is the historical baseline acceptance and D0 handoff; 208/208 source parity reconfirmed. All 12 technical and 8 visual obligations were open at R0 acceptance; current routing is [open obligations](KNOWN_ISSUES.md).
