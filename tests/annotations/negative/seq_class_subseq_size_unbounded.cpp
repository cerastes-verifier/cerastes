// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq.cpp
// Pins: 0074 item 12 (d): `s.subseq(i, s.size())` is `_take(_drop(s, i), size() - i)`: the length is under the subtraction `j - i`, so it gets item 6's `conversion` row, not provable with no upper bound on the length stated (the other rows hold under `i <= size()`); the stated bound of seq_take_drop_cat_class.cpp discharges it
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> rest_from(cerastes::seq<int> s, size_t i)
    CERASTES_REQUIRES(i <= s.size())
{
  return s.subseq(i, s.size());  // <- here
}
