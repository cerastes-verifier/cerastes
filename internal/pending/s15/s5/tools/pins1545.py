"""pins1545.py <frozen name>: the BASE's versions of question 1545's five test files, run by S/frozen/<name>/cerastes (each mode the base's
header declares, its verify-options; through memrun, 2 at a time) from S/base-wt; the raw outputs into S/<name>/pins1545/."""
import concurrent.futures, subprocess, sys
from pathlib import Path
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s5"
name = sys.argv[1]
sys.path.insert(0, S + "/base-wt/scripts")
import run_tests as rt
out = Path(S) / name / "pins1545"
out.mkdir(parents=True, exist_ok=True)
files = ["reject_struct_const_member", "fnptr_cell_reject_const_member", "struct_array_reject_members",
         "const_arr_reject_element_leaves", "fnptr_node_reject_const"]
runs = []
for n in files:
    f = f"tests/memory/negative/{n}.c"
    exp = rt.read_header(Path(S) / "base-wt" / f)
    runs += [(n, f, m, list(exp.verify_options)) for m in exp.modes]


def one(r):
    n, f, mode, opts = r
    cmd = [S + "/tools/memrun", "timeout", "300", f"{S}/frozen/{name}/cerastes", "verify", f, rt.VERIFY_STD_OPTIONS[mode], *opts]
    p = subprocess.run(cmd, cwd=S + "/base-wt", capture_output=True, text=True)
    (out / f"{n}.{mode}.txt").write_text(f"# {' '.join(cmd)}\n# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}")
    lines = []
    for l in (p.stdout + p.stderr).split("\n"):
        if ": error" in l or "verified" in l:
            lines.append(l.split(f"{n}.c", 1)[-1][:140])
    return n, mode, p.returncode, lines


with concurrent.futures.ThreadPoolExecutor(2) as ex:
    for n, mode, rc, lines in ex.map(one, runs):
        print(f"== {n} [{mode}] exit {rc}")
        for l in lines:
            print("   ", l)
