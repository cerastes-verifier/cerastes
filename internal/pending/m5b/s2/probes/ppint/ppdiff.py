#!/usr/bin/env python3
"""Differential test of #if values: EDG (branch m5b-i, --diag_error=pp_value_wraps) against clang-21 and gcc-16.
usage: ppdiff.py <c|cpp> <number of expressions> <seed>.  Fixed seed; at most 4 processes."""
import concurrent.futures, json, os, random, re, subprocess, sys, collections
from pathlib import Path

D = Path(__file__).resolve().parent
EDG_TREE = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-i"
ENV = dict(os.environ, EDG_BASE=EDG_TREE + "/bases/docker/dev-env/gcc")
INC = "/usr/lib/llvm-21/lib/clang/21/include"
BATCH = 1000
M64 = (1 << 64) - 1
SMAX = (1 << 63) - 1
SMIN = -(1 << 63)


def cmds(lang):
    std = "--c23" if lang == "c" else "--c++20"
    edg = [str(D / "cpfe"), "--clang_version=210108", std, "--display_error_number", "--no_wrap_diagnostics",
           "--error_limit=10000000", f"--sys_include={INC}", "-E"]
    return {
        "edg0": edg,
        "edg": [str(D / "cpfe"), "--clang_version=210108", std, "--diag_error=pp_value_wraps",
                "--display_error_number", "--no_wrap_diagnostics", "--error_limit=10000000", f"--sys_include={INC}", "-E"],
        "clang": ["/usr/bin/clang-21" if lang == "c" else "/usr/bin/clang++-21", "-std=c23" if lang == "c" else "-std=c++20",
                  "-E", "-P", "-ferror-limit=0"],
        "gcc": ["/usr/bin/gcc-16" if lang == "c" else "/usr/bin/g++-16", "-std=c23" if lang == "c" else "-std=c++20",
                "-E", "-P", "-ftrack-macro-expansion=0"],
    }


# ---- expression generator.  A node: (text, value or None, unsigned, flags) ----
class V:
    __slots__ = ("t", "v", "u", "f", "op")

    def __init__(self, t, v, u, f, op):
        self.t, self.v, self.u, self.f, self.op = t, v, u, f, op


def norm(v, u):
    v &= M64
    if not u and v > SMAX:
        v -= 1 << 64
    return v


BASE = [0, 1, 2, 31, 32, 63, 64, 2**31 - 1, 2**31, 2**32, SMAX]
SMALL = [0, 1, 2, 3, 5, 7, 31, 32, 63, 64, 100, 127, 128, 255, 256, 65535, 65536]
PROFILE = ["edge"]


def literal(r):
    k = r.random()
    if k < 0.08:
        t, v = r.choice([("'a'", 97), ("'\\0'", 0), ("'\\xff'", -1), ("'\\x80'", -128), ("'ab'", 97 * 256 + 98),
                         ("L'a'", 97), ("L'\\xffffffff'", -1), ("'\\x7f'", 127), ("'\\n'", 10)])
        return V(t, v, False, set(), "char")
    if k < 0.11:
        t, v = r.choice([("true", 1), ("false", 0)])
        return V(t, v, False, set(), "bool")
    if k < 0.15:
        t, v = r.choice([("defined M0", 1), ("defined(M1)", 1), ("defined UNDEF1", 0), ("__has_include(<stddef.h>)", 1),
                         ("__has_include(<no_such_header.h>)", 0), ("UNDEF2", 0), ("undefined_name", 0)])
        return V(t, v, False, set(), "pp")
    small = PROFILE[0] == "small" and r.random() < 0.95
    n = r.choice(SMALL if small else BASE)
    if r.random() < (0.0 if small else 0.04):
        n = r.choice([2**63, M64, 2**63 + 1, 2**32 - 1])
        suffix = r.choice(["u", "ull", "UL", "", ""])
        hexa = True
    else:
        suffix = r.choice(["", "", "", "", "u", "l", "ll", "ul", "ull", "U", "L", "LL", "uLL", "lu", "llu"])
        hexa = r.random() < 0.15
    if hexa:
        body = hex(n) if r.random() < 0.7 else "0X%X" % n
    elif r.random() < 0.07:
        body = bin(n)
    elif r.random() < 0.06 and n:
        body = "0%o" % n
    else:
        body = str(n)
    if r.random() < 0.07 and len(body) > 3:
        i = r.randrange(3 if body[:2].lower() in ("0x", "0b") else 1, len(body))
        if i < len(body) and body[i - 1].isalnum() and body[i].isalnum():
            body = body[:i] + "'" + body[i:]
    u = "u" in suffix.lower() or n > SMAX
    t = body + suffix
    node = V(t, n, u, set(), "lit")
    if r.random() < 0.08:
        # a macro that expands to the literal
        name = "C%d" % r.randrange(40)
        node.t = name
        node.v, node.u = MACROS[name][1], MACROS[name][2]
    return node


MACROS = {}


def make_macros(r):
    for i in range(40):
        n = r.choice(BASE)
        s = r.choice(["", "", "u", "ll", "ull"])
        neg = r.random() < 0.2
        t = str(n) + s
        v, u = n, "u" in s
        if neg:
            t = "(-%s)" % t
            v = norm(-n, u)
        MACROS["C%d" % i] = (t, v, u)


BIN = ["+", "-", "*", "/", "%", "<<", ">>", "<", ">", "<=", ">=", "==", "!=", "&", "^", "|", "&&", "||"]
ALT = {"&&": "and", "||": "or", "&": "bitand", "|": "bitor", "^": "xor", "!=": "not_eq", "!": "not", "~": "compl"}


def binop(op, a, b):
    f = set(a.f) | set(b.f)
    if op in ("&&", "||"):
        av = a.v
        if av is None:
            return None, False, f
        if (op == "&&" and av == 0) or (op == "||" and av != 0):
            return (0 if op == "&&" else 1), False, set(a.f)
        if b.v is None:
            return None, False, f
        return int(b.v != 0), False, f
    if a.v is None or b.v is None:
        return None, False, f
    if op in ("<<", ">>"):
        u = a.u
        n = b.v
        if n < 0 or n >= 64:
            f.add("badshift")
            return None, u, f
        if op == "<<":
            exact = a.v << n
            res = norm(exact, u)
            if res != exact:
                f.add("wrap" if u else "ovf")
        else:
            res = a.v >> n
        return res, u, f
    u = a.u or b.u
    x, y = norm(a.v, u), norm(b.v, u)
    if u and (x != a.v or y != b.v):
        f.add("conv")
    if op in ("/", "%"):
        if y == 0:
            f.add("div0")
            return None, u, f
        q = abs(x) // abs(y)
        if (x < 0) != (y < 0):
            q = -q
        exact = q if op == "/" else x - q * y
        if not u and q > SMAX:
            f.add("ovf")
        return norm(exact, u), u, f
    if op in ("+", "-", "*"):
        exact = x + y if op == "+" else x - y if op == "-" else x * y
        res = norm(exact, u)
        if res != exact:
            f.add("wrap" if u else "ovf")
        return res, u, f
    if op in ("&", "^", "|"):
        res = x & y if op == "&" else x ^ y if op == "^" else x | y
        return norm(res, u), u, f
    res = {"<": x < y, ">": x > y, "<=": x <= y, ">=": x >= y, "==": x == y, "!=": x != y}[op]
    return int(res), False, f


def expr(r, depth, cpp):
    if depth == 0 or r.random() < 0.28:
        return literal(r)
    k = r.random()
    if k < 0.16:
        a = expr(r, depth - 1, cpp)
        op = r.choice(["+", "-", "~", "!"])
        f = set(a.f)
        if a.v is None:
            v, u = None, a.u
        elif op == "+":
            v, u = a.v, a.u
        elif op == "-":
            v, u = norm(-a.v, a.u), a.u
            if v != -a.v:
                f.add("wrap" if a.u else "ovf")
        elif op == "~":
            v, u = norm(~a.v, a.u), a.u
        else:
            v, u = int(a.v == 0), False
        o = op
        if cpp and op in ALT and r.random() < 0.05:
            o = ALT[op] + " "
        inner = a.t if a.op in ("lit", "char", "bool", "pp") and not (a.t.startswith("defined")) else "(" + a.t + ")"
        if o in "+-" and inner[0] in "+-":
            inner = " " + inner
        return V(o + inner, v, u, f, "un" + op)
    if k < 0.24:
        c = expr(r, depth - 1, cpp)
        a = expr(r, depth - 1, cpp)
        b = expr(r, depth - 1, cpp)
        u = a.u or b.u
        if c.v is None:
            v, f = None, set(c.f)
        else:
            s = a if c.v else b
            f = set(c.f) | set(s.f)
            v = None if s.v is None else norm(s.v, u)
            if s.v is not None and v != s.v:
                f.add("conv")
        return V("(%s) ? (%s) : (%s)" % (c.t, a.t, b.t), v, u, f, "?:")
    op = r.choice(BIN)
    a = expr(r, depth - 1, cpp)
    b = expr(r, depth - 1, cpp)
    if op in ("<<", ">>") and r.random() < 0.6:
        n = r.choice([0, 1, 2, 31, 32, 62, 63, 64, 70])
        b = V(str(n), n, False, set(), "lit")
    v, u, f = binop(op, a, b)
    o = op
    if cpp and op in ALT and r.random() < 0.05:
        o = ALT[op]
    lt = a.t if a.op in ("lit", "char", "bool") else "(" + a.t + ")"
    rt = b.t if b.op in ("lit", "char", "bool") else "(" + b.t + ")"
    if r.random() < 0.03:
        lt, rt = a.t, b.t  # no parentheses: the grammar decides
    return V("%s %s %s" % (lt, o, rt), v, u, f, op)


def vtext(v, u):
    if u:
        return "0x%xull" % (v & M64)
    if v == SMIN:
        return "(-9223372036854775807 - 1)"
    return str(v)


HEAD = "#define M0 0\n#define M1\n"


def head():
    return HEAD + "".join("#define %s %s\n" % (k, t) for k, (t, _, _) in MACROS.items())


def block(lines_cond):
    """Each condition prints `qq <n> 1|0`.  Returns the text and the map line -> index."""
    text = head()
    line = text.count("\n") + 1
    lmap = {}
    out = [text]
    for i, c in enumerate(lines_cond):
        out.append("#if %s\nqq %d 1\n#else\nqq %d 0\n#endif\n" % (c, i, i))
        lmap[line] = i
        line += 5
    return "".join(out), lmap


DIAG = re.compile(r'^"[^"]*", line (\d+): (?:catastrophic )?error #(\d+)(?:-D)?: ')
GDIAG = re.compile(r'^[^:]+:(\d+):\d+: (?:fatal )?error: (.*)$')
MARK = re.compile(r'^\s*qq (\d+) ([01])\s*$', re.M)


def run_one(tool, cmd, f, lmap, n):
    p = subprocess.run(cmd + [f.name], cwd=f.parent, capture_output=True, text=True, env=ENV, errors="replace", timeout=300)
    res = [None] * n
    for m in MARK.finditer(p.stdout):
        res[int(m.group(1))] = int(m.group(2))
    errs = collections.defaultdict(list)
    for l in p.stderr.splitlines():
        m = (DIAG if tool.startswith("edg") else GDIAG).match(l)
        if m:
            i = lmap.get(int(m.group(1)))
            if i is None:
                raise RuntimeError(f"{tool} {f}: error on an unmapped line: {l}")
            errs[i].append(m.group(2))
    missing = [i for i, x in enumerate(res) if x is None]
    if missing:
        raise RuntimeError(f"{tool} {f}: {len(missing)} conditions printed nothing; rc {p.returncode}: {p.stderr[-800:]}")
    return res, errs


def evaluate(lang, name, conds, pool):
    """Run all three tools on the conditions; returns {tool: (bits, errors)}."""
    work = D / "work" / lang
    work.mkdir(parents=True, exist_ok=True)
    text, lmap = block(conds)
    f = work / (name + (".c" if lang == "c" else ".cpp"))
    f.write_text(text)
    out = {tool: run_one(tool, cmd, f, lmap, len(conds)) for tool, cmd in cmds(lang).items()}
    f.unlink()
    return out


def main():
    lang, total, seed = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    cpp = lang == "cpp"
    r = random.Random(seed)
    make_macros(r)
    exprs = []
    for _ in range(total):
        PROFILE[0] = r.choice(["edge", "small", "small"])
        exprs.append(expr(r, r.choice([1, 2, 3, 4, 4]), cpp))

    def batch(k):
        conds = []
        for e in exprs[k:k + BATCH]:
            conds += [e.t, "(%s) == %s" % (e.t, vtext(0 if e.v is None else e.v, e.u))]
        return evaluate(lang, "b%06d" % k, conds, None)

    records = []
    todo = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        starts = list(range(0, total, BATCH))
        for k, res in zip(starts, pool.map(batch, starts)):
            for j, e in enumerate(exprs[k:k + BATCH]):
                rec = {"i": k + j, "t": e.t, "py": e.v, "u": e.u, "f": sorted(e.f), "op": e.op}
                for tool, (bits, errs) in res.items():
                    rec[tool] = [bits[2 * j], bits[2 * j + 1]]
                    rec[tool + "_err"] = sorted(set(errs.get(2 * j, [])))     # the condition itself
                    rec[tool + "_err2"] = sorted(set(errs.get(2 * j + 1, [])))  # the equality probe
                records.append(rec)
                compilers_ok = not rec["clang_err"] and not rec["gcc_err"]
                if not rec["edg_err"]:
                    others = [rec[t] for t in ("clang", "gcc") if not rec[t + "_err"]]
                    if others and (rec["edg_err2"] or rec["edg"][1] == 0 or any(o != rec["edg"] for o in others)):
                        todo.append(rec)
                elif compilers_ok and (rec["clang"] != rec["gcc"] or rec["clang"][1] == 0 or rec["edg0"] != rec["clang"]):
                    todo.append(rec)

        # second pass: the exact value, bit by bit, for every doubtful expression
        def bits_of(chunk):
            conds = []
            for rec in chunk:
                conds += ["(((0ll + (%s)) >> %d) & 1)" % (rec["t"], b) for b in range(64)]
            res = evaluate(lang, "p%07d" % chunk[0]["i"], conds, None)
            for j, rec in enumerate(chunk):
                for tool, (bits, errs) in res.items():
                    if any(errs.get(64 * j + b) for b in range(64)):
                        rec[tool + "_val"] = None
                    else:
                        rec[tool + "_val"] = sum(bits[64 * j + b] << b for b in range(64))
        chunks = [todo[k:k + 100] for k in range(0, len(todo), 100)]
        list(pool.map(bits_of, chunks))
    with open(D / f"res-{lang}-{seed}.jsonl", "w") as out:
        for rec in records:
            out.write(json.dumps(rec) + "\n")
    print(lang, "expressions", len(records), "second pass", len(todo))


if __name__ == "__main__":
    main()
