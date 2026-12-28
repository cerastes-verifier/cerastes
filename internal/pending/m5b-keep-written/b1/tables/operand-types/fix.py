# fix.py: the front end's __builtin_types_compatible_p calls two enumerations with the same FIXED underlying type compatible, so the
# twin normalisation turns such an enumeration into its integer type in the front end's column.  Read the real type from the IL.
import sys,json,re,subprocess
lang=sys.argv[2]
exec(open(__file__.rsplit('/', 1)[0] + '/analyze.py').read())
FE="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1/frozen/c1/cerastes-fe"
U={'E_s':'short','E_u8':'unsigned char','E_ch':'char'}
cand=[(i,e) for i,s,e,d in rows if d[0].startswith('{') and re.search(r'\{(const |volatile )*(short|unsigned char|char)\}',d[0]) and any(re.search(r'enum E_(s|u8|ch)\b',x) for x in d[1:])]
head=preamble(lang,[],set())
path='%s/src/fix.c'%OUTDIR
open(path,'w').write(head+''.join('__typeof__(%s) x_%d;\n'%(e,i) for i,e in cand))
cmd=compile_cmd('fe',lang,path)
p=subprocess.run(cmd,capture_output=True,text=True,env=ENV,timeout=300)
assert p.returncode==0,p.stderr[-2000:]
real={}
for b in re.split(r'\n\n+',p.stdout):
    if b.startswith('file-scope variable@'):
        n=re.search(r'name:\s+file-scope id-name@[0-9a-f]+: "x_(\d+)"',b)
        t=re.search(r'\ndeclared_type:\s+file-scope type@[0-9a-f]+: (.*)',b)
        if n and t: real[int(n.group(1))]=t.group(1).strip()
json.dump(real,open('%s/realtype-%s.json'%(OUTDIR,lang),'w'))
import collections
print(len(cand), collections.Counter(real.values()).most_common(20))
