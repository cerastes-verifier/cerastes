#!/usr/bin/env python3
"""Checks of the consolidated internal/handoff.md against the file before it (git 9b785a0a):
1. the headings sections 1 to 8 and 4.1 to 4.4 exist;
2. every test file name, internal/pending or build path and question number of the OLD section 3 occurs in the new
   handoff, in the M4.5e2 plan or in plan.md; what occurs in none is printed (to be restored or explained);
3. every question number that plan.md, the M4.5e2 plan and the agent files cite is at most 467 and, if it is not
   written out in the new handoff, lies inside the digested range 1 to 443;
4. line counts."""
import re
import subprocess
import sys
from pathlib import Path

REPO = Path("/Users/mattborland/Documents/cerastes/cerastes")
OLD_REV = "9b785a0a"
PLAN = REPO / ".claude/plans/m4-5e2-pointer-arithmetic-and-heap-arrays.md"

old = subprocess.run(["git", "-C", str(REPO), "show", f"{OLD_REV}:internal/handoff.md"], check=True,
                     capture_output=True, text=True).stdout
new = (REPO / "internal/handoff.md").read_text(encoding="utf-8")
plan = PLAN.read_text(encoding="utf-8")
planmd = (REPO / "plan.md").read_text(encoding="utf-8")
status = (REPO / "internal/status.md").read_text(encoding="utf-8")


def section(text, start, end):
    a = text.index(start)
    b = text.index(end, a) if end else len(text)
    return text[a:b]


old3 = section(old, "\n## 3. Open notes", "\n## 4. Session plans")
new3 = section(new, "\n## 3. Open notes", "\n## 4. Session plans")

problems = 0
for h in ["## 1. State", "## 2. Owner steps", "## 3. Open notes", "## 4. Session plans", "### 4.1 ", "### 4.2 ",
          "### 4.3 ", "### 4.4 ", "## 5. Known gaps carried", "## 6. Process notes", "## 7. Acceptance",
          "## 8. Questions for the owner"]:
    if new.count("\n" + h) != 1:
        print("HEADING missing or repeated:", h)
        problems += 1

FILE_RE = re.compile(r"\b[A-Za-z0-9_{},]+(?:[A-Za-z0-9_]+)\.(?:c|cpp|vpr|py|md|sh|inc)\b")
PATH_RE = re.compile(r"(?:internal/pending|build)/[A-Za-z0-9_./{}*,-]+")
QRUN_RE = re.compile(r"[Qq]uestions?\s+((?:\d{1,3}(?:\s*(?:,|and|to|–|-)\s*)?)+)")


def questions(text):
    out = set()
    for m in QRUN_RE.finditer(text):
        run = m.group(1)
        nums = [int(x) for x in re.findall(r"\d{1,3}", run)]
        out.update(nums)
        for a, b in re.findall(r"(\d{1,3})\s*(?:to|–)\s*(\d{1,3})", run):
            if int(a) < int(b) <= int(a) + 60:
                out.update(range(int(a), int(b) + 1))
    return out


everywhere = new + "\n" + plan + "\n" + planmd
for label, rx in (("file", FILE_RE), ("path", PATH_RE)):
    items = sorted(set(rx.findall(old3)))
    missing = [x for x in items if x.rstrip(".,") not in everywhere]
    print(f"{label}s in the old section 3: {len(items)}; in none of the new handoff, the plan, plan.md: {len(missing)}")
    for x in missing:
        print("   ", x)
q_old3 = questions(old3)
q_have = questions(everywhere)
missing_q = sorted(q for q in q_old3 if q not in q_have)
print(f"question numbers in the old section 3: {len(q_old3)}; cited nowhere in the new handoff, the plan or plan.md: {missing_q}")

cited = set()
for p in [REPO / "plan.md", PLAN, *sorted((REPO / ".claude/agents").glob("*.md"))]:
    cited |= questions(p.read_text(encoding="utf-8"))
q_new = questions(new)
too_big = sorted(q for q in cited if q > 467)
not_written = sorted(q for q in cited if q not in q_new and q > 443)
print(f"question numbers cited by plan.md, the plan and the agent files: {len(cited)}; above 467: {too_big}; "
      f"above 443 and not written out in the new handoff: {not_written}")
if too_big or not_written:
    problems += 1
if f"git show {OLD_REV}:internal/handoff.md" not in new:
    print("the new handoff does not name the file before the consolidation")
    problems += 1

print("lines: handoff", len(old.split("\n")), "->", len(new.split("\n")), "; section 3", len(old3.split("\n")), "->",
      len(new3.split("\n")), "; status.md", len(status.split("\n")), "; plan.md", len(planmd.split("\n")))
sys.exit(1 if problems else 0)
