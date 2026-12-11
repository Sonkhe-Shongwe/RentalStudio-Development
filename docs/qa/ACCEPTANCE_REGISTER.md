# Acceptance register | Current D1, baseline gates accepted

Current status is summarised at the end. Migration, R0, D0 and early D1 sections are historical acceptance records at their stated checkpoints.

| ID | Gate | Evidence / current status |
|---|---|---|
| BOOT-01 | Destination continuity bootstrap | PASS: all 11 bootstrap documents matched at migration |
| M0-01 | Pinned upstream main ancestry | PASS: pinned upstream is direct merge parent |
| M0-02 | Original paths/modes/blob SHA parity | PASS: 208/208 upstream files, 11/11 bootstrap files, zero mismatches or unexpected entries |
| QA-BASE | Historical upstream CI | Verified run 43417462156: Windows MSVC and Linux GCC 150/150 CTests each, 8 screenshots each, 8 relocated Windows checks |
| QA-DEST | Destination native build and regression | PASS: Run 48740332013 at d5ea4073a0ed9483f918617b7055642f7c7a57ff, jobs 149830716930 and 149830717345; logs checked 2026-12-11: 150/150 CTests each, 8 PNG checks each, 8 relocated Windows checks and walkthrough capture passed. |
| VIS-BASE | Baseline wide and compact screenshots | PASS audit: all eight committed Windows screenshots inspected, not aesthetic signoff |
| VIS-TARGET | Approved design fidelity | NOT STARTED; no approved reference |
| MOTION | Native response and frame timing | NOT MEASURED |
| ACCESS | Final keyboard, scaling, contrast, reduced-motion | Browser subset verified; full native/accessibility acceptance pending |
| DATA | Primary SQLite, migration, rollback, integrity | NOT IMPLEMENTED as main persistence |
| REL | Clean offline Windows distribution | NOT ACCEPTED; no release |

Evidence must contain source revision, environment, command, outcome and limitations. 150 tests per OS are one suite, not 300 distinct tests. Historical logs are not destination acceptance. For every failed test, record reproducible steps and exact error. No source changes in bootstrap.

## Migration evidence
Migration merge d5ea4073a0ed9483f918617b7055642f7c7a57ff: direct parents 521eae01e1b1fe0cebe4f7b92c71bfde26a92bbe (bootstrap) and 5a40c597096024e15041d9354e65f659da012eea (upstream). Complete non-truncated recursive tree comparison: 208/208 upstream entries and 11/11 bootstrap entries match path, mode, type and blob SHA; 219 total, no unexpected paths. Showcase main unchanged. Owner PowerShell push succeeded.

## R0-02 capability inventory
PASS: Source-mode and feature register docs/engineering/CAPABILITY_REGISTER.md, audited at 57ceee26930f0513afe67680e786c0bfa6acb16e; 61 explicit Quick options, 2 targets, default/persistent/SQL Lab/font/capture/compact/test modes, legacy paths, source-to-capability and regression-family map. Native baseline CI previously verified. No new runtime test or design acceptance. At that checkpoint R0-03/04/05 were open; see subsequent acceptance records.

## R0-03 architecture, rules and tests
PASS (mapping only): Architecture/contract and 12 technical debt findings with future regression obligations in docs/engineering/TECHNICAL_DEBT_REGISTER.md; exact 150-name identical Windows/Linux baseline test inventory docs/qa/BASELINE_TEST_INVENTORY.md; source audited at ddff49c1293e50f1ae11985a215062e29dbeec48, run 48740332013 logs reviewed. Static diagnosis, no new native tests.

## R0-04 visual, interaction and asset audit
PASS (audit only): docs/design/VISUAL_BASELINE_AUDIT.md at audit revision c95700d5dc3a253fd27c84f93a2507b343010cb7; eight actual wide/compact PNGs visually inspected, source motion/accessibility/tokens reviewed, 29 JPEG credit paths and 26 manifests reconciled, 60/131 mapped photo records (28/70 families), icon/font provenance mapped and eight visual findings recorded. No runtime profiling or external license clearance.

## R0-05 consolidated acceptance
PASS (audit scope): Consolidated baseline and gate handoff in docs/engineering/RECONCILIATION_ACCEPTANCE.md; at 41010719e567f9dbd04b5f0f085ae2bbd0acc3d4 remote trees complete, 208/208 original paths/types/modes/blob hashes identical, showcase unchanged, destination CI 48740332013 successful, 61 launch flags, 150 exact baseline tests, 12 TD and 8 VD records reconciled; future acceptance and owner gates explicit. No new native execution.
D0-01 research pending; D0-02 owner approval pending. No new design, feature, native performance or release acceptance.

## D0-01 comparative design research
PASS (research only): docs/design/COMPARATIVE_DESIGN_RESEARCH.md: 13 first-party reference links, five product benchmarks plus Windows/Qt/W3C guidance, baseline-linked transfer and anti-patterns, native feasibility and provisional evaluation rubric. Desk research, no new implementation or owner approval.
D0-02 owner approval pending. No concept, native motion or performance acceptance.

## D0-02 master design brief
DRAFT READY; NOT ACCEPTED. [Master design brief v0.1](../design/MASTER_DESIGN_BRIEF.md) published for explicit owner approval. No new test or aesthetic acceptance; D1 not authorized yet.

## D0-02 acceptance
PASS (owner approval): Explicit owner approval on 2026-12-11 of MASTER_DESIGN_BRIEF.md v0.1 at e6978a8f157e2b7e9bbb31a8b52875f3f482f967: "I approve the Rental Studio master design brief v0.1, including its proposed quality criteria and performance targets. Record D0-02 acceptance and proceed to D1 design exploration." Approval is limited to brief and exploration; no final direction, expanded scope, spending or weighting approval.

## Continuation recovery exercise
PASS within inspected scope on owner-supplied diagnostic and live corroboration. See [recovery evidence](../engineering/RECOVERY_TEST_EVIDENCE.md). Independence from memory cannot be externally certified; no development points or new native acceptance.

## D1-01 concept generation
PASS (narrow engineering criterion): D1 concept v0.1, docs/design/concepts/d1-v01/README.md and ASSET_HASHES.tsv; verified parent 01b6eaea65afbd6a77b5f346ea3578f6c90a009f. Three distinct overview compositions (compact dark rail, light table-first horizontal navigation, dark expanded shell/readiness-first); 21 static SVGs generated, rasterized, reviewed and geometry/text checked, 22 Git blob IDs match local source and renders. Engineering concept existence/coherence only; full rubric, asset fidelity, additional states and owner selection pending.
D1-02 and D1-03 remain pending. Native, final visual, accessibility and motion checks remain unchanged. No new CI or runtime results.

## D1 Figma v0.2 overview refinement
Three editable 1500x860 frames produced and visually reviewed; corrected clipping/overlap and archived actual PNG bytes with source. [Evidence and limitations](../design/concepts/d1-figma-v02/README.md). No additional acceptance points, native test or final aesthetic signoff.

## D1 fleet v0.2 static review
12 Figma screenshots inspected and corrected, including immutable rental-history guard on C001. Actual final PNGs, node manifest and source archived. [Evidence](../design/concepts/d1-figma-fleet-v02/README.md). Pending authentic photo transfer, full state/width and accessibility/interaction verification; no new native or acceptance credit.

## D1 rental and booking v0.2 static review
15 frames visually inspected at their design dimensions; no clipping observed in review. Fixture IDs, amount definitions, return and archive/delete locks and booking outcome distinctions maintained. [Evidence](../design/concepts/d1-figma-rentals-v02/README.md). No actual transactions or runtime acceptance. Further coverage, asset fidelity and formal rubric pending.

## D1 adaptive/Lab v0.2 static review
12 screenshots visually inspected at actual dimensions, no obvious clipping observed. Overview minimum-window only, initial isolated Lab and inspector state comparison. No runtime, scaling, contrast or formal acceptance. [Evidence](../design/concepts/d1-figma-adaptive-lab-v02/README.md).

## D1 quality preflight
12 new static designs visually inspected; minimum controls restored; 70 Atelier text contrast deficiencies corrected, rerun 2871 checked/0 below. Nine example focus rings above 3:1. Authored solid-fill analysis only; rendered pixel/control, keyboard, scaling and formal aesthetic acceptance not established. [Evidence](../design/concepts/d1-figma-quality-v02/README.md).

## D1 flagship v0.3 source verification
Three SVG source outputs deterministic; rectangle/image viewport geometry and text origins checked; exact embedded photo/logo bytes verified after GitHub readback. No actual composite render or aesthetic rubric pass; prior Figma and native acceptance unchanged. [Evidence](../design/concepts/d1-flagship-v03/verification.json).

## D1 flagship browser verification and correction

Run 48791894322, job 150006856188, source e0385b3d5d0a9dda2639976aa1a237ee1259801f: actual four PNG renders succeeded, board regenerated exactly, 190 text nodes, zero viewport overflow and one glyph-bounds collision. Three preview JPEGs inspected and archived. Corrected v0.4 pending automatic render. D1-02/03 remain pending; no native or rubric pass. [Evidence](../design/concepts/d1-flagship-v04/README.md).

## D1 v0.4 post-fix visual evidence

Automatic run 48792444074, job 150008788518, source ad73d8f47e68e308c983c7576146fe0db87f1a8f: completed success; Chrome 158.0.8127.88; three 1500x860 PNGs and one 1500x2636 composite; exact board, 194 unique text elements across the three frames, zero viewport overflow, zero glyph-bounds overlaps; three 1050x602 JPEG previews inspected and archived. Full PNG hashes in evidence/report.json, temporary full-resolution artifact 16524938761. Narrow wide-overview render gate passes; no formal D1-02/03, native, contrast, accessibility or release acceptance. [Review and limitations](../design/concepts/d1-flagship-v04/README.md).

## Current D1 evidence and outstanding acceptance

D1-01 accepted; D1-02, D1-03 and D1-04 pending. Earlier v0.5–v1.0 chronology preserved in [historical evidence index](../engineering/CHECKPOINT_HISTORY.md). v0.7 browser 21/21 including six prior gallery failures; v0.8–v1.1 interactive regressions verified. Latest v1.1 run 48812263261/job 150078504620 passed three viewport sequences, 21 PNG and HTML hashes independently reverified; photo manifest unchanged. [Report](../design/concepts/d1-cobalt-experience-v11/evidence/report.json). No final brand/direction, asset rights, full accessibility, native frame timing, D2 or release acceptance. Prior rubric 69/100 below 80; [review](../design/concepts/d1-cobalt-experience-v10/DESIGN_REVIEW.md).

## Native CI reconciliation

Run 48812263381 on 35e3765b99c336efd76ec48baeec542d4877af6e: Linux job 150078503932 succeeded, 150/150 CTests from actual logs, eight screenshot checks step succeeded. Windows job 150078502973 still in progress at audit cutoff; previous Windows job 150053803607 succeeded and actual logs show 150/150 CTests. Earlier v0.9 Linux job 150066526215 failed before configure/build: Microsoft apt repository HTTP 403, exit 100. No source defect inferred. No new native execution initiated by this docs-only audit.

All 208 inherited files match upstream exact path/mode/type/blob. No new native code changes. [Integrity audit](../engineering/PROJECT_INTEGRITY_AUDIT_2026-12-11.md). Accepted weighted points unchanged: 17/100, D1 2/10. Preserve historical failures and original acceptance evidence.


## Checkpoint 42 | D1 state closure source
[Provisional v1.2 closure candidate](../design/concepts/d1-cobalt-closure-v12/README.md) adds interactive fictional state rehearsals and original generic illustration alternative. Source syntax parsed; browser test execution pending. v1.1 preserved. Windows job 150078502973 of run 48812263381 completed success; actual log 150/150 CTests (242.51 s). No native changes or accepted-point delta. D1-02/03 pending; D1-04 owner gate unchanged.


## Checkpoint 43 | Source-parity correction
Initial v1.2 browser run 48816523510/job 150093589158 passed 36 new captures at three viewports; v1.1 regression 21 captures passed. Actual log report [archived](../design/concepts/d1-cobalt-closure-v12/evidence/initial-report.json). Native RentalListModel::filtered and FleetAddController source review found and corrected History (exclude active), ID-only search, maximum rate and category-specific specification bounds. Added isolated hypothetical archived R002 exact DELETE confirmation, separated dialog illustration preview from fleet-wide display. JS syntax, 14 eligibility and 11 filter/search checks pass; corrected browser execution pending. No point delta, native or showcase changes.


## Checkpoint 44
Corrected v1.2 run 48817017028/job 150095314421 passed 39+21 captures; independent ZIP CRC, 60 PNG and two HTML hashes verified. Eight actual frames reviewed; six-record limitation, repetitive silhouettes and small compact labels noted. [v1.3 catalogue candidate](../design/concepts/d1-cobalt-catalogue-v13/README.md) adds full fixture, original-only mode, focus loop and category art; source syntax parsed, browser pending. No native changes or acceptance delta.


## Checkpoint 45 | Verified catalogue and targeted accessibility correction
Run 48826838800/job 150130249342 succeeded: 24 catalogue + 60 prior captures; independent artifact ZIP CRC, all 84 PNG and 4 HTML hashes matched. Reviewed 24 new captures. Original-only HTML contains zero embedded JPEG references. Local Chromium 144.0.7559.96: 744 solid-background text occurrences and 168 rendered overview text ranges passed (minimum sampled overview ratio 5.70:1); scope limited. Reference dialog focus ring 2.30:1 failed, locally corrected to 9.03:1 with pale cobalt; compact tagline wrapped at 10/10/9px and tested. Source correction and targeted regression added; automatic CI pending. [Review](../design/concepts/d1-cobalt-catalogue-v13/DESIGN_REVIEW.md) 72/100 versus 80 floor; photo clearance and remaining accessibility open. No earned delta or native application changes.


## Checkpoint 46 | Studio artwork candidate
Corrected v1.3 run 48829091778/job 150138277226 succeeded, 87 captures; artifact 16547450960 independently matched ZIP CRC, 87 PNG and four HTML digests. v1.4 editable source adds ten body-style illustrations across all 70 pinned families, keeps 60 mapped photo records and original-only variant, replaces per-card blurred matte. Local Chromium 144.0.7559.96 verified 24 captures / six variant-width combinations; two galleries visually reviewed. Extended solid-background contrast: 2,304 occurrences passed across 48 views, 660 gradient/opacity cases excluded. [Evidence](../design/concepts/d1-cobalt-studio-v14/evidence/verification-46.json). Source blobs identical to locally tested art/CSS. Automatic v1.4 CI and full review pending. Last rubric 72/100; no acceptance delta, photo clearance or native changes.


## Checkpoint 47 | Studio verification and rendered quality audit
CI 48830874035/job 150144643682 succeeded: 111 captures across all four suites; independent artifact CRC, 111 PNG and six HTML hashes matched. All 24 Studio captures and ten artwork classes reviewed. Original-art candidate local Chromium 144.0.7559.96: 48 rendered views, 1216 visible text ranges passed, 159 clipped/offscreen excluded. Ten focus-edge failures corrected via smaller toolbar offset and compact nav inset; 39/39 focus and 18/18 boundary samples passed (minimum 3.923 and 3.45 respectively). Reproducible audit and exact tested CSS archived. [Engineering review](../design/concepts/d1-cobalt-studio-v14/DESIGN_REVIEW.md): 80/100 original-art concept scope; automatic repeat and hard-gate reconciliation pending. Native/rights/owner gates separate; no earned points or native source changes.


## Checkpoint 48 | Owner imagery clarification
Owner: "every vehicle should have an image i dont know if i said this". [Requirement addendum](../design/VEHICLE_IMAGE_REQUIREMENT_2026-12-11.md) records working interpretation: model-matched images across 131 records/70 families, shared model reference allowed for fictional units; generic category art is not sufficient. [Coverage inventory](../design/VEHICLE_IMAGE_COVERAGE.tsv) records 60 mapped records/28 families; 71 records/42 families missing, rights and identity revalidation pending. Original artwork and brief retained. Prior 80/100 rating historical under earlier scope, D1-02/03 pending. No weights, points, native changes or spending.


## Checkpoint 50 | Batch 06 acquisition staging
Pinned 19 real Commons file candidates covering 48 missing records; local DNS and direct web download failed, automatic read-only hosted staging workflow added. No actual file or map changes yet. Prior quality run 48833080068 and native 48833080261 concluded success; job logs not yet inspected. Next verify actual image bytes, contact sheet and provenance, commit reviewed batch, integrate updated catalogue. No weighted change or native source changes.


## Checkpoint 51 | Batch 06 photos integrated into source
Run 48835593368/job 150161350182 success: 17 of 19 photographs downloaded; artifact 16551971530 independently CRC/SHA256 verified, 17 file hashes and Git blob IDs match, actual contact sheet visually reviewed. 42 newly mapped records; 102/131 records and 45/70 families, 29 records/25 families missing. All remaining motorcycle families acquired. Grand i10 and T-Cross need alternatives. v1.5 prototype source embeds files and credits with focused browser tests pending CI. Historical mappings and native code unchanged; no acceptance-point delta.

## Checkpoint 52 | Batch 07 integrated and v1.5 CI verified
Checkpoint 52: v1.5 browser run 48836412558/job 150164279870 success; 9 new captures, 51 reference interactions across 3 widths, all 131 IDs exercised; v1.4 corrected quality audit 1216 text ranges, 159 excluded, 39 focus and 18 boundary samples passed (min 5.664/3.923/3.45). Actual log reports archived; artifact metadata only, not independent ZIP/readback. Batch07 run 48836944343/job 150166171033 acquired 25/25 JPEGs; all log-chunk SHA256 and JPEG markers independently checked and all photographs visually inspected. 24 mapped (28 new records); Toyota Quantum withheld due prominent competing minibus; GR Yaris open bonnet quality caveat. v1.6 source integrates 130/131 records and 69/70 families; new browser run pending. No native change or acceptance-point delta.
[CI log evidence](../design/concepts/d1-cobalt-photo-v15/evidence/verification-52.json). [Batch 07](../../catalogue_acquisition/batch07/README.md). [v1.6](../design/concepts/d1-cobalt-photo-v16/README.md).

## Checkpoint 53 | v1.6 verified; final imagery acquisition
Checkpoint 53: v1.6 browser CI run 48838359078/job 150171173682 succeeded; actual log records 72 reference interactions, all 131 IDs at three widths, nine capture hashes and HTML hash b730799bad8d7f3b67cbee7be9ebce6ec03aa667a62aab03d02a95de7b8f14ee. Artifact 16552164013 metadata only, not independently extracted/visually reviewed. Four Batch 08 candidates pinned for Toyota Quantum C120 and GR Yaris C102; direct local DNS blocked, existing read-only staging engine reused. Source mappings remain 130/131 records and 69/70 families until actual image review/integration; 28 historical references still require revalidation. No native change or accepted-point delta.

## Checkpoint 54 | Complete model mapping
Checkpoint 54: Batch 08 run 48839495116/job 150175265251 succeeded; four JPEGs visually inspected and independently SHA256 checked. Quantum C120 and closed-bonnet GR Yaris C102 committed and integrated in v1.7 source, 131/131 records and 70/70 model families. New browser proof, actual gallery review and historical 28 reference checks pending. No native or acceptance-point delta.

## Checkpoint 55 | v1.7 runtime proof and legacy correction
Checkpoint 55: v1.7 browser run 48840291981/job 150178097208 passed 131 catalogue IDs at each of three widths, 6 new reference interactions and 15 captures; downloaded artifact 16552178943 ZIP CRC/SHA256 and all 15 v1.7 PNGs and HTML independently verified; sampled actual gallery/inspector and all 28 historical reference images. Honda M001 CB500F incorrect older CB500 reference discovered; 131/131 source mappings remain but exact identity not accepted. Windows job 150178096180 and Linux 150178096823 actual logs each 150/150 CTests pass. Batch09 stages exact CB500F alternatives and revalidates 28 historical sources using read-only Commons metadata. No native changes or earned-point delta.

## Checkpoint 56 | Reference correction and complete credits
Checkpoint 56: Batch09 run 48847126293/job 150202469451 returned 28/28 legacy creator and CC0 licence matches; downloaded artifact 16556606528 ZIP digest/CRC verified, 28/28 legacy embedded image hashes and both staged JPEG hashes matched. Correct 2021 Honda CB500F visually selected; misleading classic CB500 Four alternative rejected. v1.8 integrates corrected M001 and all 70 in-dialog reference credits. Model-family source review complete, new browser proof and actual final visual review pending. No native or acceptance-point delta.

## Checkpoint 57 | D1 engineering closure
Checkpoint 57: v1.8 run 48847464951/job 150203685917 passed. Artifact 16557407541 ZIP SHA256/CRC, 27/27 current capture hashes and exact HTML verified; all 27 captures inspected via three contact sheets. Local Chromium 144.0.7559.96 exact HTML: 18 workspace captures at three sizes reviewed, 70/70 attribution-dialog interactions passed. Actual native job logs Windows 150203685927 and Linux 150203686571 150/150 CTests each. Concept rubric 80/100, D1-02/03 engineering acceptance +5 points; overall 22/100, D1 7/10. D1-04 explicit owner choice pending; no final brand or native redesign. Mixed photo framing, compact density and hardware/accessibility proof remain later work.

## Checkpoint 58 | D1 accepted; D2 first implemented system
Checkpoint 58: D1-04 explicitly accepted (+3 points), D1 10/10 complete, overall 25/100, D2 0/10. Selected Cobalt v1.8; brand/product gates separate. Delivered D2 v0.1 additive CSS token/component/motion layer and reproducible offline prototype; local Chromium 144.0.7559.96 six viewport/motion cases passed, 21 captures reviewed, catalogue 131/70 and source dialog preserved. Exact local CSS and HTML hashes archived. Focused automatic D2 CI pending; full component/keyboard/state verification, token approval, native feasibility and separate D2-04 acceptance pending. No native changes or extra costs.

## Checkpoint 59 | D2 operational component refinement
Checkpoint 59: D2 v0.1 CI 48851843380/job 150219066216 passed all six cases; actual HTML SHA256 matches local exact file. D2 v0.2 delivered sticky/scrollable compact inspector, distinct table selection/focus, inline duration error and aria-invalid/aria-describedby, booking stage semantics and focus transfer. Initial focus assertion failed; corrected post-openPage wrapper. Local Chromium 144.0.7559.96 three viewport reduced-motion cases passed nine check groups each, 21 actual screenshots visually reviewed, 131 records and 70 credits preserved. Remote v0.2 CI pending. No native change, additional cost or accepted-point delta. Overall 25/100, D2 0/10.

## Checkpoint 60 | Native D2 component laboratory
Checkpoint 60: D2 v0.2 automatic run 48853219912/job 150223992883 passed three widths and nine groups each; exact HTML hash matched local. Delivered isolated native C++17/Qt 6.8 Cobalt laboratory with shared Theme, eleven reusable QML components, existing MotionPolicy reuse, three representative photo specimens, booking rehearsal and six planned CTests per OS. Local Qt SDK unavailable; native build/test/render pending automatic scoped CI. Main native targets, full catalogue assets, approved direction and showcase preserved. Overall 25/100, D2 0/10; no unverified credit or cost.

## Checkpoint 61 | Native parser correction and full catalogue
Checkpoint 61: initial native run 48854473188 Linux job 150228378394 failed QML parser on invalid semicolons between child objects in Main.qml (six reported locations); fixed same pattern in Main and RimVehicleCard. Replaced hardcoded three specimens (M001 rate incorrectly R350 vs pinned R280) with reconciled 131 records/70 model references, full creator/licence/source metadata; C++ checks exact fixture and image SHA-256 on launch. Added bounded 12-item paginated responsive gallery, reused local Lucide icons, animated preferred sidebar width, reference focus restoration and selectable source text. Added pagination, reference dialog and fixture checks to native harness. Corrected automatic native CI pending; no native runtime pass, visual review or earned-point delta. Main application and showcase unchanged.

## Checkpoint 62 | Native scene load correction
Checkpoint 62: corrected checkpoint 61 Linux job 150231928032/run 48855466987 built C++/QML successfully; all six executions logged D2_CATALOGUE_VERIFIED 131 70 130 (exact seed fields and all 70 embedded asset SHA-256 checks), then failed before scene load at Main.qml:125:49, invalid assignment to Flow read-only implicitHeight. Removed both invalid Flow assignments. Refined independent table selection/accessibility and focus-ring contrast, added 19 passing source palette ratio calculations (not a rendered audit), table/gallery selection parity and quote heading-focus checks, early startup/interaction captures with SHA-256 logging. New native CI pending; no claimed native scene pass or screenshot review. Initial checkpoint 61 Windows build still in progress when checked. Existing operational targets and showcase unchanged. Overall 25/100, D2 0/10.

## Checkpoint 63 | First native renders and targeted refinements
Checkpoint 63: checkpoint 62 Linux run 48856119316/job 150234235278 built and opened native QML successfully; all six startup/catalogue and sidebar-collapse stages reached, 12 actual PNGs captured at 1500/1280/1024 in normal/reduced modes. Downloaded artifact 16560049206 (3824157 bytes, SHA-256 4147d663f9b7efbe72d081ddaf7184cf99aa780606ed8d4eb6b2c8da348336aa), ZIP CRC and 12 PNG hashes independently verified, all renders visually reviewed. All six full tests failed silently after collapse, exact exit code not available; suspected delegate lookup via QObject ownership, not confirmed. Added visual-tree lookup and explicit per-exit/stage stderr diagnostics, corrected tiny gallery/table selector, collapsed sidebar label clipping, compact inspector layout and page-selection coherence. New CI pending; no full native suite pass or accepted-point delta. Overall 25/100, D2 0/10. Existing product and showcase unchanged.
