# drv.py <outdir> <lang>: which of the differing operands would `cerastes verify` refuse in its front end (the driver's --diag_error list)?
import sys,os,re,subprocess,json
lang=sys.argv[2]
exec(open(__file__.rsplit('/', 1)[0] + '/analyze.py').read())
FE="/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1/frozen/c1/cerastes-fe"
diff=[(i,e) for i,s,e,d in rows if not (d[0]==d[1]==d[2]) and not d[0].startswith(('REJECT','HANG'))]
head=preamble(lang,[],set())
flags=['--diag_error=161,1675,1665,1422,1654,26,3255,175']
flags+= ['--diag_error=42,144,167,513,1162,1828,138','--diag_error=1901'] if lang=='c' else ['--diag_error=144,167']
refused={}
ext='c' if lang=='c' else 'cpp'
for a in range(0,len(diff),500):
    live=diff[a:a+500]
    for rnd in range(60):
        path='%s/src/drv.%d.%s'%(OUTDIR,a,ext)
        open(path,'w').write(head+''.join('typedef __typeof__(%s) Z%d; unsigned long long z%d = sizeof(%s);\n'%(e,i,i,e) for i,e in live))
        first=head.count('\n')+1
        cmd=[c for c in compile_cmd('fe',lang,path) if c!='--il_display']
        cmd[-1:-1]=flags
        p=subprocess.run(cmd,capture_output=True,text=True,env=ENV,timeout=300)
        bad={}
        lines=(p.stdout+p.stderr).split('\n')
        for k,l in enumerate(lines):
            m=re.search(r'line (\d+)[^:\n]*: (?:catastrophic )?error:\s*(.*)',l)
            if m and int(m.group(1))>=first:
                txt=m.group(2) or (lines[k+1].strip() if k+1<len(lines) else '')
                bad.setdefault(int(m.group(1))-first,txt)
        if not bad: break
        for k,t in bad.items(): refused[live[k][0]]=t
        live=[x for k,x in enumerate(live) if k not in bad]
json.dump(refused,open('%s/driver-%s.json'%(OUTDIR,lang),'w'))
print(lang,len(diff),'differing operands that the front end accepts,',len(refused),'refused by the driver options')
