# Cobalt Quiet Luxury | D2 design system v0.1

Selected direction: Cobalt Quiet Luxury v1.8, owner-approved 2026-12-11 at 87403d18ac71851f84a8140ed96f93105d884815. Final brand and final product acceptance separate. This is an implemented browser design-system candidate, not final D2 acceptance or native application code.

## Semantic foundation
| Role | Initial value / rule |
|---|---|
| Workspace / surface | #F5F7FA / #FFFFFF; quiet ambient contours inherited |
| Text / muted | #111318 / #535861 |
| Identity shell | #101114; existing graphite gradient retained |
| Accent / hover / dark focus | #174DAB / #103B86 / #90B9FF |
| Border / field edge | #DCE0E5 / #788492 |
| Available / overdue | #176348 / #992B39; status text required; use lighter variants on dark surfaces |
| Spacing | 4, 8, 12, 16, 20, 24 logical px |
| Radii | 6 controls; 10 panels |
| Type | Segoe UI/system fallback; body 14, support 12–13, disclosure 10, titles adapt by viewport. Native type scale and final typography pending. Tabular currency and numeric alignment. |
| Icons | Retain existing Lucide family/native assets and accessible labels; no new brand assets; no icon-only destructive action |
| Elevation | Subtle panel shadow, stable geometry on hover, no per-card blur |
| Images | Single flat graphite matte; contain, no saturation alteration or enlargement on hover, retain original local references and all 70 credits |

Roles are separable by surface and foreground for eventual light/dark theme work, not an approved theme switch or complete second palette. system.css integrates a first subset into actual selected prototype. Legacy styles remain where not consolidated; no claim that every value has been tokenized.

## Component contract / proposed Qt translation
| Component | Required variants and behaviors | Native translation |
|---|---|---|
| Navigation | Expanded/compact, active/hover/focus; label and keyboard access retained | Existing shell, Qt Quick Controls, nav model |
| Action buttons | Primary/secondary/destructive, hover/pressed/focused/disabled; no motion gating | Shared Button style; domain eligibility from existing controller |
| Search/filter/form | Default/focus/invalid/disabled; no fake success; consistent border and spacing | TextField, ComboBox, existing validation |
| Fleet cards/register | Gallery/table, selected vs focus, empty/unavailable, scroll, common selection and model reference | GridView/ListView, FleetPhotoStore and controller |
| Inspector | Selected/unselected, pending/unavailable, contextual actions and source dialog | Existing detail controller, reusable pane |
| KPI / status | Pinned values, textual status, tabular amounts; no invented revenue | Model-derived summary and semantic labels |
| Rental register / booking | ID search, review/confirm/cancel, stale quote, errors and receipt states, preserve eligibility | RentalListModel and booking/return/archive/delete controllers |
| Dialog / notice | Confirmation, safe cancel, focus return, explicit failure, no false receipt | Dialog/Popup and accessible names, explicit controller outcome |
| SQLite Lab | Independent fictional lifecycle | Existing isolated Lab controller; not primary persistence |

## Motion contract
80 ms press, 120 hover, 90 selection, 160 step/tab, 200 workspace, 240 sidebar/inspector. Reduced motion overrides all decorative transitions. Avoid layout shifts from hover; preserve current selection and immediate domain commands. CSS durations are not measured native frame times. Prefer Qt Behavior / NumberAnimation on bounded properties, interruptible from current value; avoid per-delegate blur and continuous effects. E0/E4 retain the approved hardware measurement protocol.

## Delivery and remaining refinements
Build from historical v1.8; no domain JS rewritten. [system.css](system.css) is the actual component treatment, [build.py](build.py) reproducible builder, [test_system.py](test_system.py) exercises the resulting prototype. 21 local captures reviewed at 1500/1280/1024; six normal/reduced-motion cases passed. Exact CSS and HTML hashes recorded in evidence. Compact register and inspector require scrolling for lower controls; physical OS scaling, focus/contrast across new styles, interruption and complete state component specimens, and native feasibility prototype still need focused refinement. No further image acquisition unless specific defect found. D2-01/02/03/04 remain pending; no premature points. Next: finish reusable component variants, complete keyboard/booking/motion checks and native mapping, then present D2 system for separate owner acceptance.

Checkpoint 59: automatic v0.1 CI passed 6/6 and exact HTML SHA256 matched local; successor [v0.2](../d2-cobalt-v02/README.md).
