// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: F18 (iii-b) and (iii-c) (question 2209): a pointer local that the loop reassigns, to one target or between two parameters, then read after the loop through the atoms of the parameters
// Pre-registered (M4.8 session 2) from the outcomes of the probes internal/pending/s20/f18/f18_iii_b.c and f18_iii_c.c on this session's build, both modes, before this file's first run: verifies
#include <cerastes.h>

int same_target(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p[1])
{
  const int *pk = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && pk == p)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    pk = p;
    i++;
  }
  CERASTES_CHECK(*pk == p[0]);
  return pk[1];
}

int two_targets(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && (r == *p || r == *q))
{
  const int *pk = p;
  int i = 0;
  int seen = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (pk == p || pk == q) && (i == 0 || seen == *p || seen == *q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    seen = *pk;
    pk = q;
    i++;
  }
  CERASTES_CHECK(seen == *p || seen == *q);
  int last = *pk;
  return seen == last ? seen : last;
}
