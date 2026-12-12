# RENTinMOTION | Current continuation

**Development:** Sonkhe-Shongwe/RentalStudio-Development, main. **Showcase:** Sonkhe-Shongwe/VehicleRentalSystem, unchanged. Working brand is provisional. Fictional portfolio application; R0 additional cost.

## Live handoff

- Read [state](CONTINUATION_STATE.json), [authority](AGENTS.md) and [RAPID](docs/engineering/RAPID_DIRECTIVE.md) at verified live HEAD. Use active_context for the current task; historical records are not instructions.
- Accepted development **46/100**; D1 **10/10** complete, D2 **10/10** complete; E0 **7/10** formally accepted (E0-03 deferred to E4, unearned); E1 **4/18** active. Cobalt Quiet Luxury v1.8 explicitly selected; final brand and final product remain separate.
- [Native D2 laboratory](spikes/cobalt_d2/) and [current system guide](docs/design/system/d2-native-v01/README.md): 12/12 native tests and 300/300 baseline test executions passed across Windows/Linux; 131 fictional records and 70 model reference hashes verified. Windows larger requested windows are clamped by hosted display; full visual/native acceptance pending.
- Checkpoint 82: checkpoint 81 exact 150/150 native tests per OS, Windows diagnostic/walkthrough/relocation pass; both archive hashes and 52 actual PNG dimensions verified. Actual screenshot exposed production photo coverage mismatch (e.g. C094 Audi RS6 Avant generic art). Root cause: old production map only batches 01–05, and existing test expected missing images. Reconciled canonical coverage TSV, D2 credits and 131 live seed rows: 70 unique families/assets, zero identity/path discrepancies. Production resources now use approved 70 photos and existing credit/hash metadata, live make/model mapping, historical five-record fixture and custom sidecars unchanged. Existing portfolio smoke now requires 131/131 decoded pixel/identity/credit matches and 70/70 raw hashes; real main Overview multiple-overdue/unavailable binding/restore test added with copy-only provider. Source only pending CI. E1-02/03 remain pending, no new points. [E1 implementation](docs/engineering/E1_COBALT_IMPLEMENTATION.md).
- Next: verify checkpoint 82 actual production image coverage and Overview states, close E1-02/03, continue Rentals/booking. Physical E0-03 retained for E4.

## Essential navigation

| Purpose | Source |
|---|---|
| Current state / next action | [CONTINUATION_STATE.json](CONTINUATION_STATE.json) |
| Approved requirements | [Design brief](docs/design/MASTER_DESIGN_BRIEF.md), [imagery addendum](docs/design/VEHICLE_IMAGE_REQUIREMENT_2026-12-11.md), [product specification](docs/product/MASTER_SPECIFICATION.md) |
| Progress and next phases | [Weighted register](docs/engineering/DEVELOPMENT_PROGRESS.json), [readable progress](docs/engineering/DEVELOPMENT_PROGRESS.md), [roadmap](docs/engineering/MASTER_ROADMAP.md) |
| Acceptance and decisions | [QA](docs/qa/ACCEPTANCE_REGISTER.md), [decisions](docs/engineering/DECISION_REGISTER.md) |
| Current D2 proof | [Native run evidence](docs/design/system/d2-native-v01/verification-70.json), [D1 selected reference](docs/design/concepts/d1-cobalt-photo-v18/DESIGN_REVIEW.md), [browser D2](docs/design/system/d2-cobalt-v02/README.md) |
| Continuity and archive | [Launcher](docs/engineering/MASTER_CONTINUATION_PROMPT.md), [audit](docs/engineering/DOCUMENT_AUDIT_64.md), [history](docs/engineering/CHECKPOINT_HISTORY.md) |

Do not reopen the full archive each turn. Preserve original assets, unpublished work, separate approval gates and the existing operational targets. The D2 lab is not the production app.
