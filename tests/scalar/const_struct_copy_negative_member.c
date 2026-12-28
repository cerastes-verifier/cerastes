// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C1 (e) as built: a structure copied from an automatic `const` object with a negative member, `struct S t = u;`, where `u`'s constant is a
// folded list: the list is judged, so the copy stays accepted: in a function, in a branch and in a loop's block. The twins claim a wrong value.
#include <cerastes.h>

struct S { int x; int y; };

int of_a_function(void)
    CERASTES_ENSURES(r, r == -1)
{
  const struct S u = {-1, 2};
  struct S t = u;
  return t.x;
}

int of_a_branch(int c)
    CERASTES_ENSURES(r, r == -3)
{
  if (c != 0)
  {
    const struct S u = {-3, 4};
    struct S t = u;
    return t.x;
  }
  const struct S v = {-3, -5};
  struct S w = v;
  return w.x;
}

int of_a_loop(void)
    CERASTES_ENSURES(r, r == -14)
{
  int total = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && total == -7 * i)
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    const struct S u = {-7, 1};
    struct S t = u;
    total += t.x;
    ++i;
  }
  return total;
}
