# D1 v0.2 | Minimum registers, feedback, Lab lifecycle and contrast correction

Provisional editable Figma design studies at parent 1f378b7e435cb2f42fedefc79aa3787157382b8a. No final brand, native implementation, real transaction or owner direction selection.

| Direction | Study | Dimensions | Figma | PNG | Git blob |
|---|---|---|---|---|---|
| Obsidian | fleet-min | 1024×660 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-2) | [PNG](obsidian-fleet-min-1024.png) | `d4e32326298247f1eadde4bdcab462bb31ff3f05` |
| Precision | fleet-min | 1024×660 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-112) | [PNG](precision-fleet-min-1024.png) | `0a5105df8fc3ab9e2bb7d012c8254c39ba89ace5` |
| Atelier | fleet-min | 1024×660 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-194) | [PNG](atelier-fleet-min-1024.png) | `424358b664a3d6eb07c477b9a74d01e93311dc78` |
| Obsidian | rental-min | 1024×660 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-304) | [PNG](obsidian-rental-min-1024.png) | `7e708f919f5b6648c50e2bd237049f63b20a1b0f` |
| Precision | rental-min | 1024×660 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-397) | [PNG](precision-rental-min-1024.png) | `374443c2aa834525fffcadb56c2a7c0225e6901d` |
| Atelier | rental-min | 1024×660 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-462) | [PNG](atelier-rental-min-1024.png) | `cc63dfc12706e6ddb5d9fe4ce640339042070d93` |
| Obsidian | lab-lifecycle | 1500×860 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-555) | [PNG](obsidian-lab-lifecycle-1500.png) | `386443e33cf70a53a1ab4b5653014f37e74d44f2` |
| Precision | lab-lifecycle | 1500×860 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-651) | [PNG](precision-lab-lifecycle-1500.png) | `33ede7879738d5c8c2036c1f993507f2c2e25591` |
| Atelier | lab-lifecycle | 1500×860 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-719) | [PNG](atelier-lab-lifecycle-1500.png) | `82f04ca1453b50f9194eb2dc639ee9cbe7023d7b` |
| Obsidian | feedback-states | 1500×860 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-816) | [PNG](obsidian-feedback-states-1500.png) | `24e9c6aea1b31ab65390158a9fa82deb90959d5c` |
| Precision | feedback-states | 1500×860 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-906) | [PNG](precision-feedback-states-1500.png) | `cd0113512e6b18ab0a0bae194858ebeaecd94fd1` |
| Atelier | feedback-states | 1500×860 | [Frame](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=16-968) | [PNG](atelier-feedback-states-1500.png) | `fbad54692bae884a5ca49f89a62880f86324e1f3` |

12 new frames/boards, 1,057 initial created IDs plus 18 additional nodes for missing controls/details. 54 application frames/boards total, excluding proof. Six 1024×660 fleet/rental table studies retain canonical IDs, status/amount, selected inspector, add/type filter, rental duration and locked destructive actions. All 12 initial screenshots inspected; six minimum layouts corrected and re-inspected. Minimum gallery, actual native resizing/scrolling and OS scaling remain unverified. Lab lifecycle boards visually show all six alternative stages and sole eligible action; use existing isolated controller rules, not simultaneous active controls. Feedback boards specify representative no results, focused search, unavailable read, failed return, destructive review (cancel emphasis only, full confirmation dialog pending), and invalid duration. All states are static alternatives. No database operations executed.

## Contrast preflight and correction

Read live Figma text and nearest opaque solid ancestor surface fills, using WCAG relative luminance formula. Conservative threshold 4.5:1 for sizes below 24px, 3:1 otherwise, including disabled labels. Before: 54 frames, 2,871 checked text nodes, 0 skipped, 70 below 4.5:1 (all Atelier muted #5C6A60 on #E8E4D8 at 4.48:1). Corrected exact 70 text nodes to #506056 across 14 existing/new frames after verifying IDs, text, root and previous fill. Repeat: 2,871 checked, 0 skipped, 0 below applicable threshold, lowest ratio 4.97:1. Nine 2px focus examples measured against inner/outer fills, lowest 5.36:1. See [before](CONTRAST_BEFORE.json), [after](CONTRAST_AFTER.json), [audit source](audit-contrast.js), [executed correction](correct-contrast.js), [correction manifest](CONTRAST_NODE_MANIFEST.json). These are authored fill checks, not sampled rendered pixels, sibling-overlay analysis, all nontext boundaries or actual keyboard navigation. Actual screenshots captured after correction for all 14 affected roots; three representative screenshots visually reinspected after color-only change. Older archived screenshots intentionally preserved as historical evidence.

| Affected frame | Corrected screenshot | Git blob |
|---|---|---|
| D1 v0.2 | Atelier | Fleet gallery | 1500×860 | Selected | [PNG](contrast/atelier-9-324.png) | `b6c27f0608a62bbb7de5e1e2a58a5016f91bfa9f` |
| D1 v0.2 | Atelier | Fleet gallery | 1280×720 | Selected | [PNG](contrast/atelier-9-766.png) | `160e6ab81b682a5a1504860b676c09911cf3387e` |
| D1 v0.2 | Atelier | Fleet table | 1500×860 | Unselected | [PNG](contrast/atelier-9-1151.png) | `7f4bf4da268d0770860d1a932afee526698fcd99` |
| D1 v0.2 | Atelier | Fleet table | 1500×860 | Selected | [PNG](contrast/atelier-9-1535.png) | `09f16963cd2cbd9d18ca1a6ae10551fc2e824e39` |
| D1 v0.2 | Atelier | register | 1500×860 | [PNG](contrast/atelier-12-174.png) | `6dbbea18120836fde9a20a706551ad0d26d4a790` |
| D1 v0.2 | Atelier | register | 1280×720 | [PNG](contrast/atelier-12-447.png) | `fc969b23563aa6d4516114f0ec7a351fb2628b65` |
| D1 v0.2 | Atelier | return-review | 1500×860 | [PNG](contrast/atelier-12-928.png) | `f8ff26959a046c46bd9279011fb4a8e8fea7a7bb` |
| D1 v0.2 | Atelier | booking-states | 1500×860 | [PNG](contrast/atelier-12-1152.png) | `cd1d53c45da87411d94d6681fb483fb6055e5a04` |
| D1 v0.2 | Atelier | lab | 1500×860 | [PNG](contrast/atelier-14-684.png) | `a69676d263fc9efc6d6cbb47876f5e1b40280f08` |
| D1 v0.2 | Atelier | inspector-states | 1500×860 | [PNG](contrast/atelier-14-928.png) | `511262e4231821bdc6f381ac238bb5bd2e6052cf` |
| D1 v0.2 | Atelier | fleet-min | 1024×660 | [PNG](contrast/atelier-16-194.png) | `424358b664a3d6eb07c477b9a74d01e93311dc78` |
| D1 v0.2 | Atelier | rental-min | 1024×660 | [PNG](contrast/atelier-16-462.png) | `cc63dfc12706e6ddb5d9fe4ce640339042070d93` |
| D1 v0.2 | Atelier | lab-lifecycle | 1500×860 | [PNG](contrast/atelier-16-719.png) | `82f04ca1453b50f9194eb2dc639ee9cbe7023d7b` |
| D1 v0.2 | Atelier | feedback-states | 1500×860 | [PNG](contrast/atelier-16-968.png) | `fbad54692bae884a5ca49f89a62880f86324e1f3` |

## Remaining acceptance limits
No photo or original logo imported. No image fills existed in live Figma before this batch. Repeat raw.githubusercontent.com request failed curl error 6 (DNS). Figma upload requires HTTP POST of bytes, unsupported by available tool bridge. Do not embed base64 data in authoring code or pay for AI imagery. [Owner-assisted staging instructions](ASSET_STAGING.md) provide exact existing sources and proposed safe route; this route is not yet executed or verified. Formal aesthetic rubric remains open: 80/100, each category >=3/5 cannot be claimed without imagery, identity fidelity, complete state and accessibility/interaction/feasibility evidence. No new native build or tests. No scope expansion or spending. No points awarded (17/100; D1 2/10). Prior design screenshots and original assets retained.

Recovery: [creation script](create-original.js), [node manifest](NODE_MANIFEST.json), [executed minimum-layout correction](correct-minimum.js). Creation script produces new nodes; corrections target exact live IDs; do not replay blindly. For fresh reconstruction, integrate corrections with fresh IDs and use updated Atelier muted color #506056 on soft backgrounds (or all muted labels after contrast check). Historical source preserved. 
