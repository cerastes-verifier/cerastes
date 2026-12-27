# the cases of fuzz_i2.py <seed> <n>: verify with h1b and h1c, print where one accepts and the other does not
import sys,re,os,subprocess
sys.argv=['x',sys.argv[1],sys.argv[2]]
P='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1/'
src=open(P+'auditor-hr2/fuzz_i2.py').read(); src=src[:src.index('cs=[(i,case(i))')]
WR=[l for l in src.split('\n') if l.startswith("    open(f,'wb')")][0].strip()
exec(src)
def two(a):
    i,(e,b)=a; f=P_+'q%d_%d.%s'%(seed,i,e)
    exec(WR,dict(globals(),f=f,b=b))
    res=[]
    for v in('h1b','h1c'):
        o=subprocess.run([S+'/frozen/'+v+'/cerastes','verify',f,'--cerastes_verify_selftest=silicon_timeout'],stdin=subprocess.DEVNULL,capture_output=True); o=o.stdout+o.stderr
        m=re.search(rb'line \d+: error #[^:]*: [^\n]{0,44}',o); res.append('ACC' if b'Silicon did not finish' in o else (m.group(0).decode('latin1') if m else 'other'))
    d=(res[0]=='ACC')!=(res[1]=='ACC')
    if not d: os.unlink(f)
    return d,f,res
P_=P
with ThreadPoolExecutor(10) as ex:
    for d,f,res in ex.map(two,[(i,case(i)) for i in range(cnt)]):
        if d: print(os.path.basename(f),res)
