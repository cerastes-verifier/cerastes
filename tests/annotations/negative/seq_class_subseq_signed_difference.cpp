// expect: error overflow @ L15
// expect: error out-of-bounds @ L15
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq.cpp
// Pins: 0074 items 6 and 12 (Part X mutation lane, session 6, record 0067 item 10): `subseq(i, j)` of two `int`s with `0 <= i <= size()` and `j` unbounded: the row of `_drop(s, i)` holds and the difference `j - i` may fall below `INT_MIN`, two errors, one cause: the row `j - i` fits `int` (`overflow`) and the count row of `_take(_drop(s, i), j - i)` (`out-of-bounds`), both at the return, since a difference below `INT_MIN` is also negative (no program fails the first alone)
// Pre-registered from the mutation lane's owed list (session 6), before any run: one error, category `overflow` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> signed_difference(cerastes::seq<int> s, int i, int j)
    CERASTES_REQUIRES(0 <= i && i <= s.size())
{
  return s.subseq(i, j);  // <- here
}
