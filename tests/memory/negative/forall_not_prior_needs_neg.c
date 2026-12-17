// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/forall_not_prior_guarded.c
// Pins: 0075 item 14 (audit Q S4, the record's rule: `__wf`'s `prior` does not take a clause that holds a negated quantifier): the second `ensures` reads `a[0]` with no guard of its own, and the negated first clause is no hypothesis for it (a listed limit, fail closed): permission at the second `ensures`
// Pre-registered from the audit Q report (S4) and record 0075 item 14 (the 597 lift), before the first run; question 160 applies to the expect line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool zero_at(size_t k, const char *a, size_t n)
{
  return !(k < n) || a[k] == 0;
}

CERASTES_PURE bool g(const char *a, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(zero_at, a, n))
    CERASTES_ENSURES(r, r || a[0] != 0)  // <- here
{
  return n == 0 || a[0] == 0;
}
