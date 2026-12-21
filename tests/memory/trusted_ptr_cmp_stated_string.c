// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a STATED occurrence by string atoms (record 0075 item 3): `string(a) && string(b)` in the `requires` show neither operand is one past the end; the caller passes two different literals and learns `r == 0`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes (UNSURE: the two literals' groups; the first run may correct an expect line by hand, question 160, with the reason in this header)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && r == (a == b));

int distinct(void)
    CERASTES_ENSURES(r, r == 0)
{
  bool s = same("ab", "cd");
  return s ? 1 : 0;
}
