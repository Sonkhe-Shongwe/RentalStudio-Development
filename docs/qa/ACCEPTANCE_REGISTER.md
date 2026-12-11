# Acceptance register | initial checkpoint

| ID | Gate | Evidence / current status |
|---|---|---|
| BOOT-01 | Destination continuity bootstrap | Documentation committed; verify HEAD and required files |
| M0-01 | Pinned upstream main ancestry | BLOCKED pending local Git import |
| M0-02 | Original paths/modes/blob SHA parity | NOT RUN |
| QA-BASE | Historical upstream CI | Verified run 43417462156: Windows MSVC and Linux GCC 150/150 CTests each, 8 screenshots each, 8 relocated Windows checks |
| QA-DEST | Destination native build and regression | NOT RUN |
| VIS-BASE | Baseline wide screenshots | Four upstream Windows screenshots reviewed; compact screen visual audit pending |
| VIS-TARGET | Approved design fidelity | NOT STARTED; no approved reference |
| MOTION | Native response and frame timing | NOT MEASURED |
| ACCESS | Final keyboard, scaling, contrast, reduced-motion | NOT RUN for new design |
| DATA | Primary SQLite, migration, rollback, integrity | NOT IMPLEMENTED as main persistence |
| REL | Clean offline Windows distribution | NOT ACCEPTED; no release |

Evidence must contain source revision, environment, command, outcome and limitations. 150 tests per OS are one suite, not 300 distinct tests. Historical logs are not destination acceptance. For every failed test, record reproducible steps and exact error. No source changes in bootstrap.
