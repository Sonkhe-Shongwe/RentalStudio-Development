# Cobalt D2 component contract | checkpoint 65

Source baseline: 97b9fa05c1813e6853edb1bbf95029dc88e7e1dc. Design direction and approved brief unchanged. Current implementation is the isolated laboratory, not an operational rental system. Shared semantic theme (light workspace, dark identity surface, semantic status/selection/focus, 4/8 grid, system type, local Lucide family) remains in Theme.qml. Full alternative theme switch is out of current scope.

| Component / states | Native implementation / scope |
|---|---|
| Navigation, primary/secondary/destructive actions | RimSidebar and RimButton; expanded/collapsed, selected/focus/disabled/pressed, reduced motion; no domain writes |
| Search/filter/sort | RimField and RimSelect; ID and model search, category, availability, two rate orders, reset; canonical identity preserved if visible |
| Fleet gallery and register | RimVehicleCard, RimRegisterHeader and RimRegisterRow; shared filtered dataset and canonical ID selection; aligned ID/model/rate/status columns, keyboard focus independent of selected styling |
| Inspector | RimInspector; selected/rented/unselected, safe disabled booking/reference actions in empty state |
| KPI and status | RimMetric and RimStatus; pinned counts and explicit status labels, no invented revenue |
| Booking and feedback | RimField/RimNotice/RimDialog; invalid duration, review/edit, rehearsed failure, explicit not-issued receipt; no persistence or false confirmation |
| Attribution | Existing source/creator/license/URL/modification preserved for all 70 families; image bytes and original fixture unchanged |

Filter contract: query is trimmed/case-insensitive; categories and availability match exact fictional record fields; ascending/descending ties sorted by ID. When a filtered result still contains the selected ID, its page is restored; otherwise select first matching vehicle, or clear selection and disable booking/reference when empty. Changing pages selects first visible record. Scope is the laboratory, not a new domain rule.

Verification: existing six native cases per OS retained; extended checks for M001, zero results, reset, rented-only, motorcycle count derived from seed, descending rate ordering, restoring C001, failure dialog and Escape focus return, receipt labelled Not issued and unchanged catalogue. Additional captures search-motorcycle, empty, failed-write, receipt. Actual viewport log records requested tag plus real width/height. Static source brace/separator/anchor checks only; Qt SDK unavailable locally. New runtime and screenshots pending automatic CI.

Outstanding: full real rentals register/return and booking customer/confirmation/stale quote states, isolated Lab visual states, measured rendered contrast, component typography/theme role completeness and Windows larger viewport limitation. Existing browser rehearsals are retained, not claimed as native integration. D2-01/02/03/04 remain pending until full evidence and separate owner approval.
