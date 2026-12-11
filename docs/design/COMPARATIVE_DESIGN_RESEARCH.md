# D0-01 | Premium product design research

Reviewed 2026-12-11 against repository revision 8b4e8978b15624b215dfebfaff0a569e8ebe7128. Method: compare publicly documented first-party product design and interaction patterns with the eight inspected baseline screenshots and source-backed limitations in VISUAL_BASELINE_AUDIT.md. This is desk research, not an installed-app usability trial, competitor performance benchmark or reproduction of proprietary UI assets. All proposals below require the relevant owner gate.

## Comparative evidence

| Reference | Observed documented pattern | Transfer to Rental Studio | Avoid |
|---|---|---|---|
| Linear, March 2026 refresh [S1] and 2024 redesign [S2] | Navigation and secondary elements recede; consistent headers, controlled icon use and subtle separators support dense information | Quiet navigation rail, stable workspace toolbar, fewer enclosing cards, consistent aligned headers, meaningful emphasis for overdue and primary actions (VD-01/02/03/05) | Copying its identity, shrinking important labels, hiding essential controls |
| Raycast [S3/S4] | Searchable item/command index; contextual action panel, shortcut hints and keyboard-first operation | App-local Ctrl+K search for destinations, vehicle IDs, rental IDs and safe commands; context actions on selected item; predictable Escape and focus return (VD-03/08) | Global OS hooks, keyboard-only experience, immediate irreversible commands, AI/network integrations |
| Porsche Car Configurator [S5/S6] | Vehicle visualization supports selection and inspection; responsive presentation and more detailed vehicle views | Editorial gallery and focused vehicle detail with consistent angle/scale/background, disclosed reference image vs actual unit, distinctive automotive identity (VD-01/04) | 3D/AR requirement, proprietary photographs, falsely precise trim/year/specs, car marketing taking precedence over rental tasks |
| Stripe Dashboard [S7] | Object identifier search, typed filters, dates/amount ranges and combined predicates | Direct canonical ID lookup, discoverable status/timing filters, clear counts, preserved selections and precise amount labels (VD-05) | Payment UI or fabricated collected revenue, complex query syntax as mandatory workflow |
| Fleetio [S8/S9] | Vehicle index with search, filters and saved views; details organized by vehicle, operational dashboard with actionable metrics | Fleet table for high-volume work, contextual details and history, actionable return-exception queue; saved views only if scope approved (VD-03/05/06) | Copying enterprise module bloat, maintenance or telematics controls with no implementation |
| Windows Fluent [S10/S11] | Connected and consistent motion, responsive layout, native interaction patterns | Reversible panel movement, immediate input acknowledgement, adaptive pane and rail, common timing/easing; retain native window controls (VD-07/08) | Forced animations, unnecessary acrylic/blur, custom chrome without accessibility evidence |
| Qt 6.8 [S12] | Profile first; limit delegate complexity, size image sources, asynchronously load appropriate assets; avoid excessive overdraw | Existing C++ models, GridView/ListView, bounded local media and component reuse; benchmark before enabling expensive effects (TD-08/11, VD-07) | Assuming a beautiful mockup is native performance proof, switching framework or using per-card shader effects without measurement |
| W3C WCAG 2.2 [S13] | Contrast, visible unobscured focus, operable keyboard paths | Use WCAG-inspired contrast thresholds and independent native accessibility checks (VD-02/08) | Claiming web standard conformance or screen-reader support from static contrast alone |

## Synthesis: distinctive automotive operations, not a generic dashboard

A. Calm operational shell: a single predictable navigation grammar, low-emphasis surrounding chrome, one clear primary action and an explicit session boundary. A collapsible rail should regain content space without losing labels/tooltips/focus.

B. Two modes of work, one dataset: gallery for visual exploration, dense aligned table for operational work. Selecting by canonical ID preserves search/filter/scroll context. Inspector is contextual, resizable or collapsible where feasible; avoid a large empty panel. Identity, availability, rate and reference disclosure remain visible; not all vehicles have real-model reference photos.

C. Actionable overview: prioritize overdue and due-today work, current availability, active contracts and booked contract value. Every metric has a truthful definition, empty/error state and relevant drill-through. No historical trend unless data exists. Avoid decorative graphs, percentages without denominators and enormous hero panels that bury the task.

D. Contract workbench: a consistent column grid, right-aligned currency, readable status/timing, visible filters and selection, one contextually primary action. Booking uses a clear review, revalidated quote and committed receipt. Show failed write or stale quote honestly; preserve explicit destructive confirmation and safe keyboard focus. SQLite Lab remains isolated until approved E2 integration.

E. Purposeful fluidity: short reversible transitions, anchored movement and no content/focus jump; immediate business-state feedback. Preserve current 70/100/90/165/220 ms baseline for comparison, not a final specification. No animation delays a commit or suggests a successful transaction before one exists.

F. Own identity: three genuinely differentiated concept families remain Obsidian (dark technical), Precision (light editorial), Atelier (two-tone operational). No preference ranking or decision at this gate. Compare equivalent scenarios and both viewport sizes; a theme-only recolor does not count as a distinct concept. Avoid glassmorphism everywhere, gratuitous gradients, neon decoration, car showroom imagery in every section and generic template layouts.

## Draft evaluation input for D0-02 (not approved)

| Dimension | Proposed rubric weight | Evidence to review |
|---|---:|---|
| Identity and visual craft | 25 | Cohesive original identity, deliberate typography/grid/iconography, consistent imagery or designed fallback |
| Information hierarchy and workflow clarity | 25 | Find available unit, locate overdue contract, review quote, see committed result; no misleading state or metrics |
| Interaction and motion | 20 | Keyboard and pointer routes, stable selection, focus return, responsive resize, interruption/reversal; actual motion prototype later |
| Accessibility and adaptability | 15 | Text and non-text contrast checks, keyboard/focus, scaling, long values, empty/error/disabled states |
| Qt feasibility and performance | 15 | Map to existing Qt 6.8 controls, models and native profiling plan; no expensive unproven effect |

Scores proposed 0–5 per dimension with explicit rationale; weighted score = sum(weight × score/5). Suggested concept comparison threshold 80/100 with every category ≥3/5; owner may revise. A numerical score cannot substitute for owner approval or native verification. Hard gates: no invented business data/features, no unauthorized assets or data, no broken existing workflow, no reliance on color alone, no inaccessible destructive path, no paid dependency. A concept that violates a hard gate is not selectable until corrected.

Representative comparison: 131-vehicle default catalogue; same seeded R001/R002 contracts and fixed reference date for visual comparability; 1500x860 and 1280x720; minimum 1024x660 evaluated separately; 100/125/150% scaling with actual available logical area documented. Show overview, gallery and table, selected/unselected vehicle, active/returned contract, quote review, stale quote/failure, empty/loading/disabled, isolated Lab. Larger fixtures synthetic and separately approved. Match actual IDs, rates and state to authoritative baseline; no fake payment activity. D1 should at least deliver three coherent concepts across core screens, compact and key states, owner selection; D2 interactive motion prototype and system.

Proposed measurable native targets for D0-02: ordinary local feedback within 100 ms at p95, frame target 16.7 ms at 60 Hz with frame-time distribution and dropped frames recorded (do not equate animation duration with achieved FPS); compare cold/warm startup, scrolling and filtering, selection, sidebar, booking success/failure under fixed dataset and repeatable input. Record CPU/GPU/RAM, OS/scaling, Qt/build mode, rendering backend, run count and p50/p95. Use QML Profiler and suitable native frame/presentation instrumentation at E0/E4; do not use offscreen CI timings as real Windows performance acceptance. Target hardware 8 GB integrated graphics, exact machine and test thresholds owner-reviewed. WCAG-inspired normal text 4.5:1, large text 3:1, relevant nontext 3:1, visible keyboard focus; Windows native screen-reader and scaling tests separate. No new performance values measured.

## Sources (public first-party HTML/documentation, accessed 2026-12-11)

- S1 Linear, [A calmer interface for a product in motion](https://linear.app/now/behind-the-latest-design-refresh), March 12 2026. Source for navigation hierarchy, compact tabs, separators, predictable headers.
- S2 Linear, [How we redesigned the Linear UI](https://linear.app/now/how-we-redesigned-the-linear-ui), March 28 2024. Source for hierarchy/density/alignment.
- S3 Raycast, [Action Panel](https://manual.raycast.com/action-panel), updated April 29 2026. Context actions and shortcuts.
- S4 Raycast, [Search Bar](https://manual.raycast.com/search-bar). Command discovery.
- S5 Porsche Newsroom, [Porsche Car Configurator raises the bar](https://newsroom.porsche.com/en/company/porsche-car-configurator-for-tablet-smartphone-desktop-10151.html), 2015. Historical example of responsive vehicle visualization, not a current UI audit.
- S6 Porsche Newsroom, [Three-dimensional vehicle configuration](https://newsroom.porsche.com/en_AU/2019/digital/porsche-augmented-reality-visualizer-app-car-configuration-17619.html), 2019. Historical detailed vehicle visualization example; no 3D/AR implementation proposed.
- S7 Stripe, [Perform searches in the Dashboard](https://docs.stripe.com/dashboard/search). ID-based and refined searches.
- S8 Fleetio, [Vehicle Overview](https://fleetio.helpjuice.com/en_US/vehicles/vehicle-overview). Fleet index and details organization.
- S9 Fleetio, [Dashboard Overview](https://help.fleetio.com/en_US/dashboard-overview), updated October 30 2026. Operational KPIs and actionable links.
- S10 Microsoft, [Motion in Windows](https://learn.microsoft.com/en-us/windows/apps/design/motion/). Connected and responsive motion.
- S11 Microsoft, [Responsive design techniques](https://learn.microsoft.com/en-us/windows/apps/design/layout/responsive-design). Adaptive layouts.
- S12 Qt, [QML performance considerations, Qt 6.8](https://doc.qt.io/qt-6.8/qtquick-performance.html). Native implementation guidance matched to baseline Qt.
- S13 W3C, [WCAG 2.2](https://www.w3.org/TR/wcag/). Accessibility criteria as reference, not native-app compliance certification.

No competitor assets imported, no paid services, no interactive competitor account access, no app code changes. D0-01 acceptance: sourced cross-product comparison, baseline-specific transferable and rejected patterns, Qt-native feasibility and draft evaluation criteria published. D0-02 remains an explicit owner approval gate; research is not visual direction approval.
