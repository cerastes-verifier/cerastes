#!/usr/bin/env python3
"""V-A (2)'s list, by T-A's rule (`S/il-analyst-a-report-1.md`, section 5): a program (self-test case) whose base Viper
has a method `f_*` with an `ensures` conjunct `... ==> true` (a dropped block site).  With a body: V-A (2); without:
V-A (1).  Each line of the lists is followed, in the printed table only, by the methods and their counts of dropped
conjuncts and of return rows under `false` (`assert false ==> ` / `assert (false && `).
usage: va_list.py <vpr dir> <self-test dir> <lists dir>"""
import re
import sys
from pathlib import Path

POST = re.compile(r" ==> true(?=\)|$)")
ROW = re.compile(r"^\s*assert (false ==> |\(false && )")


def sites(text):
    """[(method, has body, dropped conjuncts, rows under false)] of the f_* methods that drop a site"""
    methods, cur = [], None
    for line in text.split("\n"):
        if line.startswith("method "):
            cur = {"name": line[7:].split("(")[0], "post": 0, "rows": 0, "body": False}
            methods.append(cur)
        elif cur is None:
            continue
        elif line.startswith("  ensures "):
            cur["post"] += len(POST.findall(line))
        elif line == "{":
            cur["body"] = True
        elif ROW.match(line):
            cur["rows"] += 1
    return [(m["name"], m["body"], m["post"], m["rows"]) for m in methods if m["name"].startswith("f_") and m["post"]]


def scan(directory, key):
    found = {}
    for f in sorted(directory.rglob("*.vpr")):
        rows = sites(f.read_text())
        if rows:
            found.setdefault(key(f.relative_to(directory).as_posix()), []).extend(rows)
    return found


def program(rel):
    return re.sub(r"\.c(?:\+\+)?\w*\.vpr$", "", rel)


def main():
    if len(sys.argv) != 4:
        print(__doc__)
        return 2
    vpr, st, lists = map(Path, sys.argv[1:])
    lists.mkdir(parents=True, exist_ok=True)
    found, cases = scan(vpr, program), scan(st, lambda r: r)
    (lists / "va-list.txt").write_text("".join(k + "\n" for k in sorted(found)))
    (lists / "va-selftest.txt").write_text("".join(k + "\n" for k in sorted(cases)))
    for label, table in (("programs", found), ("self-test cases", cases)):
        print(f"{label}: {len(table)}  without a body (V-A (1)): {sum(any(not r[1] for r in v) for v in table.values())}")
        for k, v in sorted(table.items()):
            print(f"  {k}: " + ", ".join(sorted({f'{n} body={b} dropped={p} false-rows={r}' for n, b, p, r in v})))
    return 0


if __name__ == "__main__":
    sys.exit(main())
