import subprocess, collections
g=lambda *a: subprocess.run(['git',*a],capture_output=True,text=True,check=True).stdout
base=g('merge-base','HEAD','main').strip()
C=lambda t: collections.Counter(l for l in t.split('\n') if l.strip())
for f in ['internal/notes/m8.md','internal/questions.md','internal/status.md','plan.md','internal/notes/side-sessions.md']:
    b=C(g('show',f'{base}:{f}')); h=C(g('show',f'HEAD:{f}')); m=C(g('show',f'main:{f}')); r=C(open(f,encoding='utf-8').read())
    for n,s in (('HEAD',h),('main',m)):
        lost=[l for l in (s-b) if r[l]<1]
        back=[l for l in (b-s) if r[l]>=b[l] and s[l]<b[l]]
        print(f, n, 'added', sum((s-b).values()), 'lost', len(lost), 'removed-but-back', len(back))
        for l in lost+back: print('    ', l[:200])
