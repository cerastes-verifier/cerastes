from t3h import *
OUT=h.A/"mutants"; OUT.mkdir(exist_ok=True)
def sv(tag,n,fn):
    f=base(n); rows=fn(list(f.rows)); r=mut.run(L,rows,f.head); t,m=mut.render(rows,f.head)
    print(("ACCEPTED " if not r else "refused  ")+tag+("" if not r else "  <- "+r[0][:160])); (OUT/f"{tag}.vpr").write_text(t); (OUT/f"{tag}.vpr.map").write_text(m)
def app(pat,st,k=0): return lambda r:(lambda i:r[:i]+[(r[i][0]+" "+st,r[i][1])]+r[i+1:])(idx(r,pat,k))
SR=r"^      assert \(w_p_0 != null\) ==> \(offset_of\(w_p_0\) == 0\)$"; GR=r"^      assert \(w_c_0 != null\) ==> \(offset_of\(w_c_0\) == 0\)$"; OR=r"^      assert \(v_n__0 != null\) ==> \(offset_of\(v_n__0\) == 0\)$"
sv("CALL_step_row","a1_last",app(SR,"f_nodes_last__1__wf(v_n__0, 0)"))
sv("CALL_giveback_row","a1_last",app(GR,"f_nodes_last__1__wf(v_n__0, 0)"))
sv("CALL_ordinary_row","a1_last",app(OR,"f_nodes_last__1__wf(v_n__0, 0)"))
sv("ASSIGN_ordinary_row","a1_last",app(OR,"v_n__0 := null"))
