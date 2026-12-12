# R0-05 | Consolidated reconciliation acceptance and design handoff

Date: 2026-12-11. Audit input revision: `41010719e567f9dbd04b5f0f085ae2bbd0acc3d4`. This document is the consolidated acceptance boundary for R0, not a claim of product completion or correctness certification. It supersedes stale prospective status statements in prior audit records; their source evidence remains valid at the recorded revisions.

Historical R0 acceptance and D0 handoff. For the current phase, use [live state](../../CONTINUATION_STATE.json); later decisions and evidence supersede prospective statements below.

## 1. Verified baseline

| Dimension | Verified evidence | Acceptance boundary |
|---|---|---|
| Source migration | 208/208 upstream files identical in path, object type, file mode and blob hash at audit input; both recursive trees non-truncated; upstream showcase main still 5a40c597096024e15041d9354e65f659da012eea | Original source and assets intact; no new app code |
| Native regression | Destination run [48740332013](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/actions/runs/48740332013), source d5ea4073a0ed9483f918617b7055642f7c7a57ff, completed success; 150 distinct tests per Windows/Linux, eight PNG checks per OS, eight relocated Windows functional checks | Historical destination evidence applies to preserved application source; not fresh execution or clean offline installation |
| Capabilities | Two application targets, 61 explicitly registered Quick flags, operational modes and feature matrix | Inventory accepted; not every arbitrary flag combination proven |
| Architecture and data | Twelve open technical findings TD-01–TD-12, source-backed lifecycle and rollback contract, 150-name exact regression inventory | Diagnosis accepted; fixes, runtime reproductions and migration acceptance not credited |
| Visual and interaction | Eight actual screenshots at 1500x860 / 1280x720; existing motion policy, tokens, focus and native interactions reviewed | Audit accepted; no new visual concept, owner signoff or runtime frame measurement |
| Catalogue and provenance | 131 fictional records, 70 model families; 60 records / 28 families mapped to photographs, 71 illustration fallbacks; 29 JPEG credits, 26 manifest records; icon/font metadata | Local records reconciled; external license and asset hash checks, final imagery approval remain pending |

Detailed evidence: [source migration](SOURCE_MIGRATION.md), [capabilities](CAPABILITY_REGISTER.md), [technical debt](TECHNICAL_DEBT_REGISTER.md), [baseline tests](../qa/BASELINE_TEST_INVENTORY.md), [visual audit](../design/VISUAL_BASELINE_AUDIT.md), [asset credits](../ASSET_CREDITS.md).

## 2. Preserve, improve, defer

| Classification | Baseline / planned change | Guardrail |
|---|---|---|
| Preserve | C++17 / Qt Quick / QML / CMake, domain/services and test evidence; both build targets and existing fictional data boundaries | Keep existing behaviors and regression checks; do not replace technologies for cosmetic reasons |
| Preserve | Fleet search/filter/sort, gallery/table selection, vehicle details, registration/photo rules and protected deletion | Canonical identifiers, clear availability, labeled reference art, accessible controls |
| Preserve | Quote, confirm, return, history, archive, explicit destructive confirmation, overdue routing and honest booked-value metrics | Revalidate authoritative data; no success before commit; retain safe focus and recovery |
| Preserve | Temporary main demo, restricted persistent session, isolated SQL Lab | Never conflate SQLite Lab with primary persistence; no real customer records |
| Improve (proposed) | Premium shell, identity, hierarchy, imagery, typography, adaptive inspector, consistent interaction | D0/D1/D2 approval and native E1 implementation; no style chosen yet |
| Improve (proposed) | Modular application/test architecture, stronger validation and exact money, stable IDs, primary SQLite | E0/E2 engineering acceptance with parity, migration/preflight and recovery; no unapproved data-policy change |
| Defer (scope not approved) | Reservations, customer module, maintenance, inspections/extensions, reports/export/settings | E3 requirements and owner approval before implementation; no invented features |
| Defer | Published installable release, showcase replacement | REL clean offline acceptance and explicit owner authorization |

## 3. Open obligation routing

All 20 findings remain open. Priority labels are from the reviewed registers and not newly reproduced incidents. Design research may proceed while these obligations remain tracked; do not release or certify affected functionality without its required checks.

| Finding | Required evidence / gate |
|---|---|
| TD-01 | E0/E2: synthetic record-count and byte-boundary test; successful write must reopen, refusal preserves prior bytes |
| TD-02 | E2: malformed/unreadable/missing distinction; mutation blocked or reviewed quarantine without data loss |
| TD-03 | E2: migration preflight, legacy dates/amounts/orphans, source hashes, reviewed disposition; no fabricated history |
| TD-04 | E2: exact-cent input and persistence/reopen, reject fractional-cent and invalid/overflow values |
| TD-05 | E2: monotonic IDs and preservation through migration/deletion/restart |
| TD-06 | E0: remove or guard lifecycle bypass with call-site and occupancy parity evidence |
| TD-07 | E0/REL: isolate legacy storage and verify distributed Quick kit cannot unintentionally write source data |
| TD-08 | E0: small modular extraction checkpoints with original regression parity |
| TD-09 | E0: optional SQL build, CLI rejection/feedback and fixture selection tests |
| TD-10 | E2: end-to-end cents, bounded projection and aggregate overflow tests |
| TD-11 | E0/E4: profile representative 131-vehicle and approved larger fixtures, latency, frame pacing, decode/reset costs |
| TD-12 | E2: reviewed primary repository, schema upgrades, backup/restore, contention and recovery |
| VD-01 | D0/D1: distinct identity and approved concept |
| VD-02 | D2: unified type, spacing, theme and component state tokens |
| VD-03 | D1/E1: adaptive workspace and inspector layouts, compact/wide and minimum geometry |
| VD-04 | D1/D2/REL: consistent imagery/fallbacks, honest model reference labels, source/hash/rights verification |
| VD-05 | E1: aligned rental columns and action hierarchy; empty/long-list behavior |
| VD-06 | E1/E2: consistent SQL Lab primitives while keeping separate sample data |
| VD-07 | E0/E4: agreed hardware and measured interaction/animation targets |
| VD-08 | D2/E4: all state paths, scaling, keyboard, reduced motion, contrast and visual review |

Authoritative full criteria remain in the individual registers. No item closed by routing alone.

## 4. Acceptance dimensions and approval gates

| Dimension | Current state | Required evidence before final acceptance |
|---|---|---|
| Functional | Imported baseline CI passed; proposed additions not implemented | Existing lifecycle regression plus approved new feature criteria |
| Engineering | Architecture and risks mapped; no fixes credited | Modularization parity, validation, transaction integrity, migration/recovery evidence |
| Aesthetic | Baseline reviewed; no approved new direction | D0 brief approval, D1 direction approval, D2 system approval, native comparisons and E4 final visual signoff |
| Fluidity | Configured motion values only; runtime unmeasured | Measured latency and frame timing on agreed hardware, interruption/reversal and reduced-motion behavior |
| Verification | Baseline tests passed; no code coverage percentage established | Traceable native verification at changed source revisions and additional targeted cases |
| Release | Not accepted | Reproducible package, independent offline Windows acceptance, asset rights/notice review, explicit publication approval |

No exhaustive line-by-line proof, external rights clearance, new performance data, new defect reproduction, completed redesign or primary SQLite integration is asserted. Routine public hosted CI permitted within R0-cost target; manual dispatch and paid resources require approval. No showcase modification. Development weights v0.1 remain provisional, not silently ratified by continuation.

## 5. Historical D0 handoff (R0-accepted-07)

Historical status only: D0 was subsequently accepted. For current progress and next task see [continuation state](../../CONTINUATION_STATE.json).

Next authorized task D0-01 (2 weighted points): research representative premium desktop and automotive design/interaction patterns, then publish a source-grounded comparative study with concrete transferable patterns, anti-patterns and Qt-native feasibility considerations. Research alone does not choose branding, fonts, assets or final layout. Use current public primary sources where appropriate and no paid services.

D0-02 (3 weighted points): owner reviews and explicitly approves proposed design brief, identity goals and measurable visual evaluation criteria. Establish representative fictional content, target viewport/scaling/state matrix, typography and interaction quality standards, performance measurement method and tradeoffs before D1. The three earlier proposed directions remain explorations, not selections. No automatic approval on a generic "next" unless owner clearly approves the relevant decision.

R0-01 through R0-05 accepted for reconciliation scope; BOOT and M0 accepted. Overall 10/100 provisional points; R0 5/5 complete; D0 0/5 pending. Remaining development 90 points. No blocker to D0-01.
