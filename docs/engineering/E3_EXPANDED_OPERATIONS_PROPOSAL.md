# E3 | Expanded operations proposal v0.1 (original owner decision request)

Historical proposal status: PROPOSED only at submission. The owner subsequently adopted this bounded proposal under DEC-028 in the [decision register](DECISION_REGISTER.md); current acceptance is owned by the [progress register](DEVELOPMENT_PROGRESS.json). Original requirements and suggested approval wording below are retained. No feature or data-policy expansion authorized by E2 acceptance. [Product charter](../product/MASTER_SPECIFICATION.md) owns proposed scope; [roadmap](MASTER_ROADMAP.md) requires separate approval. Retain Cobalt, C++17, Qt Quick/QML, CMake, local SQLite, R0 and existing reset/demo regression paths. This is a noncommercial fictional portfolio application, not an enterprise system.

## Recommended delivery

| Existing weighted check | Proposed bounded functionality | Required evidence |
|---|---|---|
| E3-01 (3 points) | Edit make/model/specification/rate of existing vehicles, mark retired or return to service, preserve stable IDs, history and immutable booked rates; keep safe unreferenced removal. | Real QML edit and lifecycle journey, active-rental and future-booking guards, exact money, rollback, restart, photo identity correctness and full regression. |
| E3-02 (3 points) | Generated fictional customer profiles and date-based reservations; select a synthetic profile, create/cancel reservation and convert eligible reservation to rental. | No real contact entry or import; transactional overlap prevention, date boundaries, duplicate conversion refusal, fictional privacy and restart tests. |
| E3-03 (3 points) | Extend eligible active rentals, record simple fictional vehicle condition at checkout/return, and schedule maintenance that blocks conflicting availability. | Exact original and additional charge snapshots, consistent lifecycle, overlap/maintenance guards, refused invalid transitions, UI and restart parity. |
| E3-04 (3 points) | Local operations summaries, date/status filters, fictional CSV exports, and practical workspace settings. | Aggregates reconcile to exact cents and source records; deterministic filtered export, no real personal data, saved settings and unchanged original data. |

## Contract boundaries

- E3-01 first: preserve E2's existing removal, booking, archive and reset semantics. Editing a rate never changes already confirmed contract amounts. Retirement is distinct from deletion and must not interrupt an active contract. Existing 131 model-matched reference images remain associated with verified identity; changed models must not inherit misleading images.
- Reservations use explicit date intervals with documented boundary semantics before implementation. Separate reservation and rental state; no automatic conversion or double-booking. Plan transactional schema evolution and independent backup/reopen verification before changing v1 data.
- Fictional profiles use generated identifiers and sample names only; no personal contact details, identity documents, payments, external integrations, arbitrary data import or migration of real people. Keep E2 contact prohibition until explicit bounded E3 approval; approval of fictional profiles does not allow real customer data.
- Extensions, inspections and maintenance are limited to useful local portfolio workflows. Preserve existing booked monetary history. Do not claim payment tracking, billing, insurance, telematics or commercial compliance.
- Export only fictional operational records to an explicitly chosen local file, with clear nonpayment semantics. No cloud, AI, authentication/RBAC, or paid services. Windows distribution/release is a separate gate.
- Do not change weights or waive E0-03/E4 performance, accessibility, final visual/brand/product acceptance or showcase release. Each check earns its existing points only on full evidence.

## Owner decision

Recommended: approve the bounded E3-01 through E3-04 fictional scope and start E3-01. Owner may instead approve only a subset or request revisions; no unapproved package may be implemented and no automatic reweighting follows. Detailed schema/UX rules will be resolved within the approved scope before implementation.

Suggested approval text:

> I approve the bounded fictional E3 expanded operations proposal v0.1 and authorize implementation of E3-01 through E3-04 in sequence, starting with fleet editing and retirement. Preserve existing E2 behavior, R0, fictional-data restrictions, weights and separate final acceptance/release gates.
