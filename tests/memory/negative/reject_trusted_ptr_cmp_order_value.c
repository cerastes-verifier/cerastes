// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): an ordering as a VALUE: `r == (a < b)` reads the model's same-object ordering as a value; refused (verified the wrong claim on frozen/base)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool lt(char *a, char *b)
    CERASTES_ENSURES(r, r == (a < b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = lt(&x[1], &y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
