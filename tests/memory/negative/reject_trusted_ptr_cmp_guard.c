// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the orchestrator's addition (2), the guard form: an atom's guard is the premise of an implication, so `a == b || owns(*c)` is `a != b ==> owns(*c)` and `a == b` stands at positive polarity (STRONG, two inputs): refused at the comparison. With `&x[1]` and `&y[0]` the model hands the cell `*c` back to the caller (it says the pointers differ), which `g` need not do in C when they are the same address; on the baseline the caller's write `z = 6` verified
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>

void g(char *a, char *b, int *c)
    CERASTES_REQUIRES(cerastes_owns(*c))
    CERASTES_ENSURES(a == b || cerastes_owns(*c));  // <- here

int f(void)
{
  char x[1] = {0};
  char y[1] = {0};
  int z = 5;
  g(&x[1], &y[0], &z);
  z = 6;
  return z;
}
