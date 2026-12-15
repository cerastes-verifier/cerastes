// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (b) and (d) (Audit X should-fix 3 (a)): the count of `last(n)` as an `int`, a `long long` and a `char`, and the two operands of `subseq(i, j)` of different types (`unsigned`, `int`), each bounded below and above: the `conversion` row of the count (to `size_t`) holds, then `_drop`'s rows
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: verifies (twins: negative/seq_class_last_int_negative.cpp, seq_class_last_long_long_negative.cpp, seq_class_last_char_negative.cpp, seq_class_subseq_mixed_negative.cpp: each fails its `conversion` row at the return line)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> last_int(cerastes::seq<int> s, int n)
    CERASTES_REQUIRES(s.size() == 2 && 0 <= n && n <= 2)
{
  return s.last(n);
}

CERASTES_PURE cerastes::seq<int> last_long_long(cerastes::seq<int> s, long long n)
    CERASTES_REQUIRES(s.size() == 2 && 0 <= n && n <= 2)
{
  return s.last(n);
}

CERASTES_PURE cerastes::seq<int> last_char(cerastes::seq<int> s, char n)
    CERASTES_REQUIRES(s.size() == 2 && 0 <= n && n <= 2)
{
  return s.last(n);
}

CERASTES_PURE cerastes::seq<int> subseq_mixed(cerastes::seq<int> s, unsigned i, int j)
    CERASTES_REQUIRES(s.size() == 3 && 0 <= j && i <= j && j <= 3)
{
  return s.subseq(i, j);
}
