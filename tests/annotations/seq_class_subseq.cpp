// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`subseq(i, j)` is `_take(_drop(s, i), j - i)`): the three rows `0 <= i`, `i <= j`, `j <= size()` hold under `i <= j && j <= size()` for `size_t` bounds (no upper bound on the length is needed: `size()` is a comparison operand there), the first element of a window, the whole sequence and the empty window
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_subseq_negative_from.cpp, negative/seq_class_subseq_from_after_to.cpp, negative/seq_class_subseq_to_past_len.cpp, negative/seq_class_subseq_size_unbounded.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> window(cerastes::seq<int> s, size_t i, size_t j)
    CERASTES_REQUIRES(i <= j && j <= s.size())
    CERASTES_ENSURES(r, r.size() <= s.size())
{
  return s.subseq(i, j);
}

CERASTES_PURE bool window_facts(cerastes::seq<int> s, size_t i, size_t j)
    CERASTES_REQUIRES(i < j && j <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.subseq(i, j)[0] == s[i];
}

void subseq_concrete(void)
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3, 4).subseq(1, 3) == cerastes::seq<int>(2, 3));
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3, 4).subseq(0, 4) == cerastes::seq<int>(1, 2, 3, 4));
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3, 4).subseq(2, 2) == cerastes::seq<int>());
}
