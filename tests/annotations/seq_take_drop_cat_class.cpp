// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the twin proof of seq_take_drop_cat.c, line for line): `s.first(n) + s.subseq(n) == s` for `n <= size()`: `subseq(n)` is the class's `cerastes_seq_drop(s, n)`, its row `0 <= n <= size()` is the `requires`, no length bound needed
// Pre-registered from record 0074 (Part X), before any run: verifies, as the C original (twin: negative/seq_class_take_drop_wrong.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool split_joins(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.first(n) + s.subseq(n) == s;
}
