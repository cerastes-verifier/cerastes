# ask.py <file> [--stdlib=..]: verdict per line of the functions aNN, s2 and base
import re,sys,subprocess
S='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'
f=sys.argv[1]; opts=sys.argv[2:]
src=open(f).read().split('\n'); g={}
for d in ('j3','base'):
    p=subprocess.run([S+'/frozen/'+d+'/cerastes','verify',*opts,'--cerastes_verify_selftest=silicon_timeout',f],capture_output=True,text=True); t=p.stdout+p.stderr
    g[d]={}; ok='Silicon did not finish' in t
    for m in re.finditer(r'"%s", line (\d+): ((?:catastrophic )?error[^\n]*)'%re.escape(f),t): g[d].setdefault(int(m.group(1)),m.group(2).replace('error #cerastes-','')[:170])
    if any('#' in x and re.match(r'(catastrophic )?error #\d',x) for x in g[d].values()): print(d,'*** FRONT-END ERRORS: verdicts invalid ***')
    if not ok and not g[d]: print(d,'NO VERDICT',t[-500:])
    print(d,'whole file','NOT REFUSED' if ok else 'refused', len(g[d]), t.strip().split('\n')[-1][:100])
for i,l in enumerate(src,1):
    if re.search(r'\ba\d+\(',l) or i in g['j3']:
        print(l[:92].ljust(92),'| j3:',g['j3'].get(i,'ACCEPTED')[:130],'| base:',g['base'].get(i,'ACCEPTED')[:32])
