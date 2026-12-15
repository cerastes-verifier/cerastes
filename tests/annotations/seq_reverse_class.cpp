// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the twin proof of seq_reverse.c, line for line): a recursive sequence-valued `pure` function over the class, measure `s.size()`; the tail is `s.subseq(1)`, the class's `cerastes_seq_drop(s, 1)` (its `out-of-bounds` row `0 <= 1 <= size()` holds on the branch where `size() != 0`), with no bound on the length
// Pre-registered from record 0074 (Part X), before any run: verifies, as the C original (twin: negative/seq_class_reverse_wrong.cpp). class-only (the mixed `c_seq()` route has its own test, seq_class_mixed_spelling.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> seq_reverse(cerastes::seq<int> s)
    CERASTES_ENSURES(r, r.size() == s.size())
    CERASTES_DECREASES(s.size())
{
  return s.size() == 0 ? cerastes::seq<int>() : seq_reverse(s.subseq(1)) + cerastes::seq<int>(s[0]);
}

CERASTES_PURE bool reverse_of_empty(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() == 0)
    CERASTES_ENSURES(r, r)
{
  return seq_reverse(s) == cerastes::seq<int>();
}
