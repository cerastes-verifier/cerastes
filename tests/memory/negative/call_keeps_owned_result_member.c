// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/call_keeps_owned_result.c
// Pins: the callee keeps a member of the caller's own structure: `f` promises `owns(*p)`, of which it gave `owns(p->a)` away: `permission` at the closing brace
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

int *pick(int *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void f(struct S *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int *r = pick(&p->a);
  *r = 1;
} // <- here
