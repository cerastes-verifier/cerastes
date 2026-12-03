/* P86 (c): folded forms and decays */
struct S { int n; int m[4]; };
int ga[5];
int *gpp;
struct S gs;
int f(int *p, int i, int j, int *q, struct S *s)
{
  int a[4] = {1, 2, 3, 4};
  struct S l = {0, {1, 2, 3, 4}};
  int m[2][3] = {{1,2,3},{4,5,6}};
  int x = 0;
  x += *(p + i);        /* c1 */
  x += *(i + p);        /* c2 */
  x += (p + i)[j];      /* c3 */
  q = &*(p + i);        /* c4 */
  q = &p[i] + j;        /* c5 */
  x += *(a + i);        /* c6 named local array */
  x += *(ga + i);       /* c7 global array */
  x += *(l.m + i);      /* c8 member array */
  x += *(s->m + i);     /* c9 member array through pointer */
  x += *(m[i] + j);     /* c10 row */
  x += *(m + 1)[0];     /* c11 row pointer plus */
  q = a + 1;            /* c12 */
  q = ga + 2;           /* c13 */
  q = l.m + 3;          /* c14 */
  q = m[1] + 1;         /* c15 */
  q = &a[1] + 1;        /* c16 */
  q = a + 1 + 1;        /* c17 */
  q = 1 + a;            /* c18 */
  q = a - 0;            /* c19 */
  q = &*a;              /* c20 */
  q = &*(a + 2);        /* c21 */
  q = &a[i];            /* c22 baseline: subscript */
  q = (a + 1);          /* c23 parens */
  q = p + 1 + 1;        /* c24 */
  return x;
}
int main(void) { return f(0,0,0,0,0); }
