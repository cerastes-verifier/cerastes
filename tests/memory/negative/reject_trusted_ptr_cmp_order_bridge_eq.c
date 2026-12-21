// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_chain.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the mixed bridge `r == a && b <= r`: a designation by `==` and one by an ordering of one output, joined by `&&`, with inputs of different parameters: refused by the chain rule
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

char *mid(char *a, char *b)
    CERASTES_ENSURES(r, r == a && b <= r);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = mid(&x[1], &y[0]);
  (void)q;
  return 1;
}
