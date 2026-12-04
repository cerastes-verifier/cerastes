# audit C-b item 13: an occurrence-level scan of the session's marker output (read only): every `offset_of(X)` of an X that carries the marker somewhere in its file
# (as `offset_of(X) + 7777`, or at a call as `offset_of(X) + t` with `t := 7777`), where the occurrence itself is not followed by the marker
import re,sys,collections,os,glob
M='/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/il/m/out/'
tmpl=collections.Counter(); ex={}
nfiles=0; nmark=0; ncall=0
for f in sorted(glob.glob(M+'*.vpr')):
    txt=open(f).read()
    if '7777' not in txt: continue
    nfiles+=1
    temps=set(re.findall(r'(t__\d+) := 7777\b',txt))
    xs=set(re.findall(r'offset_of\((\w+)\) \+ 7777',txt))
    cs={}
    for t in temps:
        for y in re.findall(r'offset_of\((\w+)\) \+ '+re.escape(t)+r'\b',txt):
            cs.setdefault(y,set()).add(t)
    if xs: nmark+=1
    if cs: ncall+=1
    name=os.path.basename(f)
    for ln in txt.split('\n'):
        s=ln.strip()
        if s.startswith('//'): continue
        for m in re.finditer(r'offset_of\((\w+)\)',ln):
            x=m.group(1)
            if x not in xs and x not in cs: continue
            rest=ln[m.end():m.end()+12]
            if rest.startswith(' + 7777'): continue
            if x in cs and any(rest.startswith(' + '+t) and not rest[len(' + '+t):len(' + '+t)+1].isdigit() for t in cs[x]): continue
            ctx=ln[max(0,m.start()-70):m.end()+45]
            t=re.sub(r'\b'+re.escape(x)+r'\b','F',ctx)
            t=re.sub(r'\b\w+__\d+\b','v',t); t=re.sub(r'\d+','N',t)
            kind=s.split(' ',1)[0]
            key=kind+' | '+t
            tmpl[key]+=1; ex.setdefault(key,name)
print('files with the marker',nfiles,'with a marked formal',nmark,'with a call-bound marker',ncall,'templates',len(tmpl))
for t,c in tmpl.most_common():
    print(c,ex[t],'|',t)
