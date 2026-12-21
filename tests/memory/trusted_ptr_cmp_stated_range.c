// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): a STATED occurrence by range atoms with literal counts (`reads_range(a, 2)`, count >= 1, no offset): neither operand is one past the end, `r == (a == b)` stands; the caller learns `same(x, y) == 0` for two distinct arrays
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

bool same(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && r == (a == b));

int distinct(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[2] = {0, 0};
  char y[2] = {0, 0};
  bool s = same(x, y);
  return s ? 1 : 0;
}
