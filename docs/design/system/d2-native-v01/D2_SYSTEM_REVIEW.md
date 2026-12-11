# Cobalt Quiet Luxury | D2 system review v0.3

Status: engineering review candidate, based on verified native source 07902366d2f8d62b8e55ab197a064637d717a514. Selected D1 direction v1.8 remains unchanged. This contract specifies reusable components and interactions for later production integration, not a claim that every operational control already exists in the lab. Approval of this system is separate from final brand and release.

## Foundation proposed for owner approval

| Role | Specification |
|---|---|
| Surface and type | Canvas #F5F7FA; surface #FFFFFF; ink #111318; muted #535861; shell #101114; shell text #EDF2FA; muted dark #C3CAD5 |
| Interaction | Accent #174DAB; hover #103B86; press #0D3273; selected #EDF3FF; shell selected #25334A; dark focus #90B9FF |
| Status | Success #176348 on #E4F2EB; warning #79520B on #FFF2D5; danger #992B39 on #FFF3F4; explicit text, not colour alone |
| Boundaries | Border #DCE0E5; field edge #788492; disabled #E0E3E9 / #535861; focus 3 logical px, distinguish selection |
| Type | Segoe UI on Windows, system fallback elsewhere; disclosure 10, support 12, body 14, heading 24, title 32 logical px; supporting emphasis 15–22 and metric 27 as seen in native specimens |
| Grid | 4/8 base; 4, 8, 12, 16, 20, 24, 32; 6px controls, 10px panels, 44px ordinary controls; flat panels and restrained boundaries; no decorative blur |
| Numbers | en_ZA ZAR formatting, right aligned amounts; date ISO in review, pinned comparison date 2026-11-13; booked value not revenue |
| Icons and assets | Existing Lucide assets and licence; theme-aware icon variant and accessible text; 70 model-family references/131 records, model reference disclosure, flat #262D38 matte, contain and bounded asynchronous decode; no new font dependency |
| Theme readiness | Separate foreground, background, semantic, focus and asset roles. Dark identity shell is implemented; an alternate full dark theme is not authorized or implemented. |

## Reusable component and state contract

| Component / source | Variants and accessibility contract | Verified specimen vs production boundary |
|---|---|---|
| RimSidebar / Main | Expanded/collapsed, active, hover, keyboard focus; icon and accessible name, native chrome; isolate Lab; focus reveal and scroll reset | Native navigation and reversal passed; production shortcuts and full keyboard path checks remain |
| RimButton | Primary, secondary, danger; enabled/disabled, hover/pressed, selected/focus distinct; accessible name; no activation during disabled or stale state | Component specimens and native action checks; destructive operations stay in approved domain controller |
| RimField / RimSelect | Search/form/default/invalid/disabled; visible label, error description, focus ring; filter names; no placeholder-only label | Search/filter/sort and duration tests; production form validation and complete traversal retained |
| RimVehicleCard / RimRegisterHeader / RimRegisterRow | Gallery/table, aligned ID/rate/status, selected/focus/empty; one canonical selection; model reference disclosure; image loading/unavailable must be labelled rather than show false model; visible keyboard focus | Gallery/table, search, pagination, no-result and lower-card focus geometry pass; add/remove/photo writes and image failure/loading behaviours must use baseline controllers at integration |
| RimInspector | Selected/unselected; unavailable hides stale details; available-only booking; source info modal; scroll to focus; preserve context when production list scrolls | Native read-only selection and reference dialog; inspector currently shares workspace scroll, so can move offscreen; sticky production refinement remains |
| RimMetric / RimOverview | Normal, loading, unavailable; hide values until verified; text statuses, no invented trends; amounts and overdue facts trace to fixture | 131 fleet, 130 available, 1 active, R1,400 booked, R001 overdue verified; actual read loading/failure wired at integration |
| RimRentalRegister | ID search, active/history/overdue/returned/archived filters; explicit selection and eligibility; return/archive/delete only via domain controller | Pinned R001/R002 register, empty/selection clearing, return/archive rehearsals, disabled delete; no operational writes |
| Main booking / RimDialog | Valid/invalid, review, stale, cancel, failure, no false receipt; separate actual committed receipt after controller success only; modal initial focus, Escape, Close, focus return; keyboard reveal | Valid/invalid/quote/stale/cancel/failure/not issued/existing contract passed; existing receipt is not newly committed booking; production actual commit remains separate |
| RimNotice / RimStatus / RimPanel | Informational, neutral/loading, warning, error, success, disabled; status text required; only verified success announced; readable focus and error content | Native state specimens, rendered sample 6/6 and source pairs 10/10; full rendered contrast/assistive review remains |
| RimLabSpecimens | READY/QUOTED/ACTIVE/RETURNED/ARCHIVED/RETIRED plus unavailable; separate fictional dataset; hide unavailable values; no global rental action; disabled write specimens | All six state facts and unavailable restoration tested; actual isolated SQLite controller unchanged |

## Motion and interaction contract

80ms press, 120ms hover, 90ms selection, 160ms tab/step, 200ms workspace and 240ms panels; reduced motion sets decorative duration to zero. Domain and focus changes are immediate, never animation-gated. Native sidebar reversal and button color transitions are implemented; other duration tokens are the production interaction specification, not a claim of measured or fully implemented workspace transitions. Browser prototype supplies additional interaction evidence. Focused offscreen controls are revealed within the scroll extent; a real keyboard activation closes dialogs and returns focus. Production must maintain primary keyboard paths, modal containment and accessible names, with Windows assistive-technology verification. No claim of 60 FPS or latency target.

## Evidence and gate reconciliation

[Latest native verification](verification-70.json): six tests per OS at Qt 6.8.3, normal/reduced motion across three requested sizes, 288 recovered PNGs, both ZIP hashes matched, 26 reviewed frames. Latest baseline CI 150/150 per OS and screenshot checks passed; relocated Windows passed. Prior [rendered feedback samples](verification-68.json) and [source contrast](component-contract-68.md) remain scoped evidence. Browser interaction sources: [v0.1](../d2-cobalt-v01/README.md), [v0.2](../d2-cobalt-v02/README.md). The approved design brief remains authoritative.

| Gate | Decision |
|---|---|
| D2-01 (3) | Complete candidate token/type/icon specification; awaiting explicit approval, no earned credit |
| D2-02 (3) | Engineering acceptance of reusable component/state specification with representative native and browser accessibility evidence. Does not certify production implementation or full accessibility |
| D2-03 (2) | Engineering acceptance of interactive prototype: native navigation, panels, quote review, stale/cancel, focus, reduced motion and reversal passed |
| D2-04 (2) | Pending explicit owner approval and resolution of larger Windows viewport evidence. Native feasibility verified, final acceptance not inferred |

Overall accepted 30/100, D2 5/10. D2-04 may not be silently bypassed. Hosted Windows clips larger requests to 1028x749 / 1028x720; exact 1024x660 confirmed and Linux exact all three. For gate closure, either obtain native Windows target-size evidence from a suitable display, or owner explicitly approves transferring the outstanding larger viewport validation to E0/E4 while retaining all original quality requirements. No transfer is authorized yet. Full 100/125/150% scaling, actual screen-reader, measured representative machine latency/frame timing, complete production interaction and final visual rubric remain required under original brief; no reduction of targets. Approval of tokens (D2-01) and system (D2-04) is not release approval. Do not begin production redesign before authorized gate closure.

## Review request

Review the native CI captures and this candidate specification. Owner may approve the tokens independently, request design changes, or explicitly decide how to resolve Windows wide viewport proof. If deciding to transfer that proof to the later integrated phase, record the exact scope and remaining required evidence. No owner decision has been inferred from continuation.
