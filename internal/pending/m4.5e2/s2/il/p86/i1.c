/* P86 (i): owning(n) on each target */
#include <cerastes.h>
#include <stdlib.h>
struct Q { int n; CERASTES_OWNING_N(n) int *a; };    /* member whose count names a sibling */
struct R { CERASTES_OWNING_N(4) int *a; };           /* member with a constant */
CERASTES_OWNING_N(4) int *gp;                        /* global with a constant */
CERASTES_OWNING_N(8) int *gp2 = 0;
CERASTES_OWNING_N(3) static int *sgp;
[[cerastes::owning(4)]] int *mk4(void);              /* function, leading */
int *mk_n(int n) [[cerastes::owning(n)]];            /* function, trailing, count names a parameter */
[[cerastes::owning(n)]] int *mk_n2(int n);           /* function, leading */
void use(int n, int *src)
{
  [[cerastes::owning(n)]] int *loc = 0;              /* local, count names a parameter */
  [[cerastes::owning(4)]] int *loc2 = 0;             /* local with a constant */
  [[cerastes::owning(n + 1)]] int *loc3 = 0;         /* expression */
  [[cerastes::owning(4)]] static int *sl = 0;        /* static local */
  (void)loc; (void)loc2; (void)loc3; (void)sl; (void)src;
}
void param_ref(CERASTES_OWNING_N(n) int *p, int n) {}  /* a parameter, P52's shape (count names a later parameter) */
void param_ref2(int n, CERASTES_OWNING_N(n) int *p) {} /* a parameter, count names an earlier parameter */
int main(void) { return 0; }
