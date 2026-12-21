// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a WEAK ordering in an `ensures` is accepted (`r == 1 || !(a <= b)`): the model's same-object ordering of one pointer with itself is true, and C agrees; the caller passes the same pointer twice and derives `r == 1`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: verifies in both modes (probe ord/weak.c verified on the baseline, both modes)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool le(char *a, char *b)
    CERASTES_ENSURES(r, r == 1 || !(a <= b));

int same_ptr(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[1] = {0};
  return le(&x[0], &x[0]);
}
