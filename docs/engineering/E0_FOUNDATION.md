# E0 | Engineering foundation

D2 approved by owner at checkpoint 72 (DEC-026). Existing Qt 6/C++17 and operational baseline preserved. Pinned pre-change source 5ab0f8a31da07d1e5a0fe1ec94775a61b40c29f1; native source 07902366d2f8d62b8e55ab197a064637d717a514; baseline run 48870992687 succeeded on both platforms. E0 does not authorize primary SQLite migration, expanded scope, final brand or release.

## First implementation

- Root CMake test registration moved verbatim into cmake/LegacyTests.cmake, included in the original directory scope before optional subdirectories.
- Qt Quick test registration moved verbatim into spikes/qtquick_p2/NativeTests.cmake, preserving CTest directory, commands, conditions, timeouts and fixtures.
- Extracted the three original Q_OBJECT FleetModel/FleetProxy/FleetController classes byte-for-byte into spikes/qtquick_p2/fleet_presentation.h, explicitly added to the existing target for AUTOMOC; no main.moc remains because no Q_OBJECT remains in main.cpp. Existing typed FleetReadService, QML properties, selection and refresh contracts preserved.
- tests/verify_ctest_inventory.py uses CTest JSON and the accepted 150-entry inventory to fail on missing, unexpected or duplicate test names. Invoked before existing native CTests in the standard automatic Windows/Linux workflow. No new dependency.

Source preflight: extracted blocks reproduced from pinned source; exactly three Q_OBJECT classes relocated; no test command rewritten. Native Qt unavailable locally; CI must compile and pass the exact accepted 150 tests per OS, screenshot checks and relocated Windows checks. No E0 points earned yet. Next split runtime/test harness responsibly and reconcile TD-01/06/07/08/09 as appropriate; preserve actual domain ownership and no policy changes.

## Transferred viewport and measurement obligations

Owner transfers only the outstanding larger Windows viewport verification to E0/E4 without weakening requirements. Native D2 Windows requested 1500x860 and 1280x720 were clamped, actual 1024x660 verified. E0 must document actual work area, physical/logical dimensions, DPI, display refresh, CPU/GPU/RAM, OS, Qt version, renderer, build type, fixture and measurement tool on the representative Windows hardware. Record exact actual Windows target dimensions and scaling (100/125/150%) on suitable display; repeat integrated E4 validation, including essential actions, long content, keyboard routes, screen-reader and rendered contrast. Do not substitute offscreen or synthetic scaling for physical measurement. E0-03 requires at least five cold/warm launches and representative operations, >=30 feedback trials per operation with p50/p95, actual presented frame intervals; preserve p95 <=100ms feedback, 60Hz/16.7ms budget and agreed outlier criteria in approved design brief. No actual hardware measurement claimed. Obtain owner-local evidence only if hosted capability cannot provide it. No waiver or new approval inferred.

## Checkpoint 73 | Launch and walkthrough modules

Checkpoint 73: extracted launch option registration (61 declared options plus built-in help) and the original 54-frame fictional portfolio walkthrough into independently compiled modules. Existing option order, feature guards, parser dispatch, capture stages, commands, and caller-owned fixture isolation preserved; no business-rule or QML changes. Checkpoint 72 CI Qt 6.8.3 / Linux GCC: in_progress; Qt 6.8.3 / Windows MSVC: in_progress at cutoff. New native regression pending.

The launch registry is compiled under the original target definitions (including the existing P7 feature guard; TD-09's unconditional option assumption is not present in the pinned source). Runtime no-SQL launch verification remains open. The walkthrough function body is unchanged apart from external linkage; its declaration receives the same window, Fleet controller, rental model, booking controller and const domain reference. The existing automatic Windows walkthrough step validates all 54 frames, while the original 150-test inventory remains mandatory. This is not a complete test-harness separation. New runtime evidence not yet available.

## Checkpoint 74 | Independent process test orchestration

Checkpoint 74: recovered full native CI for checkpoints 72 and 73, 150/150 exact configured names and passing tests per OS per checkpoint (600 executions); both Windows walkthroughs and relocated checks passed. Extracted the complete P6 restart/integrated-process parent orchestration and child fixture validation into process_test_harness.cpp, preserving original branch bodies, markers, isolation, diagnostics and exit codes; optional result distinguishes completed or failed tests from continuing startup. New native regression pending. No E0 credit before criterion closure.

[Recovered evidence](E0_VERIFICATION_73.json). The extracted block accepts existing validated fixture paths, bytes, hashes and launch mode flags; it does not acquire new domain ownership or change data policy. Parent modes retain the unique temporary workspace lifetime and child stage order. Child mode validation occurs before domain loading as before. The process harness returns an optional exit code; empty means continue, including validated child and ordinary launch. The original readFile helper is duplicated with internal linkage for this module to avoid changing other callers. Existing 150-test CI includes both process families; no new tests or reduced coverage. This is not yet a complete native smoke dispatch separation.
