import sys,subprocess,concurrent.futures as cf
sys.dont_write_bytecode=True
from pathlib import Path
J=Path(sys.argv[1]); BIN=sys.argv[2]; MR=sys.argv[3]; LIST=[l.strip() for l in open(sys.argv[4]) if l.strip()]; KINDS=sys.argv[5].split(",")
sys.path.insert(0,str(J/"scripts")); import run_tests as rt
runs=[]
for f in LIST:
    p=J/f
    if p.suffix not in(".c",".cpp") or not p.is_file(): continue
    e=rt.read_header(p)
    if isinstance(e,rt.HeaderError) or e.kind not in KINDS: continue
    for m in e.modes[len(runs)%2:][:1] or e.modes[:1]: runs.append((f,m,e))
def one(r):
    f,m,e=r
    p=subprocess.run([MR,"timeout","300",BIN,"verify",f,rt.VERIFY_STD_OPTIONS[m],*e.verify_options],cwd=J,capture_output=True,text=True)
    v=rt.parse_verify_output(p.stdout,p.stderr)
    if e.kind=="verified": ok=p.returncode==0 and not v.errors; return f,m,ok,p.returncode,""
    d=rt.compare_errors(e.errors,v.errors,f) if p.returncode==1 else ["exit %d"%p.returncode]
    return f,m,not d,p.returncode,d
n=b=0
with cf.ThreadPoolExecutor(int(sys.argv[6])) as ex:
    for f,m,ok,c,d in ex.map(one,runs):
        n+=1
        print("ok " if ok else "BAD", f, m, flush=True)
        if not ok: b+=1; print("DEPARTS",f,m,c,d,flush=True)
print(n,"runs",b,"depart",flush=True)
