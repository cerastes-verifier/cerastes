// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R12 R5: was `fnptr_cell_reject_subscript.c` (retired); the two steps gain an atom over the cell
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
  return pp[0] != NULL;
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
