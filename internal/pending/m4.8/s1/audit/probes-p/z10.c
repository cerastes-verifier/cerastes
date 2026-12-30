#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct S { int x; int y; int a[3]; };
#define LIVE2 CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
CERASTES_PREDICATE _Bool nord(int *p, int *q) { return !(p <= q); }
void use(void) { struct S s; int *p = &s.y; int *q = &s.x;
  CERASTES_FOLD(nord(q, p));
  CERASTES_UNFOLD(nord(q, p)); }
int main(void) { return 0; }
