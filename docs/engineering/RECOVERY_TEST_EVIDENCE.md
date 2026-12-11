# Independent recovery exercise | evidence and reconciliation

Date: 2026-12-11. Owner returned a read-only continuation diagnostic after being asked to run a repository-only recovery exercise in a new conversation. The supplied report was reviewed; local text evidence SHA-256 f161020915868d59263dd7205b41ad2110ca13ec7b257161a34d3977be57f57d. This is a technical summary of that report rather than the entire chat transcript.

Audited HEAD: a07cf5a6c2169abdb75966f2cb77e4dcfd552764. Owner-supplied diagnostic reports the same HEAD at start and end, no repository writes or workflow dispatches.

| Requirement | Reported result | Current-chat corroboration |
|---|---|---|
| Live branch, checkpoint and governance | HEAD above; D1-asset-archived-13; 3 entry documents | Live HEAD, state and files re-read |
| Original source and migration history | 208/208 original source, 11/11 bootstrap at migration, 219 merged entries, zero mismatch, nontruncated trees | 208 original blobs independently matched by path/type/mode/SHA; showcase unchanged |
| Reference resolution | 22/22 | 22/22 rechecked before maintenance |
| Weighted progress | 15/100; D1 0/10; 12/44 accepted; v0.1 provisional | Recomputed from live JSON; zero duplicate check IDs |
| Approved decisions | v0.1 design brief, marketability, exploratory RENTinMOTION; approval gates retained | Decision register and state agree |
| Original creative asset | Reported remote PNG bytes decoded and hashed: 1448 x 1086, 1556775 bytes, SHA-256 df379a908349b7c3be9b096b7360cf6757c701bc272081b3135e5eb74b53603e | Remote tree blob a49e2b4871852dceccfb3f76a4798d04e4ca790b matches archived identity. This maintenance turn did not independently re-download remote binary |
| Historical CI | Reported direct job log retrieval; 150/150 each Windows/Linux; PNG and relocated Windows checks | Prior verified baseline recorded; no new CI execution |
| Figma | Reported read access and empty Page 1 | Existing file URL and prior empty inspection agree; authoring not verified |
| Open obligations and next task | 12 technical + 8 visual; D1-01; no premature acceptance | State and registers agree |
| Read-only exercise | Report states no writes; same HEAD | Live HEAD agrees with exercise's ending HEAD |

## Verdict

PASS for repository-based recovery of the inspected project state and assets, on owner-returned diagnostic evidence corroborated by live repository checks. This satisfies the practical recovery exercise within its inspected scope. Independence from account memory or conversation history cannot be externally certified by either assistant; retain that limitation rather than claim formal isolation. The original report itself called independence conditional. Do not describe the same-chat corroboration as a separate independent recovery exercise. No development points added; all 20 findings remain open, no native performance or new runtime test result.

## Findings and maintenance

- Low: historical R0 handoff, preapproval design brief, PNG pending notes and prior recovery-test expectations were potentially confusing. Preserve historical numbers and wording as historical evidence but add clear current-status pointers and correct the next-test expectations.
- Medium: development weights remain provisional, Figma editable authoring not established, future editable design recovery needs repository-backed exports or source artifacts rather than a URL alone. Track these through D1 and approval gates; no paid plan or export assumption.
- Advisory: live GitHub reports main unprotected and audited commit unsigned. Corroborated in this turn. These are governance risks, not a demonstrated compromise. Recommend reviewing branch protection and signed commits with owner; no settings changed, no signing claim.
- Continue D1-01 with a free, verified editable authoring workflow. Use provisional RENTinMOTION and archived reference, same fictional scenario. Record editable design source and visual exports plus digest/provenance at each accepted concept checkpoint, or explicitly disclose export limitations. D1-04 remains owner selection gate.

No changes to scope, weighting, name approval, application source, showcase, account permissions or release status. Future independent recovery exercises should validate the current live state, not hard-code this historical percentage or pending obligations.
