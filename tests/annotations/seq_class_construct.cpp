// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the constructors): `seq()`, `seq{}` and `{}` (the empty sequence, as a result and as a by-value argument), the element constructor over `int`, `char`, `long long` and `unsigned` elements (and `bool`), each element converted to `T` with a `conversion` row that the stated bounds discharge, `r[i]` and `size()` of the results
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_element_out_of_range.cpp, negative/seq_class_element_unsigned_negative.cpp, negative/seq_class_element_long_long.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> none(void)
{
  return cerastes::seq<int>();
}

CERASTES_PURE cerastes::seq<int> none_braces(void)
{
  return {};
}

CERASTES_PURE size_t length_of(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000)
{
  return s.size();
}

CERASTES_PURE cerastes::seq<int> mixed(char c, long long big, unsigned u)
    CERASTES_REQUIRES(-100 <= big && big <= 100 && u <= 100)
    CERASTES_ENSURES(r, r.size() == 3 && r[0] == c && r[1] == (int)big && r[2] == (int)u)
{
  return cerastes::seq<int>(c, big, u);
}

CERASTES_PURE cerastes::seq<char> letter(void)
{
  return cerastes::seq<char>(65);
}

CERASTES_PURE cerastes::seq<long long> wide(int x)
    CERASTES_ENSURES(r, r.size() == 2 && r[0] == x && r[1] == 5000000000LL)
{
  return cerastes::seq<long long>(x, 5000000000LL);
}

CERASTES_PURE cerastes::seq<unsigned> limits(void)
    CERASTES_ENSURES(r, r.size() == 2 && r[0] == 0 && r[1] == 4294967295u)
{
  return cerastes::seq<unsigned>(0, 4294967295u);
}

CERASTES_PURE cerastes::seq<int> flags(void)
    CERASTES_ENSURES(r, r.size() == 2 && r[0] == 1 && r[1] == 0)
{
  return cerastes::seq<int>(true, false);
}

void construct_checks(void)
{
  CERASTES_CHECK(none().size() == 0 && none_braces().size() == 0);
  CERASTES_CHECK(none() == none_braces());
  CERASTES_CHECK(length_of({}) == 0);
  CERASTES_CHECK(cerastes::seq<int>{}.size() == 0);
  CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).size() == 3 && cerastes::seq<int>(1, 2, 3)[2] == 3);
  CERASTES_CHECK(letter()[0] == 65);
  CERASTES_CHECK(wide(7)[0] == 7);
  CERASTES_CHECK(limits()[1] == 4294967295u);
  CERASTES_CHECK(mixed('a', -5, 9)[2] == 9);
}
