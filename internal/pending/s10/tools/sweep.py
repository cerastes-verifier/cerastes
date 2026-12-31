#!/usr/bin/env python3
"""S10's bench over a grid: fill a template's `@NAME@` holes from a table and attack every variant (attack.py).

    sweep.py <template> <table> [--out <dir>] [attack.py's options]

The table is TSV with a header line that names the holes, one variant a row; or one `NAME: a | b | c` line a hole, for the
full grid.  Lines that start with `#` and empty lines are skipped.  `@NL@` in a value is a newline.  Columns that are no
holes: `name` (a label), `expect` (every mode), `expect-c23`, `expect-c++20`: `verified`, `error`, `error <cat>[,<cat>]` or
`refused`; an empty cell expects nothing.
"""

from __future__ import annotations

import argparse
import collections
import concurrent.futures
import itertools
import re
import sys
from pathlib import Path

# no __pycache__ beside the tools: the evaluators' `git status` must show their own files alone
sys.dont_write_bytecode = True
import attack

HOLE = re.compile(r"@([A-Za-z_][A-Za-z0-9_]*)@")
EXPECT_COLUMNS = ("expect", "expect-c23", "expect-c++20")
_GRID = re.compile(r"^([A-Za-z_][A-Za-z0-9_+-]*):(.*)$")


class TableError(Exception):
    pass


def parse_table(text: str) -> list:
    """The variants: a list of {column: value}."""
    lines = [line for line in text.split("\n") if line.strip() and not line.startswith("#")]
    if not lines:
        raise TableError("the table is empty")
    grid = [_GRID.match(line) for line in lines]
    if all(grid) and "\t" not in lines[0]:
        names = [m.group(1) for m in grid]
        values = [[v.strip() for v in m.group(2).split(" | ")] for m in grid]
        if len(set(names)) != len(names):
            raise TableError("a hole is named twice")
        return [dict(zip(names, combination)) for combination in itertools.product(*values)]
    names = [n.strip() for n in lines[0].split("\t")]
    if len(set(names)) != len(names):
        raise TableError("a column is named twice")
    rows = []
    for number, line in enumerate(lines[1:], start=2):
        cells = line.split("\t")
        if len(cells) != len(names):
            raise TableError(f"row {number} has {len(cells)} cells, the header {len(names)}")
        rows.append(dict(zip(names, (c.strip() for c in cells))))
    if not rows:
        raise TableError("the table has a header and no row")
    return rows


def fill(template: str, row: dict) -> str:
    holes = set(HOLE.findall(template))
    columns = set(row) - {"name", *EXPECT_COLUMNS}
    if holes - columns:
        raise TableError(f"no column for the holes {', '.join(sorted(holes - columns))}")
    if columns - holes:
        raise TableError(f"no hole for the columns {', '.join(sorted(columns - holes))}")
    return HOLE.sub(lambda m: row[m.group(1)].replace("@NL@", "\n"), template)


def mismatches(case: "attack.Case", row: dict) -> list:
    out = []
    for v in case.verifies:
        want = row.get(f"expect-{v.mode}") or row.get("expect") or ""
        if not want:
            continue
        outcome, _, categories = want.partition(" ")
        got_categories = set(v.categories)
        if v.outcome != outcome or (categories and set(categories.replace(" ", "").split(",")) != got_categories):
            out.append(f"{v.mode} expected {want}")
    return out


def variant_line(label: str, row: dict, case: "attack.Case", wrong: list) -> str:
    values = " ".join(f"{k}={attack.short(v, 28)}" for k, v in row.items() if k not in EXPECT_COLUMNS and k != "name")
    verdicts: dict = {}
    for v in case.verifies:
        text = v.outcome if v.outcome == "verified" else f"{v.outcome} {attack.short(v.detail, 70)}"
        verdicts.setdefault(text, []).append(v.mode)
    parts = [label, values]
    parts += [f"{' '.join(modes)}: {text}" for text, modes in verdicts.items()]
    summary = attack.summary_line(case)
    parts.append(summary.replace("SUMMARY: ", "").replace("!!! ", ""))
    for v in case.verifies:
        if v.lint and v.lint != "clean":
            parts.append(f"lint {v.mode}: {attack.short(v.lint, 90)}")
        if v.internal_note:
            parts.append(f"INTERNAL NOTE {v.mode}")
    if wrong:
        parts.append("MISMATCH: " + ", ".join(wrong))
    loud = summary.startswith("!!!") or any(v.internal_note for v in case.verifies)
    mark = "!!! " if loud else "?? " if wrong or case.failed_tool() else ""
    return mark + " | ".join(parts)


def main(argv: "list | None" = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("template", type=Path)
    parser.add_argument("table", type=Path)
    attack.add_options(parser)
    opts = parser.parse_args(attack.join_verify_options(sys.argv[1:] if argv is None else argv))
    attack.finish_options(parser, opts)
    stem = re.sub(r"\.(in|tmpl)$", "", opts.template.name)
    suffix = Path(stem).suffix
    if suffix not in (".c", ".cpp"):
        parser.error("the template's name ends in .c or .cpp, or in .c.in, .cpp.tmpl and so on")
    try:
        template = opts.template.read_text()
        rows = parse_table(opts.table.read_text())
        sources = [fill(template, row) for row in rows]
    except (OSError, TableError) as error:
        parser.error(str(error))
    out = Path(opts.out) if opts.out else attack.default_out(opts.template) / f"sweep-{Path(stem).stem}"
    out = out.resolve()
    variants = out / "variants"
    variants.mkdir(parents=True, exist_ok=True)
    labels = [f"v{i:03d}" for i in range(1, len(rows) + 1)]
    for label, source in zip(labels, sources):
        (variants / f"{label}{suffix}").write_text(source)
    # a quoted include of the template's directory must still be found
    for header in opts.template.resolve().parent.glob("*.h"):
        (variants / header.name).write_bytes(header.read_bytes())
    print(f"sweep: {len(rows)} variants of {opts.template.name}, {opts.jobs} at once; files under {out}", flush=True)

    def one(pair: tuple) -> "attack.Case":
        label = pair[0]
        return attack.attack_case(variants / f"{label}{suffix}", out / "cases" / label, opts)

    counts: collections.Counter = collections.Counter()
    loud, odd, bad = [], [], False
    lines = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=opts.jobs) as pool:
        for label, row, case in zip(labels, rows, pool.map(one, zip(labels))):
            wrong = mismatches(case, row)
            tag = row.get("name")
            line = variant_line(f"{label} {tag}" if tag else label, row, case, wrong)
            lines.append(line)
            print(line, flush=True)
            counts[attack.summary_line(case).replace("SUMMARY: ", "").replace("!!! ", "")] += 1
            if line.startswith("!!! "):
                loud.append(label)
            if wrong or case.failed_tool():
                odd.append(label)
            bad = bad or case.failed_tool()
    totals = [f"{n:4d}  {summary}" for summary, n in counts.most_common()]
    totals.append(f"loud (VERIFIED + ..., lint refused, internal note): {' '.join(loud) if loud else 'none'}")
    totals.append(f"mismatch or tool failure: {' '.join(odd) if odd else 'none'}")
    print("\n".join(totals))
    (out / "table.txt").write_text("\n".join(lines + totals) + "\n")
    return 3 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
