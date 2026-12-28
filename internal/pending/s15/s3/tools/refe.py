"""refe.py <frozen name>: reruns the front-end runs of S/base/rej-out (cerastes-fe.sh) with S/frozen/<name>/cerastes-fe.sh in S/base-wt into S/<name>-fe."""
import concurrent.futures, os, subprocess, sys
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s3"
name = sys.argv[1]
os.makedirs(f"{S}/{name}-fe", exist_ok=True)
old = f"{S}/base-wt/scripts/cerastes-fe.sh"


def one(f):
    t = open(f"{S}/base/rej-out/{f}", errors="replace").read()
    cmd = t.split("\n", 1)[0][2:].split(" ")
    assert cmd[0] == old, cmd[0]
    cmd[0] = f"{S}/frozen/{name}/cerastes-fe.sh"
    p = subprocess.run(cmd, cwd=f"{S}/base-wt", capture_output=True, text=True, timeout=600)
    open(f"{S}/{name}-fe/{f}", "w").write(f"# {' '.join(cmd)}\n# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}")


files = [f for f in sorted(os.listdir(f"{S}/base/rej-out"))
         if open(f"{S}/base/rej-out/{f}", errors="replace").readline()[2:].startswith(old)]
with concurrent.futures.ThreadPoolExecutor(4) as ex:
    list(ex.map(one, files))
import re


def body(p):
    t = open(p, errors="replace").read().split("\n", 1)[1]
    return t.replace(f"{S}/base-wt", "@W").replace(f"{S}/frozen/{name}", "@B").replace(S + "/" + name + "-wt", "@W").replace(S.rsplit("/build/", 1)[0], "@W")


diff = [f for f in files if body(f"{S}/base/rej-out/{f}") != body(f"{S}/{name}-fe/{f}")]
print(len(files), "front-end runs compared, texts differ", len(diff))
for f in diff[:20]:
    print("  differs", f)
