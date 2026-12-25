import h, re
class F:
    """a .vpr with its map, as lines each with its own map entries"""
    def __init__(s, p):
        s.p=p; s.L=p.read_text().split("\n")
        m=p.with_name(p.name+".map").read_text().split("\n")
        s.head=[]; s.ent={}
        for l in m:
            if not l: continue
            f=l.split("\t")
            if f[0].isdigit(): s.ent.setdefault(int(f[0]),[]).append(f[1:])
            else: s.head.append(l)
        s.rows=[(t, s.ent.get(i+1,[])) for i,t in enumerate(s.L)]
def render(rows, head=()):
    text="\n".join(r[0] for r in rows)
    m=list(head)
    for i,(t,e) in enumerate(rows,1):
        for x in e: m.append("\t".join([str(i)]+x))
    return text, "\n".join(m)+"\n"
def run(L, rows, head, name="m"):
    t,m=render(rows,head)
    return [x for x in L.lint_vpr(t,m,name)]
