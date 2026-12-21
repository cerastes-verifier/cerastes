// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_req.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the mirror: `requires(!(a < b))` is a WEAK ordering in a trusted `requires`: the caller proves the model's `a < b` false for two blocks while the real function sees an order; refused (verified on frozen/base)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int need(char *a, char *b)
    CERASTES_REQUIRES(!(a < b))  // <- here
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return need(&x[1], &y[0]);
}
