// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the mirror: a STRONG ordering in a trusted `requires` is accepted (`requires(a <= b)`): the caller proves the model's same-object ordering, which implies C's; the call passes two elements of one array
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: verifies in both modes (probe ord/req_le.c verified on the baseline)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int need(char *a, char *b)
    CERASTES_REQUIRES(a <= b)
    CERASTES_ENSURES(r, r == 1);

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char x[2] = {0, 0};
  return need(&x[0], &x[1]);
}
