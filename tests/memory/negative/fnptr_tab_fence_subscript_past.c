// expect: error out-of-bounds @ L20
// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_fence_subscript.c
// Pins: R12 R5: one past a single cell is read
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
  int k;
};

int subscript(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp))
{
  return pp[1] != NULL;  // <- here  // <- also
}

int of_structure(struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(r, cerastes_reads(*s))
{
  return s[0].cb != NULL;
}

int arithmetic(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp))
{
  int (**q)(int) = pp + 1;
  return q != NULL;
}

int increment(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_reads(*pp))
{
  pp++;
  return pp != NULL;
}
