# Documentation architecture | v2

Use [START_HERE](../../START_HERE.md) as the entry. Current facts live in the documents below; link instead of copying historical narratives.

| Responsibility | Authority |
|---|---|
| Engineering constraints and portfolio policy | [AGENTS](../../AGENTS.md) |
| Execution workflow | [RAPID](RAPID_DIRECTIVE.md) |
| Current checkpoint, next task, blockers, CI pointer | [State](../../CONTINUATION_STATE.json) |
| Accepted weights and check criteria | [Progress JSON](DEVELOPMENT_PROGRESS.json), [readable mirror](DEVELOPMENT_PROGRESS.md) |
| Explicit owner grants and consumed scope | [Decisions](DECISION_REGISTER.md) |
| Product scope and current E2 details | [Product charter](../product/MASTER_SPECIFICATION.md), [E2 contract](E2_PRIMARY_PERSISTENCE_PROPOSAL.md) |
| Current verification | [QA register](../qa/ACCEPTANCE_REGISTER.md), [E2 evidence](E2_VERIFICATION_90.json) |
| Delivery sequence | [Roadmap](MASTER_ROADMAP.md) |
| Open obligations | [Issues](KNOWN_ISSUES.md) |
| Historical chronology and asset provenance | [History](CHECKPOINT_HISTORY.md), [exact state 90](archive/CONTINUATION_STATE_90.json), [reference inventory](REFERENCE_MANIFEST.json) |

Historical snapshots, source audits, visual concepts and component contracts retain their exact recorded context; they are not current directives. Full prior versions of edited documents are preserved at [pinned checkpoint 90](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/tree/6b67af6a16c3deb98085d37c66444377c7afdcca).

## Maintenance and validation

From a complete checkout: `python docs/engineering/validate_documentation.py`. Optional `--ref <commit>` checks an immutable Git revision. No external dependencies, network, paid resources or additional CI infrastructure. This command validates tracked document links, state and archive references, progress mirror, current evidence pointers and state size. It cannot validate semantic truth or remote CI freshness without a live connector, visual quality, external URLs or every Markdown syntax/anchor. Reconcile newer CI through live HEAD on resume. When adding approved checks, keep the mirror and baseline inventory in sync.

Keep live state below 12,000 characters and 250 lines where feasible; archive historical details with pinned source rather than removing them. Update the history once and use evidence pointers. If state must grow to preserve a new requirement, explain why rather than discard it. This is documentation maintenance, not an acceptance gate or a product requirement.
