"""Build and run each surviving mutant of a file with a main beside its original (M4.8 s3, test-mutator-M3).

Variants (kept for a file only if the original builds): g1/g2 as run_contracts.py builds (level 1/2, without -Werror, -O0);
asan (gcc address+undefined); cxx (a .c file compiled as C++ with -fpermissive so that contracts run); msan (clang, reads of
uninitialized memory); int (clang unsigned-overflow and implicit-conversion); inv (loop invariants written as CERASTES_CHECK
at the start of the loop body, contracts on).
"""
import concurrent.futures, json, os, re, resource, shutil, signal, subprocess, sys, tempfile
from pathlib import Path

import load
import run_contracts as rc
import mutate as mu

RUN = load.RUN
W = RUN.parents[4]
INC = ["-I", str(load.TREE / "include"), "-I", str(W / "third_party/vlibc/include")]
TMP = RUN / "tmp"
RUN_TIMEOUT = 5
SAN_ENV = dict(os.environ, LC_ALL="C", TMPDIR=str(TMP),
               ASAN_OPTIONS="detect_leaks=1:hard_rss_limit_mb=1024:allocator_may_return_null=1:detect_stack_use_after_return=1",
               UBSAN_OPTIONS="print_stacktrace=0", MSAN_OPTIONS="allocator_may_return_null=1")
GCOV = "gcov-16"


def lang(suffix, level, cxx_for_c=False, clang=False, contracts=True):
    """compiler and flags"""
    if suffix == ".c" and not cxx_for_c:
        return ["clang-21" if clang else "gcc-16", "-x", "c", "-std=c23"]
    if clang:
        return ["clang++-21", "-x", "c++", "-std=c++26"]
    cmd = ["g++-16", "-x", "c++", "-std=c++26"]
    if contracts:
        cmd += ["-fcontracts", f"-DCERASTES_RUN_CONTRACTS={level}"]
    if cxx_for_c:
        cmd += ["-fpermissive"]
    return cmd


def variant_cmd(name, level, suffix):
    if name in ("g1", "g2"):
        return lang(suffix, level)
    if name == "asan":
        return lang(suffix, level) + ["-fsanitize=address,undefined", "-fno-sanitize-recover=all", "-g"]
    if name in ("cxx", "inv"):
        return lang(suffix, level, cxx_for_c=suffix == ".c") + ["-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
    if name == "msan":
        return lang(suffix, level, clang=True) + ["-fsanitize=memory", "-fno-sanitize-recover=all"]
    if name == "int":
        return lang(suffix, level, clang=True) + [
            "-fsanitize=undefined,unsigned-integer-overflow,implicit-conversion", "-fno-sanitize-recover=all"]
    raise ValueError(name)


def build(src_text, name, level, suffix, extra, d, more=()):
    f = d / ("p" + suffix)
    f.write_bytes(src_text.encode("utf-8", "surrogateescape"))
    out = d / f"{name}.bin"
    if "vlibc_malloc" in src_text:
        more = [str(W / "third_party/vlibc/src" / n) for n in ("alloc_core.c", "alloc_glue_posix.c", "stdlib.c")]
    cmd = variant_cmd(name, level, suffix) + ["-w", "-O0", *INC, *extra, str(f), *more, "-o", str(out), "-lm"]
    for _ in range(12):
        try:
            p = subprocess.run(cmd, capture_output=True, timeout=120, env=SAN_ENV, cwd=d)
        except subprocess.TimeoutExpired:
            return None, "compile timeout"
        if not p.returncode:
            return out, None
        err = p.stderr.decode("utf-8", "replace")
        if not add_const(f, err):
            break
    first = next((l for l in err.splitlines() if "error" in l or "undefined reference" in l), err[:200])
    return None, first


def add_const(f, err):
    """Level 2 of run contracts wants a by-value parameter of a `post` const: write `const` before the names gcc points at."""
    if "used in a postcondition must be const" not in err:
        return False
    at = {(int(a), int(b)) for a, b in re.findall(re.escape(str(f)) + r":([0-9]+):([0-9]+): note: parameter declared here", err)}
    if not at:
        return False
    lines = f.read_bytes().split(b"\n")
    for line, col in sorted(at, reverse=True):
        lines[line - 1] = lines[line - 1][:col - 1] + b"const " + lines[line - 1][col - 1:]
    f.write_bytes(b"\n".join(lines))
    return True


def limits(san):
    def f():
        resource.setrlimit(resource.RLIMIT_CPU, (RUN_TIMEOUT, RUN_TIMEOUT))
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
        resource.setrlimit(resource.RLIMIT_FSIZE, (1 << 20, 1 << 20))
        if not san:
            resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))
    return f


def execute(binary, name, d):
    san = name not in ("g1", "g2")
    with open(d / f"{name}.out", "wb") as so, open(d / f"{name}.err", "wb") as se:
        p = subprocess.Popen([str(binary)], stdin=subprocess.DEVNULL, stdout=so, stderr=se, cwd=d, env=SAN_ENV,
                             preexec_fn=limits(san), start_new_session=True)
        try:
            code = p.wait(timeout=RUN_TIMEOUT)
        except subprocess.TimeoutExpired:
            p.kill()
            p.wait()
            return "timeout", ""
    err = (d / f"{name}.err").read_bytes()[:4000].decode("utf-8", "replace")
    out = (d / f"{name}.out").read_bytes()[:2000].decode("utf-8", "replace")
    if "contract" in err.lower() and code:
        return "contract", err
    for key, cls in (("LeakSanitizer", "leak"), ("AddressSanitizer", "asan"), ("MemorySanitizer", "msan"),
                     ("runtime error:", "ubsan")):
        if key in err:
            if cls == "leak" and "ERROR: AddressSanitizer:" in err:
                cls = "asan"
            return cls, err
    if code < 0:
        return "signal " + signal.Signals(-code).name, err
    return f"exit {code}", out + err


def bad(cls):
    return not cls.startswith("exit ")


def instrument(src, keep=None):
    """CERASTES_CHECK(I); at the start of the body of each loop with CERASTES_INVARIANT(I); keep: indices to write."""
    try:
        tokens = mu.lex(src)
        pair = mu.matching(tokens)
    except mu.LexError:
        return None, 0
    inserts, i, n = [], 0, 0
    while i < len(tokens):
        t = tokens[i]
        if t.text.startswith("CERASTES_") and i + 1 < len(tokens) and tokens[i + 1].text == "(":
            k, invs = i, []
            while k + 1 < len(tokens) and tokens[k].text.startswith("CERASTES_") and tokens[k + 1].text == "(":
                c = pair[k + 1]
                if tokens[k].text == "CERASTES_INVARIANT":
                    invs.append(src[tokens[k + 1].end:tokens[c].start])
                k = c + 1
            last = k
            # the invariant stands before the loop's keyword (or, in older forms, before the body)
            if k + 1 < len(tokens) and tokens[k].text in ("while", "for") and tokens[k + 1].text == "(":
                k = pair[k + 1] + 1
            elif k < len(tokens) and tokens[k].text == "do":
                k += 1
            if invs and k < len(tokens) and tokens[k].text == "{":
                text = ""
                for x in invs:
                    if keep is None or n in keep:
                        text += f" CERASTES_CHECK({x});"
                    n += 1
                if text:
                    inserts.append((tokens[k].end, text))
            i = last
            continue
        i += 1
    for at, text in reversed(inserts):
        src = src[:at] + text + src[at:]
    return src, n


def base_of(subject, extra, d):
    """{variant: (level, class, output)} for the variants whose original builds, and what did not build."""
    suffix, src = subject.path.suffix, subject.source
    got, nobuild = {}, {}

    def one(name, level, text=None, keep=None):
        text = src if text is None else text
        b, why = build(text, name, level, suffix, extra, d)
        if b is None:
            nobuild[f"{name}{level}"] = why[-250:]
            return False
        cls, out = execute(b, name, d)
        got[name] = {"level": level, "class": cls, "out": out[:600], "keep": keep}
        return True

    if suffix == ".c":
        one("g1", 1)
        one("cxx", 2) or one("cxx", 1)
        one("msan", 1)
    else:
        one("g1", 1)
        one("g2", 2)
    one("asan", 2) or one("asan", 1)
    one("int", 1)
    inst, n = instrument(src)
    if n:
        ok = [k for k in range(n) if build(instrument(src, {k})[0], "inv", 1, suffix, extra, d)[0] is not None]
        if ok:
            one("inv", 1, instrument(src, set(ok))[0], keep=ok)
    return got, nobuild


def coverage(subject, extra, d):
    """{line: executed count} of the original, for lines gcov calls executable."""
    f = d / ("p" + subject.path.suffix)
    f.write_bytes(subject.source.encode("utf-8", "surrogateescape"))
    cmd = lang(subject.path.suffix, 1) + ["-w", "-O0", "--coverage", *INC, *extra, "-c", str(f), "-o", str(d / "cov.o")]
    if subprocess.run(cmd, capture_output=True, cwd=d, env=SAN_ENV).returncode:
        return None
    link = [cmd[0], "--coverage", str(d / "cov.o"), "-o", str(d / "cov.bin"), "-lm"]
    if subject.path.suffix == ".cpp":
        link[1:1] = ["-fcontracts"]
    if subprocess.run(link, capture_output=True, cwd=d, env=SAN_ENV).returncode:
        return None
    execute(d / "cov.bin", "g1", d)
    p = subprocess.run([GCOV, "-t", "-o", str(d / "cov.o"), str(f)], capture_output=True, cwd=d, env=SAN_ENV)
    got = {}
    for line in p.stdout.decode("utf-8", "replace").splitlines():
        m = re.match(r"\s*([0-9]+\*?|#####|=====|-):\s*([0-9]+):", line)
        if m and m.group(1) != "-":
            c = m.group(1)
            n = 0 if c[0] in "#=" else int(c.rstrip("*"))
            got[int(m.group(2))] = max(got.get(int(m.group(2)), 0), n)
    return got


def main():
    limit = int(sys.argv[1]) if len(sys.argv) > 1 else 0
    todo = [t for t in load.survivors() if rc.has_main(t[1].source)]
    out = RUN / "exec.jsonl"
    done = {json.loads(l)["id"] for l in out.read_text().splitlines()} if out.exists() else set()
    files = {}
    for t in todo:
        files.setdefault(t[1].path, []).append(t)
    print(len(todo), "survivors in", len(files), "files;", len(done), "done", flush=True)
    pool = concurrent.futures.ThreadPoolExecutor(max_workers=4)
    n = 0
    for path, items in sorted(files.items()):
        items = [t for t in items if t[2].id not in done]
        if not items:
            continue
        if limit and n >= limit:
            break
        n += 1
        subject = items[0][1]
        extra = (["-isystem", str(load.rt.SYSTEM_FIXTURE_DIR)]
                 if load.rt.SYSTEM_FIXTURE_OPTION in subject.verify_options else [])
        # the test's own directory, for a header it includes by a relative path
        extra += ["-iquote", str(subject.path.parent)]
        bd = Path(tempfile.mkdtemp(dir=TMP))
        base, nobuild = base_of(subject, extra, bd)
        cov = coverage(subject, extra, bd)
        shutil.rmtree(bd, ignore_errors=True)
        rel = str(path.relative_to(load.TREE))
        with (RUN / "base.jsonl").open("a") as f:
            f.write(json.dumps({"file": rel, "base": {k: {x: v[x] for x in ("level", "class", "out")}
                                                      for k, v in base.items()},
                                "nobuild": nobuild, "cov": cov is not None}) + "\n")

        def one(t):
            name, s, m, place, modes = t
            d = Path(tempfile.mkdtemp(dir=TMP))
            res, cand = {}, []
            src = m.apply(s.source)
            for v, b in base.items():
                text = src
                if v == "inv":
                    text = instrument(src, set(b["keep"]))[0]
                    if text is None:
                        continue
                binary, why = build(text, v, b["level"], s.path.suffix, extra, d)
                if binary is None:
                    res[v] = "nobuild: " + why[-160:]
                    continue
                cls, output = execute(binary, v, d)
                res[v] = cls
                if cls != b["class"]:
                    kind = "bad" if bad(cls) else "differs"
                    cand.append([v, kind, b["class"], cls, output[:900]])
            shutil.rmtree(d, ignore_errors=True)
            line = m.line
            hits = None
            if cov is not None:
                hits = cov.get(line)
            return {"id": m.id, "set": name, "file": rel, "line": line, "col": m.column, "op": m.op, "place": place,
                    "modes": modes, "hits": hits, "res": res, "cand": cand}

        with out.open("a") as f:
            for r in pool.map(one, items):
                f.write(json.dumps(r) + "\n")
                f.flush()
    print("END", n, "files", flush=True)


if __name__ == "__main__":
    main()
