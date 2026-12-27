#!/usr/bin/env python3
"""The battery of record 0081 item 7 (M4.5e1f session 1, lint-owner): every mutant of a least statement, of its binding, of its marked row and of its place must be refused by the Viper lint
(scripts/lint_viper.py with its token check); each file as given is the control and must lint clean.

    lint_battery.py [--mutants-dir DIR] [--all] <dir | .vpr file> ...

The mutants are `lint_mutate`'s `least-*` classes and the further rows of T-L's table (section 4), below.  `--mutants-dir` writes the CLEAN mutants (with `--all`: every mutant) as files, so that any
one the lint lets through can go to Silicon.  Exit 1 when a control is refused or a mutant is clean.  No verifier runs here."""
import argparse
import collections
import os
import pathlib
import re
import sys

# LINT_TREE: another tree's scripts (Part D's side worktree)
W = pathlib.Path(os.environ.get("LINT_TREE") or pathlib.Path(__file__).resolve().parents[4])
sys.dont_write_bytecode = True
sys.path.insert(0, str(W / "scripts"))
import lint_mutate as lm  # noqa: E402
import lint_viper as lv  # noqa: E402

TAG = lv.LEAST_TAG


def extras(lines):
    """(row name, lint_mutate.Mutant) of T-L's table beyond the `least-*` classes."""
    heads = sorted((m.line, m.name) for m in lm.methods_of(lines))
    for lo, hi, ind, n in lm.least_statements(lines):
        head, name = max((h for h in heads if h[0] < lo), default=(0, ""))
        stop = next((h[0] for h in heads if h[0] > head), len(lines) + 1)
        inh = lines[hi - 1]
        line = inh[:inh.index(" //")]
        after = next((k for k in range(hi + 1, stop) if not lines[k - 1].startswith((f"{ind}var lm__", f"{ind}var lw", f"{ind}inhale "))), 0)

        def mutant(row, **kw):
            return row, lm.Mutant(row, hi, f"{name}: {row}", **kw)

        def sub(row, old, new, nth=0):
            at = -1
            for _ in range(nth + 1):
                at = inh.find(old, at + 1)
                if at < 0:
                    return None
            return mutant(row, edits={hi: inh[:at] + new + inh[at + len(old):]})

        def rex(row, pattern, repl, nth=0):
            found = list(re.finditer(pattern, inh))
            if len(found) <= nth:
                return None
            m = found[nth]
            return mutant(row, edits={hi: inh[:m.start()] + (repl(m) if callable(repl) else repl) + inh[m.end():]})

        out = []
        count = re.search(r"inhale \(([\w$']+) > 0\)", inh).group(1)
        base = re.search(r"loc\(block_of\(([\w$']+)\), k\)", inh).group(1)
        out += [sub("guard-other-count", f"({count} > 0) ==>", "(t__999 > 0) ==>"), sub("guard-conjunct", f"({count} > 0) ==>", f"((t__998 > 0) && ({count} > 0)) ==>"),
                sub("bound-ge", f"(lm__{n} <= perm", f"(lm__{n} >= perm"), sub("witness-ge", f"(lm__{n} == perm", f"(lm__{n} >= perm")]
        for k, who in (("k", "bound"), (f"lw__{n}", "witness")):
            lower = rf"\((?P<x>offset_of\({base}\)|\(offset_of\({base}\) \+ [\w$']+\)) <= {k}\)"
            upper = rf"\({k} < \((?P<x>offset_of\({base}\)|\(offset_of\({base}\) \+ [\w$']+\)) \+ {count}\)\)"
            out += [rex(f"{who}-other-count", upper, lambda m: f"({k} < ({m.group('x')} + t__999))"),
                    rex(f"{who}-other-base", lower, f"(offset_of(t__999) <= {k})"),
                    rex(f"{who}-narrowed", upper, lambda m: f"({k} < (({m.group('x')} + {count}) - 1))"),
                    rex(f"{who}-widened", upper, lambda m: f"({k} < (({m.group('x')} + {count}) + 1))"),
                    rex(f"{who}-shifted", lower, lambda m: f"(({m.group('x')} + 1) <= {k})"),
                    rex(f"{who}-lower-dropped", lower + " && ", ""),
                    rex(f"{who}-upper-dropped", " && " + upper, ""),
                    rex(f"{who}-range-dropped", (lower + " && " + upper).replace("(?P<x>", "(?:"), "true")]
        out += [sub("witness-other-base", f"block_of({base}), lw__{n})", f"block_of(t__999), lw__{n})"), sub("witness-slot-0", f", lw__{n})", ", 0)"),
                rex("witness-other-leaf", rf"(?<=lm__{n} == perm\()(?P<r>.*)\), (?P<i>\d+)\), (?P<j>0|lwj__{n}|lwl__{n})\)\.", lambda m: f"{m.group('r')}), {int(m.group('i')) + 1}), {m.group('j')})."),
                rex("bound-other-field", rf"(?<=\.)v_(?=[\w$']+\)\)\) && )", "d_"),
                rex("witness-inner-other", rf"\(lw([jl])__{n} < (\d+)\)", lambda m: f"(lw{m.group(1)}__{n} < {int(m.group(2)) + 1})"),
                rex("witness-inner-dropped", rf" && \(\(0 <= lwj__{n}\) && \(lwj__{n} < \d+\)\)", ""),
                sub("binder-dropped", ", j: Int", ""), sub("binder-doubled", "k: Int", "k: Int, k: Int"),
                rex("trigger-changed", r"\{ (loc\(.*?) \} ", lambda m: f"{{ offset_of({m.group(1)}) }} "), rex("trigger-dropped", r"\{ loc\(.*?\} ", ""),
                sub("wrapped-true", "==> ((forall", "==> (true || ((forall"), mutant("and-false-outside", edits={hi: f"{line} && false {TAG}"}), mutant("or-true-outside", edits={hi: f"{line} || true {TAG}"}),
                mutant("untagged", edits={hi: line}), mutant("tag-doubled", edits={hi: f"{line} {TAG} {TAG}"}),
                mutant("assume-least", edits={hi: f"{ind}assume " + line.lstrip()[len("inhale "):] + f" {TAG}"}),
                mutant("two-on-one-line", edits={hi: f"{line} inhale false {TAG}"}), mutant("assert-before-inhale", edits={hi: f"{ind}assert true {line.lstrip()} {TAG}"}),
                mutant("glued-inhale", edits={hi: f"{ind}var zz__0: Int := 0{line.lstrip()} {TAG}"}),
                mutant("in-block-comment", inserts=[(lo - 1, f"{ind}/*", 0), (hi, f"{ind}*/", 0)]),
                mutant("lm-type-int", edits={lo: f"{ind}var lm__{n}: Int"}), mutant("lm-dropped", drops={lo}), mutant("lw-type-perm", edits={lo + 1: f"{ind}var lw__{n}: Perm"}),
                mutant("var-commented", edits={lo: f"{ind}var lm__{n}: Perm // x"}),
                mutant("between-var-and-inhale", inserts=[(hi - 1, f"{ind}assert true", 0)]), mutant("between-vars", inserts=[(lo, f"{ind}t__0 := 0", 0)])]
        for tag, between in (("assert", "assert true"), ("assign", "t__0 := 0"), ("call", "t__0 := f_x__9()"), ("exhale", "exhale true"), ("label", "label l_zz"), ("comment", "// c"), ("and", "&& false"), ("implies", "==> false"), ("unfold", "unfold acc(P(x), write)")):
            out.append(mutant(f"between-{tag}", inserts=[(hi, f"{ind}{between}", 0)]))
        body = next((k for k in range(head, lo) if lines[k - 1].strip() == "{"), 0)
        clause = next((k for k in range(head, body) if lines[k - 1].strip().startswith("requires ")), 0)
        if clause:
            out.append(mutant("lm-in-requires", inserts=[(clause, f"  requires lm__{n} == lm__{n}", 0)]))
            out.append(mutant("lm-in-ensures", inserts=[(clause, f"  ensures lm__{n} < write", 0)]))
        for other in ("fnptr_call_0", "program_start", f"{name}__wf"):
            out.append(mutant(f"method-{other.rstrip('0').split('__')[-1]}", edits={head: lines[head - 1].replace(f"{name}(", f"{other}(", 1)}))
        out.append(mutant("function-body", edits={head: re.sub(r"^method (\w+)(\(.*)$", r"function \1\2", lines[head - 1])}))
        for tag, stmt in (("bare-inhale-acc", "inhale acc(lvloc(block_of(t__2)).lv, write)"), ("bare-assume", "assume false"), ("bare-inhale", "inhale false")):
            if body:
                out.append(mutant(tag, inserts=[(body, f"  {stmt} {TAG}", 0)]))
                out.append(mutant(f"{tag}-other-reason", inserts=[(body, f"  {stmt} // cerastes:inhale-ok a reason", 0)]))
        if after:
            bind = lines[after - 1]
            call = next((k for k in range(after + 1, stop) if re.match(r"\s*(?:[\w$']+ := )?f_\w+__\d+\(", lines[k - 1])), 0)
            out.append(mutant("lm-in-invariant", inserts=[(after, f"{ind}while (false) invariant lm__{n} < write {{ }}", 0)]))
            out.append(mutant("lm-in-old", inserts=[(after, f"{ind}assert old[l_end](lm__{n}) == write", 0)]))
            out.append(mutant("second-binding", inserts=[(after, bind, 0)]))
            out.append(mutant("lm-and-first-slot", edits={after: bind.replace(f"lm__{n}", "perm(lvloc(block_of(t__2)).lv)", 1)}))
            if call:
                text = lines[call - 1]
                out.append(mutant("lm-in-call", edits={call: text.replace("(", f"(lm__{n}, ", 1)}))
                out.append(mutant("call-dropped", drops={call}))
                out.append(mutant("block-closes-before-call", inserts=[(lo - 1, f"{ind}if (true) {{", 0), (after, f"{ind}}}", 0)]))
                recv = re.search(rf"\(lm__{n} <= perm\((?P<r>[^=]*?)\.(?P<f>[vd]_[\w$']+)\)\)\) && ", inh)
                row = next((k for k in range(after + 1, call) if recv and lines[k - 1].strip().startswith("assert forall ") and f"acc({recv.group('r')}.{recv.group('f')}, " in lines[k - 1]), 0)
                if row:
                    old = lines[row - 1]
                    out += [mutant("row-other-count", edits={row: old.replace(f"+ {count})", "+ t__999)", 1)}), mutant("row-other-base", edits={row: old.replace(f"acc(loc(", "acc(loc(x__9, ", 1)}),
                            mutant("row-other-field", edits={row: old.replace(f".{recv.group('f')}, ", ".v_zz, ", 1)}), mutant("row-and-false", edits={row: old + " && false"}),
                            mutant("row-behind-call", drops={row}, inserts=[(call, old, row)], carry=True)]
                    lm_amount = re.search(r", ([\w$']+|\([^()]*\))\)$", old)
                    if lm_amount:
                        out.append(mutant("lm-in-row-amount", edits={row: old[:lm_amount.start()] + f", lm__{n})"}))
                    for what, v in (("count-assigned", count), ("base-assigned", base)):
                        if re.fullmatch(r"[A-Za-z_]\w*__\d+", v):
                            out.append(mutant(what, inserts=[(after, f"{ind}{v} := {v}", 0)]))
                    to = re.search(rf"\(offset_of\({base}\) \+ ([A-Za-z_]\w*__\d+)\) <= k", inh)
                    if to:
                        out.append(mutant("offset-assigned", inserts=[(after, f"{ind}{to.group(1)} := 0", 0)]))
        # a sibling's number: two statements with one `<n>`
        other = next((s for s in lm.least_statements(lines) if s[3] != n and head < s[0] < stop), None)
        if other:
            rows = {k: re.sub(rf"(?<![\w$'])(lm|lw|lwj|lwl)__{other[3]}(?![\w$'])", rf"\1__{n}", lines[k - 1]) for k in range(other[0], other[1] + 1)}
            out.append(mutant("one-number-twice", edits=rows))
        yield from (x for x in out if x is not None)


def copy_rows(lines):
    """Record 0081 items 5 and 7 (5): the rows of a structure copy's group (two statements over `[0, N)`, the binding, the marked rows, `copy_arr_<t>`)."""
    heads = sorted((m.line, m.name) for m in lm.methods_of(lines))
    stmts = lm.least_statements(lines)
    for (lo, hi, ind, n), (lo2, hi2, _ind2, n2) in zip(stmts, stmts[1:]):
        if lo2 != hi + 1:
            continue
        m = re.search(r"\{ loc\(block_of\((?P<b>[\w$']+)\), k\) \} \(\(0 <= k\) && \(k < (?P<c>\d+)\)\) ==> \(lm__\d+ <= perm\(.*?\.(?P<f>v_[\w$']+)\)", lines[hi - 1])
        if m is None:
            continue
        base, count, field = m.group("b"), m.group("c"), m.group("f")
        head, name = max((h for h in heads if h[0] < lo), default=(0, ""))
        stop = next((h[0] for h in heads if h[0] > head), len(lines) + 1)
        bind = hi2 + 1
        call = next((k for k in range(bind + 1, stop) if re.match(r"\s*copy_arr_[\w$']+\(", lines[k - 1])), 0)
        cm = re.match(r"(?P<i>\s*)(?P<f>copy_arr_[\w$']+)\((?P<d>[\w$']+), (?P<s>[\w$']+), (?P<n>[\w$']+), (?P<rd>[\w$']+)\)$", lines[call - 1]) if call else None
        if cm is None:
            continue
        d, s, rd, f, ci = cm.group("d", "s", "rd", "f", "i")

        def mutant(row, **kw):
            return row, lm.Mutant(row, hi, f"{name}: {row}", **kw)

        def on(row, at, old, new, count_=1):
            if old not in lines[at - 1]:
                return None
            return mutant(row, edits={at: lines[at - 1].replace(old, new, count_)})

        def both(row, old, new):
            edits = {at: lines[at - 1].replace(old, new) for at in (hi, hi2) if old in lines[at - 1]}
            return mutant(row, edits=edits) if edits else None

        out = []
        for at, k in ((hi, n), (hi2, n2)):
            w = f"lw__{k}"
            out += [on("copy-guard-other", at, f"({count} > 0) ==>", f"({int(count) - 1} > 0) ==>"), on("copy-guard-name", at, f"({count} > 0) ==>", "(t__999 > 0) ==>"),
                    on("copy-bound-lower", at, "((0 <= k)", "((1 <= k)"), on("copy-bound-upper", at, f"(k < {count}))", f"(k < {int(count) - 1}))"),
                    on("copy-bound-le", at, f"(k < {count}))", f"(k <= {count}))"), on("copy-witness-lower", at, f"((0 <= {w})", f"((1 <= {w})"),
                    on("copy-witness-upper", at, f"({w} < {count}))", f"({w} < {int(count) - 1}))"), on("copy-witness-le", at, f"({w} < {count}))", f"({w} <= {count}))"),
                    on("copy-witness-range-dropped", at, f"(((0 <= {w}) && ({w} < {count})) && ", "("), on("copy-witness-base", at, f"block_of({base}), {w})", f"block_of({d}), {w})"),
                    on("copy-witness-slot0", at, f"block_of({base}), {w})", f"block_of({base}), 0)"), on("copy-trigger", at, f"{{ loc(block_of({base}), k) }}", f"{{ offset_of(loc(block_of({base}), k)) }}"),
                    on("copy-receiver-member", at, f"loc(block_of({base}), k)", f"loc(member(loc(block_of({base}), k), 0), 0)", -1)]
        out += [both("copy-both-count-0", f"< {count})", "< 0)"), both("copy-both-count-name", f"< {count})", "< t__999)"),
                on("copy-second-field", hi2, f".d_{field[2:]}", f".v_{field[2:]}", -1), on("copy-second-type", hi2, f".d_{field[2:]}", ".d_zz", -1),
                on("copy-second-base", hi2, f"block_of({base})", f"block_of({d})", -1),
                mutant("copy-only-value", drops={lo2, lo2 + 1, hi2}, edits={bind: f"{ind}{rd} := lm__{n}"}),
                mutant("copy-only-flag", drops={lo, lo + 1, hi}, edits={bind: f"{ind}{rd} := lm__{n2}"}),
                mutant("copy-flag-first", drops={lo, lo + 1, hi}, inserts=[(hi2, lines[j - 1], 0) for j in (lo, lo + 1, hi)])]
        for row, rhs in (("copy-bind-max", f"(lm__{n} < lm__{n2}) ? lm__{n2} : lm__{n}"), ("copy-bind-swapped", f"(lm__{n2} < lm__{n}) ? lm__{n2} : lm__{n}"),
                         ("copy-bind-half", f"((lm__{n} < lm__{n2}) ? lm__{n} : lm__{n2}) / 2"), ("copy-bind-one", f"lm__{n}"), ("copy-bind-write", f"(lm__{n} < lm__{n2}) ? lm__{n} : write"),
                         ("copy-bind-first-slot", f"(perm(loc(block_of({base}), 0).{field}) < lm__{n2}) ? lm__{n} : lm__{n2}")):
            out.append(mutant(row, edits={bind: f"{ind}{rd} := {rhs}"}))
        out += [mutant("copy-call-source", edits={call: f"{ci}{f}({d}, {d}, {count}, {rd})"}), mutant("copy-call-count", edits={call: f"{ci}{f}({d}, {s}, {int(count) - 1}, {rd})"}),
                mutant("copy-call-amount", edits={call: f"{ci}{f}({d}, {s}, {count}, write)"}), mutant("copy-call-amount-half", edits={call: f"{ci}{f}({d}, {s}, {count}, {rd} / 2)"}),
                mutant("copy-call-name", edits={call: f"{ci}{f}_zz({d}, {s}, {count}, {rd})"}), mutant("copy-call-other", edits={call: f"{ci}f_x__9({d}, {s}, {count}, {rd})"}),
                mutant("copy-call-dropped", drops={call}), mutant("copy-base-assigned", inserts=[(call - 1, f"{ci}{base} := {d}", 0)]),
                mutant("copy-amount-assigned", inserts=[(call - 1, f"{ci}{rd} := write", 0)])]
        clause = next((k for k in range(1, len(lines) + 1) if lines[k - 1].startswith(f"method {f}(")), 0)
        if clause:
            want = next((k for k in range(clause + 1, clause + 8) if lines[k - 1].strip() == "requires (none < rd) && (rd <= write)"), 0)
            if want:
                out.append(mutant("copy-method-unpinned", edits={want: lines[want - 1].replace("rd <= write", "rd < write")}))
        for sfx in (field, "d_" + field[2:]):
            head_ = f"acc(loc(block_of({base}), k).{sfx}, {rd})"
            row = next((k for k in range(bind + 1, call) if head_ in lines[k - 1]), 0)
            if row:
                old = lines[row - 1]
                out += [mutant("copy-row-dropped", drops={row}), mutant("copy-row-bound", edits={row: old.replace(f"(k < {count}))", f"(k < {int(count) - 1}))", 1)}),
                        mutant("copy-row-base", edits={row: old.replace(f"acc(loc(block_of({base})", f"acc(loc(block_of({d})", 1)}), mutant("copy-row-and-false", edits={row: old + " && false"}),
                        mutant("copy-row-behind-call", drops={row}, inserts=[(call, old, row)], carry=True)]
        yield from (x for x in out if x is not None)


def groups(lines):
    """(shape line, call line, A, T, N) of every range at an offset passed to a call."""
    for i, text in enumerate(lines):
        sm = lm._CALL_SHAPE.match(text)
        if sm is None:
            continue
        for j in range(i + 1, min(len(lines), i + 400)):
            cm = lm._CALL_STMT.match(lines[j])
            if cm is not None and sm.group("a") in [x.strip() for x in cm.group("args").split(",")]:
                yield i + 1, j + 1, sm.group("a"), sm.group("t"), sm.group("n")
                break


def orderd(lines):
    """Record 0081 item 4 (order D): per range at an offset passed to a call, rows and assignments moved (only in a tree whose lint_mutate has `_rows_in_front`)."""
    if not hasattr(lm, "_rows_in_front"):
        return
    for q, call, a, t, cn in groups(lines):
        start, front = lm._rows_in_front(lines, a, q)

        def mutant(row, line, **kw):
            return row, lm.Mutant(row, line, row, carry=True, **kw)

        if front:
            for n in front:
                yield mutant("orderd-row-left-behind", n, drops={n}, inserts=[(q, lines[n - 1], n)])
            yield mutant("orderd-old-order", front[0], drops=set(front), inserts=[(q, lines[n - 1], n) for n in front])
            yield mutant("orderd-row-above-run", front[0], drops={front[0]}, inserts=[(start - 2, lines[front[0] - 1], front[0])])
            for what, local in (("base", a), ("offset", t), ("count", cn)):
                at = next((k for k in range(start - 1, 0, -1) if lines[k - 1].startswith(f"  {local} := ")), 0)
                if not at:
                    continue
                yield mutant(f"orderd-{what}-restated-between", q, inserts=[(q - 1, lines[at - 1], 0)])
                yield mutant(f"orderd-{what}-moved-between", q, drops={at}, inserts=[(q - 1, lines[at - 1], at)])
                if what == "base":
                    yield mutant("orderd-base-restated-behind-shape", q, inserts=[(q, lines[at - 1], 0)])
        else:
            rows = [n for n in range(q + 1, call) if lines[n - 1].lstrip().startswith("assert forall ") and f"loc(block_of({a}), k)" in lines[n - 1]
                    and f"(offset_of({a}) + {t}) <= k" in lines[n - 1] and re.search(r"==> acc\(.*\.[vd]_[\w$']+\)$", lines[n - 1])]
            for n in rows:
                yield mutant("orderd-cell-row-in-front", n, drops={n}, inserts=[(q - 1, lines[n - 1], n)])
            if rows:
                yield mutant("orderd-cell-rows-in-front", rows[0], drops=set(rows), inserts=[(q - 1, lines[n - 1], n) for n in rows])


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--mutants-dir", type=pathlib.Path)
    parser.add_argument("--all", action="store_true", help="write every mutant, not only the clean ones")
    parser.add_argument("paths", nargs="+")
    args = parser.parse_args(argv)
    files = []
    for a in args.paths:
        p = pathlib.Path(a)
        files += [p] if p.is_file() else sorted(p.glob("*.vpr"))
    import tempfile
    table: dict[str, collections.Counter] = {}
    bad_controls, clean, controls, skipped = [], [], 0, 0
    with tempfile.TemporaryDirectory() as tmp:
        written = []  # (path, row, text, map, problems)
        for f in files:
            text = lv.read_raw(f)
            mp = pathlib.Path(str(f) + ".map")
            lines = text.split("\n")
            if not (lm.least_statements(lines) or list(orderd(lines))) or not mp.is_file():
                skipped += 1
                continue
            map_text = lv.read_raw(mp)
            own = lv.lint_vpr(text, map_text, f.name, f.name + ".map")
            tok, err = lv.token_check_files([f])
            assert err is None, err
            own += tok.get(str(f), [])
            controls += 1
            if own:
                bad_controls.append((f, own[0][:200]))
                continue
            muts = [(m.cls, m) for m in lm.generate(lines, lm.LEAST_CLASSES, "contracts", map_text)] + list(extras(lines)) + list(copy_rows(lines)) + list(orderd(lines))
            for k, (row, m) in enumerate(muts):
                mt, mm = lm.apply(lines, map_text, m)
                assert mt != text, (f.name, row)
                problems = lv.lint_vpr(mt, mm, "F", "F.map")
                out = pathlib.Path(tmp) / f"{f.stem}.{row}.{k}.vpr"
                out.write_bytes(mt.encode())
                written.append((out, row, mt, mm, problems, f))
        tok, err = lv.token_check_files([w[0] for w in written]) if written else ({}, None)
        assert err is None, err
        for out, row, mt, mm, problems, f in written:
            t = table.setdefault(row, collections.Counter())
            t["mutants"] += 1
            refused = bool(problems or tok.get(str(out)))
            t["refused"] += refused
            t["by 0081"] += any("record 0081" in p for p in problems)
            if not refused:
                clean.append((f, row, out.name))
            if args.mutants_dir and (args.all or not refused):
                args.mutants_dir.mkdir(parents=True, exist_ok=True)
                (args.mutants_dir / out.name).write_bytes(mt.encode())
                (args.mutants_dir / (out.name + ".map")).write_bytes(mm.encode())
    print(f"{'row':34}{'mutants':>9}{'refused':>9}{'by item 7':>11}")
    for row in sorted(table):
        t = table[row]
        print(f"{row:34}{t['mutants']:>9}{t['refused']:>9}{t['by 0081']:>11}")
    total = sum(t["mutants"] for t in table.values())
    print(f"lint_battery: {len(files)} files, {skipped} without a statement or a map, {controls} controls, {len(bad_controls)} refused; {len(table)} rows, {total} mutants, {len(clean)} clean")
    for f, why in bad_controls:
        print(f"  CONTROL REFUSED {f}: {why}")
    for f, row, mut in clean[:40]:
        print(f"  CLEAN {row}: {f} ({mut})")
    return 1 if bad_controls or clean else 0


if __name__ == "__main__":
    sys.exit(main())
