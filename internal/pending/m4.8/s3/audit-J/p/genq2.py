import sys
P=sys.argv[1]
exec(open(P+'/genq.py').read().split("progs={}")[0].replace("P=sys.argv[1]",""))
progs={}
A='''void f(struct one *q, const int *w) CERASTES_REQUIRES(%s(*q) && cerastes_reads_range(w, 4)) CERASTES_ENSURES(%s(*q) && cerastes_reads_range(w, 4))
{
  const int *x = w + 1;
  const int *y = w + 2;
  struct one *c = q;
  int i = 0;
'''+L('(%s || cerastes_owns(*c))')+'''  while (i < 3) { i++; }
}
int main(void) { return 0; }
'''
progs['q8']=H+A%('cerastes_owns','cerastes_owns','y < x')
progs['q9w']=H+A%('cerastes_reads','cerastes_reads','y < x')
progs['q10w']=H+A%('cerastes_reads','cerastes_reads','!(x < y)')
progs['q11']=H+A%('cerastes_reads','cerastes_reads','x < y')
# guard reads a pointer cell of the frame (ordering of loaded pointers): the loop's own places
B='''struct pp { const int *lo; const int *hi; };
void f(struct pp *s, struct one *q, const int *w) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*q) && cerastes_reads_range(w, 4) && s->lo == w + 1 && s->hi == w + 2) CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*q) && cerastes_reads_range(w, 4))
{
  struct one *c = q;
  int i = 0;
'''+L('%s || cerastes_owns(*c)')+'''  while (i < 3) { i++; }
}
int main(void) { return 0; }
'''
progs['q15w']=H+B%'s->hi < s->lo'
progs['q16']=H+B%'s->lo < s->hi'
progs['q17w']=H+B%'!(s->lo < s->hi)'
# guard through an array of pointers held as a range
C='''void f(const int **ps, struct one *q, const int *w) CERASTES_REQUIRES(cerastes_owns_range(ps, 2) && cerastes_reads(*q) && cerastes_reads_range(w, 4) && ps[0] == w + 1 && ps[1] == w + 2) CERASTES_ENSURES(cerastes_owns_range(ps, 2) && cerastes_reads(*q) && cerastes_reads_range(w, 4))
{
  struct one *c = q;
  int i = 0;
'''+L('%s || cerastes_owns(*c)')+'''  while (i < 3) { i++; }
}
int main(void) { return 0; }
'''
progs['q18w']=H+C%'ps[1] < ps[0]'
progs['q19w']=H+C%'!(ps[0] < ps[1])'
progs['q20']=H+C%'ps[0] < ps[1]'
# guard behind a quantifier and pure application
D='''void f(struct one *q, const int *w) CERASTES_REQUIRES(cerastes_reads(*q) && cerastes_reads_range(w, 2) && w[0] == 1 && w[1] == 2) CERASTES_ENSURES(cerastes_reads(*q) && cerastes_reads_range(w, 2))
{
  struct one *c = q;
  int i = 0;
'''+L('%s')+'''  while (i < 3) { i++; }
}
int main(void) { return 0; }
'''
progs['q21w']=H+D%'cnt(w, 2) == 0 || cerastes_owns(*c)'
progs['q22w']=H+D%'w[0] == 0 || (cerastes_forall(nn, w, 2) && cerastes_owns(*c))'
progs['q23w']=H+D%'i < 0 ? cerastes_forall(nn, w, 2) : cerastes_owns(*c)'
progs['q24w']=H+D%'w[1] == 0 || (cerastes_owns(*c) && cerastes_forall(nn, w, 2))'
progs['q25w']=H+D%'cerastes_forall(nn, w, 2) && (w[0] == 0 || cerastes_owns(*c))'
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
