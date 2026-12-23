// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1: `cerastes_seq(int)` is still a sequence in a unit that has function pointers (`seq_shape` is tested first)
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
  CERASTES_CHECK(head(cerastes_seq_of(int, 3, 4)) == 3);
  return f(x);
}

int use(int x)
{
  return apply(inc, x);
}
