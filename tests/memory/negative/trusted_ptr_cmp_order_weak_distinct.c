// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the weak ordering with two distinct objects: `!(a <= b)` holds, nothing follows, `r == 1` is not proved
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: postcondition at the return of `distinct` (probe ord/weak_twin.c on the baseline)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool le(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || !(a <= b));

int distinct(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return le(&x[1], &y[0]);  // <- here
}
