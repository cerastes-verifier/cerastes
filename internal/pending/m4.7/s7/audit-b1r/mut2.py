import re,sys
sys.argv=["x"]; exec(open("/tmp/claude-1000/s/322064495391/scratchpad/b1r/mut.py").read().split('if __name__')[0])
def lint(f,lab): 
    n,l,t,m=muts.pop(); p=L.lint_vpr(t,m,"F"); print(("SURVIVED" if not p else f"killed {len(p)}"),n,"|",lab,"|",re.sub(r"^F:\d+: ","",p[0])[:170] if p else "")
b,fl,st=files
for f,tmp in ((b,"v_head__1"),(fl,"vs_v_out__3__0"),(st,"v_other__3")):
    lo=min(f.rows(f.head)); lines=list(range(lo,f.head))+[f.u]+f.rows(f.close)
    ops=[('sub',n,f.t[n-1].replace(f"({f.g})",tmp).replace(f.g,tmp).replace(f.c,tmp)) for n in lines]+[('sub',n,f.t[n-1].replace(f"({f.g})",tmp).replace(f.g,tmp)) for n in range(f.head+1,f.open) if "pg_" in f.t[n-1]]
    mk(f,"",ops); lint(f,f"consistently {tmp} for the cell's value; cell carried")
    # the same with the framing row of the cell kept
    fr=[n for n in lines if f.t[n-1].strip()==f"assert perm({f.c}) > none"]
    mk(f,"",[o for o in ops if o[1] not in fr]); lint(f,"the same, framing rows kept")
    # consistently the guarded read
    ops=[('sub',n,f.t[n-1].replace(f.g,"@@").replace(f"perm({f.c}) > none","##").replace(f.c,f"({f.g})").replace("@@",f.g).replace("##",f"perm({f.c}) > none")) for n in lines]
    mk(f,"",ops); lint(f,"consistently the guarded read in unit, rows, leak rows")
    mk(f,"",[('ins',f.head,f"  {f.c} := null")]); lint(f,"store to the cell between the rows and the while")
    mk(f,"",[('ins',f.head,f"  {f.x} := {tmp}")]); lint(f,"cell address reassigned between the rows and the while")
    # drop all rows of the instances but keep the leak rows
    seps=[n for n in lines if "!= lvloc(block_of(" in f.t[n-1]]
    mk(f,"",[('drop',n) for n in seps]); lint(f,"every separation row dropped, both places")
    mk(f,"",[('drop',n) for n in fr]); lint(f,"both framing rows dropped")
    # the cell carried without unit, all rows dropped
    mk(f,"",[('drop',f.u)]+[('drop',n) for n in lines if f.c in f.t[n-1] and n!=f.u and "forperm" not in f.t[n-1]]+[('sub',n,re.sub(r":: .*",":: false" if f is b else ":: x == "+("v_cur__2" if f is fl else "v_other__3"),f.t[n-1])) for n in lines if "forperm x" in f.t[n-1] and f.c in f.t[n-1]]+[('drop',n) for n in range(f.head+1,f.open) if "pg_" in f.t[n-1] and f.c in f.t[n-1]]); lint(f,"loop carries the cell and holds no instance over it")
# counted rows
cr=[n for n in range(1,len(fl.t)) if "(2 * write) : write))" in fl.t[n-1] and "!=" in fl.t[n-1] and fl.c in fl.t[n-1]]
for n in cr:
    l=fl.t[n-1]; sw=l.replace(fl.c,"@@").replace("v_cur__2",fl.c).replace("@@","v_cur__2")
    mk(fl,"",[('sub',n,sw)]); lint(fl,f"counted row with its two values exchanged {n}")
    mk(fl,"",[('sub',n,re.sub(r"\(\(.*?== null\)\) && \((.*)\)$",r"\1",l))]); lint(fl,f"counted row without the pair disjunct {n}")
class Raw:
    def __init__(s,name): s.name=name; s.t=open(f"{A}/base3/{name}.vpr").read().split("\n"); s.m=open(f"{A}/base3/{name}.vpr.map").read()
bs=Raw("pred_addr_loop_beside.c23")
w=[i for i,l in enumerate(bs.t,1) if l.strip()=="assert forperm x: Ref [P_nodes__1(x)] :: x == v_other__0"]
for n in w:
    cell="v_head__1.v_ptr_struct_0_node" if n>300 and n<330 else "v_head__1.v_ptr_struct_0_node"
    mk(bs,"",[('sub',n,f"    assert forperm x: Ref [P_nodes__1(x)] :: (x == v_other__0) || (x == {cell})")]); lint(bs,f"framed loop {n}: exemption names the framed cell")
    mk(bs,"",[('sub',n-1,f"    assert perm(P_nodes__1(v_other__0)) <= ((v_other__0 == {cell}) ? (2 * write) : write)")]); lint(bs,f"framed loop {n}: bound counted with the framed cell")
n=[i for i,l in enumerate(bs.t,1) if "forperm x: Ref [P_nodes__1(x)] :: false" in l and i>320]
for k in n: mk(bs,"",[('sub',k,bs.t[k-1].replace(":: false",":: x == v_head__1.v_ptr_struct_0_node"))]); lint(bs,f"end row {k} exempts the cell")
u=[i for i,l in enumerate(bs.t,1) if l.strip().startswith("invariant acc(P_nodes__1(v_other__0)")]
for k in u: mk(bs,"",[('ins',k,"    invariant acc(v_head__1.v_ptr_struct_0_node, write) && acc(v_head__1.d_ptr_struct_0_node, write)")]); lint(bs,f"framed loop {k}: carries the cell with no instance")
ne=Raw("pred_addr_loop_nested.c23")
ws=[i for i,l in enumerate(ne.t,1) if l.strip().startswith("while (")]
print("nested base",L.lint_vpr("\n".join(ne.t),ne.m,"F"))
for i,l in enumerate(ne.t,1):
    if i<270 or i>380: continue
    s=l.strip()
    if re.fullmatch(r"assert \(v_head__1\.v_ptr\S+ != null\) ==> \(lvloc.* != lvloc\(block_of\(v_head__1\)\)\)",s) or s=="assert perm(v_head__1.v_ptr_struct_0_node) > none" or "forperm" in s or " <= write" in s:
        mk(ne,"",[('drop',i)]); lint(ne,f"line {i} dropped {s[:70]}")
ju=Raw("pred_addr_loop_jumps.c23"); print("jumps base",L.lint_vpr("\n".join(ju.t),ju.m,"F"))
for i,l in enumerate(ju.t,1):
    if l.strip().startswith("label l_cont"):
        k=i+1
        while not ju.t[k-1].strip().startswith("assert perm(P_"): k+=1
        mk(ju,"",[('mv',i,k)]); lint(ju,f"continue label {i} after the framing and separation rows")
