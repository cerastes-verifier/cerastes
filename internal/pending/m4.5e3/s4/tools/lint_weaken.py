"""Each new rule of this round switched off (or widened) in a copy of scripts/ must turn a test red.  Four copies, one rule each at a time."""
import pathlib, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import queue
W_ = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3")
ROOT = W_ / "build/m4.5e3/s4/lint-owner2/weaken"
orig = (W_ / "scripts/lint_viper.py").read_text()
R = [
    ("control", "def lint_wf_witness(", "def lint_wf_witness("),
    ("framing rule off", "def leaf_framing_row_problem(rest: str, ctx: WfContext, permission: bool = False) -> str | None:", "def leaf_framing_row_problem(*_a):\n    return None\ndef _u1(rest, ctx, permission):"),
    ("B1 unread leaf", "if len(unread) == 1 and key.path not in unread:", "if False:"),
    ("B1 first set (last instead)", "                framed.setdefault(b, k)\n", "                framed[b] = k\n"),
    ("B2 disjuncts not read", "bad = next((d for d in _or_parts(consequent) if not any(_site_frames(d, s, slot, read_type, ctx) for s in mine)), None)", "bad = None"),
    ("B2 a disjunct with any site is enough", "bad = next((d for d in _or_parts(consequent) if not any(_site_frames(d, s, slot, read_type, ctx) for s in mine)), None)",
     "bad = None if any(_site_frames(d, s, slot, read_type, ctx) for d in _or_parts(consequent) for s in mine) else _or_parts(consequent)[0]"),
    ("permission rows not identified", "if not (permission and span in conclusion) or _squash(consequent) == \"false\":", "if True:"),
    ("binder-free place test", "or not all(_place_test(d, ctx.ref_formals) for d in _or_parts(consequent)):", ":"),
    ("place sides may be equal", "len(sides) == 2 and sides[0] != sides[1] and", "len(sides) == 2 and"),
    ("guard not compared", "if mine is not None and mine == theirs:", "if True:"),
    ("guarded site without guard", "        if site.guard is None:\n            if disjunct == _strip_wrap(expected):", "        if True:\n            if disjunct == _strip_wrap(expected):"),
    ("ghost names any load", "def _ghost_names_load(ghost: str, load: str, state: str, numbers: set[int]) -> bool:", "def _ghost_names_load(*_a):\n    return True\ndef _u2(ghost, load, state, numbers):"),
    ("ghost load state", "if m is None or m.group(\"state\") != state:", "if m is None:"),
    ("S3 either clause kind", "clauses = [c for c, st in ((\"requires\", \"pre\"), (\"ensures\", \"post\")) if st in states]", "clauses = [\"requires\", \"ensures\"]"),
    ("global type", "if ctx.global_types.get(g.group(\"g\")) != read_type:", "if False:"),
    ("garray sites off", "out.append(LeafSite(clause, \"garray\",", "(lambda *_: None)(LeafSite(clause, \"garray\","),
    ("conjunction depth", "        if len(conjuncts) > 1:\n            for c in conjuncts:", "        if len(conjuncts) > 1:\n            for c in conjuncts[:1]:"),
    ("S2 witness off", "def lint_wf_witness(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:", "def lint_wf_witness(*_a):\n    return\ndef _u3(src, decls, add):"),
    ("offset count unwrapped", "(r[\"off_raw\"], r[\"count_raw\"]))", "(r[\"off_raw\"], r[\"count\"]))"),
    ("offset tests not read", "if t in gate and re.match(rf\"^&&\\(.*?<=offset_of", "if False and re.match(rf\"^&&\\(.*?<=offset_of"),
    ("offset shape lines not read", "if not any(pre.endswith(f\"((offset_of({x})+{kr})+{cr})\") for kr, cr in ranges.values()):", "if False:"),
]
CLASSES = ["LeafQuantifierTests", "LeafWfTests", "LeafFramingRealTests", "LeafOffsetRealTests"]
copies = queue.Queue()
for i in range(4):
    d = ROOT / f"c{i}" / "scripts"
    if d.exists():
        shutil.rmtree(d)
    shutil.copytree(W_ / "scripts", d, ignore=shutil.ignore_patterns("__pycache__"))
    for link in ("internal", "src", "include", "tests", "doc", "third_party"):
        if not (d.parent / link).exists():
            (d.parent / link).symlink_to(W_ / link)
    copies.put(d)

def one(item):
    name, old, new = item
    if orig.count(old) != 1:
        return f"{name}: BAD PATTERN ({orig.count(old)} times)"
    d = copies.get()
    try:
        (d / "lint_viper.py").write_text(orig.replace(old, new))
        r = subprocess.run(["nice", "-n", "10", sys.executable, "test_lint_viper.py", *CLASSES], cwd=d, capture_output=True, text=True, timeout=900)
        last = [l for l in r.stderr.splitlines() if l.startswith(("FAILED", "OK", "Ran"))]
        return f"{name}: {'RED' if r.returncode else 'GREEN'} {last}"
    finally:
        copies.put(d)

with ThreadPoolExecutor(4) as ex:
    for line in ex.map(one, R):
        print(line, flush=True)
