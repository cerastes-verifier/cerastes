import sys
P=sys.argv[1]
exec(open(P+'/genw.py').read().split('for q in (')[0].replace("P=sys.argv[1]",""))
for q in ('','const '):
  k='c' if q else 'n'
  # right twins
  progs['r5'+k]=H+EAT+f'''struct one {{ {q}int x; int y; }};
int main(void)
{{
  struct one a = {{1, 2}};
  struct one b = {{3, 4}};
  struct one *c = &a;
  int i = 0;
{L('cerastes_owns(*c)')}  while (i < 3) {{ c = &b; i++; }}
  return 0;
}}
'''
  progs['r2'+k]=H+EAT+f'''struct ga {{ {q}int a[2]; }};
int main(void)
{{
  struct ga s = {{{{1, 2}}}};
  struct ga t = {{{{3, 4}}}};
  struct ga *c = &s;
  int i = 0;
{L('cerastes_owns(*c)')}  while (i < 3) {{ c = &t; i++; }}
  return 0;
}}
'''
  progs['r1'+k]=H+EAT+f'''struct ga {{ {q}int a[2]; }};
struct ga gs = {{{{1, 2}}}};
void f(void) CERASTES_REQUIRES(cerastes_owns(gs)) CERASTES_ENSURES(cerastes_owns(gs))
{{
  struct ga *c = &gs;
  int i = 0;
{L('cerastes_owns(*c)')}  while (i < 3) {{ i++; }}
}}
int main(void) {{ return 0; }}
'''
  # t's share eaten after the switch of c: claim false on the back edge only
  progs['x2'+k]=H+EAT+f'''struct ga {{ {q}int a[2]; }};
void f(struct ga *s, struct ga *t) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*t)) CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*t))
{{
  struct ga *c = s;
  int i = 0;
{L('cerastes_owns(*c) /* wrong at the end of the first iteration */')}  while (i < 3) {{ c = t; i++; }}
}}
int main(void) {{ return 0; }}
'''
  progs['x3'+k]=H+EAT+f'''struct one {{ {q}int x; }};
void f(struct one *s, struct one *t) CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*t)) CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*t))
{{
  struct one *c = s;
  int i = 0;
{L('cerastes_owns(*c) /* wrong at the end of the first iteration */')}  while (i < 3) {{ c = t; i++; }}
}}
int main(void) {{ return 0; }}
'''
  progs['x4'+k]=H+EAT+f'''struct one {{ {q}int x; }};
void f(struct one *s, struct one *t, int g) CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*t)) CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*t))
{{
  struct one *c = s;
  int i = 0;
  int on = 0;
{L('on == (i > 0)','on == 0 || cerastes_owns(*c) /* wrong from the second iteration */')}  while (i < 3) {{ c = t; on = 1; i++; }}
}}
int main(void) {{ return 0; }}
'''
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
