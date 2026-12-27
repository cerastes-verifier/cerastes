# Lengths of stringized arguments: cerastes's front end against gcc 16 and clang 21 (program macros only).
import os, re, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__))
W = HERE.split("/build/m5b-keep-written/")[0]
FE = W + "/build/m5b-keep-written/b1/frozen/c1/cerastes-fe"

DEFS = r'''#define S_(x) #x
#define XS(x) S_(x)
#define SV_(...) #__VA_ARGS__
#define XV(...) SV_(__VA_ARGS__)
#define EMPTY
#define EMPTY2 EMPTY
#define F(x) x
#define G(x) F(x)
#define H(x) (x)
#define SP(x) x x
#define LS(x)  x  y
#define ID(...) __VA_ARGS__
#define OB ab
#define OB2 a  b
#define CAT(a, b) a##b
#define CAT3(a, b, c) a ## b ## c
#define NOTHING(x)
#define PLUS +
#define MINUS -
#define ONE 1
#define DOT .
#define SELF SELF x
#define V(a, ...) a __VA_OPT__(, __VA_ARGS__)
#define VO(...) x __VA_OPT__( __VA_ARGS__ ) y
#define VOS(...) __VA_OPT__(a) b
#define GV(a, ...) a, ##__VA_ARGS__
#define TWO(a, b) a b
#define TWOT(a, b) a##b c
#define LEAD(x) pre x
#define TRAIL(x) x post
#define PAR (
#define RPAR )
#define COMMA ,
#define SEMI ;
#define OP(x) x+
#define FL(x) [x]
#define PASTE_EMPTY(a) a##EMPTY
#define PM(a, b) a ## b
#define EL(x) x EMPTY
#define LE(x) EMPTY x
'''

TEXTS = [
    "a b", "a   b", "  a  ", "a\tb", "a/**/b", "a /* c */ b", "a/* c */ /* d */b", "a \\\nb", "a\\\nb", "a //c\n b", "\na\n\nb\n",
    "a EMPTY b", "a EMPTY EMPTY b", "EMPTY a", "a EMPTY", "EMPTY", "EMPTY EMPTY", "a EMPTY2 b", "aEMPTY", "(EMPTY)", "( EMPTY )", "(a EMPTY)", "(EMPTY a)",
    "-EMPTY-", "- EMPTY-", "+EMPTY +", "a(EMPTY)b", "a EMPTY(b)", "a,EMPTY" if False else "(a,EMPTY)", "[EMPTY]", "{ EMPTY }",
    "F( a )b", "F( a ) b", "F(a)b", "F(a)F(b)", "F(a) F(b)", "a F() b", "a F( ) b", "aF()", "F()b", "F()", "F()F()", "F(F(a))b", "G(a)b", "G( G( a ) )", "F(G(a)) b",
    "H( a )b", "H()", "H( EMPTY )", "H(EMPTY a EMPTY)", "SP(a)", "SP( )", "(SP( ))", "LS(q)", "(LS())", "ID()", "a ID() b", 
    "OB", "OB2", "OB OB", "OB2OB2" , "OB2 c", "cOB2", "(OB2)", "CAT(a,b)c", "CAT(a, b) c", "CAT( , ) d", "a CAT(,) b", "CAT(a,) b", "a CAT(,b)", "CAT3(a,,c)", "CAT3(,,)",
    "a CAT3(,,) b", "NOTHING(q) a", "a NOTHING(q) b", "a NOTHING( ) NOTHING( ) b", "-PLUS", "+PLUS", "PLUS PLUS", "PLUSPLUS", "PLUS+", "x MINUS>", "1 ONE.ONE", "ONE DOT ONE", "DOT DOT DOT",
    "SELF", "a SELF b", "V(a)", "V(a,)", "VO()", "VO( a  b )", "VO(EMPTY)", "VOS()", "VOS(q)", "VOS(EMPTY)", "GV(a)", 
    "TWO(a,)", "TWO(,b)", "TWO(,)", "a TWO(,) b", "TWOT(,)", "TWOT(a,)", "LEAD()", "a LEAD() b", "TRAIL()", "a TRAIL() b",
    "PAR a RPAR", "a SEMI b", "OP(a)b", "OP(a) b", "OP()", "OP()OP()", "FL (1)", "FL", "FL EMPTY (1)", "F EMPTY (a)", "F (a)", "F\n(a)", "F\n(\na\n)\nb",
    "PASTE_EMPTY(x)", "PASTE_EMPTY()", "PM(a EMPTY, b)", "EL(a)b", "LE(a)b", "(EL())", "(LE())", "EL(EL(a))", "a EL() b", "a LE() b",
    "\"a  b\"  'c'", "\"\\\"\" x", "'\\'' y", "1.5e+10  x", "0x1p-2", "<: :>", "%: %:%:", "a->*b", "a . b", "a.b", "::x", "< :: >", "a ## b", "#", "@", "$ a", "` x", "\\u00e9 x", "é  é",
    "x = F( 1 ) + G( 2 ) ;", "F(a b)F(c d)", "F(  a  )  F(  b  )", "H(F( a ))H(b)", "F(EMPTY)", "a F(EMPTY) b", "a F(EMPTY EMPTY) b", "F(a EMPTY)b", "F(EMPTY a)b", "a G(EMPTY) b",
    "F(/**/a/**/)b", "F( a /* c */ )b", "a/**/EMPTY/**/b",
]

VARTEXTS = ["a ID( b , c ) d", "ID(a,  b)", "V(a, b)", "V( a , b , c )", "GV(a, b)", "GV( a , b )", "a COMMA b", "a ,b", "a , b , c", "EMPTY, EMPTY", "a,EMPTY,b", "F( a ),F(b)", " , ", "a,", ",a", "ID( a , b ) , c", "V( a , b ), c"]


# Added: universal character names, prefixes, splices inside literals, things that pre-expansion runs that are no macros.
TEXTS += ['"\\u00e9"', "'\\u00e9'", '"é"', "\\u00e9", 'L"a" u\'b\' U"c" u8"d"', '"a\\\nb"', "a\\\n\\\nb", '_Pragma("once") a', 'a _Pragma("once")',
          "defined(x)", "1'000'000", "a??=b", '"??="', '"\\x41\\101"', '"\\n\\t"', "' '", '"  a  b  "']
CXX_TEXTS = ['R"(a\\b "q")"', 'R"x(\n)x"', 'R"(a\nb)"', 'R"(\\u00e9)"', '"a"_s', 'a<::b>']

def lines(cpp):
    out = []
    texts = TEXTS + (CXX_TEXTS if cpp else [])
    for t in texts:
        out.append("XS(%s)" % t)
    for t in texts:
        out.append("S_(%s)" % t)
    for t in VARTEXTS:
        out.append("XV(%s)" % t)
        out.append("SV_(%s)" % t)
    return out

def run(mode):
    cpp = mode == "cxx"
    ext = "cpp" if cpp else "c"
    items = lines(cpp)
    ref = {}
    nat = os.path.join(HERE, "nat_%s.%s" % (mode, ext))
    with open(nat, "w") as f:
        f.write("#include <stdio.h>\n" + DEFS)
        for i, e in enumerate(items):
            f.write("static const char s%d[] = %s;\n" % (i, e))
        f.write("int main(void) {\n")
        for i in range(len(items)):
            f.write('    { unsigned k; printf("%d %%u ", (unsigned)sizeof(s%d)); for (k = 0; k + 1 < sizeof(s%d); ++k) printf("%%02x", (unsigned char)s%d[k]); printf("\\n"); }\n' % (i, i, i, i))
        f.write("    return 0;\n}\n")
    for comp in (["g++-16", "-std=c++20"], ["clang++-21", "-std=c++20"]) if cpp else (["gcc-16", "-std=c23"], ["clang-21", "-std=c23"]):
        exe = os.path.join(HERE, "a.out")
        r = subprocess.run(comp + ["-w", nat, "-o", exe], capture_output=True, text=True)
        if r.returncode != 0:
            print(comp[0], "failed:\n" + r.stderr[:4000])
            sys.exit(1)
        res = {}
        for ln in subprocess.run([exe], capture_output=True, text=True).stdout.splitlines():
            p = ln.split(" ")
            res[int(p[0])] = (int(p[1]), bytes.fromhex(p[2]) if len(p) > 2 else b"")
        ref[comp[0]] = res
    src = os.path.join(HERE, "fe_%s.%s" % (mode, ext))
    linemap = {}
    with open(src, "w") as f:
        f.write(DEFS)
        n = DEFS.count("\n")
        for i, e in enumerate(items):
            text = "char (*p%d)[sizeof(%s)] = 1;\n" % (i, e)
            for k in range(text.count("\n")):
                linemap[n + 1 + k] = i
            n += text.count("\n")
            f.write(text)
    env = os.environ
    inc = env["EDG_CLANG_INCL_SCRAPE" if cpp else "EDG_CLANG_CINCL_SCRAPE"]
    args = [FE, "--clang_version=" + env["EDG_CLANG_VER_SCRAPE"]] + ["--sys_include=" + d for d in inc.split(":") if d]
    args += ["--sys_include=" + env["CERASTES_INCLUDE_DIR"], "--c++20" if cpp else "--c23", "--error_limit=10000", src]
    r = subprocess.run(args, capture_output=True, text=True)
    fe = {}
    diag = r.stdout + r.stderr
    for block in diag.split("\n\n"):
        flat = re.sub(r"\n {10}", " ", block)
        m = re.search(r'", line (\d+):', flat)
        m2 = re.search(r'"char \(\*\)\[(\d+)\]"', flat)
        if m is None:
            m = re.search(r'", line *(\d+)', flat.replace("\n", " "))
        if m and m2 and int(m.group(1)) in linemap:
            fe[linemap[int(m.group(1))]] = int(m2.group(1))
    with open(os.path.join(HERE, "fe_lengths_%s.txt" % mode), "w") as f:
        for i in range(len(items)):
            f.write("%d %s\n" % (i, fe.get(i)))
    differ = []
    missing = []
    for i, e in enumerate(items):
        g = ref[list(ref)[0]][i]
        c = ref[list(ref)[1]][i]
        v = fe.get(i)
        if v is None:
            missing.append(i)
        elif v != g[0] or v != c[0]:
            differ.append((e, v, g, c))
        elif g != c:
            differ.append((e, v, g, c))
    print("== %s: %d texts, %d read by the front end, %d differ" % (mode, len(items), len(fe), len(differ)))
    for e, v, g, c in differ:
        print("  %r: front end %s, gcc %d %r, clang %d %r" % (e, v, g[0], g[1], c[0], c[1]))
    if missing:
        print("  no front-end length for: %r" % [items[i] for i in missing])
        with open(os.path.join(HERE, "fe_%s.log" % mode), "w") as f:
            f.write(diag)

if __name__ == "__main__":
    for m in sys.argv[1:] or ["c", "cxx"]:
        run(m)
