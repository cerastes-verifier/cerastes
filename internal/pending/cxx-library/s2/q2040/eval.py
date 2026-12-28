#!/usr/bin/env python3
"""Step 5: every name defined on both sides, at one unit for each distinct pair of definition closures (reps.py):
(a) the full macro expansion in both (function-like macros with placeholder arguments);
(b) for an object-like macro, its type and value as the COMPILER computes them (a program prints them), then asked of the
    front end by static_assert.
-> work/eval-<pair>.pickle = [record]; record = dict(name, fc (fe closure), cc (cc closure), units, xf, xc (expansions),
   fn (function-like), ct (compiler type or None), cv (compiler value or None), ft ("ok"|error|None), fv (...)).
usage: eval.py [-j N] [pair ...]"""
import concurrent.futures, heapq, pickle, re, sys
from common import *
from dump import TOKEN

WORKDIR = WORK / "eval"


def unit_key(u):
    h, p = u
    return (p != "", h != "", len(h), h, p)


def arity(defn):
    """(is function-like, argument list for the invocation)"""
    if not defn.startswith("("):
        return False, None
    params = defn[1:defn.index(")")]
    if params == "":
        return True, []
    return True, [f"cerastesA{i}" for i in range(1, len(params.split(",")) + 1)]


def invocation(n, defn):
    fn, args = arity(defn)
    return n + "(" + ", ".join(args) + ")" if fn else n


ERRLINE = {"fe": re.compile(r'^"[^"]*", line (\d+)[^:]*: (?:catastrophic )?error[^:]*: (.*)$', re.M),
           "cc": re.compile(r'^[^\s:][^:\n]*?/?[^:\n]*:(\d+):\d+: (?:fatal )?error: (.*)$', re.M)}


def errors_at(fam, text, fname):
    """line -> message, only for errors in the probe file itself"""
    out = {}
    if fam == "fe":
        for m in re.finditer(r'^"([^"]*)", line (\d+)(?: \(col\. \d+\))?: (?:catastrophic )?error[^:]*: (.*)$', text, re.M):
            if m.group(1).endswith(fname):
                out.setdefault(int(m.group(2)), m.group(3))
    else:
        for m in re.finditer(r'^([^:\n]+):(\d+):(?:\d+:)? (?:fatal )?error: (.*)$', text, re.M):
            if m.group(1).endswith(fname):
                out.setdefault(int(m.group(2)), m.group(3))
    return out


def expand(spec, unit, defs, tag):
    """name -> expansion text (tokens), or ("!", message)"""
    lang, fam, argv = spec
    ext = "c" if lang == "c" else "cpp"
    src = WORKDIR / "src" / f"{tag}.x.{ext}"
    head = unit_text(unit)
    names = sorted(defs)
    bad = {}
    for _ in range(8):
        base = head.count("\n")
        live = [n for n in names if n not in bad]
        src.write_text(head + "".join(f"cerastesM{i}x {invocation(n, defs[n])} cerastesE{i}x\n" for i, n in enumerate(live)))
        r = run([*argv, "-E", str(src)] if fam == "fe" else [*argv, "-E", "-P", str(src)])
        errs = errors_at(fam, r.stderr + r.stdout if fam == "fe" else r.stderr, src.name)
        new = {live[ln - base - 1]: m for ln, m in errs.items() if 0 <= ln - base - 1 < len(live)}
        if not new:
            break
        bad.update({n: ("!", m) for n, m in new.items()})
    body = "\n".join(line for line in r.stdout.split("\n") if not line.startswith("#"))
    out = dict(bad)
    live = [n for n in names if n not in bad]
    for m in re.finditer(r"cerastesM(\d+)x\b(.*?)\bcerastesE\1x\b", body, re.S):
        i = int(m.group(1))
        out[live[i]] = " ".join(TOKEN.findall(m.group(2)))
    for n in names:
        if n not in out:
            out[n] = ("!", "no output (rc %d) %s" % (r.returncode, first_error(r.stderr)))
    return out


def balanced(s):
    s = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', "0", s)
    stack = []
    for c in s:
        if c in "([{":
            stack.append(c)
        elif c in ")]}":
            if not stack or "([{".index(stack.pop()) != ")]}".index(c):
                return False
    return not stack


def probes(spec, unit, items, tag, run_it):
    """items: [(key, [line, ...])] each line self-contained.  -> {(key, line index): error}; when run_it, also the output"""
    lang, fam, argv = spec
    ext = "c" if lang == "c" else "cpp"
    head = unit_text(unit) + unit_text_extra + PRELUDE[(lang, fam)]
    src = WORKDIR / "src" / f"{tag}.p.{ext}"
    errs = {}
    flags = ["-fmax-errors=0"] if fam == "cc" and argv[0].startswith("g") else (["-ferror-limit=0"] if fam == "cc" else
                                                                             ["--error_limit=100000"])
    for attempt in range(16):
        base = head.count("\n")
        lines, where = [], []
        for key, ls in items:
            if len(ls) > 2 and (key, 1) in errs:
                errs[(key, 2)] = "no value"
            for j, text in enumerate(ls):
                if text and (key, j) not in errs:
                    lines.append(text)
                    where.append((key, j))
        tail = ""
        if run_it:
            calls = "".join(f"cerastes_p{key}();\n" for key, ls in items if len(ls) > 2 and (key, 1) not in errs)
            calls += "".join(f"cerastes_t{key}();\n" for key, ls in items if (key, 0) not in errs)
            tail = "int main(void) {\n" + calls + "return 0;\n}\n"
        src.write_text(head + "".join(x + "\n" for x in lines) + tail)
        exe = WORKDIR / "src" / f"{tag}.exe"
        if fam == "fe":
            r = run([*argv, *flags, str(src)])
            text = r.stdout + r.stderr
        else:
            r = run([*argv, "-w", *flags, "-Wl,--unresolved-symbols=ignore-all", "-o", str(exe), str(src)] if run_it else [*argv, "-w", *flags, "-fsyntax-only", str(src)])
            text = r.stderr
        found = errors_at(fam, text, src.name)
        new = {}
        for ln, m in found.items():
            k = ln - base - 1
            if 0 <= k < len(where):
                new[where[k]] = m
        if not new:
            break
        errs.update(new)
    out = None
    if run_it and r.returncode == 0:
        out = run([str(exe)]).stdout
        exe.unlink()
    elif fam == "cc" and r.returncode != 0:
        errs["unit"] = first_error(text)
    elif fam == "fe" and r.returncode != 0 and not errs:
        errs["unit"] = first_error(text)
    return errs, out


CXX_COMMON = r'''
template<class T> constexpr bool cerastes_isstr = __is_same(T, const char*) || __is_same(T, char*);
'''
C_TYPES = ["bool", "char", "signed char", "unsigned char", "short", "unsigned short", "int", "unsigned", "long", "unsigned long",
           "long long", "unsigned long long", "__int128", "unsigned __int128", "float", "double", "long double", "_Float16",
           "_Float32", "_Float64", "_Float128", "_Float32x", "_Float64x", "__float128", "char*", "const char*", "void*",
           "const void*", "int*", "typeof(nullptr)", "float _Complex", "double _Complex", "long double _Complex", "_Decimal32", "_Decimal64", "_Decimal128"]
C_USABLE = {}


def c_types(argv):
    key = tuple(argv[:1])
    if key not in C_USABLE:
        ok = []
        for t in C_TYPES:
            src = WORKDIR / "src" / f"ctype-{len(ok)}-{Path(argv[0]).name}.c"
            src.write_text(f"static_assert(_Generic(*(typeof({t})*)0, {', '.join(x + ': 0' for x in ok + [t])}, default: 0) == 0);\n")
            if run([*argv, "-fsyntax-only", str(src)]).returncode == 0:
                ok.append(t)
        C_USABLE[key] = ok
    return C_USABLE[key]


PRELUDE = {
    ("cpp", "cc"): r'''template<class T> const char* cerastes_name() { return __PRETTY_FUNCTION__; }
inline void cerastes_hex(const void* p, unsigned long n) { const unsigned char* b = static_cast<const unsigned char*>(p); for (unsigned long i = 0; i < n; ++i) __builtin_printf("%02x", b[i]); }
template<class T> void cerastes_show(int k, const T& v) {
  if constexpr (__is_same(T, const char*) || __is_same(T, char*)) { __builtin_printf("V %d s ", k); cerastes_hex(v, __builtin_strlen(v)); }
  else if constexpr (__is_same(T, decltype(nullptr))) { __builtin_printf("V %d np ", k); }
  else if constexpr (__is_pointer(T)) { __builtin_printf("V %d p %llu", k, (unsigned long long)v); }
  else if constexpr (__is_class(T) || __is_union(T)) { __builtin_printf("V %d c ", k); }
  else if constexpr (__is_same(T, long double)) { __builtin_printf("V %d l %La", k, v); }
  else { __builtin_printf("V %d b ", k); cerastes_hex(&v, sizeof v); }
  __builtin_printf("\n");
}
''',
    ("cpp", "fe"): r'''constexpr bool cerastes_streq(const char* a, const char* b) { while (*a && *a == *b) { ++a; ++b; } return *a == *b; }
template<class T, class U> constexpr bool cerastes_beq(const U& v, const char (&h)[2 * sizeof(U) + 1]) {
  struct B { unsigned char b[sizeof(U)]; };
  B x = __builtin_bit_cast(B, v);
  for (unsigned long i = 0; i < sizeof(U); ++i) {
    unsigned d = x.b[i];
    if (h[2 * i] != "0123456789abcdef"[d >> 4] || h[2 * i + 1] != "0123456789abcdef"[d & 15]) return false;
  }
  return true;
}
''',
    ("c", "cc"): r'''static void cerastes_hex(const void* p, unsigned long n) { const unsigned char* b = p; for (unsigned long i = 0; i < n; ++i) __builtin_printf("%02x", b[i]); }
static void cerastes_show(int k, const void* p, unsigned long n, int kind) {
  if (kind == 1) { const char* s = *(const char* const*)p; __builtin_printf("V %d s ", k); cerastes_hex(s, __builtin_strlen(s)); }
  else if (kind == 2) { __builtin_printf("V %d l %La", k, *(const long double*)p); }
  else if (kind == 3) { __builtin_printf("V %d p %llu", k, (unsigned long long)*(void* const*)p); }
  else { __builtin_printf("V %d b ", k); cerastes_hex(p, n); }
  __builtin_printf("\n");
}
''',
    ("c", "fe"): "",
}


def compile_values(spec, unit, names, tag):
    """names -> (type string or None, value tuple or None) as the compiler computes them"""
    lang, fam, argv = spec
    items = []
    for k, n in enumerate(names):
        if lang == "cpp":
            t = f'void cerastes_t{k}() {{ __builtin_printf("T {k} %s\\n", cerastes_name<decltype(({n}))>()); }}'
            v = f"constexpr auto cerastes_v{k} = ({n});"
            p = f"void cerastes_p{k}() {{ cerastes_show({k}, cerastes_v{k}); }}"
        else:
            gen = ", ".join(f'{x}: "{x}"' for x in c_types(argv))
            t = (f'static void cerastes_t{k}(void) {{ __builtin_printf("T {k} %s:%zu\\n", '
                 f'_Generic(({n}), {gen}, default: "?"), sizeof(({n}))); }}')
            v = f"static __typeof__((void)0, ({n})) cerastes_v{k} = ({n});"
            kind = (f'_Generic((cerastes_v{k}), char*: 1, const char*: 1, long double: 2, void*: 3, const void*: 3, '
                    f'int*: 3, default: 0)')
            p = f"static void cerastes_p{k}(void) {{ cerastes_show({k}, &cerastes_v{k}, sizeof cerastes_v{k}, {kind}); }}"
        items.append((k, [t, v, p]))
    errs, out = probes(spec, unit, items, tag, True)
    res = {n: [None, None] for n in names}
    if out is None:
        return res, errs.get("unit", "no output")
    for line in out.split("\n"):
        m = re.match(r"T (\d+) (.*)$", line)
        if m:
            s = m.group(2)
            if lang == "cpp":
                s = re.sub(r"^.*\[(?:with )?T = (.*)\]$", r"\1", s)
            res[names[int(m.group(1))]][0] = s
        m = re.match(r"V (\d+) (\w+) ?(.*)$", line)
        if m:
            res[names[int(m.group(1))]][1] = (m.group(2), m.group(3))
    return res, None


def c_escape(hexs):
    return "".join(f"\\{b:03o}" for b in bytes.fromhex(hexs))


def fe_asserts(spec, unit, rows, tag):
    """rows: [(name, type, value)] from a compiler.  -> {name: (type verdict, value verdict)}; "ok" or the front end's error"""
    lang, fam, argv = spec
    items = []
    for k, (n, t, v) in enumerate(rows):
        lt = lv = ""
        if lang == "cpp":
            lt = f'static_assert(__is_same(decltype(({n})), {t}), "");' if t else ""
        elif t:
            ty, size = t.rsplit(":", 1)
            lt = (f'static_assert(_Generic(({n}), {ty}: 1, default: 0) && sizeof(({n})) == {size}, "");' if ty != "?"
                  else f'static_assert(sizeof(({n})) == {size}, "");')
        if v:
            kind, data = v
            if kind == "s":
                if lang == "cpp":
                    lv = f'static_assert(cerastes_streq(({n}), "{c_escape(data)}"), "");'
            elif kind == "np":
                lv = f'static_assert(__is_same(decltype(({n})), decltype(nullptr)), "");'
            elif kind == "p":
                lv = f'static_assert(({n}) == 0, "");' if data == "0" else ""
            elif kind == "l":
                if "inf" in data:
                    lv = f'static_assert(__builtin_isinf(({n})), "");'
                elif "nan" in data:
                    lv = f'static_assert(__builtin_isnan(({n})), "");'
                else:
                    lv = f'static_assert(({n}) == {data}L, "");'
            elif kind == "b":
                if lang == "cpp":
                    lv = f'constexpr auto cerastes_w{k} = ({n}); static_assert(cerastes_beq<int>(cerastes_w{k}, "{data}"), "");'
                else:
                    ty = t.rsplit(":", 1)[0] if t else "?"
                    raw = bytes.fromhex(data)
                    if ty in ("float", "double", "_Float32", "_Float64", "_Float32x"):
                        import math, struct
                        x = struct.unpack("<f" if len(raw) == 4 else "<d", raw)[0]
                        if math.isinf(x):
                            lv = f'static_assert(__builtin_isinf(({n})), "");'
                        elif math.isnan(x):
                            lv = f'static_assert(__builtin_isnan(({n})), "");'
                        else:
                            lv = f'static_assert(({n}) == {x.hex()}, "");'
                    elif len(raw) <= 8 and not ty.startswith("_Float") and ty != "__float128" and not ty.startswith("_Decimal"):
                        x = int.from_bytes(raw, "little")
                        lv = f'static_assert((unsigned long long)({n}) == (unsigned long long)(({ty if ty != "?" else "int"}){x}ULL), "");'
        items.append((k, [lt, lv]))
    errs, _ = probes(spec, unit, items, tag, False)
    out = {}
    for k, (n, t, v) in enumerate(rows):
        lt, lv = items[k][1]
        out[n] = (None if not lt else errs.get((k, 0), "ok"), None if not lv else errs.get((k, 1), "ok"))
    return out, errs.get("unit")


def do_unit(job):
    pair, unit, recs, tag = job
    fspec, cspec = SPECS[pair[0]], SPECS[pair[1]]
    fdefs = {r[0]: dict(r[1])[r[0]] for r in recs}
    cdefs = {r[0]: dict(r[2])[r[0]] for r in recs}
    xf = expand(fspec, unit, fdefs, tag + "f")
    xc = expand(cspec, unit, cdefs, tag + "c")
    out = {}
    for n, fc, cc, us in recs:
        fn = arity(fdefs[n])[0] or arity(cdefs[n])[0]
        out[n] = dict(name=n, fc=fc, cc=cc, units=us, unit=unit, xf=xf[n], xc=xc[n], fn=fn, ct=None, cv=None, ft=None, fv=None,
                      note=None)
    names = [n for n, r in out.items() if not r["fn"] and isinstance(r["xc"], str) and r["xc"] and balanced(r["xc"])
             and isinstance(r["xf"], str) and balanced(r["xf"])]
    if names:
        res, err = compile_values(cspec, unit, names, tag + "v")
        rows = []
        for n in names:
            out[n]["ct"], out[n]["cv"] = res[n]
            if res[n][0]:
                rows.append((n, res[n][0], res[n][1]))
            if err:
                out[n]["note"] = "cc: " + err
        if rows:
            verdicts, err = fe_asserts(fspec, unit, rows, tag + "a")
            for n, (t, v) in verdicts.items():
                out[n]["ft"], out[n]["fv"] = t, v
                if err:
                    out[n]["note"] = "fe: " + err
    return list(out.values())


SPECS = {}
# declarations a caller of probes() wants in front of them
unit_text_extra = ""
KEYWORDS = set("""alignas alignof auto bool break case char char8_t char16_t char32_t class const consteval constexpr constinit
const_cast continue decltype default delete do double dynamic_cast else enum explicit extern false float for friend goto if
inline int long mutable namespace new noexcept nullptr operator private protected public register reinterpret_cast requires
restrict return short signed sizeof static static_assert static_cast struct switch template this thread_local throw true try
typedef typeid typename typeof typeof_unqual union unsigned using virtual void volatile wchar_t while _Alignof _Atomic _Bool
_Complex _Generic _Noreturn _Static_assert __extension__ __restrict __inline __inline__ __const __volatile__ __asm__
__attribute__ __typeof__""".split())
STR = re.compile(r'''(?:u8|[uUL])?"(?:\\.|[^"\\])*"|(?:u8|[uUL])?'(?:\\.|[^'\\])*'|\.?\d(?:[eEpP][+-]|'?[A-Za-z0-9_.])*''')


def needs_reader(cl):
    """whether two identical closures can still differ in type or value: they name something that is no macro of the closure"""
    macros = {n for n, _ in cl}
    for _, s in cl:
        body = s[s.index(")") + 1:] if s.startswith("(") else s
        params = set(s[1:s.index(")")].split(",")) if s.startswith("(") else set()
        for t in re.findall(r"[A-Za-z_$][A-Za-z0-9_$]*", STR.sub(" ", body)):
            if t not in macros and t not in KEYWORDS and t not in params:
                return True
    return False


def cover(reps):
    """a small set of units that holds every record: greedy, the unit with the most uncovered records first"""
    holds = {}
    for i, r in enumerate(reps):
        for u in r[3]:
            holds.setdefault(u, []).append(i)
    heap = [(-len(v), unit_key(u), u) for u, v in holds.items()]
    heapq.heapify(heap)
    done, out = set(), {}
    while heap and len(done) < len(reps):
        n, k, u = heapq.heappop(heap)
        live = [i for i in holds[u] if i not in done]
        if len(live) != -n:
            if live:
                heapq.heappush(heap, (-len(live), k, u))
            continue
        out[u] = [reps[i] for i in live]
        done.update(live)
    return out


def main():
    args = sys.argv[1:]
    jobs = int(args[args.index("-j") + 1]) if "-j" in args else 3
    want = [a for a in args if ":" in a]
    pairs = [tuple(a.split(":")) for a in want] or PAIRS
    (WORKDIR / "src").mkdir(parents=True, exist_ok=True)
    SPECS.update(readers())
    for pair in pairs:
        out = WORK / f"eval-{pair[0]}-{pair[1]}.pickle"
        if out.exists():
            continue
        reps = pickle.loads((WORK / f"reps-{pair[0]}-{pair[1]}.pickle").read_bytes())
        primary = WORK / "eval-fe.s16-gxx.s16.pickle"
        seen = set()
        if pair[0] != "fe.c" and pair != ("fe.s16", "gxx.s16") and primary.exists():
            seen = {(r["name"], r["fc"]) for r in pickle.loads(primary.read_bytes()) if r["fc"] == r["cc"]}
        todo, skipped = [], []
        for r in reps:
            n, fc, cc, us = r
            fnl = dict(fc)[n].startswith("(")
            if fc == cc and (fnl or not needs_reader(fc) or (n, fc) in seen):
                skipped.append(dict(name=n, fc=fc, cc=cc, units=us, unit=us[0], xf=None, xc=None, fn=fnl, ct=None, cv=None,
                                    ft=None, fv=None, note="same-closure"))
            else:
                todo.append(r)
        by_unit = cover(todo)
        res, bad_units = [], set()
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
            for round_ in range(5):
                jobs_list = [(pair, u, recs, f"{pair[0]}-{pair[1]}-{round_}-{i}-")
                             for i, (u, recs) in enumerate(sorted(by_unit.items()))]
                print(pair, "round", round_, "units to probe", len(jobs_list), flush=True)
                again = []
                for job_, part in zip(jobs_list, pool.map(do_unit, jobs_list)):
                    recs = {r[0]: r for r in job_[2]}
                    for rec in part:
                        orig = recs[rec["name"]]
                        rest = [x for x in orig[3] if x not in bad_units and x != job_[1]]
                        if rec["note"] and rest and round_ < 4:
                            bad_units.add(job_[1])
                            again.append(orig)
                        else:
                            res.append(rec)
                if not again:
                    break
                by_unit = cover([(n, fc, cc, [x for x in us if x not in bad_units] or us) for n, fc, cc, us in again])
                full = {(r[0], r[1], r[2]): r[3] for r in again}
                by_unit = {u: [(n, fc, cc, full[(n, fc, cc)]) for n, fc, cc, _ in recs] for u, recs in by_unit.items()}
        print(pair, "units that do not compile", len(bad_units), sorted(bad_units)[:20], flush=True)
        res += skipped
        out.write_bytes(pickle.dumps(res, protocol=pickle.HIGHEST_PROTOCOL))
        print(pair, "records", len(res), flush=True)


if __name__ == "__main__":
    main()
