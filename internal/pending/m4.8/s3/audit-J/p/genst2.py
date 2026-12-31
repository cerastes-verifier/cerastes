import sys
P=sys.argv[1]
t=open(P+'/genst.py').read()
exec(t[:t.index('def Q(')].replace("P=sys.argv[1]",""))
progs={n:x for n,x in progs.items() if n.startswith('st')}
def Q(inv,where):
    a=f'  CERASTES_INVARIANT({inv})\n' if where=='i' else ''; b=f'  CERASTES_CHECK({inv});\n' if where=='c' else ''
    return H+f'''void h(const char *s, const int *w, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(w, 2) && c == 0 && w[0] >= 0 && w[1] >= 0)
    CERASTES_ENSURES(cerastes_string(s) && cerastes_reads_range(w, 2))
{{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
{a}  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
{b}}}
int main(void) {{ return 0; }}
'''
for k,e in enumerate(['cerastes_forall(nn, w, (int)cerastes_strlen(s))','cerastes_forall(nn, w, cerastes_strlen(s) == 0 ? 1 : 2)']):
    progs[f'sl{k}i']=Q('c > 0 || '+e,'i'); progs[f'sl{k}c']=Q('c > 0 || '+e,'c'); progs[f'sl{k}a']=Q('c > 0 ? c == 7 : '+e,'i')
for n,x in progs.items(): open(f'{P}/{n}.c','w').write(x)
print(' '.join(progs))
