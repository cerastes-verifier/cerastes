#!/usr/bin/env python3
"""S14 planning spike: rewrite the Viper cerastes emits today for a loop that walks a list or tree owned
through members into the kept-walk form (the wand rule of the plan's section 2, item K).

usage: kw.py BASE.vpr OUT.vpr [--opt name ...]
options (each a must-fail variant unless said):
  no-backedge-package   drop the back-edge package (the wand of the invariant is not re-established)
  no-giveback           drop every give-back block G
  no-exit-step          drop the step X before a break or a return inside the loop
  no-wand-rows          drop the wand leak rows at the function's end (to show what they catch)
  script-no-fold        the back-edge script without the fold of the node left behind
  always-package        package at the back edge without the guard `cur != w_p`
  eager-apply           (a variant that must still verify where nothing is written after the loop) G right after the loop
One kept loop per method; text rewriting by the shapes the frozen base writes.
"""
import re
import sys


def block_end(lines, i):
    """index of the line that closes the block opened on line i (which ends with '{')."""
    depth = 0
    for j in range(i, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if depth == 0:
            return j
    raise SystemExit("unbalanced block at line %d" % (i + 1))


def main():
    base, out = sys.argv[1], sys.argv[2]
    opts = set(a for a in sys.argv[3:] if not a.startswith("--"))
    which = 0
    for a in sys.argv[3:]:
        if a.startswith("--loop="):
            which = int(a[7:])
    sfx = str(which) if which else ""
    lines = open(base).read().split("\n")

    # --- the loop: `while (true)` whose clauses end with `decreases PL_x(v)`
    loop = None
    seen = 0
    for i, l in enumerate(lines):
        if re.match(r"^\s*while \(true\)$", l):
            j = i + 1
            cand = None
            while re.match(r"^\s*(invariant|decreases)\b", lines[j]):
                m = re.match(r"^\s*decreases (PL_\w+)\((\w+)\)$", lines[j])
                if m:
                    cand = (i, j, m.group(1), m.group(2))
                j += 1
            if cand:
                if seen == which:
                    loop = cand
                    break
                seen += 1
    if not loop:
        raise SystemExit("no loop with an instance measure")
    wi, di, PL, v = loop
    ind = re.match(r"^(\s*)", lines[wi]).group(1)
    body_open = di + 1
    assert lines[body_open].strip() == "{", lines[body_open]
    body_close = block_end(lines, body_open)
    PW = "PW" + PL[2:]
    mm = re.match(r"^\s*label (l_brk__\d+)$", lines[body_close + 1])
    own_brk = mm.group(1) if mm else None

    def W(a, b):
        return "acc(%s(%s), write) --* acc(%s(%s), write)" % (PW, a, PW, b)

    # --- the fold on demand over the cursor at the back edge: the last block `if (perm(PL(v)) < write) {` at body indent
    bi = ind + "  "
    fod_start = None
    for k in range(body_close, body_open, -1):
        if lines[k] == "%sif (perm(%s(%s)) < write) {" % (bi, PL, v):
            fod_start = k
            break
    if fod_start is None:
        raise SystemExit("no back-edge fold on demand")
    fod_end = block_end(lines, fod_start)
    # its two instance rows follow
    rows_end = fod_end
    while lines[rows_end + 1].startswith(bi + "assert ") and "forperm" not in lines[rows_end + 1]:
        rows_end += 1
    fod_text = lines[fod_start:rows_end + 1]

    def fod(var, indent):
        """the fold on demand and its rows over another variable, at another indent."""
        res = []
        for l in fod_text:
            assert l.startswith(bi)
            res.append(indent + re.sub(r"\b%s\b" % re.escape(v), var, l[len(bi):]))
        return res

    def package_step(indent):
        s = []
        guard = "always-package" not in opts
        i2 = indent + ("  " if guard else "")
        if guard:
            s.append("%sif (%s != w_p) {" % (indent, v))
        s.append("%spackage %s {" % (i2, W(v, "w_h")))
        s.append("%s  unfold acc(%s(%s), write)" % (i2, PW, v))
        if "script-no-fold" not in opts:
            s.append("%s  fold acc(%s(w_p), write)" % (i2, PL))
        s.append("%s  fold acc(%s(w_p), write)" % (i2, PW))
        s.append("%s  apply %s" % (i2, W("w_p", "w_h")))
        s.append("%s}" % i2)
        if guard:
            s.append("%s}" % indent)
        return s

    def giveback(a, indent):
        s = ["%sif (perm(%s) > none) {" % (indent, W("w_c", "w_h"))]
        s += fod("w_c", indent + "  ")
        s.append("%s  fold acc(%s(w_c), write)" % (indent, PW))
        s.append("%s  apply %s" % (indent, W("w_c", "w_h")))
        s.append("%s  unfold acc(%s(w_h), write)" % (indent, PW))
        s.append("%s}" % indent)
        return s

    out_lines = []
    first_goto_seen = False
    i = 0
    n = len(lines)
    in_method_after_loop = False
    pred_done = any(x.startswith("predicate %s(" % PW) for x in lines)
    label_done = False
    while i < n:
        l = lines[i]
        # the wrapper predicate, after the node predicate's declaration
        if not pred_done and l.startswith("predicate %s(" % PL):
            e = block_end(lines, i)
            out_lines += lines[i:e + 1]
            out_lines += ["", "predicate %s(x: Ref) {" % PW,
                          "  acc(%s(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))" % PL, "}"]
            i = e + 1
            pred_done = True
            continue
        if l == "  var %s: Ref" % v and i < wi:
            out_lines.append(l)
            out_lines += ["  var w_h: Ref", "  var w_p: Ref", "  var w_c: Ref"]
            i += 1
            continue
        if i == wi:
            out_lines += ["%sw_h := %s" % (ind, v), "%spackage %s" % (ind, W(v, "w_h"))]
            out_lines.append(l)
            i += 1
            continue
        if i == di:
            out_lines.append("%s  invariant %s" % (ind, W(v, "w_h")))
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
            if m and m.group(2).startswith("l_brk") and m.group(2) != own_brk:
                m = None  # a jump of a loop inside this one
            if m:
                if not first_goto_seen:
                    first_goto_seen = True  # the loop's own exit test: the state is the invariant's
                elif "no-exit-step" not in opts:
                    gi = m.group(1)
                    out_lines += fod(v, gi)
                    out_lines += package_step(gi)
                    out_lines.append("%sw_c := %s" % (gi, v))
                out_lines.append(l)
                i += 1
                continue
            if l.startswith(bi + "assert forperm t: Ref [t.tok]") and i > rows_end:
                if "no-backedge-package" not in opts:
                    out_lines += package_step(bi)
                out_lines.append(l)
                i += 1
                continue
            if l.startswith(bi + "assert forperm x: Ref [%s(x)]" % PL) and i > rows_end:
                out_lines.append(l)
                out_lines.append("%sassert forperm a: Ref, b: Ref [%s] :: (a == %s) && (b == w_h)" % (bi, W("a", "b"), v))
                i += 1
                continue
            out_lines.append(l)
            i += 1
            continue
        if i == body_close:
            out_lines.append(l)
            in_method_after_loop = True
            i += 1
            continue
        if in_method_after_loop:
            if re.match(r"^\s*label l_brk__\d+$", l) and not label_done:
                label_done = True
                out_lines.append(l)
                out_lines.append("%sw_c := %s" % (ind, v))
                if "eager-apply" in opts:
                    out_lines += giveback("w_h", ind)
                i += 1
                continue
            m = re.match(r"^(\s*)if \(perm\(%s\((.+)\)\) < write\) \{$" % re.escape(PL), l)
            if m and len(m.group(1)) == 2 and "no-giveback" not in opts:
                out_lines += giveback(m.group(2), m.group(1))
                out_lines.append(l)
                i += 1
                continue
            # an inserted unfold after the loop over a variable: give back first when it is the head and not the cursor
            m = re.match(r"^(\s*)if \(\(\((\w+) != null\) && \(perm\(.*== none\)\) && \(perm\(%s\(\2\)\) >= write\)\) \{$" % re.escape(PL), l)
            if m and len(m.group(1)) == 2 and "no-giveback" not in opts:
                a = m.group(2)
                pass
                out_lines.append(l)
                i += 1
                continue
            if l.startswith("  assert forperm x: Ref [%s(x)]" % PL):
                ex = re.findall(r"\(x == (\w+)\)", l)
                ex = [e for e in ex if e != "null"]
                cond = "(w_h != null)" + "".join(" && (w_h != %s)" % e for e in ex)
                if "no-loop-row" not in opts:
                    out_lines.append("  assert (%s) ==> (perm(%s(w_h)) < write)" % (cond, PL))
                out_lines.append(l)
                if "no-wand-rows" not in opts:
                    out_lines.append("  assert perm(%s) == none" % W("w_c", "w_h"))
                    out_lines.append("  assert forperm a: Ref, b: Ref [%s] :: (a == w_c) && (b == w_h)" % W("a", "b"))
                    out_lines.append("  assert forperm x: Ref [%s(x)] :: false" % PW)
                i += 1
                continue
            if l == "}":
                in_method_after_loop = False
        out_lines.append(l)
        i += 1
    open(out, "w").write("\n".join(out_lines))


if __name__ == "__main__":
    main()
