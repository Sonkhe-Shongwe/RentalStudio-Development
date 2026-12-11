# RENTinMOTION | Flagship concept reset v0.3

Owner direction recorded 2026-12-11: avoid manual downloading and uploading between systems; concentrate on the three strongest flagship concepts instead of increasing the number of variations. This is a workflow preference and design refinement priority, not final design or brand selection, new scope, a budget change or acceptance waiver.

## Delivered

[Self-contained three-direction comparison board](flagships.svg) (1500 × 2636, three 1500 × 860 overview studies with 28px gaps). Exact source Ford Ranger model-reference photo and exact original provisional RENTinMOTION PNG embedded once, reused across all three screens. The individual SVG source files link to the original assets within the repository checkout. The board is independent of remote image requests.

| Direction | Individual editable source | Composition |
|---|---|---|
| Obsidian | [SVG](obsidian.svg) | Dark cockpit, readiness-led hierarchy, restrained teal derived from the original artwork, photographic return focus |
| Precision | [SVG](precision.svg) | Light architectural layout, open metrics band, table-first workflow, dark brand tile and photo inspector |
| Atelier | [SVG](atelier.svg) | Forest identity shell and warm workspace, photo-led urgency on left, metrics and register on right |

All three are static exploratory studies. The original logo is a raster reference rather than approved final small-size logo. The Ford Ranger photograph is an actual repository model reference, with showroom surroundings, not a photo of the fictional rental unit. Exact original source asset SHA values and verified embedded byte equality are recorded in [verification.json](verification.json). No replacement imagery, new licence clearance or final branding inferred. Actual pinned fictional scenario: 131 total/130 available/1 active/R1,400.00 active booked value, R001 due 30 October and 14 days overdue on 13 November, recent R002 and three available units. No new product features.

## Automated recovery, no owner file transfer

[generate.mjs](generate.mjs) creates editable SVG text, shapes and linked image layers. [rebuild.mjs](rebuild.mjs) is an automated Node.js 22 command-line wrapper that reads the original repository image files and produces self-contained vector output in a distinct generated directory. Intended invocation: `node docs/design/concepts/d1-flagship-v03/rebuild.mjs` from a checkout. The generator was evaluated in the connector's JavaScript environment and individual output verified byte-for-byte via GitHub readback. The wrapper's local filesystem execution has not been verified in this environment. Use a standard SVG-capable browser or local renderer for visual inspection; no owner download/upload is required to generate or integrate assets into these sources. Browser/GitHub preview availability has not been independently verified. The self-contained board is already archived, no reconstruction needed for recovery.

## Verification and limitations

- GitHub base64 fetch of the original JPEG and PNG succeeded; source images visually inspected separately; exact data verified in the embedded board after readback.
- All three linked SVGs reproduced exactly; rectangle/image viewport extents within 1500×860; text origins inside viewport; required fixture labels present. This does not check actual glyph extents, visual hierarchy, photo crops, accessibility or rendering.
- Full combined raster/browser render not obtained. Raw GitHub host DNS remains blocked in local container; external raw URL fetch unavailable; Figma upload bridge requires separate HTTP POST. No manual owner staging required or requested. No new Figma nodes, no new screenshots, no claim of successfully importing imagery into Figma. Existing 54 Figma frames and previously archived screenshots preserved.
- Do not treat the source-level refinement as visually accepted high-fidelity work. No formal rubric pass or score assigned for the unrendered v0.3 board. Previous visual/state coverage, accessibility, native feasibility, complete design quality and owner gate remain binding.
- Application source, showcase, native workflow, R0 and weighting unchanged. 17/100 overall; D1 2/10. No new accepted points.

Next: obtain actual composite rendering through an available automated R0 route, review/correct three flagship compositions against the approved rubric, then propagate improvements to required existing states. Do not request routine owner file transfers, or choose a final direction until D1-02/03 gates are met.

## Automatic composite-render checkpoint (24)

Pinned parent f9f64da2c4a5a1af7e3dc0f7ff791743e5d676c6: remote original assets and generator reproduced the archived 2,443,158-character board exactly. Local Playwright/Chromium smoke test successfully rendered a synthetic 1500×860 SVG via inline HTML and returned actual glyph bounds. Direct local GitHub DNS and file navigation were unavailable; no actual flagship image rendered locally. New [render.py](render.py) uses inline SVG, blocks network requests, verifies rebuilt board equality, captures three 1500×860 screens and 1500×2636 board, records glyph viewport and overlap findings and hashes, and emits bounded JPEG previews. [Automatic workflow](../../../../.github/workflows/design-visual.yml) uses installed Chrome on the standard public Ubuntu runner; one-day evidence retention, read-only permission, no manual dispatch or paid service. Existing native workflow untouched. Actual workflow result and visual acceptance remain pending; no point awarded. The pipeline is not a Qt runtime test.

## Observed browser evidence

Automatic run [48791894322](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/actions/runs/48791894322) completed successfully at e0385b3d5d0a9dda2639976aa1a237ee1259801f. Chrome 158.0.8127.88 rendered three full 1500×860 PNGs and the 1500×2636 composite, verified exact reconstructed board; 190 text elements, zero outside viewport. One bounding-box overlap: Obsidian FLEET READINESS / 130, 113×11 CSS pixels. The three image previews were inspected visually: authentic model reference and original provisional logo visible, undersized rail wordmark in Obsidian and cramped footer adjacency in Precision. [Exact evidence report](evidence/report.json); [Obsidian](evidence/obsidian-preview.jpg), [Precision](evidence/precision-preview.jpg), [Atelier](evidence/atelier-preview.jpg). Full-resolution artifact 16526600653 (one-day retention); durable JPEG previews archived, not full PNGs. [v0.4 refinement](../d1-flagship-v04/README.md) preserves this historical iteration.
