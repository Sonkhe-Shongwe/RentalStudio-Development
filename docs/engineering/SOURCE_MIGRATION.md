# M0 | Source import (owner-local)

The destination was initialized with documentation only. Import the pinned source commit and its complete reachable history with ordinary Git, not an archive or manual file copy. The destination main bootstrap commit and upstream main have unrelated histories; a merge preserves both. The old repository stays read-only. Only the source main history is required for M0; other upstream branches/tags may be retained locally and imported later if needed.

Before pushing, disable Actions temporarily in the **development repository only** (Settings > Actions > General > Disable actions), or obtain owner permission for the copied workflow's automatic CI. This prevents unexpected run consumption. Do not change showcase settings.

Run in a new parent directory on Windows PowerShell with Git installed and authenticated (e.g. Git Credential Manager). Do not run in an existing working copy.

```powershell
git clone https://github.com/Sonkhe-Shongwe/RentalStudio-Development.git
if ($LASTEXITCODE -ne 0) { throw "Clone failed" }
Set-Location RentalStudio-Development
git remote add upstream https://github.com/Sonkhe-Shongwe/VehicleRentalSystem.git
git fetch upstream main
if ($LASTEXITCODE -ne 0) { throw "Fetch failed" }
$baseline = "5a40c597096024e15041d9354e65f659da012eea"
git cat-file -e "$baseline^{commit}"
if ($LASTEXITCODE -ne 0) { throw "Pinned source missing" }
if ((git rev-parse "$baseline^{tree}") -ne "fe64e3c481d41e5db0393c635289e90362fe82db") { throw "Wrong source tree" }
git merge --no-edit --allow-unrelated-histories $baseline
if ($LASTEXITCODE -ne 0) { throw "Merge stopped; do not push until reviewed" }
git merge-base --is-ancestor $baseline HEAD
if ($LASTEXITCODE -ne 0) { throw "Upstream ancestry missing" }
$changed = @(git diff --name-status $baseline HEAD)
if ($LASTEXITCODE -ne 0) { throw "Diff failed" }
$changed
if (@($changed | Where-Object { $_ -notmatch '^A\s+' }).Count -ne 0) { throw "Original source differs; stop and review" }
git status --short
if (@(git status --porcelain).Count -ne 0) { throw "Working tree not clean" }
git push origin main
if ($LASTEXITCODE -ne 0) { throw "Push failed" }
git rev-parse HEAD
```

Review the diff: only newly added continuity documents should appear. Never force-push. Send the final HEAD or report the exact error. On resume, verify destination remote ancestry and compare source tree entries (mode, SHA and path) with the upstream baseline, then update the state. Preserve binary media, assets, credits and old source files. Do not claim application tests passed at destination until tested. Re-enable Actions only when appropriate. If the upstream moves, retain the pinned commit unless an explicit baseline update is agreed.
