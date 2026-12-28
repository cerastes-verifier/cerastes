#!/usr/bin/env python3
# usage: cons.py <il-display> [name-regex]   : for each variable, the initializer constant's fields
import re,sys
H=re.compile(r'^(?:file|func)-scope ([a-z0-9\-]+)@([0-9a-f]+)$')
R=re.compile(r'(?:file|func)-scope [a-z0-9\-]+@([0-9a-f]+)')
recs={};cur=None;last=None
for line in open(sys.argv[1],errors='replace'):
    line=line.rstrip('\n')
    m=H.match(line)
    if m:
        cur={'_k':m.group(1)};recs[m.group(2)]=cur;last=None;continue
    if not line: cur=None;continue
    if cur is None: continue
    m=re.match(r'^( *)([A-Za-z_][\w. \-]*?):\s*(.*)$',line)
    if m:
        k=(m.group(1)+m.group(2))
        if k.startswith('  ') and last: k=last+'>'+m.group(2)
        else: last=m.group(2)
        cur.setdefault(k,m.group(3))
    elif line.startswith(' ') is False:
        last=line.strip()
def ref(v):
    m=R.search(v or '');return recs.get(m.group(1)) if m else None
def ref_addr(v):
    m=R.search(v or '');return m.group(1) if m else None
pat=re.compile(sys.argv[2]) if len(sys.argv)>2 else None
FL=['is_simple_zero','non_arithmetic','null_keyword','nullptr_keyword','implicit_cast','explicit_cast_applied','is_result_of_constexpr_call','folded_statement_expression','null_pointer_constant_ruled_out','from_undefined_preproc_id']
def show(c,depth=0):
    if c is None: return '-'
    out=[c.get('kind','?')]
    v=c.get('integer_value') or c.get('float_value') or c.get('literal_value') or ''
    out.append(f"={v}" if v else '')
    p=f"pos={c.get('source_corresp>decl_position.seq','-')}:{c.get('source_corresp>decl_position.column','-')}"
    p+=f"..{c.get('end_position.seq','-')}:{c.get('end_position.column','-')}"
    if 'source_corresp>decl_position.orig_seq' in c or 'source_corresp>decl_position.orig_column' in c:
        p+=f" orig={c.get('source_corresp>decl_position.orig_seq')}:{c.get('source_corresp>decl_position.orig_column')}..{c.get('end_position.orig_seq')}:{c.get('end_position.orig_column')}"
    out.append(p)
    e=ref(c.get('expr'))
    if e is not None:
        out.append('expr='+e.get('kind','?')+('/'+e['operation.kind'] if 'operation.kind' in e else ''))
    elif c.get('expr'): out.append('expr=?')
    else: out.append('NOEXPR')
    if c.get('orig_type'): out.append('orig_type')
    out+= [f for f in FL if c.get(f)=='TRUE']
    return ' '.join(x for x in out if x)
for a,r in recs.items():
    if r.get('_k')!='variable': continue
    nm=(r.get('source_corresp>name') or '').split('"')
    name=nm[1] if len(nm)>2 else '?'
    if pat and not pat.fullmatch(name): continue
    ik=r.get('init_kind')
    c=None
    if ik=='initk_static': c=ref(r.get('constant'))
    elif ik=='initk_dynamic':
        d=ref(r.get('dynamic'))
        if d is None: c=None
        elif d.get('kind')=='dik_constant': c=ref(d.get('constant'))
        else:
            e=ref(d.get('expr') or d.get('expression'))
            c=None
            print(f"{name}: dynamic {d.get('kind')} expr-kind={e.get('kind') if e else None}{'/'+e.get('operation.kind') if e and 'operation.kind' in e else ''}")
            if e and e.get('kind')=='enk_constant': c=ref(e.get('constant'))
            elif e: continue
    elif ik: print(f"{name}: init_kind {ik}"); continue
    else: continue
    print(f"{name}: {show(c)}")
