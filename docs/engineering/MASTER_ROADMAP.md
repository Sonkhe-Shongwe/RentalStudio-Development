# Roadmap | proposed order

| Gate | Objective | Acceptance |
|---|---|---|
| M0 (accepted) | Import source/history | Upstream pinned commit reachable; original paths/modes/blob SHAs match; no unauthorized changes |
| R0 (accepted) | Full reconciliation | Complete capability, code, risk, test and asset inventory; known/unknown recorded |
| D0 (accepted) | Identity and design research | Owner-reviewed design brief and evaluation criteria |
| D1 (accepted) | Three high-fidelity directions | Coherent core screens and interaction paths; explicit owner selection |
| D2 (accepted) | Design system and motion prototypes | Approved tokens/components, keyboard/reduced motion and native feasibility |
| E0 (7/10; physical check deferred to E4) | Engineering foundation | Gradual modularization, regression parity, measured performance baseline |
| E1 (engineering accepted) | Redesigned core workspaces | Overview, fleet, rentals and booking approved against reference; regression suite |
| E2 (owner contract gate) | Unified persistence | Reviewed migration, data integrity, exact money, IDs, recovery, no data loss |
| E3 | Expanded product operations | Approved reservations/customer/fleet/maintenance/reporting slices with tests |
| E4 | Polish and performance | Real hardware profiling, accessibility, visual regression and owner signoff |
| REL | Release | Clean offline Windows acceptance, legal asset checks, reproducible package; explicit showcase authorization |

M0, R0 and D0 are accepted. Cobalt v1.8 direction explicitly accepted; final brand, expanded scope and release remain owner decisions. Keep separate evidence for functional, engineering, aesthetics, fluidity, verification and release; do not invent percentages.

## Active delivery path: E2

D2 10/10 accepted; overall 60/100; E0 7/10; E1 18/18 engineering accepted; E2 0/12. DEC-027 explicitly sequences remaining E0-03 physical verification at E4 without waiver or reweighting. [E1 implementation](E1_COBALT_IMPLEMENTATION.md).

| Check | Points | Current action |
|---|---:|---|
| E0-01 | 3 | Modularize application and test orchestration; prove regression parity |
| E0-02 | 2 | Establish reusable native UI architecture and domain boundaries |
| E0-03 | 3 | Deferred verification at E4; unearned; original requirements retained |
| E0-04 | 2 | Verify regression parity and maintainability |

E1-01 through E1-05 accepted on native/visual evidence; E2-01 requires explicit owner approval of [primary persistence contract](E2_PRIMARY_PERSISTENCE_PROPOSAL.md). E3–REL remain pending. [Progress](DEVELOPMENT_PROGRESS.md) · [current state](../../CONTINUATION_STATE.json).
