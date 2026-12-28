import os, subprocess, sys
D, S, W = sys.argv[1:4]
top = os.path.join(D, "long", "top"); os.makedirs(top, exist_ok=True); cwd = os.path.join(top, "cwd"); os.makedirs(cwd + "/d1", exist_ok=True)
open(cwd + "/d1/n.h", "w").write("/* an ordinary header */\n")
os.chdir(cwd)
os.chmod(top, 0)
try:
    for b in ("asm1",):
        p = subprocess.run([f"{S}/frozen/{b}/cerastes", "verify", f"{D}/long/w1.c", "-Id1", f"-I{D}/long/d2"], capture_output=True, text=True)
        print("closed parent", b, (p.stdout + p.stderr).strip().splitlines()[-1][-160:] if (p.stdout + p.stderr).strip() else "", p.returncode)
    for c in ("gcc-16", "clang-21"):
        r = subprocess.run([c, "-w", "-std=c23", f"-I{W}/include", "-Id1", f"-I{D}/long/d2", f"{D}/long/w1.c", "-o", f"{D}/y"], capture_output=True, text=True)
        print(c, "build", r.returncode, "exits", subprocess.run([f"{D}/y"]).returncode if r.returncode == 0 else r.stderr[:100])
finally:
    os.chmod(top, 0o755)
