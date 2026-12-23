#!/usr/bin/env python3
# edit.py name...: vpr/<name>.vpr -> fn/<name>.vpr: the cells of the u64 stand-in become the record's (`v_fn_0_step: Int`,
# `d_fn_0_step`), every range fact and range row on such a value is replaced (`true` / `false`), and for the `pred*`
# programs (but pred_noclause_fail) the value clause `h->cb != NULL` joins the predicate body, with its row before each
# `fold` on the fold's own line.  Line numbers are kept, so vpr/<name>.vpr.map still applies.
import re, sys, shutil
MAX = "18446744073709551615"

def group_back(s, close):
    depth = 0
    for i in range(close, -1, -1):
        if s[i] == ")":
            depth += 1
        elif s[i] == "(":
            depth -= 1
            if depth == 0:
                return i
    raise ValueError("unbalanced")

def strip(line):
    n = 0
    # facts: (0 <= T) && (T <= MAX)
    while True:
        k = line.find(" <= %s)" % MAX)
        if k < 0:
            break
        close = k + len(" <= %s)" % MAX) - 1
        open_ = group_back(line, close)
        t = line[open_ + 1:k]
        first = "(0 <= %s) && " % t
        start = open_ - len(first)
        if start < 0 or line[start:open_] != first:
            raise ValueError("not a range fact: " + line[max(0, open_ - 80):close + 1])
        line = line[:start] + "true" + line[close + 1:]
        n += 1
    # rows: (T < 0) || (MAX < T)
    while True:
        k = line.find("(%s < " % MAX)
        if k < 0:
            break
        depth = 0
        for j in range(k, len(line)):
            depth += {"(": 1, ")": -1}.get(line[j], 0)
            if depth == 0:
                break
        t = line[k + len("(%s < " % MAX):j]
        first = "(%s < 0) || " % t
        start = k - len(first)
        if start < 0 or line[start:k] != first:
            raise ValueError("not a range row: " + line)
        line = line[:start] + "false" + line[j + 1:]
        n += 1
    return line, n

total = 0
for name in sys.argv[1:]:
    out = []
    for line in open("vpr/%s.vpr" % name).read().split("\n"):
        line, n = strip(line)
        total += n
        line = re.sub(r"\bv_ulong\b", "v_fn_0_step", line)
        line = re.sub(r"\bd_ulong\b", "d_fn_0_step", line)
        out.append(line)
    if name.startswith("pred") and name != "pred_noclause_fail":
        i = next(k for k, l in enumerate(out) if l.startswith("predicate P_holder__"))
        out[i + 1] = out[i + 1] + " && (loc(member(p, 0), 0).v_fn_0_step != 0)"
        folds = 0
        for k, l in enumerate(out):
            m = re.match(r"(\s*)fold acc\(P_holder__\d+\((\w+)\), write\)$", l)
            if m:
                out[k] = "%sassert loc(member(%s, 0), 0).v_fn_0_step != 0; %s" % (m.group(1), m.group(2), l.strip())
                folds += 1
        assert folds, name
    text = "\n".join(out)
    code = re.sub(r"//.*", "", text)
    if MAX in code or "ulong" in code:
        print("left in", name, [l for l in out if MAX in l or "ulong" in l][:2])
    open("fn/%s.vpr" % name, "w").write(text)
    shutil.copy("vpr/%s.vpr.map" % name, "fn/%s.vpr.map" % name)
print("replaced", total)
