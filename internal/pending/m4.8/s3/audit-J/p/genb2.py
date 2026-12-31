import sys
P=sys.argv[1]
t=open(P+'/genb.py').read()
exec(t.split("progs['b6']")[0].replace("P=sys.argv[1]","").split("B='v->data")[0])
B='v->data == NULL || cerastes_owns_block(v->data)'
D='  v->data = (int *)malloc(sizeof(int));\n  if (v->data != NULL) { *v->data = 1; }\n'
for n in ('pf1w','pf2w'):
    pass
progs2={}
exec("progs={}\n"+t.split("progs={}\n")[1].split("# a break with")[0])
for n in ('pf1w','pf2w'):
    progs2[n]=progs[n].replace('int t = three(w, 2); CERASTES_CHECK(t == ','CERASTES_CHECK(three(w, 2) == ')
progs2['b3x']=M(D,L(B),'    if (i == 1) { free(v->data); goto out; }\n','out:\n')
progs2['b3y']=M(D,L(B),'    if (i == 1) { free(v->data); v->data = NULL; goto out; }\n','out:\n')
progs2['b2x']=M(D,L(B),'    if (i == 1) { free((*pv)->data); break; }\n','')
progs2['b2y']=M(D,L(B),'    if (i == 1 && v->data != NULL) { t.n = *v->data; break; }\n','  if (v->data != NULL) { CERASTES_CHECK(*v->data == 1); }\n')
progs2['b2z']=M(D,L(B),'    if (v->data != NULL) { int *z = (*pv)->data; *z = 2; } \n','  if (v->data != NULL) { CERASTES_CHECK(*v->data == 1); } // wrong\n')
for n,x in progs2.items(): open(f'{P}/{n}.c','w').write(x)
print(' '.join(progs2))
