import re, sys; ONLY="t3" in sys.argv[0]
sys.argv=sys.argv[:1]
from t2 import *
def block(rows,i):
    """index right after the block opened at line i"""
    d=0
    for j in range(i,len(rows)):
        c=rows[j][0].split("//")[0]; d+=c.count("{")-c.count("}")
        if d<=0: return j+1
def edit(n,name,fn):
    f=base(n); rows=list(f.rows); rows=fn(rows); return show(f"{n}: {name}",rows,f)
def move(rows,a,b,to):
    """rows[a:b] taken out and put before the line that was at `to`"""
    x=rows[a:b]
    if to>=b: return rows[:a]+rows[b:to]+x+rows[to:]
    return rows[:to]+x+rows[to:a]+rows[b:]
W_="acc\\(PW_node__0\\("
STEP=r"^\s*if \(v_\w+ != w_p_\d+\) \{"; BACK=r"^\s*if \(perm\(acc\(PW_"
WROW=r"assert forperm a: Ref, b: Ref \[acc\(PW_.*(== w_h_\d+\)|:: false)$"; PROW=r"assert forperm x: Ref \[PW_"; K1=r"assert \(+w_h_\d+ != null"
# --- rows' places at an enclosing loop
n="n1_rounds"
for nm,pat,k in (("wand row (enclosing)",WROW,1),("wrapper row (enclosing)",PROW,1),("K1 row (enclosing)",K1,0)):
    edit(n,f"{nm} moved to the top of the enclosing body, behind the ghosts' resets",lambda r:(lambda i:move(r,i,i+1,idx(r,r"^    w_c_0 := null")+1))(idx(r,pat,k)))
    edit(n,f"{nm} moved to right before the walk's entry",lambda r:(lambda i:move(r,i,i+1,idx(r,r"^    w_h_0 := v_n__5")))(idx(r,pat,k)))
    edit(n,f"{nm} moved behind the walk's `w_c := v`",lambda r:(lambda i:move(r,i,i+1,idx(r,r"^    w_c_0 := v_n__5")+1))(idx(r,pat,k)))
edit(n,"all three item-6 rows of the enclosing loop moved to its top",lambda r:(lambda a:(lambda rr:rr)( [x for q,x in enumerate(r[:idx(r,r"^    w_c_0 := null")+1])]+[r[i] for i in a]+[x for q,x in enumerate(r) if q>idx(r,r"^    w_c_0 := null") and q not in a]))([idx(r,K1,0),idx(r,WROW,1),idx(r,PROW,1)]))
n="own_walk_nested_continue"
for nm,pat,k in (("wand row (enclosing)",WROW,1),("wrapper row (enclosing)",PROW,1),("K1 row (enclosing)",K1,0)):
    edit(n,f"{nm} moved to before `label l_cont__1`, which a `continue` jumps to",lambda r:(lambda i:move(r,i,i+1,idx(r,r"^    label l_cont__1")))(idx(r,pat,k)))
# the walk's own rows
edit("a1_last","own wand row and wrapper row both right behind `w_p := v`",lambda r:(lambda i:move(r,i,i+2,idx(r,r"^    w_p_0 := v_n__0")+1))(idx(r,WROW,0)))
# for comparison: the ordinary rows moved the same way (pre-existing rules)
edit("a1_last","ORDINARY forperm PL row to the top of the body",lambda r:(lambda i:move(r,i,i+1,idx(r,r"^    w_p_0 := v_n__0")+1))(idx(r,r"assert forperm x: Ref \[PL_",0)))
edit("a1_last","ORDINARY token row to the top of the body",lambda r:(lambda i:move(r,i,i+1,idx(r,r"^    w_p_0 := v_n__0")+1))(idx(r,r"assert forperm t: Ref",0)))
# --- give-backs
def dup(r):
    i=idx(r,BACK,0); j=block(r,i); return r[:j]+r[i:j]+r[j:]
edit("a1_last","give-back twice in a row",dup)
edit("c4_two_walks","give-back of walk 0 also inside the loop of walk 1",lambda r:(lambda i:(lambda j,t:r[:t]+r[i:j]+r[t:])(block(r,i),idx(r,r"^    w_p_1 := v_b__3")+1))(idx(r,BACK,0)))
edit("c4_two_walks","give-back of walk 0 moved behind walk 1",lambda r:(lambda i:(lambda j:move(r,i,j,idx(r,r"^  w_c_1 := v_b__3")+1))(block(r,i)))(idx(r,BACK,0)))
edit("c4_two_walks","give-back of walk 0 moved to the end, right before goto l_end",lambda r:(lambda i:(lambda j:move(r,i,j,idx(r,r"^  goto l_end")))(block(r,i)))(idx(r,BACK,0)))
edit("a1_last","give-back moved behind `label l_end`",lambda r:(lambda i:(lambda j:move(r,i,j,idx(r,r"^  label l_end")+1))(block(r,i)))(idx(r,BACK,0)))
edit("a1_last","give-back moved behind the end rows",lambda r:(lambda i:(lambda j:move(r,i,j,idx(r,PROW,1)+1))(block(r,i)))(idx(r,BACK,0)))
edit("a1_last","give-back behind goto l_end (dead)",lambda r:(lambda i:(lambda j:move(r,i,j,idx(r,r"^  goto l_end")+1))(block(r,i)))(idx(r,BACK,0)))
edit("a5_return","landing's give-back dropped",lambda r:(lambda i:r[:i]+r[block(r,i):])(idx(r,BACK,1)))
edit("a5_return","the loop's give-back dropped, the landing's kept",lambda r:(lambda i:r[:i]+r[block(r,i):])(idx(r,BACK,0)))
# --- steps
edit("a5_return","jump's step dropped with its w_c",lambda r:(lambda i:r[:i]+r[block(r,i)+1:])(idx(r,STEP,0)))
edit("a5_return","jump's step dropped, w_c kept",lambda r:(lambda i:r[:i]+r[block(r,i):])(idx(r,STEP,0)))
edit("a5_return","jump's w_c dropped",lambda r:(lambda i:r[:i]+r[i+1:])(idx(r,r"^\s+w_c_0 := v_n__0",0)))
edit("inner_return","landing's step dropped with its w_c",lambda r:(lambda i:r[:i]+r[block(r,i)+1:])(idx(r,STEP,1)))
edit("inner_return","landing: step and w_c moved behind the give-back",lambda r:(lambda i:(lambda j:move(r,i,j+1,block(r,idx(r,BACK,1))))(block(r,i)))(idx(r,STEP,1)))
edit("inner_return","landing's step moved into the inner loop before the goto",lambda r:(lambda i:(lambda j:move(r,i,j+1,idx(r,r"goto l_ret__1")))(block(r,i)))(idx(r,STEP,1)))
edit("c4_two_walks","step of walk 0 in the loop of walk 1",lambda r:(lambda i:(lambda j:move(r,i,j,idx(r,STEP,1)))(block(r,i)))(idx(r,STEP,0)))
edit("a1_last","back-edge step moved before the advance",lambda r:(lambda i:(lambda j:move(r,i,j,idx(r,r"^    t__0 := ")))(block(r,i)))(idx(r,STEP,0)))
edit("a1_last","back-edge step twice",lambda r:(lambda i:(lambda j:r[:j]+r[i:j]+r[j:])(block(r,i)))(idx(r,STEP,0)))
edit("a1_last","step with nested blocks dropped",lambda r:(lambda i:(lambda k:r[:k]+r[block(r,k):])(next(q for q in range(i+1,len(r)) if r[q][0].strip().startswith("if ("))))(idx(r,STEP,0)))
edit("a1_last","step under `if (false)`-like extra block",lambda r:(lambda i:(lambda j:r[:i]+[("    if (v_last__1 > 5) {",[])]+r[i:j]+[("    }",[])]+r[j:])(block(r,i)))(idx(r,STEP,0)))
edit("a4_break","break's step + w_c moved out of its if, before it",lambda r:(lambda i:(lambda j:move(r,i,j+1,i-1))(block(r,i)))(idx(r,STEP,0)))
# --- another walk's names
edit("c4_two_walks","walk 1's step applies walk 0's wand",lambda r:[(t.replace("w_h_1","w_h_0"),e) if idx(r,STEP,1)<=q<block(r,idx(r,STEP,1)) else (t,e) for q,(t,e) in enumerate(r)])
edit("c4_two_walks","walk 1 uses walk 0's ghosts throughout",lambda r:[(re.sub(r"\bw_([hpc])_1\b",r"w_\1_0",t),e) for t,e in r])
edit("c4_two_walks","end: K1 row of walk 1 dropped",lambda r:(lambda i:r[:i]+r[i+1:])(idx(r,K1,1)))
# --- tree: link row over the other link; both; loop assigns
edit("tree_min","link row re-aimed at the other member",lambda r:[(re.sub(r"(assert \(w_p_\d+ != null\) && \(v_\w+ == loc\(member\(w_p_\d+, )(\d+)",lambda m:m.group(1)+("1" if m.group(2)=="0" else "0"),t),e) for t,e in r])
