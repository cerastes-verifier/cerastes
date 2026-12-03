# S52 fixture builder (spike script; its output is the fixtures; not run again once they are in the tree)
import os, re, sys
BASE = open('build/m4.5e2/s52/c/base1.vpr').read().split('\n')
PRELUDE = BASE[2:36]   # fields + domain + (line 36 blank) -- check below
# prelude = from '// the memory model' to end of domain, plus the alloc_arr_int trusted method
i0 = next(i for i,l in enumerate(BASE) if l.startswith('// the memory model'))
i1 = next(i for i,l in enumerate(BASE) if l.startswith('  decreases _'))
PRELUDE = BASE[i0:i1+1]

def WFP(x): return f"({x} == null) || ((({x} == loc(block_of({x}), offset_of({x}))) && (0 <= offset_of({x}))) && (offset_of({x}) <= len(block_of({x}))))"
def INT(x): return f"((-2147483648) <= {x}) && ({x} <= 2147483647)"
def LO(P,K): return f"(offset_of({P}) + {K})" if K!='0' else f"offset_of({P})"
def HI(P,K,N): return f"({LO(P,K)} + {N})"
def Q(P,K,N,body, extra=None):
    g = f"(({LO(P,K)} <= k) && (k < {HI(P,K,N)}))"
    if extra: g = f"({g} && {extra})"
    return f"forall k: Int :: {{ loc(block_of({P}), k) }} {g} ==> {body}"
def cell(P): return f"loc(block_of({P}), k)"
def shape(P,K,N):
    s = [f"{P} != null", WFP(P)]
    if K!='0': s.append(f"0 <= {K}")
    s += [f"0 <= {N}", f"{HI(P,K,N)} <= len(block_of({P}))"]
    return s
def atom_perm(P,K,N):
    return [Q(P,K,N,f"acc({cell(P)}.v_int)"), Q(P,K,N,f"acc({cell(P)}.d_int)")]
def atom_rest(P,K,N):
    return [Q(P,K,N,f"{cell(P)}.d_int"),
            Q(P,K,N,f"((-2147483648 <= {cell(P)}.v_int) && ({cell(P)}.v_int <= 2147483647))".replace('-2147483648','(-2147483648)',1))]
def atom_clauses(P,K,N,A):
    return shape(P,K,N)+atom_perm(P,K,N)+atom_rest(P,K,N)+[f"acc(lvloc(block_of({P})).lv, {A})"]

def elem_in(P,K,N,idx):
    # the framed value of p[idx] in an ensures: conditional on the interval
    L = f"loc(block_of({P}), offset_of({P}) + {idx})"
    return (f"(((block_of({L}) == block_of({P})) && ({LO(P,K)} <= offset_of({L}))) && (offset_of({L}) < {HI(P,K,N)}))", L)
def read_value(P,K,N,idx):
    c, L = elem_in(P,K,N,idx)
    return f"({c} ? {L}.v_int : 0)"

class F:
    def __init__(self): self.lines=[]; self.rows=[]
    def add(self, l, row=False):
        self.lines.append(l + ("  // ROW" if row else ""))
    def extend(self, ls, ind='  ', pre='', row_idx=None):
        for l in ls: self.add(ind+pre+l)

def method(name, formals, requires, ensures, body, ret='res: Int'):
    out = [f"method {name}({formals})" + (f" returns ({ret})" if ret else "")]
    for r in requires: out.append("  requires "+r)
    for e in ensures: out.append("  ensures "+e)
    out.append("  decreases")
    out.append("{")
    out += ["  "+b if not b.startswith('  ') or True else b for b in body]
    out.append("}")
    return out

def write_fixture(path, expects, comment, methods_lists):
    lines = list(expects_placeholder(expects)) 
    body = []
    body += ["// "+c for c in comment]
    body.append("// (hand-written spike fixture of record 0065 (S52), derived from the emitted Viper of `build/cerastes verify` on a hand-written C program; not checked by lint_viper.py; no `define`; no inhale or assume)")
    body += PRELUDE
    for m in methods_lists:
        body.append("")
        body += m
    nh = len(expects)
    rowlines = [i+1+nh for i,l in enumerate(body) if l.rstrip().endswith('// ROW')]
    hdr = []
    for e in expects:
        if e == 'verified': hdr.append("// expect: verified")
        else:
            # e = ('assert', n) : n-th ROW
            kind, n = e
            if isinstance(n,str):
                ln = next(i+1+nh for i,l in enumerate(body) if n in l)
            else: ln = rowlines[n]
            hdr.append(f"// expect: error {kind} @ L{ln}")
    open(path,'w').write("\n".join(hdr+body)+"\n")
def expects_placeholder(e): return e
