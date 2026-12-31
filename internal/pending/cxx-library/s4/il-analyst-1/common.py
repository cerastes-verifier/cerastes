import json, os, re, subprocess, sys, hashlib
from pathlib import Path
OUT = Path(__file__).resolve().parent
W = OUT.parents[3]
sys.path.insert(0, str(W/"scripts"))
import stdlib_macros as sm
STD = "-std=c++20"
def gcc(n): return "/usr/lib/gcc/x86_64-linux-gnu/%d"%n
READERS = {
 "g++-16/16": ("libstdc++-16", ["g++-16", STD, "-w"]),
 "g++-15/15": ("libstdc++-15", ["g++-15", STD, "-w"]),
 "clang/16": ("libstdc++-16", ["clang++-21", STD, "-w", "-stdlib=libstdc++", "--gcc-install-dir="+gcc(16)]),
 "clang/15": ("libstdc++-15", ["clang++-21", STD, "-w", "-stdlib=libstdc++", "--gcc-install-dir="+gcc(15)]),
 "clang/libc++21": ("libc++-21", ["clang++-21", STD, "-w", "-stdlib=libc++"]),
}
ENV = dict(os.environ, LC_ALL="C")
def run(cmd, src, timeout=300, cwd=None):
    return subprocess.run(cmd+["-x","c++","-"], input=src, capture_output=True, text=True, env=ENV, timeout=timeout, cwd=cwd or str(OUT))
def include(h):
    return "#if __has_include(<%s>)\n#include <%s>\n#endif\n"%(h,h)
STDTU = "".join(include(h) for h in sm.HEADERS)
def raw(cmd, flags, tu):
    return run(cmd+flags+["-E","-P","-dD"], tu)
def strip(out, n):
    return re.sub(r"(?m)^#(?:define|undef) %s(?![\w])[^\n]*\n" % n, "", out)
def preprocess(cmd, flags, tu, p=None):
    p = p or raw(cmd, flags, tu)
    if p.returncode != 0:
        return {"rc":p.returncode, "err":[l for l in p.stderr.split("\n") if "error" in l][:3]}
    code=[]; macros={}
    for l in p.stdout.split("\n"):
        s=l.strip()
        if not s: continue
        m=re.match(r"#\s*(define|undef)\s+(\w+)(.*)",s)
        if m:
            if m.group(1)=="define": macros[m.group(2)]=m.group(3).strip()
            else: macros.pop(m.group(2),None)
        else:
            code.append(" ".join(s.split()))
    return {"rc":0,"code":code,"macros":macros}
