// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_chain.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the bridge: `a <= r && r <= b` places two inputs in one object through the result (an honest `return a;` satisfies it in C++ when the addresses coincide): two designations of the result joined by `&&` whose inputs are different parameters (not same-root): refused by the chain rule (verified the wrong claim on frozen/base)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed . CORRECTED after the first run on frozen/p4 (question 160): the narrowed rule (Audit P) refuses each of the two orderings `a <= r` and `r <= b` on its own (neither input has an atom in the `requires`), so the one comparison line prints two diagnostics, both at the marked line: two expect lines (the line also moved by one with the second expect line)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

char *mid(char *a, char *b)
    CERASTES_ENSURES(r, a <= r && r <= b);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = mid(&x[1], &y[0]);
  (void)q;
  return 1;
}
