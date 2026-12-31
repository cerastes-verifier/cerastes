import sys
P=sys.argv[1]
exec(open(P+'/genz.py').read().split("\nprogs={}\n")[0].replace("P=sys.argv[1]",""))
progs={}
def F(pre,inv,body='',post='',ret='0',params=None,spec=''):
    head=f'void f({params}) {spec}' if params else 'int main(void)'
    tail='}\nint main(void) { return 0; }\n' if params else f'  return {ret};\n}}\n'
    return H+f'''{head}
{{
{pre}  int i = 0;
{L(*inv)}  while (i < 3) {{ {body} i++; }}
{post}{tail}'''
AB='  struct one a = {3, 4};\n  struct one b = {5, 6};\n'
progs['z14']=F(AB,[],body='poke(&a);',post='  CERASTES_CHECK(b.y == 6);\n')
progs['z15']=F(AB,[],body='poke(&a);',post='  CERASTES_CHECK(b.x == 5);\n')
IN='''
    int j = 1;
    CERASTES_INVARIANT(1 <= j && j <= 3)
%s    CERASTES_DECREASES(3 - j)
    while (j < 3) { %s j++; }
   '''
V='  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};\n'
progs['nn1']=F(V+AB+'  struct one *c = &a;\n',['cerastes_owns(*c)'],body=IN%('    CERASTES_INVARIANT(cerastes_owns(*c))\n','v[j].y = i; c->y = j;'),post='  CERASTES_CHECK(v[0].y == 2 && a.x == 3 && v[2].x == 5);\n')
progs['nn1w']=F(V+AB+'  struct one *c = &a;\n',['cerastes_owns(*c)'],body=IN%('    CERASTES_INVARIANT(cerastes_owns(*c))\n','v[j].y = i; c->y = j; c = &v[0];'),post='  CERASTES_CHECK(v[0].y == 2); // wrong\n')
progs['nn2w']=F(V+AB+'  struct one *c = &a;\n',['cerastes_owns(*c)'],body=IN%('    CERASTES_INVARIANT(cerastes_owns(*c))\n','v[j].y = i; eat(&c->y); /* wrong */'))
progs['nn3w']=F(V+AB+'  struct one *c = &a;\n',['i == 0 || cerastes_owns(*c)'],body='eat(&a.y); /* wrong: c is &a */ v[i].y = 1;')
progs['nn4w']=F(V,['cerastes_forall(ny0, v, 1) || i > 5'],body=IN%('','v[j].y = -1;')+' if (i == 1) { v[0].y = -1; } /* wrong */')
progs['nn4w']=progs['nn4w'].replace('int main(void)','CERASTES_PURE bool ny0(int i, const struct one *a, int n) { return !(0 <= i && i < n) || a[i].y >= 0; }\nint main(void)',1)
progs['nn4']=progs['nn4w'].replace(' if (i == 1) { v[0].y = -1; } /* wrong */','')
progs['nn5w']=F('  struct S s = {{1, 2, 3}, {4, 5, 6}};\n  int *x = s.a;\n  int *y = s.b;\n',['x < y || y < x /* wrong in an invariant: two members */'],body='s.a[i] = i;')
progs['nn6w']=F('  struct S s = {{1, 2, 3}, {4, 5, 6}};\n  int *x = s.a;\n  int *y = s.b;\n  int t = 0;\n',['t == 0'],body='if (y < x) { t = 1; } if (x < y) { t = 1; } /* wrong */')
progs['nn6']=progs['nn6w'].replace(' if (x < y) { t = 1; } /* wrong */','')
progs['nn7w']=F('  struct S s = {{1, 2, 3}, {4, 5, 6}};\n  int *x = s.a;\n  int *y = s.b;\n',['cerastes_reads(*x)' if False else '0 <= i'],body='x = x + 1; if (x < y) { s.b[0] = *x; } /* wrong: one past the end, undecided */')
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(progs))
