// expect: error permission @ L38
// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_lend.c
// Pins: record 0078 item 11, "A lend through `gp`": after `gp = q` with `q` at K2, a lend through `gp` to a callee that holds K and K2 (a cell and a range): the share of every held block counts, not of `gp`'s own target only
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: permission at both calls, not Silicon's precondition failure
// Corrected after the first run of the built code: the sum in the callee's contract gave `overflow` (no value fact for an element there), so the two values stand apart
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int K2[3] = {7, 8, 9};
static const int *gp = K;

static int of_both(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == K[0] && K2[0] == 7)
{
  (void)p;
  return K[0];
}

static int of_both_range(const int *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == K[0] && K2[0] == 7)
{
  (void)p;
  (void)n;
  return K[0];
}

int cell(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(r, cerastes_owns(gp))
{
  const int *q = K2;
  gp = q;
  return of_both(gp);  // <- here
}

int range(void)
    CERASTES_REQUIRES(cerastes_owns(gp))
    CERASTES_ENSURES(r, cerastes_owns(gp))
{
  const int *q = K2;
  gp = q;
  return of_both_range(gp, 1);  // <- here
}
