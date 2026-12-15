// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`operator[]` is `_at`): the row `0 <= i && i < size()` holds under a stated bound, for an unsigned index and for a signed one; the first and the last element of a concrete sequence; an index of another integer type (`long long`)
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_index_past_end.cpp, negative/seq_class_index_negative.cpp; the empty sequence: negative/seq_at_empty_class.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_or(cerastes::seq<int> s, size_t i)
    CERASTES_REQUIRES(i < s.size())
    CERASTES_ENSURES(r, r == s[i])
{
  return s[i];
}

CERASTES_PURE int at_signed(cerastes::seq<int> s, int i)
    CERASTES_REQUIRES(0 <= i && i < 5 && 5 <= s.size())
{
  return s[i];
}

CERASTES_PURE int head(cerastes::seq<int> s)
    CERASTES_REQUIRES(0 < s.size())
{
  return s[0];
}

void at_boundaries(void)
{
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3)[0] == 1);
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3)[2] == 3);
  CERASTES_CHECK(cerastes::seq<int>(4, 5, 6)[1LL] == 5);
}
