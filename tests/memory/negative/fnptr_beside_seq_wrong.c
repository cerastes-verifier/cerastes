// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_beside_seq.c
// Pins: record 0076 item 1: the sequence's value is computed, so a wrong head fails the `check`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE int head(cerastes_seq(int) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
{
  return cerastes_seq_at(s, 0);
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  CERASTES_CHECK(head(cerastes_seq_of(int, 3, 4)) == 4);  // <- here
  return f(x);
}

int use(int x)
{
  return apply(inc, x);
}
