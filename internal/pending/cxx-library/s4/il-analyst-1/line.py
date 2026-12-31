#!/usr/bin/env python3
"""The recommended combined line per library: true in every default build of the readers (and the front end), false with each switch."""
import json, subprocess, tempfile, shutil, concurrent.futures as cf
from common import *
import stdlib_values as sv, run_tests as rt
env = rt.load_env(); FELIB = {l.label: l for l in sv.make_libraries(env)}
DEF = "#define S_(x) #x\n#define S(x) S_(x)\n#define U(x) (__builtin_strcmp(S(x), #x) == 0)\n"
# U(x): x is macro-expanded by S(x), not by #x
STDCXX = ["_GLIBCXX_DEBUG", "_GLIBCXX_DEBUG_PEDANTIC", "_GLIBCXX_PARALLEL"]
LIBCXX = """_LIBCPP_ABI_ALTERNATE_STRING_LAYOUT _LIBCPP_ABI_BITSET_VECTOR_BOOL_CONST_SUBSCRIPT_RETURN_BOOL _LIBCPP_ABI_BOUNDED_ITERATORS
_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY _LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING _LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR
_LIBCPP_ABI_BOUNDED_UNIQUE_PTR _LIBCPP_ABI_ENABLE_SHARED_PTR_TRIVIAL_ABI _LIBCPP_ABI_ENABLE_UNIQUE_PTR_TRIVIAL_ABI
_LIBCPP_ABI_FIX_CITYHASH_IMPLEMENTATION _LIBCPP_ABI_FIX_UNORDERED_CONTAINER_SIZE_TYPE _LIBCPP_ABI_FIX_UNORDERED_NODE_POINTER_UB
_LIBCPP_ABI_FORWARD_LIST_REMOVE_NODE_POINTER_UB _LIBCPP_ABI_INCOMPLETE_TYPES_IN_DEQUE _LIBCPP_ABI_IOS_ALLOW_ARBITRARY_FILL_VALUE
_LIBCPP_ABI_LIST_REMOVE_NODE_POINTER_UB _LIBCPP_ABI_NO_COMPRESSED_PAIR_PADDING _LIBCPP_ABI_NO_FILESYSTEM_INLINE_NAMESPACE
_LIBCPP_ABI_NO_ITERATOR_BASES _LIBCPP_ABI_OPTIMIZED_FUNCTION _LIBCPP_ABI_REGEX_CONSTANTS_NONZERO
_LIBCPP_ABI_STRING_OPTIMIZED_EXTERNAL_INSTANTIATION _LIBCPP_ABI_TREE_REMOVE_NODE_POINTER_UB _LIBCPP_ABI_USE_WRAP_ITER_IN_STD_ARRAY
_LIBCPP_ABI_USE_WRAP_ITER_IN_STD_STRING_VIEW _LIBCPP_ABI_VARIANT_INDEX_TYPE_OPTIMIZATION
_LIBCPP_DEPRECATED_ABI_DISABLE_PAIR_TRIVIAL_COPY_CTOR""".split()
def line(family):
    if family == "libc++":
        parts = ["_LIBCPP_ABI_VERSION == 1"] + ["U(%s)" % n for n in LIBCXX]
    else:
        parts = ["_GLIBCXX_USE_CXX11_ABI == 1"] + ["U(%s)" % n for n in STDCXX]
    return "static_assert(" + " && ".join(parts) + ', "cerastes-line");\n'
def src(reader, header="cstddef"):
    family = "libc++" if "libc++" in reader else "libstdc++"
    return "#include <%s>\n" % header + DEF + line(family)
MODES = [["-O0"], ["-O2"], ["-std=gnu++20"], ["-std=c++23"], ["-std=c++17"]]
def check(cmd, flags, s):
    p = run(cmd + flags + ["-fsyntax-only"], s); return p.returncode == 0, "cerastes-line" in p.stderr, p.stderr
def fe(lib, s):
    d = Path(tempfile.mkdtemp(dir=OUT/"tmp")); (d/"t.cpp").write_text(s)
    p = subprocess.run([env["CERASTES_FE"], *FELIB[lib].front, "t.cpp"], capture_output=True, text=True, env=env, cwd=str(d))
    shutil.rmtree(d, ignore_errors=True)
    return p.returncode == 0, "cerastes-line" in p.stdout + p.stderr, p.stdout + p.stderr
jobs = []
for reader, (lib, cmd) in READERS.items():
    names = LIBCXX if "libc++" in reader else STDCXX
    for h in ("cstddef", "vector"):
        for m in MODES: jobs.append((reader, "default " + h + " " + m[0], cmd, m, src(reader, h), True))
    for n in names:
        jobs.append((reader, "-D" + n, cmd, ["-D" + n], src(reader), False))
        jobs.append((reader, "-D" + n + "=0", cmd, ["-D" + n + "=0"], src(reader), False))
    jobs.append((reader, "abi", cmd, ["-D" + ("_LIBCPP_ABI_VERSION=2" if "libc++" in reader else "_GLIBCXX_USE_CXX11_ABI=0")], src(reader), False))
def one(j):
    reader, what, cmd, flags, s, want = j
    ok, mine, err = check(cmd, flags, s)
    good = ok if want else (not ok and mine)
    return None if good else (reader, what, "passes" if ok else ("line" if mine else err.strip()[:200]))
with cf.ThreadPoolExecutor(10) as pool:
    bad = [r for r in pool.map(one, jobs) if r]
print("checks", len(jobs), "not as wanted:", len(bad))
for b in bad: print(" ", b)
(OUT/"tmp").mkdir(exist_ok=True)
for reader, (lib, cmd) in READERS.items():
    names = LIBCXX if "libc++" in reader else STDCXX
    ok, _, txt = fe(lib, src(reader))
    miss = []
    for n in names:
        o, mine, t = fe(lib, "#define %s 1\n" % n + src(reader))
        if o or not mine: miss.append((n, "passes" if o else t[:150]))
    print("FE", reader, "default", "ok" if ok else txt[:200], "switches not caught:", miss)
print(line("libstdc++")[:200]); print(line("libc++")[:200])
