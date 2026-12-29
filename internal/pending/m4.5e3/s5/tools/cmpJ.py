#!/usr/bin/env python3
"""cmpJ.py <name>: the V-0 verdict of the proof S/<name> (proofJ.sh) against S15's baseline S/base (a link; read only).

Viper and maps: every baseline file is there and identical; new files are allowed.  Self-test files: the same (ALLOW_ST="a b" names files that may
differ).  Refusals: identical, but for the text-only list (same exit status and the same (line, tag) rows) and F-4 (retired: only in the baseline).
Paths of both trees and their frozen binaries are normalized.  The baseline's checkouts: BASE_ROOT (several separated by ":": the one the
regeneration ran in and the one the binaries were built in), else the "from <dir>" of S/frozen/base/README.
Writes S/<name>/verdict.txt; exit 0 only on PASS."""
import os
import re
import sys
from pathlib import Path

W = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3"
S = os.environ.get("CMPJ_S", W + "/build/m4.5e3/s5")
os.environ["TMPDIR"] = S + "/tmp"
TEXT_ONLY = ("const_stat_struct_reject_quantifier", "forall_reject_base_loaded", "forall_reject_old_argument",
             "reject_pure_forall_argument_reads_memory")
RETIRED = ("forall_reject_argument_reads_memory", "forall_reject_argument_cell_by_name")

if len(sys.argv) != 2:
    sys.exit(__doc__)
name = sys.argv[1]
new = Path(S) / name
base = Path(S) / "base"
new_bin = str(Path(S) / "frozen" / name)
base_bin = str((Path(S) / "frozen" / "base").resolve())
base_roots = [r for r in os.environ.get("BASE_ROOT", "").split(":") if r]
if not base_roots:
    m = re.search(r" from (\S+)", (Path(S) / "frozen" / "base" / "README").read_text())
    base_roots = [m.group(1)] if m else []
if not base_roots:
    sys.exit("cmpJ: set BASE_ROOT to the checkout of the baseline's binaries")
new_roots = [os.environ.get("NEW_ROOT", W)]


def normal(text: str, bin_dir: str, roots: list[str]) -> str:
    text = text.replace(bin_dir, "@BIN@")
    for root in sorted(roots, key=len, reverse=True):
        text = text.replace(root, "@WT@")
    text = text.replace("@WT@/build/", "@BIN@/")
    text = re.sub(r"[^\s\"']*/tmp/[A-Za-z0-9_.-]+", "@TMP@", text)
    return re.sub(r"\b\d+\.\d+ ?s\b", "T", text)


def files(top: Path) -> dict[str, Path]:
    return {p.relative_to(top).as_posix(): p for p in top.rglob("*") if p.is_file() and p.name not in ("MANIFEST", ".regen.lock")}


report: list[str] = []
bad: list[str] = []


def compare(kind: str, allow: set[str]) -> None:
    a, b = files((base / kind).resolve()), files(new / kind)
    differ = []
    for n in sorted(set(a) & set(b)):
        ta = normal(a[n].read_bytes().decode("latin-1"), base_bin, base_roots)
        tb = normal(b[n].read_bytes().decode("latin-1"), new_bin, new_roots)
        if ta != tb:
            differ.append(n)
    only_base = sorted(set(a) - set(b))
    only_new = sorted(set(b) - set(a))
    report.append(f"{kind}: {len(a)} baseline, {len(b)} new, {len(set(a) & set(b))} compared, {len(differ)} differ, "
                  f"{len(only_base)} only in the baseline, {len(only_new)} only new")
    report.extend(f"  only new {n}" for n in only_new[:60])
    bad.extend(f"{kind}: differs {n}" for n in differ if n not in allow)
    bad.extend(f"{kind}: missing {n}" for n in only_base)


def rows(text: str) -> list[tuple[str, str]]:
    return re.findall(r"line (\d+): (?:error|catastrophic error) #(\S+?):", text) + re.findall(r":(\d+): error: ([a-z-]+):", text)


def status(text: str) -> str:
    m = re.search(r"^# exit (-?\d+)$", text, re.M)
    return m.group(1) if m else "?"


def stem(n: str) -> str:
    return n.split("__")[-1].split(".")[0]


def refusals() -> None:
    a, b = files((base / "rej-out").resolve()), files(new / "rej-out")
    text_only, other = [], []
    for n in sorted(set(a) & set(b)):
        # the first line is the command (the binary's path)
        ta = normal(a[n].read_text(errors="replace").split("\n", 1)[1], base_bin, base_roots)
        tb = normal(b[n].read_text(errors="replace").split("\n", 1)[1], new_bin, new_roots)
        if ta == tb:
            continue
        if stem(n) in TEXT_ONLY and status(ta) == status(tb) and rows(ta) == rows(tb) and rows(ta):
            text_only.append(n)
        else:
            other.append(n)
    only_base = sorted(set(a) - set(b))
    only_new = sorted(set(b) - set(a))
    report.append(f"rej-out: {len(a)} baseline, {len(b)} new, {len(set(a) & set(b))} compared, {len(text_only)} differ in text only (listed), "
                  f"{len(other)} differ otherwise, {len(only_base)} only in the baseline, {len(only_new)} only new")
    report.extend(f"  text only {n}" for n in text_only)
    report.extend(f"  only new {n}" for n in only_new[:60])
    report.extend(f"  retired {n}" for n in only_base if stem(n) in RETIRED)
    bad.extend(f"rej-out: differs {n}" for n in other)
    bad.extend(f"rej-out: missing {n}" for n in only_base if stem(n) not in RETIRED)


compare("vpr", set())
compare("st", set(os.environ.get("ALLOW_ST", "").split()))
refusals()
for line in (new / "steps.txt").read_text().split("\n"):
    if line.startswith(("st ", "regen ", "stlint ", "vlint ", "headers ", "rejtexts ")) and " rc=0 " not in line:
        bad.append("step: " + line)
report.append("steps:")
report.extend("  " + x for x in (new / "steps.txt").read_text().split("\n") if x)
report.append("VERDICT: PASS" if not bad else f"VERDICT: FAIL ({len(bad)})")
report.extend("  " + x for x in bad[:80])
(new / "verdict.txt").write_text("\n".join(report) + "\n")
print("\n".join(report))
sys.exit(1 if bad else 0)
