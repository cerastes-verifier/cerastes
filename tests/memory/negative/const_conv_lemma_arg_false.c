// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/const_conv_lemma_arg.c
// Pins: the lemma's claim about the value through the dropping cast is checked in its own body
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe d07), before this file was first run
// Expect corrected after the first run: was L17, the `ensures` clause; a failed postcondition is reported at the exit, the clause is its note
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

CERASTES_LEMMA(void same(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p) && get((int *)p) == 0)
{
})  // <- here

int f(void)
{
  const int k = 3;
  const int *q = &k;
  CERASTES_GHOST(same(q));
  CERASTES_CHECK(k == 3);
  return *q;
}
