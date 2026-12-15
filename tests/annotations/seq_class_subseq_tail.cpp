// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`subseq(i)`, the tail from `i`, read as `cerastes_seq_drop(s, i)`): its row `0 <= i <= size()` holds under `i <= size()` for an unsigned index and under `0 <= i` and an upper bound for a signed one, with no bound on the length (no subtraction is involved); `s.first(i) + s.subseq(i) == s`, the first element of a tail, the whole sequence (`subseq(0)`) and the empty tail (`subseq(size())`)
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_subseq_from_past_len.cpp, negative/seq_class_subseq_from_negative.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool split_at(cerastes::seq<int> s, size_t i)
    CERASTES_REQUIRES(i <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.first(i) + s.subseq(i) == s;
}

CERASTES_PURE cerastes::seq<int> tail_signed(cerastes::seq<int> s, int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && 3 <= s.size())
    CERASTES_ENSURES(r, r.size() <= s.size())
{
  return s.subseq(i);
}

CERASTES_PURE bool tail_facts(cerastes::seq<int> s)
    CERASTES_REQUIRES(2 <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.subseq(1)[0] == s[1] && s.subseq(0) == s && s.subseq(s.size()) == cerastes::seq<int>();
}

void subseq_tail_concrete(void)
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3, 4).subseq(1) == cerastes::seq<int>(2, 3, 4));
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3, 4).subseq(4) == cerastes::seq<int>());
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3, 4).subseq(0) == cerastes::seq<int>(1, 2, 3, 4));
}
