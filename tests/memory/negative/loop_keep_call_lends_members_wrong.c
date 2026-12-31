// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/loop_keep_call_lends_members.c
// Pins: the written member is not kept from before the loop
// Pre-registered (M4.8) for the joined tree, before its first run there; program and line corrected once after that run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  int key;
  int count;
  int tag;
};

void look(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

int main(void)
{
  struct item v[2] = {{1, 5, 9}, {2, 6, 8}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (i == 0 ? v[1].count == 6 : v[1].count == i - 1))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    look(&v[0].key);
    look(&v[0].key);
    look(&v[0].count);
    look(&v[1].key);
    look(&v[0].key);
    v[1].count = i;
    i = i + 1;
  }
  CERASTES_CHECK(v[0].tag == 9 && v[1].tag == 8);
  CERASTES_CHECK(v[1].count == 6);  // <- here
  return v[0].key * 0;
}
