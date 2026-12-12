# Acceptance register | E2 active

The [weighted register](../engineering/DEVELOPMENT_PROGRESS.json) defines unchanged criteria and earned points. Test success, implementation, design approval and release are separate.

| Gate | Current status and evidence |
|---|---|
| BOOT/M0 | Accepted. Migration parity at merge: 208/208 original and 11/11 bootstrap files; upstream ancestry preserved. |
| R0 | Accepted mapping, baseline and visual audit; [reconciliation](../engineering/RECONCILIATION_ACCEPTANCE.md). |
| D0 | Accepted master design brief v0.1; [brief](../design/MASTER_DESIGN_BRIEF.md). |
| D1 | Accepted 10/10: concept review 80/100 and owner explicitly selected Cobalt v1.8; [review](../design/concepts/d1-cobalt-photo-v18/DESIGN_REVIEW.md), [decisions](../engineering/DECISION_REGISTER.md). |
| QA-DEST | Checkpoint 90 exact 153/153 each OS; original 150 preserved, three E2 cases pass; Windows diagnostic, walkthrough and relocation pass. [Evidence](../engineering/E2_VERIFICATION_90.json). |
| D2 native | Run 48870992787: 6/6 per OS; 131/70 verified catalogue, 288 PNGs and ZIP digests checked. [Evidence](../design/system/d2-native-v01/verification-70.json). |
| D2-01/02/03 | Accepted; D2-01 explicit owner approval, D2-02/03 engineering acceptance. [Approval](../design/system/d2-native-v01/D2_APPROVAL.md). |
| D2-04 | Accepted by owner with larger Windows viewport proof transferred to E0/E4, not waived. |
| VIS-TARGET | Direction selected; production fidelity/final 90/100 target pending. |
| MOTION | Native reversal and reduced-motion cases pass. Physical frame timing/latency not measured. |
| ACCESS | Source contrast and targeted keyboard states verified; full scaling, assistive technology, essential-path and rendered accessibility pending. |
| DATA | E2 bounded contract approved; actual bundled seed, refusal and commands passed; primary controllers, interrupted staging, backup/restore and UI integration pending. |
| REL | Not accepted; final brand and release approvals separate. |

Evidence must contain source revision, environment, command, outcome and limitations. 153 tests per OS are one suite, not 306 distinct tests; the 150-name baseline is preserved. Failures are recorded with exact errors when available. Historical upstream logs are not new destination acceptance.

## Scope and recovery

All previous migration, R0, D0, D1 and failed/passed D2 notes preserved in [pinned pre-audit register](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/blob/26a5bf59c52032c515fe005484a9c096120b9574/docs/qa/ACCEPTANCE_REGISTER.md) and [checkpoint history](../engineering/CHECKPOINT_HISTORY.md). No criteria removed, no source or acceptance change in checkpoint 64. Windows larger screenshot requests clamped; full native quality acceptance not inferred. [Live state](../../CONTINUATION_STATE.json).

E0-01/02/04 accepted (7/10); physical E0-03 retained at E4. E1-01 through E1-05 engineering accepted (18/18); E2-01 accepted on explicit owner approval; E2-02/03/04 partially evidenced but unaccepted; see checkpoint 90 evidence and E2 contract. Final visual, physical, assistive and release gates remain.
