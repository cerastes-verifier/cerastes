# show.py <std> <file...>: per marked function, what each binary said.  A verdict is given only for a FINISHED run (last line "exit 0" or "exit 1"); every other state is named.
import sys,re,os
A=os.path.dirname(os.path.abspath(__file__)); std=sys.argv[1]; C=int(os.environ.get('C','70'))
tot={'W ok':0,'W VERIFIES':0,'OK ok':0,'OK refused':0,'no verdict':0}
for f in sys.argv[2:]:
    n=os.path.basename(f); src=open(os.path.join(A,'p',n)).read().split('\n'); marks=[]
    for i,l in enumerate(src):
        m=re.match(r'// (W|OK\??)(?: (.*))?$',l)
        if m: marks.append((i+1,m.group(1),m.group(2) or '',re.search(r'(\w+)\(',src[i+1]).group(1)))
    res={}
    for b in ('v1','base','f1'):
        o=os.path.join(A,'out',f'{n}.{std}.{b}')
        if not os.path.exists(o): continue
        ls=open(o).read().strip().split('\n'); m=re.match(r'exit (\d+) ',ls[-1]); errs={}; other=[]
        state={None:'RUNNING','0':'done','1':'done','2':'REJECTED FILE','124':'TIMEOUT','137':'KILLED'}.get(m.group(1) if m else None,'EXIT '+(m.group(1) if m else '?'))
        for l in ls:
            e=re.match(r'"?.*?'+re.escape(n)+r'(?::|", line )(\d+)(?::\d+)?: (?:error|rejected)[: ]+(.*)',l)
            if e:
                ln=int(e.group(1)); cur=None
                for k in marks:
                    if k[0]<=ln: cur=k[3]
                errs.setdefault(cur,[]).append((ln,e.group(2)))
            elif re.search(r'internal|xception|unmapped|error:',l): other.append(l)
        if state=='done' and m.group(1)=='1' and not errs: state='EXIT 1 WITHOUT A PARSED ERROR'
        res[b]=(errs,other,state,ls[-1])
    print('=====',n,std,{b:(r[2],r[3]) for b,r in res.items()})
    for b,r in res.items():
        for l in r[1]: print('   !!',b,l[:300])
        if None in r[0]: print('   outside a marked function',b,r[0][None][:4])
    for ln,k,note,fn in marks:
        def say(b):
            e=res[b][0].get(fn,[])
            if e: return '; '.join(f'L{a} {m[:C]}' for a,m in e)
            return 'verified' if res[b][2]=='done' else 'no verdict ('+res[b][2]+')'
        bad=''
        if 'v1' in res:
            s=say('v1')
            if res['v1'][2]!='done': tot['no verdict']+=1
            elif k=='W': 
                tot['W VERIFIES' if s=='verified' else 'W ok']+=1; bad='  <<<<<< WRONG VERIFIES' if s=='verified' else ''
            else:
                tot['OK ok' if s=='verified' else 'OK refused']+=1
                if s!='verified': bad='  <-- refused'+(' REGRESSION' if 'base' in res and say('base')=='verified' else '')
        print(f'  {k:3} {fn} ({note}){bad}')
        for b in res: print('         '+b+': '+say(b))
print(tot)
