import re,os,sys
E='/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s10/667/evidence'
W='/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6'
lst=[l.split() for l in open(E+'/list_raw.txt')]
AE={n for g,n in lst if g in 'ABCDE'}
roots=['/usr/include','/usr/lib/llvm-21/include/c++/v1','/usr/lib/llvm-21/lib/clang/21/include','/usr/local/include',W+'/include',W+'/third_party/vlibc/include']
ident=re.compile(r'[A-Za-z_]\w*')
defre=re.compile(r'^\s*#\s*define\s+(\w+)(\([^)]*\))?(.*)$')
out=open(E+'/rawgrep.txt','w')
cnt=0
for r in roots:
    for dp,dn,fn in os.walk(r):
        for f in fn:
            p=os.path.join(dp,f)
            try: lines=open(p,errors='replace').read().split('\n')
            except Exception: continue
            i=0
            while i<len(lines):
                l=lines[i]; ln=i+1
                if re.match(r'^\s*#\s*define\b',l):
                    full=l
                    while full.endswith('\\') and i+1<len(lines):
                        i+=1; full=full[:-1]+' '+lines[i]
                    full=re.sub(r'/\*.*?\*/','',full)
                    m=defre.match(full)
                    if m:
                        body=m.group(3)
                        hits=sorted(set(x for x in ident.findall(body) if x in AE))
                        if hits:
                            out.write(f"{p}:{ln}\t{m.group(1)}{m.group(2) or ''}\t{','.join(hits)}\t{body.strip()[:160]}\n"); cnt+=1
                i+=1
print(cnt)
