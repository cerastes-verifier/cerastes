// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/call_keeps_owned_result.c
// Pins: PIN of question 394 (M8): the callee keeps `owns(*a)` of one argument and returns an owned result; the caller then fails to give back `owns(*p)`, which it never lent: a false `permission` at the closing brace
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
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
  int *r = pick(y);
  *r = 1;
} // <- here
