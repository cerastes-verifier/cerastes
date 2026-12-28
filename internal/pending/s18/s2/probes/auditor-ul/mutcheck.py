import sys
from pathlib import Path
S=Path(sys.argv[1]); sys.path.insert(0,str(S/"audit-u-wt/scripts"))
import lint_mutate as lm, lint_viper as lv, viper_mutate as vm
shapes_of=lambda ls:{}
for f in sys.argv[2:]:
    ls=Path(f).read_text().split("\n"); cb=lm.chain_blocks(ls,1,len(ls)); cc=vm.chain_conditions(ls)
    src=None; bad=0
    names={w for w in __import__("re").findall(r"v_\w+__\d+"," ".join(ls))}
    import re
    shapes={hm.group(1): lv.pred_shape_of(ls[k+1].strip()) for k,l in enumerate(ls) if (hm:=re.match(r"^predicate (PL_\w+)\(p: Ref\)",l))}
    d={n:c for n,c,_ in cc}
    for n,m,conds in cb:
        want=lv.chain_head_condition(ls[n-1].strip(), lv.link_path(m.group("v")), m.group("q"), shapes)
        if (want or "")!=d.get(n,""): bad+=1; print("DIFF",n,want,d.get(n))
        if want and lv.chain_condition_problem(want,names): print("REFUSED",want)
    total=sum(1 for i,l in enumerate(ls) if re.match(r"\s*unfold acc\(PL_\w+\(loc\(member\(.*\), write\)$",l) and ls[i-1].lstrip().startswith("if ("))
    muts=vm.chain_condition_mutants(ls,frozenset(vm.CHAIN_COND_CLASSES)); k={}
    for x in muts: k[x.cls]=k.get(x.cls,0)+1
    h=lm.generate(ls,frozenset({"chain-condition"}),"contracts",Path(f+".map").read_text()); 
    print(f.split("/")[-1],"chain blocks",len(cb),"of",total,"with condition",len(cc),"viper mutants",k,"lint mutants",len(h),"diff",bad)
