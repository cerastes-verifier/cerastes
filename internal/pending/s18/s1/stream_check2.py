#!/usr/bin/env python3
"""The orchestrator's stream rule, over the driver's annotated reading, for the corpus' files that include a user header.
Usage: stream_check.py <worktree> <list of test files>   (reads each test's mode: and -D options)"""
import re, subprocess, sys, os

W = sys.argv[1]
S = os.path.join(W, "build/s18/s1/il-analyst")
PROTECTED = ("/usr/", os.path.join(W, "include/cerastes.h"), os.path.join(W, "third_party/vlibc/include/vlibc"),
             os.path.join(W, "third_party/vlibc/src"), os.path.join(W, "scripts/testdata/"))
TOK = re.compile(r'(?:u8|u|U|L)?R"([^\s()\\]{0,16})\(.*?\)\1"|(?:u8|u|U|L)?"(?:\\.|[^"\\\n])*"|'
                 r"(?:u8|u|U|L)?'(?:\\.|[^'\\\n])*'|\.?\d(?:'?[\w.]|[eEpP][+-])*|[^\W\d]\w*|<<=|>>=|\.\.\.|->\*|<=>|"
                 r"::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%^&|]=|##|\S", re.S)
MARKER = re.compile(r'^\s*#\s*(?:line\s+)?(\d+)\s*(?:"((?:\\.|[^"\\])*)")?[\s\d]*$')


def check(path, mode, opts):
    args = [os.path.join(S, "pp.sh"), path]
    # the helper's saved options are c23 / c++20
    r = subprocess.run(args[:1] + opts + args[1:], capture_output=True, text=True, errors="replace", timeout=120)
    files, cur, primary = [], None, None
    toks = []
    for line in r.stdout.split("\n"):
        m = MARKER.match(line)
        if m:
            if m.group(2) is not None:
                cur = m.group(2)
                if primary is None:
                    primary = cur
            continue
        if line.lstrip().startswith("#"):
            continue
        for t in TOK.finditer(line):
            toks.append((t.group(0), cur))
            if t.group(0) == "#":
                return "MIDLINE-# in %s" % cur
    def user(f):
        return f is not None and f != primary and not os.path.realpath(f).startswith(PROTECTED) and not f.startswith("<")
    # positions: the last time a user file was current, over markers, so re-scan the markers with token counts
    n, cur, last_leave, was_user = 0, None, None, False
    for line in r.stdout.split("\n"):
        m = MARKER.match(line)
        if m:
            if m.group(2) is not None:
                new = m.group(2)
                if was_user and new == primary:
                    last_leave = n
                if user(new):
                    was_user = True
                elif new == primary:
                    was_user = False
                cur = new
            continue
        if line.lstrip().startswith("#"):
            continue
        n += len(TOK.findall(line)) if False else sum(1 for _ in TOK.finditer(line))
    if last_leave is None:
        return "no-user-header-read" + (" (rc %d)" % r.returncode if r.returncode else "")
    probs = []
    own = [t for t, f in toks[:last_leave] if f == primary]
    if own:
        probs.append("own tokens before last leave: %s" % " ".join(own[:12]))
    bal = 0
    b = {"(": 0, "[": 0, "{": 0}
    for t, _ in toks[:last_leave]:
        if t in b:
            b[t] += 1
        elif t in (")", "]", "}"):
            b[{")": "(", "]": "[", "}": "{"}[t]] -= 1
    if any(b.values()):
        probs.append("unbalanced %s" % b)
    st = []
    pair = {")": "(", "]": "[", "}": "{", ":>": "<:", "%>": "<%"}
    for t, _ in toks[:last_leave]:
        if t in ("(", "[", "{"):
            st.append(t)
        elif t in (")", "]", "}"):
            if not st or st.pop() != pair[t]:
                probs.append("nesting at %r" % t)
                break
    if last_leave and toks[last_leave - 1][0] not in (";", "}"):
        probs.append("ends with %r" % toks[last_leave - 1][0])
    if last_leave and toks[last_leave - 1][0] == "}":
        nx = toks[last_leave][0] if last_leave < len(toks) else None
        nx2 = toks[last_leave + 1][0] if last_leave + 1 < len(toks) else None
        ops = ("and", "or", "xor", "bitand", "bitor", "not_eq", "and_eq", "or_eq", "xor_eq")
        ok = nx is None or (nx == "[" and nx2 == "[") or (re.match(r"[^\W\d]\w*$", nx) and nx not in ops)
        print("  }-end: next %r %r -> %s (%s)" % (nx, nx2, "ok" if ok else "REFUSED", os.path.relpath(path, W)))
        if not ok:
            probs.append("} followed by %r" % nx)
    return "; ".join(probs) if probs else "ok"


def main():
    import collections
    c = collections.Counter()
    for path in sys.argv[2:]:
        head = []
        for l in open(path, errors="replace"):
            if not l.startswith("//") and l.strip():
                break
            head.append(l)
        kind = next((re.match(r"//\s*expect:\s*(\S+)", l).group(1) for l in head if re.match(r"//\s*expect:", l)), "?")
        modes = []
        for l in head:
            m = re.match(r"//\s*mode:\s*(.*)", l)
            if m:
                modes += [x.strip() for x in m.group(1).split(",")]
        modes = modes or (["c++20"] if path.endswith(".cpp") else ["c23"])
        opts = []
        for l in head:
            m = re.match(r"//\s*verify-options:\s*(.*)", l)
            if m:
                opts += [x for x in m.group(1).split() if x.startswith("-D")]
        for mode in modes:
            p = path
            if mode == "c++20" and path.endswith(".c"):
                extra = ["__CXX__"]
            res = check(p, mode, opts) if not (mode == "c++20" and path.endswith(".c")) else check_cxx(p, opts)
            c[(kind, res.split(":")[0] if res != "ok" else "ok")] += 1
            if res != "ok":
                print("%s [%s %s] %s" % (os.path.relpath(path, W), kind, mode, res))
    for k, v in sorted(c.items()):
        print(k, v)


def check_cxx(path, opts):
    """A .c file in c++20 mode: the C++ options, with the language forced."""
    import shutil, tempfile
    os.environ["PP_LANG"] = "cxx"
    try:
        return check(path, "c++20", opts)
    finally:
        del os.environ["PP_LANG"]


main()
