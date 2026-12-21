// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_string.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the claim made wrong: `r == 1` for two different literals
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: postcondition at the return of `distinct`
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == (a == b));

int distinct(void)
    CERASTES_ENSURES(r, r == 1)
{
  bool s = same("ab", "cd");
  return s ? 1 : 0;  // <- here
}
