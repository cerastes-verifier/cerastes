"""A bounded-input run of the survivors that no `main` reaches, for functions whose parameters are all integers: the file
is built with a written `main` that calls each such function on boundary values that satisfy its (mutated) `requires`,
with the contracts on (C++26, level 2) and address+UB sanitizers, and by clang with its integer checks."""
import concurrent.futures, itertools, json, re, shutil, sys, tempfile, collections
from pathlib import Path
import exec as ex
import load, run_contracts as rc
import mutate as mu

WORDS = {"int", "unsigned", "signed", "long", "short", "char", "bool", "_Bool", "size_t", "const", "int8_t", "int16_t",
         "int32_t", "int64_t", "uint8_t", "uint16_t", "uint32_t", "uint64_t", "ptrdiff_t", "uintptr_t", "intptr_t"}


def scalar_functions(src):
    """[(name, [(type, param)], [requires clause])]"""
    tokens = mu.lex(src)
    pair = mu.matching(tokens)
    out = []
    for sig in mu.function_signatures(src):
        if sig.name == "main":
            continue
        head = [k for k in range(sig.first, sig.open_i) if tokens[k].text == sig.name and tokens[k + 1].text == "("]
        if not head:
            continue
        v = head[0] + 1
        params, cur = [], []
        for t in tokens[v + 1:pair[v]]:
            if t.text == ",":
                params.append(cur)
                cur = []
            else:
                cur.append(t)
        params.append(cur)
        if len(params) == 1 and [t.text for t in params[0]] in ([], ["void"]):
            params = []
        got = []
        for p in params:
            if len(p) < 2 or any(t.kind != "ident" for t in p) or any(t.text not in WORDS for t in p[:-1]):
                got = None
                break
            got.append((" ".join(t.text for t in p[:-1] if t.text != "const"), p[-1].text))
        if got is None or len(got) > 4 or not got:
            continue
        req = [src[a:b] for name, a, b, _ in (c for c, _ in mu._contract_calls(src))
               if name == "REQUIRES" and sig.decl_start <= a < sig.body_end]
        if "cerastes::requires" in src[sig.decl_start:sig.body_end]:
            continue
        out.append((sig.name, got, req))
    return out


def values(src, small):
    lits = {int(m) for m in re.findall(r"(?<![\w.])([1-9][0-9]{0,18})(?=[uUlL]*(?![\w.]))", src)}
    vals = [0, 1, -1, 2, 3, 5]
    for x in sorted(lits):
        if not small or x <= 2000:
            vals += [x - 1, x, x + 1, -x - 1, -x, -x + 1]
    if not small:
        vals += [126, 127, 128, 255, 256, 32767, 32768, 65535, 65536, 2147483646, 2147483647, 2147483648, -2147483647,
                 -2147483648, 4294967295, 4294967296, 9223372036854775807, -9223372036854775807]
    seen = []
    for v in vals:
        if -(2 ** 63) < v < 2 ** 63 and v not in seen:
            seen.append(v)
    return seen


def driver(src, small):
    fns = scalar_functions(src)
    if not fns:
        return None
    body = ["", "#include <limits.h>", "#include <stdio.h>"]
    vals = values(src, small)
    calls = []
    for i, (name, params, req) in enumerate(fns):
        cap = max(3, int(4000 ** (1.0 / len(params))))
        v = vals if len(vals) <= cap else vals[:: max(1, len(vals) // cap)] if len(params) > 1 else vals
        if len(params) > 1 and len(vals) > cap:
            v = sorted(set(v) | {0, 1, -1, 2147483647, -2147483648} if not small else set(v) | {0, 1, -1})
        lines = [f"static const long long cr_v{i}[] = {{{', '.join(str(x) + 'LL' for x in v)}}};"]
        lines.append(f"static void cr_f{i}(void) {{")
        for k, (t, p) in enumerate(params):
            lines.append(f" for (unsigned cr_i{k} = 0; cr_i{k} < sizeof cr_v{i} / sizeof *cr_v{i}; ++cr_i{k}) {{")
            lines.append(f"  {t} {p} = ({t})cr_v{i}[cr_i{k}];")
            lines.append(f"  if ((long long){p} != cr_v{i}[cr_i{k}]) continue;")
        for clause in req:
            lines.append(f"  if (!({clause})) continue;")
        args = ", ".join(p for _, p in params)
        fmt = " ".join("%lld" for _ in params)
        lines.append(f'  fprintf(stderr, "in {name} {fmt}\\n", ' + ", ".join(f"(long long){p}" for _, p in params) + ");")
        lines.append(f"  (void){name}({args});")
        lines.append(" }" * len(params) + " }")
        body += lines
        calls.append(f"cr_f{i}();")
    body.append("int main(void) { " + " ".join(calls) + " return 0; }")
    tokens = mu.lex(src)
    for t, u in reversed(list(zip(tokens, tokens[1:]))):
        if t.text == "main" and u.text == "(":
            src = src[:t.start] + "cr_main_of_the_file" + src[t.end:]
    return src + "\n".join(body) + "\n"


def run_one(text, name, level, suffix, extra, d):
    b, why = ex.build(text, name, level, suffix, extra, d)
    if b is None:
        return "nobuild", why[-200:]
    with open(d / "run.err", "wb") as se:
        import subprocess
        p = subprocess.Popen([str(b)], stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE, cwd=d,
                             env=ex.SAN_ENV, preexec_fn=ex.limits(True), start_new_session=True)
        # only the tail of standard error is kept: the last inputs and the report
        tail, size = b"", 0
        import time, select
        end = time.monotonic() + ex.RUN_TIMEOUT
        while True:
            r, _, _ = select.select([p.stderr], [], [], max(0.0, end - time.monotonic()))
            if not r:
                p.kill()
                p.wait()
                return "timeout", tail[-600:].decode("utf-8", "replace")
            chunk = p.stderr.read1(65536)
            if not chunk:
                break
            tail = (tail + chunk)[-6000:]
        code = p.wait()
    err = tail.decode("utf-8", "replace")
    if code == 0 and "runtime error" not in err:
        return "clean", ""
    at = err.find("\nin ", max(0, len(err) - 3000))
    last = [l for l in err.splitlines() if l.startswith("in ")][-1:]
    report = [l for l in err.splitlines() if not l.startswith("in ")][:12]
    return f"bad {code}", (last[0] if last else "") + " | " + " | ".join(report)[:600]


def main():
    exed = {r["id"]: r for r in map(json.loads, open(ex.RUN / "exec.jsonl"))}
    files = {}
    for t in load.survivors():
        r = exed.get(t[2].id)
        if r is None or not (r["hits"] or 0) > 0:
            files.setdefault(t[1].path, []).append(t)
    only = sys.argv[1:]
    pool = concurrent.futures.ThreadPoolExecutor(max_workers=4)
    out = (ex.RUN / ("fuzz2.jsonl" if only else "fuzz.jsonl")).open("w")
    if only:
        # the driver drops the pointers a function returns: no leak report for these files
        ex.SAN_ENV["ASAN_OPTIONS"] = ex.SAN_ENV["ASAN_OPTIONS"].replace("detect_leaks=1", "detect_leaks=0")
    for path, items in sorted(files.items()):
        if only and not any(str(path).endswith(x) for x in only):
            continue
        s = items[0][1]
        suffix = path.suffix
        fns = scalar_functions(s.source)
        if not fns:
            continue
        extra = ["-iquote", str(path.parent)]
        if load.rt.SYSTEM_FIXTURE_OPTION in s.verify_options:
            extra += ["-isystem", str(load.rt.SYSTEM_FIXTURE_DIR)]
        rel = str(path.relative_to(load.TREE))
        d = Path(tempfile.mkdtemp(dir=ex.TMP))
        builds = {}
        for name, levels in (("cxx" if suffix == ".c" else "asan", (2, 1)), ("int", (1,))):
            for level in levels:
                for small in (False, True):
                    cls, err = run_one(driver(s.source, small), name, level, suffix, extra, d)
                    if cls == "clean":
                        builds[name] = (level, small)
                        break
                    if cls != "timeout":
                        break
                if name in builds or cls != "nobuild":
                    break
            if name not in builds:
                out.write(json.dumps({"file": rel, "variant": name, "base": cls, "why": err}) + "\n")
        out.write(json.dumps({"file": rel, "functions": [f[0] for f in fns], "builds": builds, "survivors": len(items)}) + "\n")

        def one(t):
            m = t[2]
            src = m.apply(s.source)
            dd = Path(tempfile.mkdtemp(dir=ex.TMP))
            res = {}
            for name, (level, small) in builds.items():
                text = driver(src, small)
                res[name] = ("nofunction", "") if text is None else run_one(text, name, level, suffix, extra, dd)
            shutil.rmtree(dd, ignore_errors=True)
            inside = [f[0] for f in mu.function_signatures(s.source) for f in [(f.name, f.decl_start, f.body_end)]
                      if f[1] <= m.start < f[2]]
            return {"id": m.id, "place": t[3], "in": inside, "res": res}

        if builds:
            for r in pool.map(one, items):
                out.write(json.dumps(r) + "\n")
        out.flush()
        shutil.rmtree(d, ignore_errors=True)
    print("END")


if __name__ == "__main__":
    main()
