// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_guard.c
// Pins: the same for a `const` array member: the back edge's own row asks the const share of the amount taken at the entry
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7)
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
};

void of_array(struct rec *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_reads(*q))
{
  struct rec *c = q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == q && (i == 0 || cerastes_owns(*c)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (c != NULL) {
      i++;
    }
  }  // <- here
}
