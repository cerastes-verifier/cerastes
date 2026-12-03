/* P86 (a): updates of pointers on each target */
struct S { int *p; };
int *gp;
int g[4];
void f_local(int *p, int i)
{
  int a[4];
  int *q = a;
  q += i;        /* a1 local: add_assign */
  q -= i;        /* a2 */
  q++;           /* a3 */
  ++q;           /* a4 */
  q--;           /* a5 */
  --q;           /* a6 */
  p += i;        /* a7 parameter */
  p -= 1;        /* a8 */
  p++;           /* a9 */
  ++p;           /* a10 */
  p--;           /* a11 */
  --p;           /* a12 */
  int *r = q++;  /* a13 postfix value */
  int *t = ++q;  /* a14 prefix value */
  int *u = (q += 1); /* a15 value of += */
  (void)r; (void)t; (void)u; (void)p;
}
void f_pp(int **pp, struct S *s, int *arr[2], int i)
{
  *pp += i;      /* b1 */
  (*pp)++;       /* b2 */
  ++*pp;         /* b3 */
  s->p += i;     /* b4 */
  s->p++;        /* b5 */
  --s->p;        /* b6 */
  arr[1] += i;   /* b7 */
  arr[1]++;      /* b8 */
  gp += i;       /* b9 global */
  gp++;          /* b10 */
  --gp;          /* b11 */
}
void f_addr(int *p)
{
  int *q = p;
  int **qq = &q;
  (*qq)++;       /* c1 address-taken local through pointer */
  q++;           /* c2 address-taken local directly */
}
void f_oddities(int *p, long l, unsigned u, char c)
{
  p += l;        /* d1 long */
  p += u;        /* d2 unsigned */
  p += c;        /* d3 char */
  p -= u;        /* d4 */
  *p++ = 1;      /* d5 */
}
int main(void) { return 0; }
