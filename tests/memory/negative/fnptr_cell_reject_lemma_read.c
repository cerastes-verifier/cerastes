// expect: rejected cerastes-unsupported_type @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 Not built (C6): a lemma that reads a function pointer through `K **` (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void look(int (**pp)(int)) CERASTES_REQUIRES(cerastes_reads(*pp)) CERASTES_ENSURES(cerastes_reads(*pp)) { CERASTES_CHECK(*pp != NULL || *pp == NULL); })  // <- here

int use(int x)
{
  return x;
}
