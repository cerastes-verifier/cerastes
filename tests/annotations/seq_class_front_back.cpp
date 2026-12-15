// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`front()` is `s[0]`, `back()` is `s[size() - 1]`): `front()` under `1 <= size()`; `back()` under `1 <= size()` and an upper bound on the length (the length is under a subtraction: its `conversion` row, and the unsigned subtraction's `overflow` row, which is the row `1 <= size()`: item 12 (d))
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_front_empty.cpp, negative/seq_class_back_empty.cpp, negative/seq_class_back_unbounded.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int head(cerastes::seq<int> s)
    CERASTES_REQUIRES(1 <= s.size())
    CERASTES_ENSURES(r, r == s[0])
{
  return s.front();
}

CERASTES_PURE int tail_element(cerastes::seq<int> s)
    CERASTES_REQUIRES(1 <= s.size() && s.size() < 1000000)
    CERASTES_ENSURES(r, r == s[s.size() - 1])
{
  return s.back();
}

void front_back_concrete(void)
{
  CERASTES_CHECK(cerastes::seq<int>(5, 6, 7).front() == 5);
  CERASTES_CHECK(cerastes::seq<int>(5, 6, 7).back() == 7);
  CERASTES_CHECK(cerastes::seq<int>(9).front() == cerastes::seq<int>(9).back());
}
