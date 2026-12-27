// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 394's twin: the callee takes nothing and returns an owned structure; the caller keeps `owns(*p)` and returns it
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

int *pick0(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *r = pick0();
  *r = 1;
  (void)p;
  (void)y;
}
