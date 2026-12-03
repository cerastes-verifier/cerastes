/* P86 (a)/(d)/(e) oddities: void *, function pointers, row pointers, bool and integer targets */
#include <stdbool.h>
typedef int (*fp_t)(int);
struct Inc;
int fn(int x) { return x; }
long odd(void *v, void *w, fp_t fp, fp_t fq, int (*r)[3], bool b, int *p, const int *cp, struct Inc *inc, int i)
{
  long n = 0;
  v++;               /* o1 void * post_incr */
  v += 1;            /* o2 */
  w = v + 1;         /* o3 */
  n += (char *)v - (char *)w;  /* o4 baseline cast */
  n += (long)(v - w);          /* o5 void * difference */
  fp++;              /* o6 */
  fp += 1;           /* o7 */
  fq = fp + 1;       /* o8 */
  n += fp - fq;      /* o9 */
  n += fp < fq;      /* o10 */
  n += v < w;        /* o11 */
  r++;               /* o12 row pointer */
  r += 1;            /* o13 */
  b += p != 0;       /* o14 bool target, integer operand */
  n += p < 5;        /* o15 pointer against nonzero integer */
  n += (long)p < (long)cp; /* o16 */
  cp++;              /* o17 const pointee */
  cp += i;           /* o18 */
  inc++;             /* o19 incomplete pointee */
  n += inc < inc;    /* o20 */
  p += 1.0 > 0 ? 1 : 0;      /* o21 integer conditional */
  return n + b;
}
int main(void) { return 0; }
