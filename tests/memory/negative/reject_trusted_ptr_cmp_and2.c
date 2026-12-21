// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): e1_and2.c: two designations of the result joined by `&&`: `r == a && r == b` states `a == b` through the result (the chain rule); an honest `return a;` satisfies it when the addresses coincide, and the caller `same_ptr(&x[1], &y[0])` then has `a` identical to `b`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stddef.h>

char *same_ptr(char *a, char *b)
    CERASTES_ENSURES(r, r == a && r == b);  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = same_ptr(&x[1], &y[0]);
  if (q != 0) {
    return 1;
  }
  return 0;
}
