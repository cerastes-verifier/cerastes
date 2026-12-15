// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (both spellings in one file): a `pure` function in each spelling applied to the other's values (the class converts from `cerastes_seq(T)` implicitly on a call, `c_seq()` converts it out); `==` and `!=` between the spellings in both operand orders; an element of one built from the other
// Pre-registered from record 0074 (Part X), before any run: verifies (twin: negative/seq_class_mixed_spelling_precondition.cpp). UNSURE: `c == s` and `c != s` (the reversed rewritten `operator==` with the C value converted in a temporary, item 12 (e)); `s.c_seq() == c` (the C spelling's `==` of two C values)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int c_head(cerastes_seq(int) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
    CERASTES_ENSURES(r, r == cerastes_seq_at(s, 0))
{
  return cerastes_seq_at(s, 0);
}

CERASTES_PURE int cpp_head(cerastes::seq<int> s)
    CERASTES_REQUIRES(0 < s.size())
    CERASTES_ENSURES(r, r == s[0])
{
  return s[0];
}

CERASTES_PURE int c_to_cpp(cerastes_seq(int) c)
    CERASTES_REQUIRES(0 < cerastes_seq_len(c))
{
  return cpp_head(c);
}

CERASTES_PURE int cpp_to_c(cerastes::seq<int> s)
    CERASTES_REQUIRES(0 < s.size())
{
  return c_head(s.c_seq());
}

CERASTES_PURE bool same_values(cerastes::seq<int> s, cerastes_seq(int) c)
    CERASTES_REQUIRES(s == c)
    CERASTES_ENSURES(r, r)
{
  return c == s && !(c != s) && s == c && !(s != c) && s.c_seq() == c;
}

void mixed_concrete(void)
{
  CERASTES_CHECK(cpp_head(cerastes_seq_of(int, 3, 4)) == 3);
  CERASTES_CHECK(c_head(cerastes::seq<int>(3, 4).c_seq()) == 3);
  CERASTES_CHECK(c_to_cpp(cerastes_seq_of(int, 8)) == cpp_to_c(cerastes::seq<int>(8)));
  CERASTES_CHECK(cerastes::seq<int>(5, 6) == cerastes_seq_of(int, 5, 6));
  CERASTES_CHECK(cerastes_seq_of(int, 5, 6) != cerastes::seq<int>(6, 5));
}
