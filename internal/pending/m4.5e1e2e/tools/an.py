import re,sys,collections
def kind(msg):
    if "is not the trusted array allocation" in msg: return "ALLOC: not the trusted array allocation"
    if "is not the trusted zero fill" in msg: return "ZERO: not the trusted zero fill"
    if msg.startswith("`forall` outside the shapes"): return "FORALL outside the shapes"
    if msg.startswith("`old[label]`"): return "OLD[label] kept-row"
    return "OTHER: "+msg[:80]
def case(path):
    n=path.split("/")[-1]
    n=re.sub(r'\.vpr$','',n); n=re.sub(r'\.(c23|c\+\+20|cxx20)$','',n)
    n=re.sub(r'\.c$','',n)
    return n
def fam(n):
    return n
def load(fn):
    rows=[]
    for l in open(fn):
        m=re.match(r'(\S+?\.vpr):(\d+): (.*)$',l.rstrip("\n"))
        if m: rows.append((case(m.group(1)),int(m.group(2)),m.group(3),m.group(1)))
    return rows
if __name__=="__main__":
    rows=load(sys.argv[1])
    kc=collections.Counter(kind(r[2]) for r in rows)
    for k,v in kc.most_common(): print(v,k)
    print("files with problems:",len({r[0] for r in rows}))
