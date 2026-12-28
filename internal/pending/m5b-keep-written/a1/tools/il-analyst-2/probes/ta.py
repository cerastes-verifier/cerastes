#!/usr/bin/env python3
# list nontype template argument constants of class instances whose name matches X\d
import re,sys
exec(open('cons.py').read().split('pat=')[0].replace('sys.argv[2]','None') if False else '')
H=re.compile(r'^(?:file|func)-scope ([a-z0-9\-]+)@([0-9a-f]+)$')
R=re.compile(r'(?:file|func)-scope [a-z0-9\-]+@([0-9a-f]+)')
txt=open(sys.argv[1],errors='replace').read().split('\n\n')
recs={}
for blk in txt:
    lines=blk.split('\n')
    m=H.match(lines[0]) if lines else None
    if not m: continue
    d={'_k':m.group(1),'_lines':lines}
    last=None
    for l in lines[1:]:
        mm=re.match(r'^( *)([A-Za-z_][\w. \-]*?):\s*(.*)$',l)
        if mm:
            k=mm.group(2)
            if mm.group(1) and last: k=last+'>'+k
            else: last=k
            d.setdefault(k,mm.group(3))
        else: last=l.strip().rstrip(':')
    recs[m.group(2)]=d
def ref(v):
    m=R.search(v or '');return recs.get(m.group(1)) if m else None
FL=['is_simple_zero','non_arithmetic','null_keyword','nullptr_keyword','implicit_cast','explicit_cast_applied']
def show(c):
    out=[c.get('kind','?'),'='+c.get('integer_value','')]
    out.append(f"pos={c.get('source_corresp>decl_position.seq','-')}:{c.get('source_corresp>decl_position.column','-')}..{c.get('end_position.seq','-')}:{c.get('end_position.column','-')}")
    out.append('expr' if c.get('expr') else 'NOEXPR')
    if c.get('orig_type'): out.append('orig_type')
    out+=[f for f in FL if c.get(f)=='TRUE']
    return ' '.join(out)
for a,r in recs.items():
    if r.get('_k')!='type' or not r.get('extra_info'): continue
    nm=(r.get('source_corresp>name') or '').split('"')
    name=nm[1] if len(nm)>2 else ''
    if not re.match(r'X\d+$',name): continue
    sup=ref(r['extra_info'])
    if not sup: continue
    ls=sup['_lines'];args=[];inlist=False
    for l in ls:
        if l.startswith('template_arg_list'): inlist=True;continue
        if inlist:
            if l and l[0]!=' ': inlist=False;continue
            mm=re.match(r'\s+constant:\s+(.*)$',l)
            if mm: c=ref(mm.group(1)); args.append(show(c) if c else mm.group(1))
    if args: print(name,' | '.join(args))
