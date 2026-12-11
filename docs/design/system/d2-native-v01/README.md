# Native Cobalt component laboratory v0.1 | current

Selected Cobalt Quiet Luxury v1.8 direction, owner-approved D1. Existing main Qt and Widgets targets unchanged. Isolated C++17 / Qt 6.8 QML module: [source](../../../../spikes/cobalt_d2). No operational writes, network services, real records or primary SQLite integration.

## Implemented

Shared Theme and eleven components: RimButton, RimField, RimSelect, RimStatus, RimMetric, RimPanel, RimNotice, RimVehicleCard, RimSidebar, RimInspector and RimDialog. Full 131-record/70-family read-only catalogue, 12-item paging, gallery and register specimens, compact inspector, existing Lucide icons, verified reference metadata, sidebar reduced-motion and reversal, booking validation and quote review. Existing MotionPolicy reused. Overview/Rentals/Lab remain component-lab specimens, not integrated operational replacements.

## Build and verification

Qt 6.8.3: `cmake -S spikes/cobalt_d2 -B build-d2 -DCMAKE_BUILD_TYPE=Release`; `cmake --build build-d2 --config Release`; `ctest --test-dir build-d2 -C Release --output-on-failure -V`. Linux use xvfb-run. Scoped automatic [workflow](../../../../.github/workflows/d2-native.yml).

Source 26a5bf59c52032c515fe005484a9c096120b9574: native run [48856842348](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/actions/runs/48856842348) passed all six tests per OS. Baseline run 48856842467 passed 150/150 per OS. [Actual logs, artifact digests and dimensions](verification-64.json). 48 captures per OS; Linux exact target sizes, Windows clamped 1500x860 to 1028x749 and 1280x720 to 1028x720. Normal-motion sheets reviewed; no final native visual certification. First rendered startup/collapse evidence [checkpoint 63](native-render-63.json); previous failures [61](correction-61.json), [62](correction-62.json), browser [60](browser-verification-60.json).

## Current source increment (checkpoint 67)

Checkpoint 67: recovered checkpoint 65 baseline regression run 48866553508; Windows job 150271326736 and Linux job 150271327543 each passed 150/150 (232.90s/207.78s). Checkpoint 66 overview/rental build verification at cutoff: native (ubuntu-24.04) completed success, build success; native (windows-2022) completed success, build success. Added native booking expected return date from pinned 13 Nov 2026, fixed fictional contact fields, explicit confirmation review, stale-quote state that blocks confirmation/receipt, cancel and fresh review. Added six read-only SQLite Lab lifecycle presentation specimens from original Lab contract plus unavailable snapshot with hidden metrics; no SQL, actual transactions or simulated successful writes. Native tests extended, static source preflight passed, new native CI pending. Existing application and original fixtures untouched, R0, accepted progress unchanged.

[Current contract](component-contract-67.md) · [Fleet native evidence](verification-66.json) · [Overview and rental contract](component-contract-66.md).

## Remaining D2 closure

- D2-01: consolidate and review token, type, icon, spacing and theme-ready system; source contrast evidence in correction-62.json; focused rendered checks pending.
- D2-02: complete states and component mapping, including search/filter, proper register, receipt/dialog/feedback, accessibility semantics and compact behavior. Improve imagery composition and visual hierarchy.
- D2-03: reconcile interactive prototype coverage against brief; normal/reduced motion and selected booking sequence verified, other states still require review.
- D2-04: native feasibility demonstrated, full acceptance and explicit owner approval pending. Obtain real Windows target viewport proof and document remaining native/hardware limitations; E0/E4 physical performance and final accessibility tests remain separate.

No native scope, design approval or weighted point inferred from tests. Historical original guide at [checkpoint 63](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/blob/26a5bf59c52032c515fe005484a9c096120b9574/docs/design/system/d2-native-v01/README.md). Current progress 25/100, D2 0/10. [Live state](../../../../CONTINUATION_STATE.json).

## Checkpoint 68

Checkpoint 68: added read-only existing-contract receipt from pinned rental register, distinct from unissued booking preview; reusable semantic notice tones, stale warning and labelled loading/success specimens. Added native receipt ID, disclosure, capture and focus-return checks. Source token contrast passed 10/10 named pairs; rendered review and native CI pending. No production writes or acceptance changes. [Receipt and feedback contract](component-contract-68.md).

## Checkpoint 69

Checkpoint 69: visually reviewed 16 compact captures across Linux and Windows from checkpoint 67. Corrected Lab header context and hid global New rental, condensed lifecycle navigation, unified ZAR formatting, reset workspace scroll on navigation and replaced generic dialog header/close styling with Cobalt controls. Added isolation and keyboard-close tests. New native CI pending; no production or acceptance changes. [Verification](verification-67.json) · [Correction contract](component-contract-69.md).

## Checkpoint 70

Checkpoint 70: recovered checkpoint 68 native 6/6 per OS and 276 screenshots; both ZIP digests matched. Reviewed seven compact frames per OS; confirmed existing-contract receipt and stale-quote warning. Sampled actual rendered foreground/background pixels for warning, returned and overdue treatments (6/6 pairs >=4.5:1). Added workspace focus reveal for keyboard navigation and a native geometry/capture regression for the lower gallery card. New source CI pending; no production or acceptance changes. [Verification](verification-68.json) · [Correction contract](component-contract-70.md).
