// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the orchestrator's item (3): a member of a parameter passed by value is an input of a designation: `r == s.q`; the caller reads `x` through the result of `member(s)` with `s.q == &x`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md sections 2 and 6), before any run: verifies in both modes
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

struct S {
  int *q;
};

int *member(struct S s)
    CERASTES_ENSURES(r, r == s.q);

int through_member(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 5;
  struct S s = {&x};
  int *q = member(s);
  return *q;
}
