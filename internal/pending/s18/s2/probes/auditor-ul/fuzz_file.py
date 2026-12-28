# file-level: mutants of the chain blocks (heads and bodies) of real files under both lints; what the new lint accepts and the base refuses must be item 18's text once the C in front (read by the reference) is taken out
import importlib.util, random, re, sys, time
from pathlib import Path
S = Path(sys.argv[1]); seed = int(sys.argv[2]); budget = float(sys.argv[3]); files = [Path(p) for p in sys.argv[4:]]
sys.path.insert(0, str(S / "audit-u-wt/scripts"))
def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(spec); sys.modules[name] = m; spec.loader.exec_module(m); return m
new = load("lv_new", S / "audit-u-wt/scripts/lint_viper.py"); old = load("lv_old", S / "base-wt/scripts/lint_viper.py")
rnd = random.Random(seed)
TOK = re.compile(r"v_\w+__\d+|t__\d+|loc|member|perm|PL_\w+|\.v_\w+|null|none|write|\d+|&&|\|\||[=!<>]=|.", re.A)
ATOM = re.compile(r"\(v_[A-Za-z0-9_]+__[0-9]+ != 0\)|\(!\(v_[A-Za-z0-9_]+__[0-9]+ != 0\)\)|v_\w+__\d+")
def strip_c(line):
    # take the text between the opening run and the last ` && (root != null)` out (independent of the lint)
    m = re.match(r"^(\s*if )(\(+)(.*) && \((v_\w+__\d+) != null\)\)( && \(perm\(loc\(member\(\4, .*)$", line)
    if m is None: return None
    ind, op, c, root, rest = m.groups()
    for k in range(len(op), 0, -1):
        cc = "(" * (len(op) - k) + c
        if cc.count("(") == cc.count(")"):
            return cc, f"{ind}{'(' * k}{root} != null){rest}"
    return None
def blocks(ls):
    return [i for i in range(len(ls) - 2) if ls[i].lstrip().startswith("if (") and re.match(r"\s*unfold acc\(PL_\w+\(.*\), write\)$", ls[i + 1]) and ls[i + 2].strip() == "}"]
data = []
for f in files:
    t = f.read_text().split("\n"); mp = Path(str(f) + ".map").read_text()
    a, b = new.lint_vpr("\n".join(t), mp, "t.vpr", "t.vpr.map"), old.lint_vpr("\n".join(t), mp, "t.vpr", "t.vpr.map")
    print(f.name, "new", len(a), "base", len(b), "blocks", len(blocks(t)), flush=True)
    data.append((f, t, mp, blocks(t)))
t0 = time.time(); n = acc = both = 0; odd = []; kinds = {}
while time.time() - t0 < budget:
    f, t, mp, bl = rnd.choice(data)
    if not bl: continue
    i = rnd.choice(bl); ls = list(t); k = rnd.random()
    line = i if k < .85 else i + 1
    toks = TOK.findall(ls[line]); r = rnd.random()
    body = [j for j, x in enumerate(toks) if x.strip()]
    if r < .25:
        j = rnd.choice(body); d = toks[:j] + toks[j + 1:]
    elif r < .45:
        j, h = rnd.choice(body), rnd.choice(body); d = list(toks); d[j], d[h] = d[h], d[j]
    elif r < .6:
        j = rnd.choice(body); d = toks[:j] + [rnd.choice(toks)] + toks[j:]
    elif r < .8 and line == i:
        c = rnd.choice(["(v_have__1 != 0)", "true", "(!(v_have__1 != 0))", "v_have__1", "(perm(PL_node__0(v_n__0)) >= write)", "((v_have__1 != 0) || true)", "(v_n__0 != null)"])
        s = ls[i]; p = [m.start() for m in re.finditer(r"\(", s)]; q = rnd.choice(p) + 1
        d = [s[:q] + c + " && " + s[q:]] if rnd.random() < .3 else None
        if d is None:
            m = re.search(r"\((\w+ != null)\)", s)
            if m is None: continue
            d = [s[:m.start()] + f"({c} {rnd.choice(['&&', '&&', '||', '==>'])} ({m.group(1)}))" + s[m.end():]]
    else:
        c = strip_c(ls[line])
        if c is None: continue
        d = [c[1]] if rnd.random() < .3 else [ls[line].replace(c[0], rnd.choice([f"({c[0]} && {c[0]})", f"(!{c[0]})", f"{c[0]} && {c[0]}", f"({c[0]})", "false", "none"]), 1)]
    ls[line] = "".join(d)
    if ls == t: continue
    n += 1
    a = new.lint_vpr("\n".join(ls), mp, "t.vpr", "t.vpr.map")
    if a: continue
    acc += 1
    b = old.lint_vpr("\n".join(ls), mp, "t.vpr", "t.vpr.map")
    if not b: both += 1; continue
    # the new lint alone accepts: with every C out, the base must accept
    ls2 = list(ls); cs = []
    for j in blocks(ls):
        c = strip_c(ls[j])
        if c is not None: cs.append(c[0]); ls2[j] = c[1]
    if not cs or old.lint_vpr("\n".join(ls2), mp, "t.vpr", "t.vpr.map"): odd.append((f.name, i + 1, ls[line].strip()))
    for c in cs: kinds[c] = kinds.get(c, 0) + 1
print("mutants", n, "accepted by new", acc, "by both", both, "ODD", len(odd)); [print("  ODD", o) for o in odd[:20]]
print("conditions of accepted mutants:", sorted(kinds.items(), key=lambda x: -x[1])[:40])
