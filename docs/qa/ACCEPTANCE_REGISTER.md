# Acceptance register | E1 active

The [weighted register](../engineering/DEVELOPMENT_PROGRESS.json) defines unchanged criteria and earned points. Test success, implementation, design approval and release are separate.

| Gate | Current status and evidence |
|---|---|
| BOOT/M0 | Accepted. Migration parity at merge: 208/208 original and 11/11 bootstrap files; upstream ancestry preserved. |
| R0 | Accepted mapping, baseline and visual audit; [reconciliation](../engineering/RECONCILIATION_ACCEPTANCE.md). |
| D0 | Accepted master design brief v0.1; [brief](../design/MASTER_DESIGN_BRIEF.md). |
| D1 | Accepted 10/10: concept review 80/100 and owner explicitly selected Cobalt v1.8; [review](../design/concepts/d1-cobalt-photo-v18/DESIGN_REVIEW.md), [decisions](../engineering/DECISION_REGISTER.md). |
| QA-DEST | Latest verified source dde1530, run 48890548490: exact 150/150 tests per OS, verified screenshot archives, Windows diagnostic/walkthrough/relocation. [Evidence](../engineering/E1_VERIFICATION_80.json). |
| D2 native | Run 48870992787: 6/6 per OS; 131/70 verified catalogue, 288 PNGs and ZIP digests checked. [Evidence](../design/system/d2-native-v01/verification-70.json). |
| D2-01/02/03 | Accepted; D2-01 explicit owner approval, D2-02/03 engineering acceptance. [Approval](../design/system/d2-native-v01/D2_APPROVAL.md). |
| D2-04 | Accepted by owner with larger Windows viewport proof transferred to E0/E4, not waived. |
| VIS-TARGET | Direction selected; production fidelity/final 90/100 target pending. |
| MOTION | Native reversal and reduced-motion cases pass. Physical frame timing/latency not measured. |
| ACCESS | Source contrast and targeted keyboard states verified; full scaling, assistive technology, essential-path and rendered accessibility pending. |
| DATA | Primary SQLite migration/integration not accepted; Lab remains isolated. |
| REL | Not accepted; final brand and release approvals separate. |

Evidence must contain source revision, environment, command, outcome and limitations. 150 tests per OS are one suite, not 300 distinct tests. Failures are recorded with exact errors when available. Historical upstream logs are not new destination acceptance.

## Scope and recovery

All previous migration, R0, D0, D1 and failed/passed D2 notes preserved in [pinned pre-audit register](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/blob/26a5bf59c52032c515fe005484a9c096120b9574/docs/qa/ACCEPTANCE_REGISTER.md) and [checkpoint history](../engineering/CHECKPOINT_HISTORY.md). No criteria removed, no source or acceptance change in checkpoint 64. Windows larger screenshot requests clamped; full native quality acceptance not inferred. [Live state](../../CONTINUATION_STATE.json).

E0-01/02/04 accepted (7/10). DEC-027 sequences E0-03 physical verification to E4 without credit/waiver. E1-01 accepted (4/18) on checkpoint 80 native shell/adaptive evidence; E1-02/03 pending checkpoint 81 native/visual verification.
