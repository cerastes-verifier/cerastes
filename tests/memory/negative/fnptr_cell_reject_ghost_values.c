// expect: rejected cerastes-sequence @ L21
// expect: rejected cerastes-ghost @ L28
// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_loop.c
// Pins: record 0076 Not built (C6): a function-pointer cell as a sequence element, as a ghost local's value and in a `decreases`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

void element(struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  CERASTES_GHOST(cerastes_seq(int) v = cerastes_seq_of(int, s->cb));  // <- here
}

void local(struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  CERASTES_GHOST(int (*g)(int) = s->cb);  // <- here
}

void measure(struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  int n = 1;
  CERASTES_INVARIANT(cerastes_reads(*s))
  CERASTES_DECREASES(s->cb)  // <- here
  while (n > 0) {
    n -= 1;
  }
}
