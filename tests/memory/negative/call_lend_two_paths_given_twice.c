// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/call_lend_two_paths.c
// Pins: record 0086 item 4: one result given away twice: the cap of the output temporary is not a permission
// Pre-registered from record 0086 (S19 Part A), before its code
#include <cerastes.h>
#include <stddef.h>

int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void put(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(true);

void one_of_two_paths(int c, int *q)
    CERASTES_REQUIRES(cerastes_reads(*q))
{
  int *g = get();
  if (c) {
    g = get();
  }
  put(g);
  put(g);
  (void)q;
}

void copied(void)
{
  int *g = get();
  int *d = g;
  put(d);
}
