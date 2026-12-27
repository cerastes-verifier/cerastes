import os,subprocess,sys
S=sys.argv[1]; G=S+"/g2-wt"; os.chdir(G)
b=S+"/base/rej-out"; n=S+"/pg2b/rej-out"
def norm(t):
    for x in("base-wt","g2b-wt","g2-wt"): t=t.replace(f"{S}/{x}","@W")
    for x in("base","g2b"): t=t.replace(f"{S}/frozen/{x}","@B")
    return t.replace("@W/build/","@B/")
tot=dif=0
for f in sorted(os.listdir(b)):
    if not f.startswith("tests__vlibc"): continue
    t=open(f"{b}/{f}",errors='replace').read(); cmd=t.split("\n",1)[0][2:].split(" ")
    if "vlibc_source_fixture" not in " ".join(cmd): continue
    c=[x.replace(S+"/base-wt/build/cerastes",S+"/frozen/g2b/cerastes").replace(S+"/base-wt",G) for x in cmd]
    p=subprocess.run(c,capture_output=True,text=True)
    new=f"# {' '.join(c)}\n# exit {p.returncode}\n{p.stdout}\n---stderr---\n{p.stderr}"
    tot+=1
    A=norm(t).split("\n",1)[1]; B=norm(new).split("\n",1)[1]
    if A!=B: dif+=1; print("DIFF",f); print(A[:300]); print(B[:300])
print("vlibc fixture refusals:",tot,"differ",dif)
