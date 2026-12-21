// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): e2_valout.c: an output (an owned cell, `*out`) equal to an input and a VALUE use of a comparison with it: `r == (a == *out)`; an honest `*out = b; return a == *out;` satisfies it, and the caller derives `r` <=> `a` identical to `b`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b, char **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(r, cerastes_owns(*out) && *out == b && r == (a == *out));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *c = &x[0];
  bool s = same(&y[0], &x[1], &c);
  if (s) {
    return 1;
  }
  return 0;
}
