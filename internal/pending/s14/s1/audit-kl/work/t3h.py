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
