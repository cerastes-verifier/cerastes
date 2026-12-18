"""Generator core for test-mutator-c2t's Part C2 tests (const arrays; writes files under tests/)."""
import os, re, sys

W = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6"
SL = '''size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}
'''
TESTS = []
BOTH = "c23, c++20"


def T(name, kind, item, pins, prereg, body, expects=None, twin=None, mode=BOTH,
      native=None, includes=None, cnote=None, ext=".c", vopts=None, timeout=None, rule="", u="", corr=""):
    """kind: 'pos' (tests/memory), 'neg' (tests/memory/negative), 'lpos' (tests/long/memory),
    'lneg' (tests/long/memory/negative; test-mutator-c4); timeout: a `// timeout:` line (long tier).
    expects: list of strings with {0}, {1}.. for the lines of the n-th '// <- here' marker;
    None means verified."""
    TESTS.append(dict(name=name, kind=kind, item=item, pins=pins, prereg=prereg, body=body,
                      expects=expects, twin=twin, mode=mode, native=native,
                      includes=includes, cnote=cnote, ext=ext, vopts=vopts, timeout=timeout, rule=rule, u=u, corr=corr))


def render(t):
    inc = t["includes"] if t["includes"] is not None else ["<cerastes.h>", "<stddef.h>"]
    native = t["native"] if t["native"] is not None else (t["expects"] is None)
    head_len_guess = 0
    body = t["body"].lstrip("\n")
    body = body.replace("@SL@", SL)
    # EDG in C++ mode reports #550 for a local initialized from an array read and used only in a (void) cast
    # or a check: use it in the return of the function instead (x - x), as the existing tests do (`return s - s;`)
    names = re.findall(r"^  [A-Za-z ]+ (\w+) = [A-Za-z_]\w*\[[^\n]*;\n(?=(?:.*\n)*?  \(void\)\1;)", body, flags=re.M)
    if names:
        for n in names:
            body = body.replace("  (void)%s;\n" % n, "", 1)
        assert "  return 0;\n" in body, (t["name"], names)
        expr = " + ".join("(int)(%s - %s)" % (n, n) for n in names)
        body = body.replace("  return 0;\n", "  return %s;\n" % expr, 1)

    def build(lines_for_expects):
        h = []
        if t["expects"] is None:
            h.append("// expect: verified")
        else:
            for e in lines_for_expects:
                h.append("// expect: " + e)
        if native:
            h.append("// expect: native-ok")
        h.append("// mode: " + t["mode"])
        if t["cnote"]:
            h.append("// " + t["cnote"])
        if t.get("timeout"):
            h.append("// timeout: %d" % t["timeout"])
        if t.get("vopts"):
            h.append("// verify-options: " + t["vopts"])
        if t["twin"]:
            h.append("// twin: " + t["twin"])
        h.append("// Pins: " + t["pins"])
        h.append("// Pre-registered from record 0075 " + t["item"] + " (Part C2), before any run: " + t["prereg"])
        if t.get("corr"):
            h.append("// Corrected after its first run (question 160): " + t["corr"])
        for i in inc:
            h.append("#include " + i)
        return "\n".join(h) + "\n" + body
    # two passes: placeholders -> line numbers
    n = len(t["expects"]) if t["expects"] else 0
    text = build(["X"] * n)
    lines = text.split("\n")
    marks = [i + 1 for i, l in enumerate(lines) if "// <- here" in l]
    if t["expects"]:
        exp = []
        for e in t["expects"]:
            exp.append(re.sub(r"\{(\d+)\}", lambda m: str(marks[int(m.group(1))]), e))
        text = build(exp)
        lines = text.split("\n")
        marks2 = [i + 1 for i, l in enumerate(lines) if "// <- here" in l]
        assert marks == marks2, (t["name"], marks, marks2)
    else:
        assert not marks, t["name"]
    if not text.endswith("\n"):
        text += "\n"
    return text


def write_all(only=None):
    man = []
    seen = set()
    for t in TESTS:
        assert t["name"] not in seen, t["name"]
        seen.add(t["name"])
        d = os.path.join(W, {"neg": "tests/memory/negative", "pos": "tests/memory",
                             "lpos": "tests/long/memory", "lneg": "tests/long/memory/negative"}[t["kind"]])
        p = os.path.join(d, t["name"] + t["ext"])
        txt = render(t)
        if os.path.exists(p) and "(Part C2)" not in open(p).read():
            raise SystemExit("refusing to overwrite " + p)
        with open(p, "w") as f:
            f.write(txt)
        exp = ";".join(t["expects"]) if t["expects"] else "verified"
        man.append("\t".join([os.path.relpath(p, W), t["mode"], re.sub(r"\{(\d+)\}", "L?", exp), t["item"], t["rule"], t["u"]]))
    with open(os.path.join(W, "build/m4.6/s5/test-mutator-c2t/manifest.tsv"), "w") as f:
        f.write("\n".join(man) + "\n")
    print(len(TESTS), "tests")
