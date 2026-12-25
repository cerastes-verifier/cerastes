from t3h import *
def sv(tag,n,fn):
    f=base(n); rows=fn(list(f.rows)); r=mut.run(L,rows,f.head)
    print(("ACCEPTED " if not r else "refused  ")+f"[{n}] "+tag+("" if not r else "  <- "+r[0][:200])); sys.stdout.flush()
n="own_walk_nested_continue"
def j(r):
    i=idx(r,STEP,0); e=block(r,i)+1; assert r[e][0].strip()=="goto l_brk__2",r[e]; return r[:i]+[(r[e][0].replace("l_brk__2","l_cont__1"),r[e][1])]+r[e+1:]
sv("a jump from inside the walk to the enclosing loop's `l_cont__1`, no step and no w_c before it",n,j)
def j2(r):
    i=idx(r,STEP,0); e=block(r,i)+1; return r[:i]+[(r[e][0].replace("l_brk__2","l_user_x__1"),r[e][1])]+r[e+1:]
sv("the same to a label `l_user_x__1`",n,j2)
# drop of the step at the first jump of a loop without a test: `for (;;)`-like
def j3(r):
    i=idx(r,STEP,0); e=block(r,i); return r[:i]+r[e+1:]
sv("the step and w_c before the break of a walk whose loop has no test of its own",n,j3)
# K1 row: moved between tok and PL stays; the ordinary row's exemption widened together with K1
def ex(r):
    out=[]
    for t,e in r:
        t=t.replace(":: (x == null) || (x == p_n__0)",":: ((x == null) || (x == p_n__0)) || (x == w_h_0)"); out.append((t,e))
    return out
sv("the end's ordinary row also exempts w_h_0","a1_last",ex)
def ex2(r):
    out=[]
    for t,e in r:
        t=t.replace(":: (x == null) || (x == p_n__0)",":: ((x == null) || (x == p_n__0)) || (x == v_n__0)").replace("((w_h_0 != null) && (w_h_0 != p_n__0))","(((w_h_0 != null) && (w_h_0 != p_n__0)) && (w_h_0 != v_n__0))"); out.append((t,e))
    return out
sv("the end's ordinary row also exempts v_n__0, K1 row with it","a1_last",ex2)
def perm(r): return [(t.replace("(perm(PL_node__0(w_h_0)) < write)","(perm(PL_node__0(w_h_0)) <= write)"),e) for t,e in r]
sv("K1 row <= write","a1_last",perm)
def halfwand(r): return [(re.sub(r"\[acc\(PW_node__0\(a\), write\)",r"[acc(PW_node__0(a), 1/2)",t),e) for t,e in r]
sv("the rows' wand with half an amount (another wand shape)","a1_last",halfwand)
def bb(r): return [(t.replace("(a == v_n__0) && (b == w_h_0)","(a == v_n__0) || (b == w_h_0)"),e) for t,e in r]
sv("own row with || for &&","a1_last",bb)
