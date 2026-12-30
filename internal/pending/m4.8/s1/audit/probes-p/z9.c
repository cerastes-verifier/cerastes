#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>
struct S { int x; int y; int a[3]; };
#define LIVE2 CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q)) CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
CERASTES_PREDICATE _Bool ord(int *p, int *q) { return p <= q; }
long use(int *p, int *q) LIVE2 CERASTES_REQUIRES(!!(p <= q)) {
  CERASTES_FOLD(ord(p, q));
  CERASTES_UNFOLD(ord(p, q));
  return q - p; }
long use2(int *p, int *q) LIVE2 CERASTES_REQUIRES(ord(p, q)) CERASTES_ENSURES(ord(p, q)) {
  CERASTES_UNFOLD(ord(p, q));
  long d = q - p;
  CERASTES_FOLD(ord(p, q));
  return d; }
long call2(void) { struct S s;
  CERASTES_FOLD(ord(&s.x, &s.y));
  long d = use2(&s.x, &s.y);
  CERASTES_UNFOLD(ord(&s.x, &s.y));
  return d; }
int main(void) { return 0; }
