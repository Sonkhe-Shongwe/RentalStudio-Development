# D1 v0.2 | Fleet gallery and register

Status: provisional, static editable design studies. Parent 73320e9b81a67dd93d7244ddd549ddfb38a1ee2d. No owner selection, no final brand, no native implementation or new acceptance credit.

## Actual Figma screens and visual evidence

| Direction | Mode | Size | Inspector | Editable frame | Screenshot | Git blob |
|---|---|---|---|---|---|---|
| Obsidian | gallery | 1500×860 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-2) | [PNG](obsidian-gallery-1500-selected.png) | `3fceca2e3508a30372238dfbc87a4d2d15a0199c` |
| Precision | gallery | 1500×860 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-177) | [PNG](precision-gallery-1500-selected.png) | `76b3410880eb11ce4147a16b65cd5fee7fa5aa64` |
| Atelier | gallery | 1500×860 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-324) | [PNG](atelier-gallery-1500-selected.png) | `8ed2b6ad5a4ce20c35595d9114061e195c3a9285` |
| Obsidian | gallery | 1280×720 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-500) | [PNG](obsidian-gallery-1280-selected.png) | `f2d2a263309d05619caf12b462065bafb6df7592` |
| Precision | gallery | 1280×720 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-647) | [PNG](precision-gallery-1280-selected.png) | `a2f4c5957ab83782113f754a8693a160d7dfb6f7` |
| Atelier | gallery | 1280×720 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-766) | [PNG](atelier-gallery-1280-selected.png) | `fb0ed54eae7c6a8ca4a051dc7903a310c91b75f9` |
| Obsidian | table | 1500×860 | Unselected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-913) | [PNG](obsidian-table-1500-unselected.png) | `c1d3d3d8bf66082bb72e2fbfb5df685d2a95ade3` |
| Precision | table | 1500×860 | Unselected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-1046) | [PNG](precision-table-1500-unselected.png) | `f25440834a9cd66c91308670a84e114faf2c3f26` |
| Atelier | table | 1500×860 | Unselected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-1151) | [PNG](atelier-table-1500-unselected.png) | `07580753c640695fdece13cdea31bb36831bd597` |
| Obsidian | table | 1500×860 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-1285) | [PNG](obsidian-table-1500-selected.png) | `1487bf2a248cd4838f968a813cf2abcb75cf1708` |
| Precision | table | 1500×860 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-1424) | [PNG](precision-table-1500-selected.png) | `3667cdd52256a84c59c21a2c443c6763858f7c4d` |
| Atelier | table | 1500×860 | C001 selected | [Figma](https://www.figma.com/design/df6Dqvgl3h3GnDkey37g78?node-id=9-1535) | [PNG](atelier-table-1500-selected.png) | `58bb116c05981344d93bd4312d168088339692cf` |

12 editable frames, 1,673 created node IDs. Six gallery frames at approved 1500×860 and 1280×720 dimensions; six wide table frames covering selected and unselected states. Existing three overview designs are preserved. All 12 rendered twice and final 12 PNG bytes archived directly from Figma screenshot responses. Visual inspection found and corrected clipping in disabled photo labels, tight compact detail spacing and a material domain-rule error: C001 is available but R002 returned rental history prohibits removal. Corrected nine selected inspectors to display a locked removal action and specific explanation; all unselected actions visibly disabled. Reviewed final screenshots; no formal accessibility, dynamic interaction, native scaling, performance or aesthetic rubric pass claimed.

## Fixture and behavior constraints
- Six cars C001–C006, ID-sorted excerpt of 131-record fictional fixture, not an exhaustive gallery. Compact gallery shows first four. Existing IDs, rates, availability, type and C001 door count reproduced from `portfolio/vehicles.txt`.
- `demo/rentals.txt` and `rentalsystem.cpp` at parent establish the R002 returned history and immutable vehicle reference rule. `RentalSystem::removeVehicle` rejects rented vehicles and vehicles with any surviving rental history. Start rental is an illustrative action only; no transaction executed.
- Gallery/table share intended query, filter and sort state and canonical selected vehicle ID; no interaction is actually wired. Switching view should preserve selection if visible; filter exclusion clears it, and disabled actions must never activate. Removal requires eligibility check and explicit confirmation; photo actions retain existing policy. No expanded scope authorized.
- Existing visual language and original Lucide assets reused; provisional typography retained. No new font binaries or library imports.

## Photo transfer
39 individually identified editable image-slot frames across the new designs; six mapped repository source JPEGs, exact Git blob IDs in [photo transfer manifest](PHOTO_TRANSFER.json). Original reference photos are available in GitHub; local raw.githubusercontent.com transfer attempted again and failed with curl error 6 (DNS resolution). Figma upload requires an HTTP POST of raw bytes; no verified cross-tool transfer route. Paid Figma AI generation not invoked. Do not claim photography imported or model/trim-specific accuracy; icon plus explicit pending label in every slot. Aesthetic refinement remains blocked on transfer. Existing asset rights and provenance remain subject to final review.

Possible owner-assisted route (not yet executed): use the pinned repository checkout to locate the six source JPEGs in the manifest, import copies into the existing Figma file as a separate asset staging area, then reuse confirmed image hashes in the designated slots and hide the placeholder children only after verification. Preserve a visible model-reference disclosure. Do not replace or delete original assets. Do not send confidential local files.

## Recovery
[Original creation script](create-original.js), [executed correction](correct-live.js), [node manifest](NODE_MANIFEST.json) and [consolidated reconstruction](reconstruct.js) archived. Reconstruction is derived from the executed scripts but has not been replayed; creates fresh nodes, not a native Figma file export. Correction script is only for the original node IDs and must not be blindly replayed. The original Figma authoring proof and v0.1/v0.2 overview files are untouched. No native source, showcase, plan, spending or CI dispatch changes.

## Next
Finish rental-register/return and booking/quote-review Figma screens across three directions, resolve R0 photo transfer and brand asset fidelity, then complete remaining compact/state/Lab coverage, focus/error/receipt states, rubric and native-feasibility checks. Do not move into D1-04 selection until D1-02/03 gates are met. Overall 17/100; D1 2/10. No new weighted points.