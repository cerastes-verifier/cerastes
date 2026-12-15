// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 6 and 12: `s.size()` in arithmetic, as a returned value and as an argument is not exact: each gets the `conversion` row "the length fits size_t", discharged by the stated bound `s.size() < 1000`
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_size_arith_unbounded.cpp, seq_class_size_return_unbounded.cpp, seq_class_size_argument_unbounded.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t half(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000)
{
  return s.size() / 2;
}

CERASTES_PURE size_t as_result(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000)
{
  return s.size();
}

CERASTES_PURE size_t identity(size_t n)
{
  return n;
}

CERASTES_PURE size_t as_argument(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000)
{
  return identity(s.size());
}

void use_half(void)
{
  CERASTES_CHECK(half(cerastes::seq<int>()) == 0);
  CERASTES_CHECK(as_result(cerastes::seq<int>(7)) == 1);
}
