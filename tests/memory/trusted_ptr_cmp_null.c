// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a comparison with a null pointer is exempt (the lowering's own exemption: a pointer is null or not in the model and in C alike): `r == (p == NULL)` stands in a bodiless contract
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool is_null(int *p)
    CERASTES_ENSURES(r, r == (p == NULL));

int null_is_null(void)
    CERASTES_ENSURES(r, r == 1)
{
  bool s = is_null(NULL);
  return s ? 1 : 0;
}

int local_is_not_null(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = 0;
  bool s = is_null(&x);
  return s ? 1 : 0;
}
