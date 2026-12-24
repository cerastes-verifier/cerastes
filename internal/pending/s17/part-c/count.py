import collections, os, resource, subprocess, sys, tempfile, concurrent.futures
from pathlib import Path
W = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s17")
A = W / "build/s17/s1/il-analyst"
sys.path[:0] = [str(A / "rc"), str(W / "scripts")]
import run_tests as rt, run_contracts as rc
env = rt.load_env()
incs = ["-I", str(A / "count/include"), "-I", rt.vlibc_include_dir(env)]
resource.setrlimit(resource.RLIMIT_CORE, (1, resource.getrlimit(resource.RLIMIT_CORE)[1]))
programs = rc.sweep_programs([])
def one(item):
    (path, extra), level = item
    with tempfile.TemporaryDirectory(dir=os.environ["TMPDIR"]) as tmp:
        exe = Path(tmp) / "p"
        b = subprocess.run(["g++-16", "-x", "c++", "-std=c++26", "-fcontracts", "-O0", f"-DCERASTES_RUN_CONTRACTS={level}", *incs, *extra, str(path), "-o", str(exe)], capture_output=True, text=True, timeout=300, cwd=tmp)
        if b.returncode: return level, "does not build"
        try:
            r = subprocess.run([str(exe)], capture_output=True, text=True, errors="replace", timeout=10, cwd=tmp, stdin=subprocess.DEVNULL)
        except subprocess.TimeoutExpired:
            return level, "timeout"
        return level, "at least one clause evaluated" if "CLAUSE_RUN\n" in r.stdout else "no clause evaluated"
with concurrent.futures.ThreadPoolExecutor(6) as pool:
    res = list(pool.map(one, [(p, l) for p in programs for l in (1, 2)]))
for l in (1, 2):
    print("level", l, len(programs), "programs:", dict(collections.Counter(s for x, s in res if x == l)))
