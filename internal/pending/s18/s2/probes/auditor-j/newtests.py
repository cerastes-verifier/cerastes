# every test that either side added or changed, on a binary through the hook; prints what departs from the header
import sys, os, subprocess, concurrent.futures as cf
sys.dont_write_bytecode=True
from pathlib import Path
J=Path(sys.argv[1]); BIN=sys.argv[2]; LIST=[l.strip() for l in open(sys.argv[3]) if l.strip()]
sys.path.insert(0,str(J/"scripts"))
import run_tests as rt
rt_reg=None
runs=[]
for f in LIST:
    p=J/f
    if p.suffix not in (".c",".cpp") or not p.is_file(): continue
    e=rt.read_header(p)
    if isinstance(e,rt.HeaderError): print("BADHDR",f,e); continue
    if e.kind not in ("rejected","verified","verify-errors") and e.kind!="verify":
        runs.append((f,None,e)) if False else None
        if e.kind not in SEEN if 'SEEN' in globals() else True: pass
    for m in e.modes: runs.append((f,m,e))
def one(r):
    f,m,e=r
    if e.kind in("frontend-diag",): return (f,m,e.kind,"skip","")
    cmd=[BIN,"verify",f,rt.VERIFY_STD_OPTIONS[m],"--cerastes_verify_selftest=silicon_timeout",*[o for o in e.verify_options]]
    p=subprocess.run(cmd,cwd=J,capture_output=True,text=True,timeout=400)
    return (f,m,e.kind,p.returncode,p.stderr,e)
from collections import Counter
C=Counter()
with cf.ThreadPoolExecutor(6) as ex:
    for r in ex.map(one,runs):
        f,m,k,c,err=r[:5]
        if c=="skip": C["skip"]+=1; continue
        ok=(k=="rejected")==(c==2)
        if k=="rejected" and c==2:
            parsed=rt.parse_fe_diagnostics(err)
            got=sorted((d.line or 0) for d in parsed.diags if d.severity=="error")
            want=sorted((d.line or 0) for d in r[5].diags if d.severity=="error")
            if got!=want: print("LINES",f,m,got,want); 
        C[(k,c)]+=1
        if not ok: print("DEPARTS",f,m,k,c,err.strip().splitlines()[-2:] )
print(C)
