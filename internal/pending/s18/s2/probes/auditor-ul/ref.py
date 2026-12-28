# function-level fuzz: chain_head_condition + chain_condition_problem against an independent recursive-descent reference
import importlib.util, random, re, sys
def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(spec); sys.modules[name] = m; spec.loader.exec_module(m); return m
sys.path.insert(0, sys.argv[1] + "/scripts")
lv = load("lv_new", sys.argv[1] + "/scripts/lint_viper.py")
NAMES = {"v_a__1", "v_b__2", "v_p__3", "v_a__1__4", "v_n__0"}
OPS = ["==", "!=", "<", "<=", ">", ">=", "&&", "||"]
def ref(s):
    # returns True iff s is exactly one expression of the grammar
    def leaf(i):
        m = re.compile(r"[A-Za-z_0-9$']+").match(s, i)
        if m:
            t = m.group()
            if t in NAMES or t in ("null", "true", "false") or t == "0" or (t.isascii() and t.isdigit() and t[0] != "0"):
                return m.end()
            return None
        return None
    def expr(i):
        if i < len(s) and s[i] == "(":
            j = i + 1
            if s[j:j+1] == "-":
                j += 1
                m = re.compile(r"(0|[1-9][0-9]*)\)").match(s, j)
                if m and s[j:m.end()].isascii(): return m.end()
                m = re.compile(r"\(-[1-9][0-9]*\)\)").match(s, j)
                if m and s[j:m.end()].isascii(): return m.end()
                return None
            if s[j:j+1] == "!":
                k = expr(j + 1)
                return k + 1 if k is not None and s[k:k+1] == ")" else None
            k = expr(j)
            if k is None: return None
            for op in sorted(OPS, key=len, reverse=True):
                if s.startswith(f" {op} ", k):
                    e = expr(k + len(op) + 2)
                    return e + 1 if e is not None and s[e:e+1] == ")" else None
            return None
        return leaf(i)
    try:
        return expr(0) == len(s) and len(s) > 0
    except RecursionError:
        return None
rnd = random.Random(int(sys.argv[2]))
def gen(d):
    r = rnd.random()
    if d == 0 or r < .25:
        return rnd.choice(sorted(NAMES) + ["null", "true", "false", "0", "7", "2147483647", "(-1)", "(-0)", "(-(-5))"])
    if r < .4: return f"(!{gen(d-1)})"
    return f"({gen(d-1)} {rnd.choice(OPS)} {gen(d-1)})"
FRAG = ["(", ")", " ", "!", "-", "&&", " && ", "||", "==", " == ", "!=", "v_a__1", "v_a__1$", "v_z__9", "d_v_a__1", "t__0", "old(", "perm(", ".v_int", "loc(member(v_n__0, 0), 0).v_ptr_struct_0_node", "null", "nullx", "00", "01", "1", "٣", "é", "'", "$", "//", "/*", "\t", "\u00a0", ",", ";", "{", "}", ") {", "==>", "+", "0", "true", "\x0b", "  ", "?", ":", " in ", "forall x: Int :: "]
def mutate(s):
    for _ in range(rnd.choice([0, 1, 1, 1, 2, 3])):
        r = rnd.random(); i = rnd.randrange(len(s) + 1)
        if r < .4: s = s[:i] + rnd.choice(FRAG) + s[i:]
        elif r < .7: s = s[:i] + s[i + rnd.randint(1, 3):]
        elif r < .85:
            j = rnd.randrange(len(s) + 1); a, b = min(i, j), max(i, j); s = s[:a] + s[b:] if rnd.random() < .5 else s[:b] + s[a:b] + s[b:]
        else: s = s.replace(rnd.choice(["(", ")", " ", "v_a__1"]), rnd.choice(FRAG), 1)
    return s
N = int(sys.argv[3]); yes = no = 0; bad = []
for _ in range(N):
    s = mutate(gen(rnd.randint(0, 4)))
    got = lv.chain_condition_problem(s, NAMES) is None; want = ref(s)
    yes += got; no += not got
    if got != want: bad.append((s, got, want))
print("accepted", yes, "refused", no, "disagreements", len(bad)); [print(repr(b)) for b in bad[:20]]
