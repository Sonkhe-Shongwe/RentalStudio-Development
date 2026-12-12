# Documentation health and migration handoff | checkpoint 127

Audited source `761b1fa006f36159aa1e0f9e9d6e8ff67bb32a85`, checkpoint 126. Owner requested documentation health, then explicitly authorised the consolidated update. This is documentation/evidence maintenance, not a product, scope, weighting, brand or release decision.

## Verified baseline

- Complete tracked tree: 90 Markdown files; checked all 494 relative Markdown link targets against the pinned tree (none missing). External URLs and anchors not verified.
- Schema 3, 4,154 characters / 89 lines; 26 distinct live pointers and 285 unique historical references present; historical manifest equals archived reference set. Both archived continuation states matched the pinned source text. All 44 check IDs unique, positive weights, 84/100 accepted, generated Markdown matches canonical JSON exactly. E4-01 valid pending next task. Four static routing pages contain no prohibited manual progress summaries.
- DEC-027 and DEC-028 present. No changes to decisions, original requirements or earned weights.

## Maintenance delivered

- [Architecture](../ARCHITECTURE.md) and [entry README](../../README.md) distinguish reset, persistent legacy, explicit primary SQLite v3, lab and recovery commands; current expanded operations are described with links to their contracts.
- [Testing guide](../TESTING.md) includes focused primary test command and expanded verified coverage. [Runtime guide](E0_RUNTIME_PROBE.md) identifies the additive swap diagnostic and distinguishes hosted evidence from actual presentation.
- [E2 contract](E2_PRIMARY_PERSISTENCE_PROPOSAL.md) and [E3 proposal](E3_EXPANDED_OPERATIONS_PROPOSAL.md) clarify historical approval context without changing scope or suggested approval language.
- [Checkpoint 125 evidence](E4_VERIFICATION_125.json) and [checkpoint 126 evidence](E4_VERIFICATION_126.json) record both successful 154-test OS runs. Both runtime archives matched their published SHA-256; independently recomputed 480 raw operation samples, all operation quantiles matched summaries. Booking p95 state-observation 307.47 to 52.36 ms, inspector 84.54 to 117.45 ms; different CPUs prevent controlled A/B attribution. No physical performance acceptance.
- [Live state](../../CONTINUATION_STATE.json) routes to the current evidence, task and this audit. Prior audit remains unchanged in Git. [Master launcher](MASTER_CONTINUATION_PROMPT.md) remains reusable as written.

## Recovery boundary

Validate updated files and new links against the staged tree before publication. Full local Python/Git validator cannot execute here because the repository cannot be cloned (DNS/network unavailable); connector-based equivalent checks cover tracked paths, pinned archive identity, generated progress, arithmetic, task/authority, evidence and static routing. Independent fresh-chat recovery, external URL/anchor validation, physical Windows measurements and final visual/release approval remain unverified. No application source or CI configuration changes. No additional-cost or manual-dispatch action.
