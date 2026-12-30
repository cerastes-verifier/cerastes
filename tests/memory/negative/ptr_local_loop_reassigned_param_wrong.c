// expect: error out-of-bounds @ L22
// expect: error permission @ L22
// expect: error postcondition @ L42
// mode: c23, c++20
// twin: tests/memory/ptr_local_loop_reassigned_param.c
// Pins: F18 (iii-b) and (iii-c): a read through the reassigned pointer outside the parameter's range is reported, and so is the claim that the value read after the loop is that of the first target
// Pre-registered (M4.8 session 2), before this file's first run: out-of-bounds and permission at the read `pk[3]` (two rows of one read), then postcondition at the `return` (corrected after the first run: the pre-registered rows were permission alone and the `ensures` line)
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
  CERASTES_CHECK(pk[3] == p[0]);  // <- here
  return pk[1];
}

int two_targets(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == *p)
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
  return seen == last ? seen : last;  // <- here
}
