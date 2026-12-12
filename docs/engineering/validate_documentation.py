"""Zero-cost tracked-document validation; run from a complete Git checkout."""
import argparse
import json
import posixpath
import re
import subprocess
from pathlib import Path
from urllib.parse import unquote, urlsplit

def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT)

ROOT = Path(__file__).resolve().parents[2]

def validate(ref=None):
    errors = []
    def check(condition, message):
        if not condition:
            errors.append(message)
    if ref:
        names = set(git("ls-tree", "-r", "--name-only", "-z", ref).decode().split("\0")) - {""}
        def read(name):
            return git("show", f"{ref}:{name}")
    else:
        names = set(git("ls-files", "-z").decode().split("\0")) - {""}
        def read(name):
            return (ROOT / name).read_bytes()
    directories = {posixpath.dirname(n) for n in names}
    for directory in list(directories):
        while directory:
            directories.add(directory)
            directory = posixpath.dirname(directory)
    def text(name):
        return read(name).decode("utf-8")
    def obj(name):
        return json.loads(text(name))
    state = obj("CONTINUATION_STATE.json")
    check(state.get("schema_version") == 2, "Expected current state schema 2")
    required = {"checkpoint", "next_task", "active_context", "weighted_progress",
                "destination_ci", "approval_gate", "reference_manifest", "historical_state"}
    check(required <= state.keys(), "Missing current state fields")
    raw = text("CONTINUATION_STATE.json")
    check(len(raw) <= 12000 and len(raw.splitlines()) <= 250, "Live state exceeds maintenance target")
    manifest = obj(state["reference_manifest"])
    archive = obj(state["historical_state"]["path"])
    historical = manifest["references"]
    current = state["references"]
    for label, paths in (("historical", historical), ("current", current)):
        check(len(paths) == len(set(paths)), f"Duplicate {label} paths")
        check(set(paths) <= names, f"Missing {label} references: {sorted(set(paths)-names)}")
    check(set(historical) == set(archive["references"]), "Historical manifest differs from archived state")
    check(read(state["historical_state"]["path"]) ==
          git("show", state["historical_state"]["source"] + ":CONTINUATION_STATE.json"),
          "Archived state differs from original pinned Git bytes")
    active = state["active_context"]
    paths = active["entry"] + active["current_task"] + active["acceptance"]
    check(set(paths) <= names and set(paths) <= set(current), "Active context is not fully referenced")
    progress = obj(state["weighted_progress"]["report"])
    checks = [c for phase in progress["phases"] for c in phase["checks"]]
    check(len({c["id"] for c in checks}) == len(checks), "Duplicate check IDs")
    total = sum(c["weight"] for c in checks)
    earned = sum(c["weight"] for c in checks if c["status"] == "accepted")
    w = state["weighted_progress"]
    check(total == progress["weights_total"] == w["total_points"] and
          earned == progress["earned_points"] == w["earned_points"], "Weighted totals disagree")
    check(abs(w["overall_percent"] - 100 * earned / total) < 0.0001 and
          abs(progress["overall_percent"] - 100 * earned / total) < 0.0001,
          "Overall percent disagrees")
    phase = next(p for p in progress["phases"] if p["id"] == w["current_phase"])
    pe = sum(c["weight"] for c in phase["checks"] if c["status"] == "accepted")
    pt = sum(c["weight"] for c in phase["checks"])
    check((pe, pt) == (w["phase_earned"], w["phase_total"]) and
          abs(w["phase_percent"] - 100 * pe / pt) < 0.0001, "Phase totals disagree")
    next_id = state["next_task"]["id"]
    check(any(c["id"] == next_id and c["status"] != "accepted" for c in checks),
          "Next task is absent or already accepted")
    mirror = text("docs/engineering/DEVELOPMENT_PROGRESS.md").splitlines()
    for c in checks:
        rows = [l for l in mirror if l.startswith(f"| {c['id']} |")]
        check(len(rows) == 1 and f"| {c['weight']} |" in rows[0] and
              f"| {c['status']} |" in rows[0], f"Progress mirror mismatch: {c['id']}")
    ci = state["destination_ci"]
    ev = obj(ci["evidence"])
    check(ci["source"] == ev.get("source") and ci["run_id"] == ev.get("run_id", ev.get("run")),
          "CI evidence source or run mismatch")
    check(ci["evidence"] in names and ci["evidence"] in current, "Missing current CI reference")
    count = 0
    docs = sorted(n for n in names if n.endswith(".md"))
    pattern = re.compile(r"!?\[[^\]]*\]\(([^)\s]+)\)")
    for name in docs:
        for match in pattern.finditer(text(name)):
            target = urlsplit(match.group(1))
            if target.scheme or target.netloc or not target.path:
                continue
            dest = posixpath.normpath(posixpath.join(posixpath.dirname(name), unquote(target.path)))
            count += 1
            check(dest in names or dest in directories, f"Broken relative link: {name} -> {dest}")
    if errors:
        raise SystemExit("\n".join(errors))
    print(f"Documentation PASS: {len(docs)} Markdown files, {count} relative paths; "
          f"{len(historical)} historical and {len(current)} current references; "
          f"{len(checks)} checks, {earned}/{total} accepted; CI {ci['run_id']}; "
          f"{len(raw)} state characters. External links/anchors and live CI freshness not checked.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--ref", help="Optional immutable Git revision")
    validate(parser.parse_args().ref)
