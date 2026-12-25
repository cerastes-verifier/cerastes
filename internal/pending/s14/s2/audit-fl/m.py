import re, sys
from h import L
class Doc:
    """lines with their map entries attached; edits keep the map in step"""
    def __init__(s, path):
        s.l=open(path).read().split("\n"); s.name=path.split("/")[-1]
        s.head=[]; s.e={}
        for x in open(path+".map").read().split("\n"):
            m=re.match(r"(\d+)\t",x)
            if m: s.e.setdefault(int(m.group(1)),[]).append(x.split("\t",1)[1])
            else: s.head.append(x)
        s.r=[[t,s.e.get(i+1,[])] for i,t in enumerate(s.l)]
    def copy(s):
        d=Doc.__new__(Doc); d.name=s.name; d.head=s.head; d.r=[[a,list(b)] for a,b in s.r]; return d
    def find(s, pat, k=0):
        h=[i for i,(t,_) in enumerate(s.r) if re.search(pat,t)]
        return h[k]
    def all(s, pat): return [i for i,(t,_) in enumerate(s.r) if re.search(pat,t)]
    def text(s): return "\n".join(t for t,_ in s.r)
    def map(s):
        out=[h for h in s.head if h]
        for i,(t,es) in enumerate(s.r):
            out+= [f"{i+1}\t{e}" for e in es]
        return "\n".join(out)+"\n"
    def lint(s): return L.lint_vpr(s.text(), s.map(), s.name)
    def sub(s,i,a,b,n=1):
        assert a in s.r[i][0], (a, s.r[i][0][:200]); s.r[i][0]=s.r[i][0].replace(a,b) if n==0 else s.r[i][0].replace(a,b,n); return s
    def suball(s,a,b,flt=None):
        c=0
        for r in s.r:
            if a in r[0] and (flt is None or re.search(flt,r[0])): r[0]=r[0].replace(a,b); c+=1
        assert c,a
        return s
    def rm(s,*idx):
        for i in sorted(idx,reverse=True): del s.r[i]
        return s
    def ins(s,i,t,es=()): s.r.insert(i,[t,list(es)]); return s
