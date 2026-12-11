# SQLite Lab interaction contract | D1 v0.2

Design-only mapping from pinned parent 214db18df752ba66be9c58d57448921bac6d18e5, `spikes/qtquick_p2/P7FictionalSqlLab.qml`, `src/application/p7_sandbox/repository_preview_controller.h`, and `tests/p7_sandbox/p7_qml_preview_tests.cpp`. This is not a new persistence implementation. The three Lab screenshots show READY only; the lifecycle table specifies other stages, not screenshots or executed transitions.

| Current stage | Sole eligible lifecycle action | Next stage on success | Expected verified read-model facts |
|---|---|---|---|
| READY | Preview 3 days | QUOTED | C001 available; no rental issued; quote R1,350.00 |
| QUOTED | Confirm booking | ACTIVE | R001 issued; 1 active, 0 history; C001 unavailable; active booked R1,350.00 |
| ACTIVE | Return rental | RETURNED | 0 active, 1 history; C001 available |
| RETURNED | Archive rental | ARCHIVED | 0 active, 1 history; C001 available; archived record retained |
| ARCHIVED | Retire vehicle | RETIRED | 0 active, 1 history; C001 retired and unavailable |
| RETIRED | None | None | Completion, archived history retained; temporary database resets on exit |

The displayed initial snapshot has 1 total and 1 available vehicle, 0 active and 0 history contracts, R0.00 active booked value. These are sample-only values, not the main fleet. The sample controller is the sole owner of lifecycle eligibility. All other controls remain disabled. Quote is not payment and no customer information is collected. The explorers are read-only projections, not arbitrary SQL consoles. Fleet filters All/Available/Unavailable, rental filters All/Active/History, each independent search and selection. Retain distinct filter and search controls in implementation; the compact combined field in the current mockups is visual grouping only, not a new interaction requirement. Main rental shortcut must exit the lab context, never mutate its data.

Unavailable snapshot: hide the affected counts and selected details, expose the existing corresponding Retry Fleet/Rentals/Overview read command and suppress unverified values. A failed or unavailable lifecycle operation must not advance the state or claim a receipt. No-results state differs from unavailable snapshot. A keyboard user must reach the current eligible step, then the read-only explorers and their independent filters/search/selection; focus indication and disabled semantics require D1-03/D2/native verification. Preserve controller-owned focus and reduced motion. No deletion in the lab; retirement preserves archived history. All proposed visual choices remain provisional.
