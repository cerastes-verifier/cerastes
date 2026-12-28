// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/range_least_scalars.c
// Pins: PIN, fail closed, home M8 (question 1917, record 0081 item 3): the program is CORRECT and needs the least share (two keeps leave slot 1 a quarter, and the first slot would lend a half), but its function holds two read ranges of one field, which may be one block, so the lend stays at the first slot's share and is refused. Why: with the least there, Silicon's time on WRONG programs of that shape is so long that their error comes late or not at all
// Pre-registered from record 0081 item 3 before its first run
#include <cerastes.h>
#include <stddef.h>

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
}

void borrowed(const int *p, int n, const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && cerastes_reads_range(q, n))
{
  (void)q;
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  peek(p, n);  // <- here
}
