// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_weak.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): (the advisor's escape, probed on frozen/base, session 9: it is refused already, before the new rule; this pins the combined outcome, which the new rule must not change) a predicate instance whose body compares two pointers, in a bodiless contract: an instance of a predicate in the contract of a function with no body is refused (decision 0069 item 4, M8: M6's contract manifest), so a predicate cannot carry the comparison
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_annotation at the marked line (the existing outcome: read off frozen/base, which the new rule must not change), both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

CERASTES_PREDICATE bool eqp(char *a, char *b)
{
  return a == b;
}

bool same(char *a, char *b)
    CERASTES_ENSURES(r, eqp(a, b));  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  bool s = same(&x[1], &y[0]);
  if (s) {
    return 1;
  }
  return 0;
}
