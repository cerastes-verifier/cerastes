#include <cerastes.h>
#include <stddef.h>
struct W {
  int n;
  int m[2][2];
};
struct S2 {
  int a;
  struct W w;
};
void gw(struct W *)
{
  (void)0;
}
void ok(void)
{
  struct S2 s;
  gw(&s.w);
  struct S2 *q = &s;
  gw(&q->w);
}
void f(void)
{
  struct S2 s;
  struct S2 *q = &s;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    gw(&q->w);
    q = &s;
    i = i + 1;
  }
}
