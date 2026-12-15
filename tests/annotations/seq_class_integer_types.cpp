// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (b) and (c) (Audit X should-fix 3 (b)): an index (`operator[]`), a count (`first(n)`) and an element (the constructor) of the integer types `char`, `unsigned char`, `short`, `long long` and `unsigned long long`, each bounded as the row needs it
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: verifies (twins: negative/seq_class_integer_types_index_past_end.cpp, seq_class_integer_types_count_negative.cpp; the element conversions of `long long` and `signed char` have seq_class_element_long_long.cpp and seq_class_element_out_of_range.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int by_uchar(cerastes::seq<int> s, unsigned char c)
    CERASTES_REQUIRES(c < s.size())
{
  return s[c];
}

CERASTES_PURE int by_char(cerastes::seq<int> s, char c)
    CERASTES_REQUIRES(0 <= c && c < s.size())
{
  return s[c];
}

CERASTES_PURE int by_short(cerastes::seq<int> s, short c)
    CERASTES_REQUIRES(0 <= c && c < s.size())
{
  return s[c];
}

CERASTES_PURE int by_long_long(cerastes::seq<int> s, long long c)
    CERASTES_REQUIRES(0 <= c && c < s.size())
{
  return s[c];
}

CERASTES_PURE int by_unsigned_long_long(cerastes::seq<int> s, unsigned long long c)
    CERASTES_REQUIRES(c < s.size())
{
  return s[c];
}

CERASTES_PURE cerastes::seq<int> first_short(cerastes::seq<int> s, short n)
    CERASTES_REQUIRES(0 <= n && n <= s.size())
{
  return s.first(n);
}

CERASTES_PURE cerastes::seq<int> first_unsigned_char(cerastes::seq<int> s, unsigned char n)
    CERASTES_REQUIRES(n <= s.size())
{
  return s.first(n);
}

CERASTES_PURE cerastes::seq<int> first_unsigned_long_long(cerastes::seq<int> s, unsigned long long n)
    CERASTES_REQUIRES(n <= s.size())
{
  return s.first(n);
}

CERASTES_PURE cerastes::seq<int> elements(char a, unsigned char b, short c, long long d, unsigned long long e)
    CERASTES_REQUIRES(-100 <= d && d <= 100 && e <= 100)
{
  return cerastes::seq<int>(a, b, c, d, e);
}
