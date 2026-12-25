import sys, pathlib, re, collections
R = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/audit-r1")
sys.path.insert(0, str(R / "k3/scripts")); sys.dont_write_bytecode = True
import viper_mutate as vm, lint_viper as L
tot = collections.Counter(); bad = 0; muts = collections.Counter(); unl = collections.Counter()
for p in sorted((R / "regen").rglob("*.vpr")):
    t = p.read_text(); ls = t.split("\n"); s = vm.walk_shapes(ls)
    a = len(re.findall(r"^ *if \(w_r_\d+ && \(perm\(acc\(PW_", t, re.M)); b = len(re.findall(r"^ *if \(v_\w+ != w_p_\d+\) \{", t, re.M)); c = len(re.findall(r"^ *package .*[^{]$", t, re.M))
    l = len(re.findall(r"^ *assert \(w_p_\d+ != null\) && ", t, re.M))
    if (len(s.givebacks), len(s.steps), len(s.walks)) != (a, b, c): bad += 1; print("DIFF", p.name, (len(s.givebacks), len(s.steps), len(s.walks)), (a, b, c))
    tot.update(giveback=a, step=b, walk=c, link=l, link_live=len(s.link_rows), wc=len(s.left_at)); tot["files"] += 1; tot["files with a walk"] += c > 0
    pos = "/negative/" not in str(p)
    if c:
        for m in vm.walk_mutants(ls, frozenset(vm.WALK_CLASSES), pos): muts[(m.cls, "pos" if pos else "neg")] += 1
print(dict(tot), "files with a difference:", bad); print(dict(muts))
