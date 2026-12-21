// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_req_strong.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the orchestrator's addition (2), the guard form in the mirror: `a != b || owns(*c)` is a WEAK occurrence (`!=` at positive polarity) in a `requires`: the caller proves it from the model's `a != b` for `&x[1]` and `&y[0]`, while the real function, with the addresses equal, relies on `owns(*c)` that the caller never gave (here `c` is NULL): refused at the comparison
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed
#include <cerastes.h>
#include <stddef.h>

int differ(char *a, char *b, int *c)
    CERASTES_REQUIRES(a != b || cerastes_owns(*c))  // <- here
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  char y[1] = {0};
  return differ(&x[1], &y[0], NULL);
}
