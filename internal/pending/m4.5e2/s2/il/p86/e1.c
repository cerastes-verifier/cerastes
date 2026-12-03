/* P86 (e): ordering comparisons */
#include <stddef.h>
int f(int *p, int *q, long n)
{
  int a[4] = {1,2,3,4};
  int c = 0;
  c += p < q;              /* e1 */
  c += p <= q;             /* e2 */
  c += p > q;              /* e3 */
  c += p >= q;             /* e4 */
  c += p == q;             /* baseline eq */
  c += a < p;              /* e5 decay on the left */
  c += p < a;              /* e6 decay on the right */
  c += &a[4] < p;          /* e7 one past */
  c += p < &a[n];          /* e8 */
  c += (char *)p < (char *)q;  /* e9 cast */
  c += p < NULL;           /* e10 null constant */
  c += NULL < p;           /* e11 */
  c += p < (int *)0;       /* e12 */
  c += p + 1 < q;          /* e13 padd operand */
  c += p < q ? 1 : 0;      /* e14 */
  if (p < q) { c++; }      /* e15 */
  while (p < q) { p++; }   /* e16 */
  c += !(p < q);           /* e17 */
  c += (p < q) && (q < p + n); /* e18 */
  return c;
}
int main(void) { return 0; }
