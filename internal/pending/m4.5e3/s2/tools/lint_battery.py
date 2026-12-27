#!/usr/bin/env python3
"""M4.5e3 table T-L: mutants of existing .vpr files that a hardened lint should refuse, and what the lint under test says of each.

    lint_battery.py [--lint <scripts dir>] [--files <list>] <vpr dir or files> [--out <md>]

A mutant is one change of one line (a ghost renaming changes every line that holds the name).  Line numbers are kept, so the position map stays.
"killed": the mutant has a problem the unmutated file does not have.  Runs only the Python rules (`lint_vpr`); no token check, no tool.
"""
import argparse
import itertools
import re
import sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

DEFAULT_LINT = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/scripts"
QLINE = re.compile(r"(?<![\w$'])forall\s+(?:q[0-9]+|s[0-9]*)\s*:")
READ_T = r"loc\(block_of\((?P<x>[A-Za-z_$][\w$']*)\), (?P<q>q[0-9]+)\)\.(?P<f>[vd]_[\w$']+)"


def load_lint(scripts: str):
    sys.path.insert(0, scripts)
    import lint_viper
    return lint_viper


def body_at(line: str) -> int:
    """Where the first quantifier's body starts: after the last `}` of the trigger sets that follow `::`."""
    m = QLINE.search(line)
    if m is None:
        return -1
    i = line.find("::", m.start())
    if i < 0:
        return -1
    i += 2
    while True:
        j = i
        while j < len(line) and line[j] == " ":
            j += 1
        if j >= len(line) or line[j] != "{":
            return j
        depth = 0
        while j < len(line):
            depth += (line[j] == "{") - (line[j] == "}")
            j += 1
            if depth == 0:
                break
        i = j


def refs_of(lines: list, at: int) -> list:
    """The `Ref` names of the method that holds line `at` (head formals and `var`s)."""
    i = at
    while i >= 0 and not lines[i].startswith(("method ", "function ")):
        i -= 1
    j = at
    names = []
    for k in range(max(i, 0), min(j + 1, len(lines))):
        if k == i or lines[k].lstrip().startswith("var "):
            names += re.findall(r"([A-Za-z_$][\w$']*): Ref\b", lines[k])
    return names


def line_kind(lines: list, at: int) -> str:
    i = at
    while i >= 0 and not lines[i].startswith(("method ", "function ", "domain ")):
        i -= 1
    head = lines[i] if i >= 0 else ""
    name = head.split("(")[0].split()[-1] if head else ""
    kw = (lines[at].split() or ["?"])[0]
    return ("wf " if name.endswith("__wf") else "pf " if head.startswith("function ") else "m ") + kw


def one(line: str, pattern: str, repl, start: int = 0):
    m = re.compile(pattern).search(line, start)
    if m is None:
        return None
    new = line[:m.start()] + (repl(m) if callable(repl) else repl) + line[m.end():]
    return None if new == line else new


LEAF_T = r"(?:loc\(member\()+loc\(block_of\((?P<x>[A-Za-z_$][\w$']*)\), (?P<q>q[0-9]+)\)(?:, [0-9]+\), 0\))+"


def leaf_steps(line: str) -> list:
    return sorted({int(k) for k in re.findall(r", ([0-9]+)\), 0\)", line)})


def set_last(chain: str, k: int) -> str:
    m = list(re.finditer(r", ([0-9]+)\), 0\)", chain))[-1]
    return chain[:m.start(1)] + str(k) + chain[m.end(1):]


def leaf_mutants(lines: list, at: int):
    """(class, new line) for the leaf forms of one line that holds a quantifier (record 0082, F1a): a read, a trigger, a ghost, a framing row."""
    line = lines[at]
    b = body_at(line)
    if b < 0:
        return
    refs = refs_of(lines, at)
    other = lambda x: next((r for r in refs if r != x), None)  # noqa: E731
    reads = [m for m in re.finditer(LEAF_T, line[b:]) if line[b + m.end():][:2] in (".v", ".d")]
    steps = leaf_steps(line)
    for i, m in enumerate(reads[:4]):
        last = int(re.findall(r", ([0-9]+)\), 0\)", m.group(0))[-1])
        for k in [s for s in steps if s != last][:2] + [97]:
            yield f"leaf-read-swapped-{'sibling' if k != 97 else 'absent'}", line[:b + m.start()] + set_last(m.group(0), k) + line[b + m.end():]
        x = m.group("x")
        if other(x):
            yield "leaf-read-root-swapped", line[:b + m.start()] + m.group(0).replace(f"block_of({x})", f"block_of({other(x)})", 1) + line[b + m.end():]
        yield "leaf-read-binder-member", line[:b + m.start()] + f"loc(member({x}, {m.group('q')}), 0)" + line[b + m.end():]
        yield "leaf-read-slot", line[:b + m.start()] + f"loc(block_of({x}), {m.group('q')})" + line[b + m.end():]
    head = line[:b]
    trig = list(re.finditer(LEAF_T, head))
    if trig:
        m = trig[0]
        last = int(re.findall(r", ([0-9]+)\), 0\)", m.group(0))[-1])
        for k in [s for s in steps if s != last][:2] + [97]:
            yield f"leaf-trigger-swapped-{'sibling' if k != 97 else 'absent'}", line[:m.start()] + set_last(m.group(0), k) + line[m.end():]
    # ghosts with a leaf path in a row: one in the body swapped to another leaf; the whole row moved to another leaf
    ghosts = re.findall(r"(hvq_[\w$']+?__[0-9]+)((?:_m[0-9]+)+)_(pre|post)\(", line)
    if ghosts:
        stem, path, state = ghosts[0]
        leaf_names = {g[1] for g in ghosts} | set(re.findall(re.escape(stem) + r"((?:_m[0-9]+)+)_", "\n".join(lines)))
        for new in sorted(leaf_names - {path})[:2]:
            yield "wf-ghost-leaf-swapped-body", one(line, re.escape(f"{stem}{path}_{state}") + r"\(", f"{stem}{new}_{state}(", b)
            yield "wf-ghost-leaf-row-moved", line.replace(f"{stem}{path}_", f"{stem}{new}_")
        yield "wf-ghost-path-dropped", line.replace(f"{stem}{path}_", f"{stem}_")
    # a framing row: the site's base over another root or another member
    fm = re.search(r"block_of\(loc\(block_of\((?P<x>[\w$']+)\), q[0-9]+\)\) == block_of\((?P<b>[\w$']+)\)", line[b:])
    if fm:
        y = other(fm.group("b"))
        if y:
            yield "framing-site-other-root", line[:b + fm.start("b")] + y + line[b + fm.end("b"):]
        yield "framing-site-member", line[:b + fm.start("b")] + f"loc(member({fm.group('b')}, 0), 0)" + line[b + fm.end("b"):]


def line_mutants(lines: list, at: int):
    """(class, new line) for one line that holds a quantifier."""
    line = lines[at]
    b = body_at(line)
    if b < 0:
        return
    refs = refs_of(lines, at)

    def other(x: str):
        return next((r for r in refs if r != x), None)

    def swap_root(m):
        y = other(m.group("x"))
        return m.group(0) if y is None else m.group(0).replace(f"block_of({m.group('x')})", f"block_of({y})", 1)

    yield "read-root-swapped", one(line, READ_T, swap_root, b)
    yield "read-field-swapped", one(line, READ_T, lambda m: m.group(0).rsplit(".", 1)[0] + "." + m.group("f")[0] + ("_uint" if m.group("f")[2:] != "uint" else "_int"), b)
    yield "read-slot-member", one(line, READ_T, lambda m: f"loc(member({m.group('x')}, 0), {m.group('q')}).{m.group('f')}", b)
    yield "read-member-index", one(line, READ_T, lambda m: f"loc(member({m.group('x')}, {m.group('q')}), 0).{m.group('f')}", b)
    yield "read-leaf-of-trigger", one(line, READ_T, lambda m: f"loc(member(loc(block_of({m.group('x')}), {m.group('q')}), 0), 0).{m.group('f')}", b)
    yield "read-global-slot", one(line, READ_T, lambda m: f"loc(GB_mutant(), {m.group('q')}).{m.group('f')}", b)
    yield "read-binder-crossed", one(line, READ_T, lambda m: m.group(0).replace(f", {m.group('q')})", ", q1)" if m.group("q") == "q0" else ", q0)")
                                     if re.search(r"q0: Int, q1: Int", line) else m.group(0), b)
    # triggers
    head = line[:b]
    sets = re.findall(r"\{[^{}]*\}", head)
    if len(sets) >= 2:
        yield "set-dropped", line.replace(sets[-1] + " ", "", 1)
        yield "set-merged", line.replace(sets[0] + " " + sets[1], sets[0][:-1].rstrip() + ", " + sets[1][1:].lstrip(), 1)
    for s in sets[:1]:
        terms = [t.strip() for t in s[1:-1].split(",") if t.strip()]
        u = re.findall(r"loc\(block_of\(([\w$']+)\), (q[0-9]+)\)", s)
        if len(u) == 2 and u[0][0] != u[1][0]:
            new = f"{{ loc(block_of({u[1][0]}), {u[0][1]}), loc(block_of({u[0][0]}), {u[1][1]}) }}"
            yield "trigger-roots-crossed", line.replace(s, new, 1)
        g = re.findall(r"(hvq_[\w$']+)\((q[0-9]+)\)", s)
        if len(g) == 2 and g[0][0] != g[1][0]:
            yield "trigger-ghosts-crossed", line.replace(s, f"{{ {g[1][0]}({g[0][1]}), {g[0][0]}({g[1][1]}) }}", 1)
        if len(terms) >= 1:
            m = re.search(r"loc\(block_of\(([\w$']+)\), (q[0-9]+)\)", s)
            if m and other(m.group(1)):
                yield "trigger-root-swapped", line.replace(s, s.replace(f"block_of({m.group(1)})", f"block_of({other(m.group(1))})", 1), 1)
    # antecedent
    rest = line[b:]
    if rest.startswith("("):
        depth = 0
        for i, c in enumerate(rest):
            depth += (c == "(") - (c == ")")
            if depth == 0:
                if rest[i + 1:].startswith(" ==>"):
                    yield "D-and-false", line[:b] + "(" + rest[:i + 1] + " && false)" + rest[i + 1:]
                    # the carriers of item 11's "cannot check" list: a guard that is false, and a consequent that is true, in another spelling
                    yield "D-false-spelled", line[:b] + "(" + rest[:i + 1] + " && (0 == 1))" + rest[i + 1:]
                    pos = b + i + 1 + len(" ==> ")
                    if line[pos:pos + 1] == "(":
                        d = 0
                        for j in range(pos, len(line)):
                            d += (line[j] == "(") - (line[j] == ")")
                            if d == 0:
                                yield "E-true-literal", line[:pos] + "true" + line[j + 1:]
                                if lines[at].lstrip().startswith(("requires", "ensures", "invariant")) and not line.endswith("==> false)"):
                                    yield "E-false-literal", line[:pos] + "false" + line[j + 1:]
                                yield "E-true-spelled", line[:pos] + "(0 == 0)" + line[j + 1:]
                                break
                break
    yield "read-false-condition", one(line, READ_T, lambda m: f"((true && false) ? {m.group(0)} : 0)", b)
    free = re.search(r"loc\(block_of\((?P<x>[A-Za-z_$][\w$']*)\), offset_of\((?P=x)\) \+ [\w$']+\)", line[b:])
    # (the field read itself: the same term also stands in the read's membership test, which is no read)
    yield "free-offset-choice", one(line, r"loc\(block_of\((?P<x>[A-Za-z_$][\w$']*)\), offset_of\((?P=x)\) \+ (?P<e>[\w$']+)\)\.(?=[vd]_)",
                                    lambda m: m.group(0)[:-2] + " == 0 ? 1 : 2).", b)
    if free and other(free.group("x")):
        yield "free-root-swapped", line[:b] + line[b:].replace(free.group(0), free.group(0).replace(free.group("x"), other(free.group("x"))), 1)
    # wf facts and rows
    if line_kind(lines, at).startswith("wf"):
        if lines[at].lstrip().startswith("assert"):
            # the framing row's slot over another root than the trigger ghost's (every address of one slot of the conclusion)
            concl = line.rfind("forall ")
            sm = re.compile(r"loc\(block_of\((?P<x>p[\w$']*)\), (?P<q>q[0-9]+)\)").search(line, body_at(line[concl:]) + concl if concl >= 0 else b)
            if sm and other(sm.group("x")):
                yield "wf-slot-root-swapped", line[:sm.start()] + line[sm.start():].replace(sm.group(0), f"loc(block_of({other(sm.group('x'))}), {sm.group('q')})")
        if lines[at].lstrip().startswith("assert"):
            # the carrier of item 11's "a __wf row's ghost has the state of the clause's read": the whole row (trigger and body) in the other state
            g = re.search(r"(hvq_[\w$']+?)_(pre|post)\(q[0-9]\)", line)
            if g is not None:
                new_state = "post" if g.group(2) == "pre" else "pre"
                yield "wf-row-state-swapped", line.replace(f"{g.group(1)}_{g.group(2)}(", f"{g.group(1)}_{new_state}(")
        yield "ghost-swapped-in-body", one(line, r"(hvq_[\w$']+?)_(pre|post)\((?P<a>[^()]*)\)", lambda m: f"{m.group(1)}_{'post' if m.group(2) == 'pre' else 'pre'}({m.group('a')})", b)
        if lines[at].lstrip().startswith("requires"):
            yield "fact-a-range-narrowed", one(line, r"<= (2147483647|4294967295|127|255|32767|65535)\b", "<= 100", b)
            yield "fact-a-range-widened", one(line, r"<= (127|255|32767|65535)\b", "<= 4294967295", b)
            yield "fact-c-guard-dropped", one(line, r"\(block_of\([\w$']+\) == block_of\([\w$']+\)\) ==> ", "")
            yield "fact-d-guard-true", one(line, r"(?<=requires ).*? ==> (?=\(?forall)", "")
            yield "fact-d-count-widened", one(line, r"s < \(offset_of\((?P<p>[\w$']+)\) \+ (?P<n>[\w$']+)\)", lambda m: f"s < (offset_of({m.group('p')}) + ({m.group('n')} + 1))", b)
            yield "fact-d-low-dropped", one(line, r"\(offset_of\((?P<p>[\w$']+)\) <= s\)", "(0 <= s)", b)


def ground_mutants(lines: list, at: int):
    """The ground facts of an `f__wf` method (b) and the ground form of (d)."""
    line = lines[at]
    if not line.lstrip().startswith("requires") or "hvq_" not in line or QLINE.search(line):
        return
    yield "fact-b-state-crossed", one(line, r"(hvq_[\w$']+?)_(pre|post)\(", lambda m: f"{m.group(1)}_{'post' if m.group(2) == 'pre' else 'pre'}(")
    yield "fact-b-slot-shifted", one(line, r"\(offset_of\((?P<p>[\w$']+)\)", lambda m: f"(offset_of({m.group('p')}) + 1", 0)
    yield "fact-b-slot-other-root", one(line, r"offset_of\((?P<p>[\w$']+)\)", lambda m: "offset_of(" + next((r for r in refs_of(lines, at) if r != m.group("p")), m.group("p")) + ")")


def rename_mutants(lines: list):
    """(class, {line: new}) renaming one ghost function everywhere it stands."""
    names = []
    for ln in lines:
        m = re.match(r"\s*function (hvq_[\w$']+?__[0-9]+__[\w$']+)_(pre|post)\(", ln)
        if m:
            names.append((m.group(1), m.group(2)))
    if not names:
        return
    stem, state = names[0]
    for cls, new in (("ghost-name-suffix", f"{stem}_m1_{state}"), ("ghost-root-bogus", re.sub(r"p_[\w$']+?__[0-9]+$", "p_zz__99", stem) + f"_{state}"),
                     ("ghost-name-member-array", f"{stem}_r0_{state}")):
        old = f"{stem}_{state}"
        if new != old:
            yield cls, {i: re.sub(rf"(?<![\w$']){re.escape(old)}(?![\w$'])", new, ln) for i, ln in enumerate(lines) if re.search(rf"(?<![\w$']){re.escape(old)}(?![\w$'])", ln)}


def run_file(job):
    scripts, path = job
    L = load_lint(scripts)
    p = Path(path)
    text = p.read_text()
    mp = Path(path + ".map")
    mtext = mp.read_text() if mp.exists() else None

    def lint(t: str):
        try:
            return L.lint_vpr(t, mtext, p.name, mp.name if mtext is not None else None)
        except Exception as e:  # a crash on a mutant is reported, not hidden
            return [f"{p.name}:0: CRASH {type(e).__name__}: {e}"]

    lines = text.split("\n")
    base = Counter(lint(text))
    out = []
    todo = []
    seen = set()
    declared = set(re.findall(r"(?m)^\s*function (hvq_[\w$']+)\(", text))

    def undeclared(new: str) -> bool:  # a mutant that names a ghost the file does not declare is a Viper error, no test of the lint
        return any(g not in declared for g in re.findall(r"(?<![\w$'])(hvq_[\w$']+)\(", new))
    for i, ln in enumerate(lines):
        if ln.startswith(("//", "domain")):
            continue
        gens = itertools.chain(line_mutants(lines, i), leaf_mutants(lines, i)) if QLINE.search(ln) else ground_mutants(lines, i)
        for cls, new in gens:
            key = (cls, line_kind(lines, i))
            if new is not None and new != ln and key not in seen and not undeclared(new):
                seen.add(key)
                todo.append((cls, key[1], i + 1, {i: new}))
    # an unframed read's entry row changes places with the assignment before it
    for i, ln in enumerate(lines):
        if i > 1 and re.match(r"\s*while\b", ln) and lines[i - 1].endswith("==> false)") and lines[i - 1].lstrip().startswith("assert ") and ":=" in lines[i - 2]:
            todo.append(("cover-moved", "invariant", i - 1, {i - 2: lines[i - 1], i - 1: lines[i - 2]}))
    for cls, changes in rename_mutants(lines):
        todo.append((cls, "all", min(changes) + 1, changes))
    for cls, kind, at, changes in todo:
        t = list(lines)
        for i, new in changes.items():
            t[i] = new
        fresh = Counter(lint("\n".join(t))) - base
        first = next(iter(fresh), "")
        out.append((cls, kind, str(p), at, bool(fresh), first[:260]))
    return path, sum(base.values()), out


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lint", default=DEFAULT_LINT)
    ap.add_argument("--out")
    ap.add_argument("paths", nargs="+")
    a = ap.parse_args()
    files = []
    for x in a.paths:
        files += sorted(str(q) for q in Path(x).rglob("*.vpr")) if Path(x).is_dir() else [x]
    files = [f for f in files if re.search(r"(?<![\w$'])forall (?:q[0-9]|s[0-9]*:)|hvq_", Path(f).read_text())]
    with ProcessPoolExecutor(2) as pool:
        results = list(pool.map(run_file, [(a.lint, f) for f in files]))
    table: dict = {}
    examples: dict = {}
    dirty = [(f, n) for f, n, _o in results if n]
    for _f, _n, out in results:
        for cls, kind, f, at, killed, first in out:
            k = (cls, kind)
            c = table.setdefault(k, [0, 0])
            c[0] += 1
            c[1] += killed
            examples.setdefault((k, killed), (f, at, first))
    rows = [f"# lint battery: lint={a.lint}, {len(files)} files with a user quantifier or a ghost; {len(dirty)} of them have problems unmutated", "",
            "| class | line kind | mutants | refused | passes (example file:line) | refusal (example) |", "|---|---|---|---|---|---|"]
    for k in sorted(table):
        n, killed = table[k]
        alive = examples.get((k, False))
        dead = examples.get((k, True))
        rows.append(f"| {k[0]} | {k[1]} | {n} | {killed} | " + (f"{alive[0].split('/base/')[-1]}:{alive[1]}" if alive else "-") + " | "
                    + (dead[2].split(": ", 1)[-1][:110].replace("|", "/") if dead else "-") + " |")
    text = "\n".join(rows) + "\n"
    if a.out:
        Path(a.out).write_text(text)
    print(text)


if __name__ == "__main__":
    main()
