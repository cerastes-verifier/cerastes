// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/trusted_ptr_cmp_stated_reads.c
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the orchestrator's item (4): STATED needs the atom in the function's `requires`; an `ensures`-only atom does not state it. Here `reads(*a) && reads(*b)` stand in the `ensures` only beside `r == (a == b)`. An earlier rule of the checker already refuses the atom (an `ensures` `reads` with no `reads` of the same parameter in the `requires`, `unsupported_annotation`, the contract manifest, decision 0052 item 2a), so the new rule is never reached: this pins the combined outcome, which must not change (`unsupported_annotation` at the atom's line, not a verdict)
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663; design: internal/pending/m4.6/s8/662/design-P.md section 6), before any run: rejected cerastes-unsupported_annotation at the marked line (the existing outcome: read off frozen/base, which the new rule must not change), both modes, and nothing else printed
#include <cerastes.h>
#include <stdbool.h>

bool same(char *a, char *b)
    CERASTES_ENSURES(r, cerastes_reads(*a) && cerastes_reads(*b) && r == (a == b));  // <- here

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
