// expect: error permission @ L34
// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/call_two_given_results_literal.c
// Pins: record 0086 item 4 as amended by question 2234: a call's result lent for reading to a callee that keeps it, in a function that holds a `const` object: the two rows at the return, not Silicon's internal check
// Pre-registered from record 0086 items 3 and 4 as amended by question 2234 (S19 Part A), before the run of its binary
#include <cerastes.h>
#include <stddef.h>

void keepr(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

const int *same(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*r) && r == p)
{
  return p;
}

static const int K = 1;

int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const int *kp = &K;
  const int *q = same(p);
  if (p == kp) {
    keepr(q);
  }
  return 0;  // <- here
}
