# Native Cobalt component laboratory v0.1 | current

Selected Cobalt Quiet Luxury v1.8 direction, owner-approved D1. Existing main Qt and Widgets targets unchanged. Isolated C++17 / Qt 6.8 QML module: [source](../../../../spikes/cobalt_d2). No operational writes, network services, real records or primary SQLite integration.

## Implemented

Shared Theme and eleven components: RimButton, RimField, RimSelect, RimStatus, RimMetric, RimPanel, RimNotice, RimVehicleCard, RimSidebar, RimInspector and RimDialog. Full 131-record/70-family read-only catalogue, 12-item paging, gallery and register specimens, compact inspector, existing Lucide icons, verified reference metadata, sidebar reduced-motion and reversal, booking validation and quote review. Existing MotionPolicy reused. Overview/Rentals/Lab remain component-lab specimens, not integrated operational replacements.

## Build and verification

Qt 6.8.3: `cmake -S spikes/cobalt_d2 -B build-d2 -DCMAKE_BUILD_TYPE=Release`; `cmake --build build-d2 --config Release`; `ctest --test-dir build-d2 -C Release --output-on-failure -V`. Linux use xvfb-run. Scoped automatic [workflow](../../../../.github/workflows/d2-native.yml).

Source 26a5bf59c52032c515fe005484a9c096120b9574: native run [48856842348](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/actions/runs/48856842348) passed all six tests per OS. Baseline run 48856842467 passed 150/150 per OS. [Actual logs, artifact digests and dimensions](verification-64.json). 48 captures per OS; Linux exact target sizes, Windows clamped 1500x860 to 1028x749 and 1280x720 to 1028x720. Normal-motion sheets reviewed; no final native visual certification. First rendered startup/collapse evidence [checkpoint 63](native-render-63.json); previous failures [61](correction-61.json), [62](correction-62.json), browser [60](browser-verification-60.json).

## Current source increment (checkpoint 65)

Checkpoint 65: native D2 laboratory expanded with case-insensitive ID/model search, category and availability filters, ascending/descending rate sorting, canonical selection and pagination over filtered rows, explicit no-result inspector and disabled actions, aligned reusable register header/row components, fictional failed-write and not-issued receipt dialogues. Added native checks and captures for motorcycle search, empty state, filtering/sorting, focus restoration and no-write outcomes; actual viewport dimensions logged. Exact prior checkpoint 63 native and baseline passes remain historical baseline; new code not compiled or executed locally, automatic CI pending. No production controller or fixture changes, no points or owner approval.

[Component and state contract](component-contract-65.md). Previous 12/12 native pass is the tested baseline; do not infer that the new source has passed.

## Remaining D2 closure

- D2-01: consolidate and review token, type, icon, spacing and theme-ready system; source contrast evidence in correction-62.json; focused rendered checks pending.
- D2-02: complete states and component mapping, including search/filter, proper register, receipt/dialog/feedback, accessibility semantics and compact behavior. Improve imagery composition and visual hierarchy.
- D2-03: reconcile interactive prototype coverage against brief; normal/reduced motion and selected booking sequence verified, other states still require review.
- D2-04: native feasibility demonstrated, full acceptance and explicit owner approval pending. Obtain real Windows target viewport proof and document remaining native/hardware limitations; E0/E4 physical performance and final accessibility tests remain separate.

No native scope, design approval or weighted point inferred from tests. Historical original guide at [checkpoint 63](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/blob/26a5bf59c52032c515fe005484a9c096120b9574/docs/design/system/d2-native-v01/README.md). Current progress 25/100, D2 0/10. [Live state](../../../../CONTINUATION_STATE.json).
