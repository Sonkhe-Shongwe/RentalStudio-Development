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
| E2 (active) | Unified persistence | Reviewed migration, data integrity, exact money, IDs, recovery, no data loss |
| E3 | Expanded product operations | Approved reservations/customer/fleet/maintenance/reporting slices with tests |
| E4 | Polish and performance | Real hardware profiling, accessibility, visual regression and owner signoff |
| REL | Release | Clean offline Windows acceptance, legal asset checks, reproducible package; explicit showcase authorization |

M0, R0 and D0 are accepted. Cobalt v1.8 direction explicitly accepted; final brand, expanded scope and release remain owner decisions. Keep separate evidence for functional, engineering, aesthetics, fluidity, verification and release; do not invent percentages.

## Active delivery path: E2

63/100 accepted; E1 18/18; E0 7/10; E2 3/12. E0-03 physical evidence retained at E4 (DEC-027). DEC-007 approved bounded primary SQLite only.

| Check | Points | Current action |
|---|---:|---|
| E2-01 | 3 | Accepted owner-approved schema and migration contract |
| E2-02 | 3 | Native seed command tests passed; actual shared controllers and exact money integration pending |
| E2-03 | 3 | Bundled seed reconciliation/reopen passed; interruption and backup/restore pending |
| E2-04 | 3 | Explicit persistent SQLite mode and real UI restart parity pending |

[Approved contract](E2_PRIMARY_PERSISTENCE_PROPOSAL.md) · [Native evidence](E2_VERIFICATION_90.json) · [Current state](../../CONTINUATION_STATE.json). E3 scope, E4 physical/final review and release separate.
