// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the orchestrator's addition (1): `!(r != a || r != b)` is `r == a && r == b` (the `||` at negative polarity is an `&&`): two designations of the result whose nearest common position is an `||` at NEGATIVE polarity: refused by the chain rule, at the comparison (the first run says which of the two). On the baseline it verified the wrong claim `f() == 0` (`return 1` accepted)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stddef.h>

char *same_ptr(char *a, char *b)
    CERASTES_ENSURES(r, !(r != a || r != b));  // <- here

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
