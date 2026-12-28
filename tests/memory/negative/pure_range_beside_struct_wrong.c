// expect: error postcondition @ L23
// mode: c23, c++20
// twin: tests/memory/pure_range_beside_struct.c
// Pins: 0082 item 10 (F2) twin: the ensures claims that the application over the range is greater than 1, of which the requires says only that it is greater than 0, beside `cerastes_reads(*t)` of a structure in both clauses (the contract that ended in an internal error before Part F2's lowering)
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int x;
};

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

int held(const struct table *t, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_reads_range(a, 4) && first(a, 4) > 0)
    CERASTES_ENSURES(r, cerastes_reads(*t) && cerastes_reads_range(a, 4) && first(a, 4) > 1 && r == t->x)
{
  return t->x; // <- post
}
