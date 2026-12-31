// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_array.c
// Pins: the entry without the half of a `const` array member: the function holds `reads(*p)` only
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7)
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
};

void f(struct rec *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= 3)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
