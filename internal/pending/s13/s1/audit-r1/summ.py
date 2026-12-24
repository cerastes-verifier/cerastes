import json,collections,sys
T=collections.defaultdict(lambda:[0,0,0]); own=[]; reg=[]; bad=set(); L=[json.loads(l) for l in open(sys.argv[1])]
for f,c,d,n,b,nw,w in L:
    if c=='own':
        own.append(f); 
        if b or nw: bad.add((f,b,nw))
for f,c,d,n,b,nw,w in L:
    if c in('own','GENFAIL'): 
        if c=='GENFAIL': print(f,c,d)
        continue
    t=T[c]; t[0]+=1
    if nw==0: t[1]+=1
    if nw==0 and b>0:
        t[2]+=1; reg.append((f,c,d,n,b,w))
print(len(own),'files; own nonzero (base, f2):',sorted(bad)); print('class: mutants, f2 accepts, of these base refuses')
for c,t in sorted(T.items()): print(' ',c,t)
print('ACCEPTED BY f2, REFUSED BY BASE:',len(reg)); [print('  ',x) for x in reg[:int(sys.argv[2])]]
