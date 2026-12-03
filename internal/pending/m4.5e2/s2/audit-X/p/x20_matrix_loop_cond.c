#include <cerastes.h>
#include <stddef.h>
struct W {
  int n;
  int m[2][2];
};
void gw(struct W *)
{
  (void)0;
}
void f(void)
{
  struct W v[2];
  struct W *q = &v[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    gw(i == 1 ? q : &v[0]);
    q = &v[i];
    i = i + 1;
  }
}
