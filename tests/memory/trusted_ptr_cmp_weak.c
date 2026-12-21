// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a WEAK occurrence is accepted (the contract only gets harder to satisfy where the model calls two pointers different that C calls equal): `r == 1 || a != b` and `!(a == b) || r == 0`; the caller passes the same pointer twice and derives `r == 1` (resp. `r == 0`), which C agrees with (the same pointer is C-equal)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes: the same pointer is model-identical, so the weak disjunct fails and the other holds (probe e5_weak.c verified on the baseline)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int w(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || a != b);

int neg(char *a, char *b)
    CERASTES_ENSURES(r, !(a == b) || r == 0);

int same_object(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  return w(&x[0], &x[0]);
}

int same_object_neg(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  return neg(&x[0], &x[0]);
}
