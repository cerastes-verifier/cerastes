// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`first(n)` is `_take`, `last(n)` is `_drop(s, size() - n)`): the row `n <= size()` of `first` at both boundaries; `last(n)` under `n <= size()` and an upper bound on the length (item 12 (d): the length under a subtraction, then the unsigned subtraction's `overflow` row); a sequence is its first part and its last part
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_first_past_len.cpp, negative/seq_class_first_negative.cpp, negative/seq_class_last_past_len.cpp, negative/seq_class_last_unbounded.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool first_facts(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(0 < n && n <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.first(n).size() <= s.size() && s.first(n)[0] == s[0];
}

CERASTES_PURE bool split_at(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size() && s.size() < 1000000)
    CERASTES_ENSURES(r, r)
{
  return s.first(s.size() - n) + s.last(n) == s;
}

CERASTES_PURE cerastes::seq<int> last_n(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size() && s.size() < 1000000)
{
  return s.last(n);
}

void first_last_concrete(void)
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).first(0) == cerastes::seq<int>());
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).first(2) == cerastes::seq<int>(1, 2));
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).first(3) == cerastes::seq<int>(1, 2, 3));
  CERASTES_CHECK(cerastes::seq<int>(5, 6, 7).last(0) == cerastes::seq<int>());
  CERASTES_CHECK(cerastes::seq<int>(5, 6, 7).last(2) == cerastes::seq<int>(6, 7));
  CERASTES_CHECK(cerastes::seq<int>(5, 6, 7).last(3) == cerastes::seq<int>(5, 6, 7));
}
