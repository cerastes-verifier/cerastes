// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_null.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: `r == 0` for NULL
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `null_is_null`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool is_null(int *p)
    CERASTES_ENSURES(r, r == (p == NULL));

int null_is_null(void)
    CERASTES_ENSURES(r, r == 0)
{
  bool s = is_null(NULL);
  return s ? 1 : 0;  // <- here
}
