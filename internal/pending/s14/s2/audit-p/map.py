import re,sys
port=open(sys.argv[1]).read().split('\n'); org=open(sys.argv[2]).read().split('\n')
line=[l for l in port if l.startswith('// Line map')][0]
body,rest=line.split('(no counterpart',1)
pairs=[(int(a),int(b)) for a,b in re.findall(r'(\d+) : (\d+)',body)]
nc=set()
for a,b in re.findall(r'(\d+)(?: to (\d+))?',rest.split(': blank')[0]):
    nc|=set(range(int(a),int(b or a)+1))
m={a for a,b in pairs}
n=len(port)-1
print('unmapped, unlisted:',[i for i in range(9,n+1) if i not in m and i not in nc]); print('both:',sorted(m&nc))
for a,b in pairs: print(f'{a:4} {port[a-1].strip()[:75]:75} | {b:4} {org[b-1].strip()[:70]}')
used={b for a,b in pairs}
print('original lines without a counterpart:',[i for i in range(1,len(org)+1) if i not in used and org[i-1].strip()])
