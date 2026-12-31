// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_guard.c
// Pins: the guard is false at the entry and the function holds `reads(*q)` only: the amount taken at the entry is smaller than the const share, and only the back edge's own row asks the share
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7)
#include <cerastes.h>
#include <stddef.h>

struct one {
  const int x;
};

void of_member(struct one *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_reads(*q))
{
  struct one *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == q && (i == 0 || cerastes_owns(*c)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c != NULL) {
      i++;
    }
  }  // <- here
}
