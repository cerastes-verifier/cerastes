// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_order_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a lone ordering of two inputs in an `ensures`: `a <= b` states the same object and position (an ordering draws no row), so with `(&x[1], &y[0])` the model's ensures is false and the caller proves anything; in C++ an honest function satisfies it when the addresses coincide. A STRONG ordering between two inputs: refused at the comparison (verified the wrong claim on frozen/base)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void ord(char *a, char *b)
    CERASTES_ENSURES(a <= b);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  ord(&x[1], &y[0]);
  return 1;
}
