// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_range_guard_loaded.c
// Pins: question 2314 with S15's form (a pointer read from memory, `**pp`): the guard `a[0] == 0 ||` is false, so the loop claims to own an object the function does not hold; the atom's error is `permission` at the clause
// Pre-registered (M4.8, test-mutator-1) from question 2314 and internal/notes/s21.md "For the join", before this file's first run
#include <cerastes.h>
#include <stddef.h>

struct one {
  const int x;
};

void of_loaded(struct one **pp, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(cerastes_reads(*pp) && cerastes_reads_range(a, 2))
{
  (void)a;
  (void)pp;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_reads(*pp))
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns(**pp))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
}
