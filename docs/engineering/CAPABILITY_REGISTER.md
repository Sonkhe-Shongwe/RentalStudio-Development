# R0-02 | Capability and operating-mode register

Reviewed destination source at `57ceee26930f0513afe67680e786c0bfa6acb16e` on 2026-12-11. Native baseline verification: [run 48740332013](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/actions/runs/48740332013), source d5ea4073a0ed9483f918617b7055642f7c7a57ff. This is a source-backed reachable feature inventory, not a new interactive test or an exhaustive line-by-line correctness proof. CI-only paths are not operator features.

**Historical R0 snapshot.** Current E1 engineering redesign and E2 approved work supersede baseline UI descriptions. Checkpoint 90 added a test-executable seed repository and unreferenced removal, not a new operator mode. [Current state](../../CONTINUATION_STATE.json) · [E2 evidence](E2_VERIFICATION_90.json).

## Build and launch modes

| Mode | Target / switch | Fleet / data | Persistence / boundaries |
|---|---|---|---|
| Main catalogue | rental_studio_qtquick_spike, no args | 131 vehicles (121 cars, 10 motorcycles), two seed rentals | Temporary QSaveFile text ledger, source/embedded seed SHA verified; fleet admin/photo replacement/archive deletion available subject to rules |
| Fixed fictional session | --persistent-fictional-demo alone | 5 fixed sample vehicles; original 2 rentals plus new synthetic bookings | AppLocalDataLocation/rental-studio-p5-fictional-only-v1; QLockFile beside root; exact entry allowlist, marker/seed validation; contact exactly Fictional Demo Session / 0000000000 for new bookings; add/remove/photos/permanent deletion disabled; archive and return enabled |
| SQL Lab | --p7-fictional-sql-lab alone, compiled with BUILD_P7_SQLITE_SANDBOX | Main text workspaces use five-vehicle seed; separate lab uses one generated Corolla C001 | Separate temporary SQLite repository, no customer details; fixed three-day quote and five-step journey; never primary storage |
| Font trial | --r2-font-inter, compiled with BUILD_R2_INTER_FONT_TRIAL | Standard five-vehicle seed unless another permitted catalogue test is used | Temporary main ledger; explicitly loads embedded pinned Inter; otherwise fails, no runtime network fetch |
| Portfolio capture | --portfolio-demo-capture alone | 131-vehicle catalogue | Temporary session, 54-frame walkthrough; automated showcase capture, not general operator workflow |
| Compact | --compact | Five-vehicle seed when used alone (no-argument catalogue branch not taken) | Test viewport option, not equivalent to manually resizing normal catalogue |
| Native harnesses | remaining options below | Temporary fixture / test-specific root | P5 test roots separated using QStandardPaths test mode; P6 process parent owns marked temporary directory, child phases verify allowlist; failure injection and smoke modes are test-only |
| Original Widgets | VehicleRentalSystem_A3; default main.cpp | Source-adjacent vehicles.txt and rentals.txt (not committed at root); may start empty | Legacy MainWindow default uses RentalSystem empty-directory fallback; not protected by Quick fixture isolation; use fictional data only. Explicit injected directory used by tests. Separate target, no Qt Quick/SQLite integration |
| Original Widgets capture | --portfolio-screenshot[-small], --portfolio-fleet-screenshot[-small], --portfolio-rent-screenshot[-small], --portfolio-history-screenshot[-small], --portfolio-return-screenshot[-small] | Legacy Widgets view | Capture paths, not general features; retain pending legacy safety review |

Evidence: Quick main.cpp lines 465–678, 680–860, 960–1055 and 1277–1301; root main.cpp lines 13–29; mainwindow.cpp lines 49–82; rentalsystem.cpp lines 37–53; P5 synthetic session lines 69–157; Quick CMakeLists lines 136–183; CMakePresets.json. Default build options for Quick and P7 are OFF in root CMake; local preset enables both and BUILD_TESTING. CI also enables opt-in Inter. Qt Quick requires Qt 6.5+; verified Qt 6.8.3.

## Feature and reachability matrix

D = default catalogue; P = persistent demo; L = isolated SQL Lab; W = original Widgets. “L fixed” refers only to its sample lifecycle. The main workspaces remain text-backed in the SQL Lab launch. Tests cited by family are existing CTest evidence, not new tests.

| Capability | D | P | L | W | Source / regression family |
|---|---|---|---|---|---|
| Overview fleet total/availability/composition, active and booked value | yes | yes | L fixed projections | yes, legacy labels | FleetController, RentalListModel, Main.qml; p5_overview, pa_overview, p3_rental_model, gui_lifecycle |
| Due today/overdue; oldest overdue routing; bounded recent contracts | yes | yes | snapshot metrics | distinct legacy recent list; modern routing not established | rental_read_service, rental_list_model; p3_rental_read, p3_rental_model, p6_recent_activity |
| Gallery/table, shared selected vehicle ID, inspector | yes | yes | separate fixed lab snapshots | table/inspector | FleetModel/FleetProxy/FleetController; p2_model, pa_fleet, portfolio_catalog |
| Fleet search by case-insensitive ID/name, status All/Available/Rented, sort Name/Rate | yes | yes | not a general catalogue | legacy search and fleet filter | Quick main.cpp 136–188; p2_model, arrows/focus edges, fleet read |
| Reference art, model disclosure, full photo/credit and silhouette fallback | yes | limited seed | no full catalogue | legacy photo inspector | FleetPhotoStore, Main.qml, VehicleSilhouette; fleet_photo |
| Add car/motorcycle, generated ID, rate/spec validation, optional staged image | yes | no | generated seed only | yes | FleetAddController, RentalSystem, FleetWriteService; p6_fleet_add, p3_admin_commands |
| Replace/restore custom photo | yes | no | no | not established | FleetPhotoStore, Main.qml; fleet_photo |
| Remove vehicle | exact REMOVE ID; no live/history reference | no | retirement only after archive | confirmation + shared domain restrictions | FleetRemoveController, rental_admin_commands, RentalSystem; p6_fleet_remove |
| Quote for today, 1–365 days, daily rate and total, expected date | yes | yes | fixed 3 days, integer cents | legacy estimate/confirmation | quote and confirm services; p3_quote, p3_confirm, p5_stale_quote |
| Booking review, cancel/Escape/abandonment clears draft | yes | yes | fixed preview step | legacy confirmation | RentalBookingController, Main.qml; p3_booking_controller, p5_booking_cancel |
| Customer name/contact | sample input, no real data intended | exact synthetic values enforced | none | legacy inputs, use fictional only | rental_confirm_service, booking controller; p3_confirm, p5_session_tamper |
| Confirm, revalidate stale quote and availability, save before receipt | yes | yes | yes, separate SQL transaction | domain createRental; not identical review protocol | rental_confirm_service, rentalsystem, sqlite_repository; p3_confirm, p5_stale_quote, p7_normalized |
| Register filters All/Active/Returned/Archived/History/Overdue/DueToday | yes | yes | limited projected records | legacy default excludes archived, separate Active/Returned/Archived | rental_list_model.cpp 213–251, mainwindow.cpp 1531–1566; p3_filter |
| Lookup by rental ID or unique vehicle ID, explicit ambiguity and unavailable handling | yes | yes | fixed lab | legacy ID inputs | rental_list_model; p3_rental_filter/model, p6_contract_detail |
| Contract detail, selected ID tracked, no contact data in Quick projection | yes | yes | no PII | different legacy table, not same projection | RentalReadService/RentalListModel; p6_contract_detail |
| Return active rental with actual date, refresh fleet/history | yes | yes | fixed step | yes | rental_return_controller, RentalSystem; p3_return_controller, p3_return_qml |
| Archive returned contract; history retained | yes | yes | fixed step | yes | rental_archive_controller, RentalSystem; p3_archive_controller, p3_archive_qml |
| Permanently delete only archived | exact DELETE ID | disabled | no | confirmation dialog, not exact typed phrase | archived delete controller/service; p6_archived_delete, p3_admin_commands |
| Retire vehicle while preserving references | not implemented | not implemented | fixed step | not implemented | SQLite repository retire; p7_normalized |
| Keyboard, focus route, collapsible sidebar, responsive layout, accessibility names, reduced motion | yes | same shell | lab-specific labels/retries | legacy Qt Widgets, not same policies | DesignTokens, MotionPolicy, Main.qml; p4, ux_ctrl, ux_shell, pa_shell |
| Failed reads hide invalid snapshots/retry; no optimistic mutation success | model and controllers | same | explicit read retry and projections | distinct legacy handling | rental_list_model, p7 snapshot classes; p3_model, p5_write_failure, p7_actual_app_lab |
| Database transactions/foreign keys/integer cents/monotonic counters | no | no | yes | no | p7_sandbox/sqlite_repository.h; p7_sqlite, normalized, process, bridge, backup families |
| Restart durable operator session | no | restricted | no, separate test reopen only | legacy source-adjacent files | QSaveFile, P5SyntheticSession; p5_session, p5_ui_session |
| Future-date reservations, extension, maintenance, structured customers, payments, export/report suite, settings | not established | not established | not established | not established | proposed product scope only; no accepted implementation |

## Boundary findings to carry into R0-03

- Persistent validator refuses ledgers with more than 40 records or 65,536 bytes on reopen. Verify whether booking-side cap is enforced before writing; do not characterize as a reproduced defect yet.
- Legacy Widgets constructor defaults to source-adjacent storage, unlike the Quick fixture boundary. Preserve legacy target, but never direct real data into it. Audit safety and legacy money labels separately.
- The Inter flag and standalone compact flag do not automatically retain the 131-vehicle default catalogue; this matters for representative design/performance comparisons.
- The SQLite lab is conditional at build time. With the lab macro absent, the parser still declares the switch; inspect the behavior before claiming graceful unsupported-mode handling.
- Native tests exercise a distinct five-vehicle fixture as well as 131-catalogue smoke; they must not be conflated.
- Public source comments or labels claiming “read-only” may predate later mutating modes; actual gates determine reachability.

## QML direct calls (mechanically extracted)

- `archiveActions.archiveSelectedFor`
- `archivedDelete.clearMessage`
- `bookingActions.confirm`
- `bookingActions.discardPreview`
- `bookingActions.preview`
- `fleet.clearSelection`
- `fleet.selectById`
- `fleet.selectVisibleIndex`
- `fleet.selectedVisibleIndex`
- `fleetPhotos.attributionFor`
- `fleetPhotos.hasCustomPhoto`
- `fleetPhotos.hasPhoto`
- `fleetPhotos.replaceFor`
- `fleetPhotos.restoreDefaultFor`
- `fleetRemove.canRemoveVehicle`
- `fleetRemove.clearMessage`
- `fleetRemove.hasRentalHistory`
- `rentalActions.returnSelectedFor`
- `rentalsModel.clearSelection`
- `rentalsModel.locateActiveReturn`
- `rentalsModel.locateById`
- `rentalsModel.locateForOperator`
- `rentalsModel.refresh`
- `rentalsModel.selectById`
- `rentalsModel.selectOldestOverdue`
- `rentalsModel.selectVisibleRow`

External component actions and bound properties also provide reachability; e.g. FleetAddDialog, FleetRemoveDialog, P6ArchivedDeleteDialog, P7FictionalSqlLab. Direct call extraction is not a call graph or proof of all dynamically invoked methods.

## All explicitly registered Qt Quick flags (61)

`--help` is provided by QCommandLineParser separately. The descriptions below are extracted from the pinned source, not promises that arbitrary flag combinations are supported. Test-only flags must not be used on real records.

| Flag | Classification | Source description |
|---|---|---|
| `--self-test` | test/harness | Test model, filtering, selection, and fixture integrity without a GUI. |
| `--ui-smoke` | test/harness | Load the native QML scene and capture actual Gallery/Table views. |
| `--startup-fit-smoke` | test/harness | Verify default real Qt window fits the available desktop without changing OS scaling. |
| `--compact` | viewport/test modifier | Use the compact 1280x720 viewport for the UI smoke. |
| `--input-smoke` | test/harness | Drive actual QML buttons with keyboard events and test live resize. |
| `--arrows-smoke` | test/harness | Exercise native QML Gallery/Table arrow navigation, focus, and filter parity. |
| `--focus-edges-smoke` | test/harness | Test filtered selection, sorted focus, empty states, boundaries and responsive columns. |
| `--dpi-smoke` | test/harness | Assert a real Qt window screenshot with synthetic device pixel ratio. |
| `--rentals-smoke` | test/harness | Test the real read-only QML Rentals view and C++ commit-triggered refresh. |
| `--rentals-page-scroll-smoke` | test/harness | Native Rentals page scroll and PageUp/PageDown reachability smoke. |
| `--rentals-filter-smoke` | test/harness | Test real QML Active/History filtering and keyboard selected IDs. |
| `--rentals-return-smoke` | test/harness | Test real QML confirmed return through C++ domain and model refresh. |
| `--rentals-booking-smoke` | test/harness | Drive real QML booking review and domain confirm in temporary fixtures. |
| `--rentals-archive-smoke` | test/harness | Drive real QML archival confirmation on a returned fictional rental. |
| `--persistent-fictional-demo` | opt-in mode | Opt-in fixed app-owned fictional session surviving restart; never real customer storage. |
| `--p5-session-seed-test` | test/harness | CI-only first process persists a controlled fictional booking. |
| `--p5-session-reopen-test` | test/harness | CI-only separate process verifies the saved rental and refuses duplicates. |
| `--p5-session-clean-test` | test/harness | CI-only remove the identified fixed test sandbox. |
| `--p5-ui-session-seed-test` | test/harness | CI-only real QML booking inside a persistent fictional first launch. |
| `--p5-ui-session-reopen-test` | test/harness | CI-only second real QML launch displays the previously saved booking. |
| `--p5-ui-session-clean-test` | test/harness | CI-only clean the identified QML session test sandbox. |
| `--p5-ui-write-failure-test` | test/harness | CI-only real QML confirmation with an injected failed durable write. |
| `--p5-session-tamper-test` | test/harness | CI-only verify unexpected files and contact records are rejected. |
| `--p5-session-lock-probe-test` | test/harness | CI-only child process verifies a held fictional session lock. |
| `--p5-booking-cancel-smoke` | test/harness | Verify Cancel, Escape and declined booking abandonment scrub drafts without saving. |
| `--p5-stale-quote-smoke` | test/harness | Test stale price and occupied vehicle rejection in real QML, with explicit quote refresh. |
| `--p5-fleet-to-booking-smoke` | test/harness | Use actual Fleet inspector keyboard action to open and save an authoritative rental. |
| `--p5-overview-smoke` | test/harness | Exercise real C++ operational overview, committed booking/return and safe navigation. |
| `--p6-recent-activity-smoke` | test/harness | Test C++-backed bounded recent contracts, scrolling and read-only routing in real QML. |
| `--p6-contract-detail-smoke` | test/harness | Test no-PII selected rental contract details and safe close on native Qt Quick. |
| `--ux-ctrl-002-smoke` | test/harness | Verify owner-approved Qt directional keys, semantic danger and read-only contract Enter. |
| `--ux-ctrl-003-smoke` | test/harness | Verify bidirectional cross-region Qt Quick keyboard navigation with no fixture writes. |
| `--ux-shell-004-smoke` | test/harness | Native collapsible icon sidebar and Fleet All/Name/Search navigation proof. |
| `--pa-shell-001-smoke` | test/harness | Precision Automotive Light real booking shortcut, icon rail and focus restoration. |
| `--r2-font-inter` | opt-in mode | Opt in to the locally embedded official Inter font trial. |
| `--r2-font-trial-smoke` | test/harness | CI-only real Qt Inter font and dual-size screenshot check. |
| `--pa-overview-002-smoke` | test/harness | Native Precision Automotive Overview real C++ totals, availability ring and recent panel. |
| `--pa-fleet-003-smoke` | test/harness | Native Precision Automotive Fleet gallery/table/inspector presentation and data-safety proof. |
| `--pa-rentals-004-smoke` | test/harness | Inspect the actual Precision Automotive Rentals contract panels, register and status. |
| `--portfolio-catalog-smoke` | test/harness | CI-only real 131-vehicle offline portfolio demo check. |
| `--portfolio-demo-capture` | capture | Capture a fictional quote, booking and return for the portfolio video. |
| `--p6-fleet-add-smoke` | test/harness | Native fictional fleet creation test. |
| `--fleet-photo-smoke` | test/harness | Native fictional offline photo source, safe import and gallery/inspector test. |
| `--p6-fleet-remove-smoke` | test/harness | Native confirmed fictional vehicle removal test. |
| `--p6-archived-delete-smoke` | test/harness | Test exact-confirmation permanent deletion of archived fictional rentals. |
| `--p6-restart-flow` | test/harness | CI-only separate-process P6 fictional lifecycle orchestrator. |
| `--p6-restart-child-seed` | test/harness | CI-only first native P6 process, synthetic test working directory. |
| `--p6-restart-child-update` | test/harness | CI-only second native P6 process, synthetic test working directory. |
| `--p6-restart-child-final` | test/harness | CI-only third native P6 process, synthetic test working directory. |
| `--p6-integrated-flow` | test/harness | CI-only genuine three-process native synthetic rental journey. |
| `--p6-integrated-child-seed` | test/harness | CI-only native synthetic create-and-book stage. |
| `--p6-integrated-child-finish` | test/harness | CI-only native synthetic return/archive/delete/remove stage. |
| `--p6-integrated-child-verify` | test/harness | CI-only native synthetic final independent restart stage. |
| `--p4-shell-smoke` | test/harness | Verify shared Qt Quick focus and keyboard/modal shell at wide/compact sizes. |
| `--p4-components-smoke` | test/harness | Drive reusable rental fields, status and safe shared confirmation dialogs. |
| `--p4-tab-smoke` | test/harness | Test Qt-native Fleet tab order and bounded modal Tab/Shift+Tab across workspaces. |
| `--p4-a11y-smoke` | test/harness | Check live Qt accessibility names, roles and mutually exclusive states on fictional controls. |
| `--p4-motion-smoke` | test/harness | Test native Qt Quick reduced-motion policy with fictional data only. |
| `--p4-reduce-motion` | test/harness | Test-only reduced-motion preference; requires --p4-motion-smoke. |
| `--p7-fictional-sql-lab` | opt-in mode | Explicit isolated generated-fictional SQLite Lab inside real Qt Quick app. No commercial data. |
| `--p7-fictional-sql-app-smoke` | test/harness | CI-only native test of the real app's isolated fictional SQLite Lab. |

## Acceptance

R0-02 is satisfied at the feature/mode inventory level: all named primary targets and reachable operator modes distinguished; public vs test-only switches catalogued; main workspace functionality and original Widgets differences mapped to source and regression families; unknowns explicitly carried forward. R0-03, R0-04 and R0-05 subsequently accepted for audit scope; see RECONCILIATION_ACCEPTANCE.md for current handoff. No design or functional implementation credit awarded; no new application test executed.
