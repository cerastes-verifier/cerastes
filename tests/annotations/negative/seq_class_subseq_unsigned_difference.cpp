// expect: error overflow @ L15
// expect: error out-of-bounds @ L15
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq.cpp
// Pins: 0074 items 6 and 12 (Part X mutation lane, session 6, record 0067 item 10): `subseq(i, j)` of two `size_t` with the length bounded and `i <= size()` and `j` unbounded: the rows for the length and `_drop(s, i)` hold, the unsigned difference `j - i` may be negative, two errors, one cause: the row `j - i` fits `unsigned long` (`overflow`) and the count row of `_take` (`out-of-bounds`), both at the return (no program fails the first alone)
// Pre-registered from the mutation lane's owed list (session 6), before any run: one error, category `overflow` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> unsigned_difference(cerastes::seq<int> s, size_t i, size_t j)
    CERASTES_REQUIRES(s.size() < 1000 && i <= s.size())
{
  return s.subseq(i, j);  // <- here
}
