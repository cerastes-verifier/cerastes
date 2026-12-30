// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 394 (record 0086 item 3, mended in part): the callee keeps `owns(*y)` and returns an owned result; `f` lends only its own share of `y`'s block, never more, so it gives `owns(*p)` back whole
// Was the must-fail test call_keeps_owned_result_pin (a false `permission` before record 0086); a third keeping call is still refused (negative/call_keeps_owned_result_third.c)
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)p;
  int *r = pick(y);
  *r = 1;
}
