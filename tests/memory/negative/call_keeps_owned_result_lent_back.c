// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/call_keeps_owned_result_lent.c
// Pins: the twin: `f` promises `owns(*y)`, which it gave to the callee that keeps it: `permission` at the closing brace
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
    CERASTES_ENSURES(cerastes_owns(*y))
{
  (void)p;
  int *r = pick(y);
  *r = 1;
} // <- here
