// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/call_keeps_owned_result_lent.c
// Pins: PIN of what is left of question 394 (M8): the error is FALSE. The third keeping call lends half of the least of what is held and the caller's own share of `y`, not of what is left of that share, so it takes from `p`'s share: `f` is refused at its closing brace although it gives `owns(*p)` back whole
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
  int b;
};

void watchi(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

void f(struct S *p, int *y)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  (void)p;
  watchi(y);
  watchi(y);
  watchi(y);
} // <- here
