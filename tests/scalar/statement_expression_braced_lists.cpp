// expect: verified
// expect: native-ok
// Pins: record 0020, question 1611: a braced list after a `(` is no statement expression: as a function's argument and as an aggregate's member; neither is `({ int q = 3; q; })` in a comment, a string or a skipped group
#include <cerastes.h>

struct Pair { int first; int second; };
struct Outer { Pair pair; int last; };

static_assert(sizeof(int) == 4, "({ int q = 3; q; })");

#if 0
int skipped() { return ({ int q = 3; q; }); }
#endif

int sum(Pair p)
    CERASTES_REQUIRES(0 <= p.first && p.first < 100 && 0 <= p.second && p.second < 100)
    CERASTES_ENSURES(r, r == p.first + p.second)
{
  return p.first + p.second;
}

int total(Outer o)
    CERASTES_REQUIRES(0 <= o.pair.first && o.pair.first < 100 && 0 <= o.pair.second && o.pair.second < 100)
    CERASTES_REQUIRES(0 <= o.last && o.last < 100)
    CERASTES_ENSURES(r, r == o.pair.first + o.pair.second + o.last)
{
  return o.pair.first + o.pair.second + o.last;
}

int as_an_argument()
    CERASTES_ENSURES(r, r == 3)
{
  return sum({1, 2});
}

int as_a_member()
    CERASTES_ENSURES(r, r == 6)
{
  return total({{1, 2}, 3});
}
