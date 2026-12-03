/* P86 (f): pointer difference */
#include <stddef.h>
struct P { int x; int y; };
int g(int *p, int *q, struct P *ps, struct P *qs, char *cp, char *cq)
{
  int a[4] = {1,2,3,4};
  long l = p - q;            /* f1 */
  int i = (int)(p - q);      /* f2 explicit cast to int */
  int j = p - q;             /* f3 implicit narrowing */
  ptrdiff_t d = q - p;       /* f4 */
  long m = &a[3] - a;        /* f5 */
  long n = a - p;            /* f6 */
  long s = qs - ps;          /* f7 structure pointers */
  long t = cq - cp;          /* f8 char */
  long u = (p + 1) - p;      /* f9 */
  unsigned long v = (unsigned long)(p - q); /* f10 */
  long w = (p - q) + 1;      /* f11 */
  return i + j + (int)(l + d + m + n + s + t + u + w + (long)v);
}
int main(void) { return 0; }
