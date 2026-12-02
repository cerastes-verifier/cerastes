# Step B of Task 2: swap the session token in the literals the checked table names.
import re,subprocess,sys
base_text=subprocess.check_output(['git','show','8ae0d0f2:src/backend/encode.cpp']).decode()
lines=base_text.split('\n')
m8=[];e4=[]
for l in open('build/m4.5e1e2f/repoint-table.md'):
    if not l.startswith('| ') or l.startswith('| line'): continue
    c=[x.strip() for x in l.split('|')]
    n=int(c[1]); act=c[8]
    if act.startswith('swap to M8'): m8.append(n)
    elif act.startswith('swap to M4.5e4'): e4.append(n)
m8=[n for n in m8 if n not in (13792,13807,2303)]
assert len(m8)==48 and e4==[15690],(len(m8),e4)
for n in m8+e4:
    l=lines[n-1]
    assert l.count('M4.5e2')==1 and not l.strip().startswith('//'),(n,l)
    lines[n-1]=l.replace('M4.5e2','M8' if n in m8 else 'M4.5e4',1)
open('build/m4.5e1e2f/encode.edg01.cpp','w').write('\n'.join(lines))
print(len(m8),len(e4))
