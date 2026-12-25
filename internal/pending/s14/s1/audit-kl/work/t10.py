import time, cProfile, pstats, io
from t3h import *
def sv(tag,n,fn):
    f=base(n); rows=fn(list(f.rows)); r=mut.run(L,rows,f.head)
    print(("ACCEPTED " if not r else "refused  ")+f"[{n}] "+tag+("" if not r else "  <- "+r[0][:200])); sys.stdout.flush()
def stepc(r,k=0):
    i=idx(r,STEP,k); return i,block(r,i)+1
def dup_step(r):
    i,j=stepc(r); q=idx(r,r"^  label l_ret__1"); return r[:q+1]+r[i:j]+r[q+1:]
sv("a second step and w_c in the landing, before its give-back","a5_return",dup_step)
def step_after(r):
    i,j=stepc(r); q=idx(r,r"^  goto l_end"); return r[:q]+r[i:j]+r[q:]
sv("a step and w_c after the loop's give-back, before goto l_end (no jump leaves the walk there)","a5_return",step_after)
def gb_in_walk(r):
    i=idx(r,BACK,0); j=block(r,i); q=idx(r,r"^\s+goto l_ret__1"); return r[:q]+r[i:j]+r[q:]
sv("a give-back inside the walk's own loop before the return's jump","a5_return",gb_in_walk)
def pkg_if(r):
    q=idx(r,r"^  package "); return r[:q-1]+[("  if (true) {",[])]+r[q-1:q+1]+[("  }",[])]+r[q+1:]
sv("the entry package in a block of its own","a1_last",pkg_if)
def loop_in(r):
    q=idx(r,r"^  package "); return r[:q+1]+[("  v_n__0 := null",[])]+r[q+1:]
sv("the cursor assigned between the entry package and the while","a1_last",loop_in)
def wc_other(r):
    q=[k for k in range(len(r)) if re.match(r"^  w_c_0 := v_n__0",r[k][0])][0]; return r[:q]+[("  v_n__0 := w_h_0",[])]+r[q:]
sv("a ghost read into the cursor","a1_last",wc_other)
def giveif(r):
    i=idx(r,BACK,0); j=block(r,i); return r[:i]+[("  if (v_last__1 > 3) {",[])]+r[i:j]+[("  }",[])]+r[j:]
sv("the give-back under a condition of the program","a1_last",giveif)
def rowif(r):
    i=idx(r,WROW,1); return r[:i]+[("  if (false) {",[]),r[i],("  }",[])]+r[i+1:]
sv("the end's wand row inside a block","a1_last",rowif)
def rowgoto(r):
    i=idx(r,WROW,0); return r[:i]+[("    goto l_x__9",[]),r[i],r[i+1],("    label l_x__9",[])]+r[i+2:]
sv("the back edge's rows jumped over","a1_last",rowgoto)
def endgoto(r):
    i=idx(r,WROW,1); return r[:i]+[("  goto l_x__9",[]),r[i],r[i+1],("  label l_x__9",[])]+r[i+2:]
sv("the end's wand and wrapper rows jumped over","a1_last",endgoto)
f=base("own_walk_return_in_inner_walk"); t,m=mut.render(f.rows,f.head)
pr=cProfile.Profile(); a=time.time(); pr.enable(); L.lint_vpr(t,m,"x"); pr.disable(); print("6940 lines:",round(time.time()-a,1),"s with the profiler")
s=io.StringIO(); pstats.Stats(pr,stream=s).sort_stats("cumulative").print_stats(45)
print("\n".join(l[:150] for l in s.getvalue().split("\n") if "lint_" in l or "kept" in l or "Kept" in l))
