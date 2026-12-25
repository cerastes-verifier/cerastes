#!/usr/bin/env python3
"""S14 planning spike, second half: a walk over a USER's predicate with a kept clause (item F of the plan's section 2).

usage: kw2.py BASE.vpr OUT.vpr SPEC [--opt ...]
SPEC is a Python file that defines:
  PRED   the predicate's Viper name (P_nodes__1)
  CUR    the cursor's Viper variable
  GETS   {short: viper getter name}  the getters the clause applies
  WHEN   a format string over {a} (the left side's pointer) and the ghosts g0, g1, ...; getter applications as G_short({a})
  THEN   a format string over {a}, {b} (the whole) and the ghosts; rest values as OLD(G_short({a}))
  GHOSTS [(type, viper expression over the method's variables)]  each maximal getter-free subexpression of the clause
  EAGER  True: give back right after the loop;  False: on demand (see DEMANDS)
  DEMANDS [regex of a line (method indent) before which the give-back block stands, with group 1 = the demanded pointer]
options: no-when (the wand without its condition), no-giveback, no-backedge, script-no-fold, no-wand-rows,
         then-wrong (the fact with g+1), no-when-row
"""
import re
import sys


def block_end(lines, i):
    depth = 0
    for j in range(i, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if depth == 0:
            return j
    raise SystemExit("unbalanced")


def main():
    base, out, specf = sys.argv[1:4]
    opts = set(sys.argv[4:])
    spec = {}
    exec(open(specf).read(), spec)
    P, v = spec["PRED"], spec["CUR"]
    PW = "PW" + P[1:]
    gets = spec["GETS"]
    ghosts = spec["GHOSTS"]
    ng = len(ghosts)
    lines = open(base).read().split("\n")

    def subst(fmt, a, b, gs, lhs_old=True):
        s = fmt
        for short, name in gets.items():
            s = s.replace("G_%s(" % short, "pgw_%s(" % name[3:])
        s = s.replace("OLD(", "old[lhs](")
        d = {"a": a, "b": b}
        for k, g in enumerate(gs):
            d["g%d" % k] = g
        return s.format(**d)

    def W(a, b, gs):
        lhs = "acc(%s(%s), write)" % (PW, a)
        if "no-when" not in opts and spec["WHEN"]:
            lhs = "(%s && (%s))" % (lhs, subst(spec["WHEN"], a, b, gs))
        then = spec["THEN"]
        if "then-wrong" in opts:
            then = then.replace("{g1}", "({g1} + 1)")
        rhs = "acc(%s(%s), write)" % (PW, b)
        if then:
            rhs = "(%s && (%s))" % (rhs, subst(then, a, b, gs))
        return "%s --* %s" % (lhs, rhs)

    G = ["w_g%d" % k for k in range(ng)]
    GN = ["w_n%d" % k for k in range(ng)]

    # the loop: the `while (true)` whose invariants hold the unit of P over v
    wi = None
    for i, l in enumerate(lines):
        if re.match(r"^\s*while \(true\)$", l):
            j = i + 1
            hit = False
            while re.match(r"^\s*(invariant|decreases)\b", lines[j]):
                if lines[j].strip().startswith("invariant acc(%s(%s), write)" % (P, v)):
                    hit = True
                j += 1
            if hit:
                wi, body_open = i, j
                break
    if wi is None:
        raise SystemExit("no loop over %s(%s)" % (P, v))
    ind = re.match(r"^(\s*)", lines[wi]).group(1)
    bi = ind + "  "
    body_close = block_end(lines, body_open)

    def snap(names, indent):
        return ["%s%s := %s" % (indent, n, e) for n, (_, e) in zip(names, ghosts)]

    def package_fold(indent):
        s = snap(GN, indent)
        s.append("%sif (%s != w_p) {" % (indent, v))
        s.append("%s  package %s {" % (indent, W(v, "w_h", GN)))
        s.append("%s    unfold acc(%s(%s), write)" % (indent, PW, v))
        if "script-no-fold" not in opts:
            s.append("%s    fold acc(%s(w_p), write)" % (indent, P))
        s.append("%s    fold acc(%s(w_p), write)" % (indent, PW))
        s.append("%s    apply %s" % (indent, W("w_p", "w_h", G)))
        s.append("%s  }" % indent)
        s.append("%s} else {" % indent)
        s.append("%s  package %s {" % (indent, W(v, "w_h", GN)))
        s.append("%s    apply %s" % (indent, W(v, "w_h", G)))
        s.append("%s  }" % indent)
        s.append("%s}" % indent)
        s += ["%s%s := %s" % (indent, g, gn) for g, gn in zip(G, GN)]
        return s

    def giveback(indent):
        """the give-back, at a fixed place: only where the wand is held and the cursor's instance is."""
        s = ["%sif ((perm(%s) > none) && (perm(%s(w_c)) >= write)) {" % (indent, W("w_c", "w_h", G), P)]
        i2 = indent + "  "
        s.append("%sassert (w_c != null) ==> (perm(lvloc(block_of(w_c)).lv) == write)" % i2)
        if spec["WHEN"] and "no-when" not in opts and "no-when-row" not in opts:
            w = spec["WHEN"]
            for short, name in gets.items():
                w = w.replace("G_%s(" % short, "%s(" % name)
            d = {"a": "w_c", "b": "w_h"}
            for k, g in enumerate(G):
                d["g%d" % k] = g
            s.append("%sassert %s" % (i2, w.format(**d)))
        s.append("%sfold acc(%s(w_c), write)" % (i2, PW))
        s.append("%sapply %s" % (i2, W("w_c", "w_h", G)))
        s.append("%sunfold acc(%s(w_h), write)" % (i2, PW))
        s.append("%s}" % indent)
        return s

    qv = "a: Ref, b: Ref" + "".join(", e%d: %s" % (k, t) for k, (t, _) in enumerate(ghosts))
    E = ["e%d" % k for k in range(ng)]

    out_lines = []
    pred_done = False
    first_goto = False
    after = False
    i = 0
    while i < len(lines):
        l = lines[i]
        if not pred_done and l.startswith("predicate %s(" % P):
            e = block_end(lines, i)
            out_lines += lines[i:e + 1]
            out_lines += ["", "predicate %s(x: Ref) {" % PW,
                          "  acc(%s(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))" % P, "}"]
            i = e + 1
            pred_done = True
            continue
        if l == "  var %s: Ref" % v and i < wi:
            out_lines.append(l)
            out_lines += ["  var w_h: Ref", "  var w_p: Ref", "  var w_c: Ref"]
            for k, (t, _) in enumerate(ghosts):
                out_lines += ["  var w_g%d: %s" % (k, t), "  var w_n%d: %s" % (k, t)]
            i += 1
            continue
        if i == wi:
            out_lines.append("%sw_h := %s" % (ind, v))
            out_lines += snap(G, ind)
            out_lines.append("%spackage %s" % (ind, W(v, "w_h", G)))
            out_lines.append(l)
            i += 1
            continue
        if i == body_open - 1:
            # before the last clause (the measure): the wand and the ghosts' equalities
            out_lines.append("%s  invariant %s" % (ind, W(v, "w_h", G)))
            for g, (_, e) in zip(G, ghosts):
                out_lines.append("%s  invariant %s == (%s)" % (ind, g, e))
            out_lines.append(l)
            i += 1
            continue
        if i == body_open:
            out_lines.append(l)
            out_lines.append("%sw_p := %s" % (bi, v))
            i += 1
            continue
        if body_open < i < body_close:
            m = re.match(r"^(\s*)goto (l_brk__\d+|l_ret__\d+|l_end)$", l)
            if m:
                if not first_goto and not spec.get("NO_EXIT_TEST"):
                    first_goto = True
                else:
                    out_lines += package_fold(m.group(1))
                    out_lines.append("%sw_c := %s" % (m.group(1), v))
                out_lines.append(l)
                i += 1
                continue
            if l.startswith(bi + "assert forperm t: Ref [t.tok]"):
                if "no-backedge" not in opts:
                    out_lines += package_fold(bi)
                out_lines.append(l)
                out_lines.append("%sassert forperm %s [%s] :: ((a == %s) && (b == w_h))%s" % (
                    bi, qv, W("a", "b", E), v, "".join(" && (%s == %s)" % (e, g) for e, g in zip(E, G))))
                i += 1
                continue
            out_lines.append(l)
            i += 1
            continue
        if i == body_close:
            out_lines.append(l)
            after = True
            i += 1
            continue
        if after:
            if re.match(r"^\s*label l_brk__\d+$", l):
                out_lines.append(l)
                out_lines.append("%sw_c := %s" % (ind, v))
                if spec.get("EAGER") and "no-giveback" not in opts:
                    out_lines += giveback(ind)
                i += 1
                continue
            done = False
            for rx in spec.get("AFTER", []):
                m = re.match(rx, l)
                if m and "no-giveback" not in opts:
                    out_lines.append(l)
                    out_lines += giveback(m.group(1))
                    i += 1
                    done = True
                    break
            if done:
                continue
            if l.startswith("  assert forperm x: Ref [%s(x)]" % P):
                out_lines.append(l)
                if "no-wand-rows" not in opts:
                    out_lines.append("  assert perm(%s) == none" % W("w_c", "w_h", G))
                    out_lines.append("  assert forperm %s [%s] :: ((a == w_c) && (b == w_h))%s" % (
                        qv, W("a", "b", E), "".join(" && (%s == %s)" % (e, g) for e, g in zip(E, G))))
                    out_lines.append("  assert forperm x: Ref [%s(x)] :: false" % PW)
                i += 1
                continue
            if l == "}":
                after = False
        # the wrapper getters, after each getter's declaration
        m = re.match(r"^function (pg_\w+)\((\w+): Ref\): (\w+)", l)
        if m and m.group(1) in gets.values():
            # copy the function, then its wrapper
            j = i
            while not lines[j].startswith("{"):
                j += 1
            e = block_end(lines, j)
            out_lines += lines[i:e + 1]
            name = m.group(1)
            out_lines += ["", "function pgw_%s(x: Ref): %s" % (name[3:], m.group(3)),
                          "  requires acc(%s(x), wildcard)" % PW, "{",
                          "  unfolding acc(%s(x), wildcard) in %s(x)" % (PW, name), "}"]
            i = e + 1
            continue
        out_lines.append(l)
        i += 1
    open(out, "w").write("\n".join(out_lines))


if __name__ == "__main__":
    main()
