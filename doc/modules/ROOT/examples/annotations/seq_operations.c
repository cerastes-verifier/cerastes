// expect: verified
// expect: native-ok
// mode: c23, c++20
// The sequence operations in contracts and checks: length, element, concatenation, take and drop, equality, inequality and the conditional.
// Derived from tests/annotations/seq_take_drop_cat.c, seq_of.c, seq_equal.c and seq_cond.c.
#include <cerastes.h>
#include <stddef.h>

// tag::ops[]
CERASTES_PURE bool split_joins(cerastes_seq(int) s, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(s))
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_concat(cerastes_seq_take(s, n), cerastes_seq_drop(s, n)) == s;
}

CERASTES_PURE cerastes_seq(int) pick(int c, cerastes_seq(int) s, cerastes_seq(int) t)
    CERASTES_ENSURES(r, (c != 0 && r == s) || (c == 0 && r == t))
{
  return c ? s : t;
}

void concrete(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_empty(int)) == 0);
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_of(int, 10, 20, 30)) == 3);
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 10, 20, 30), 1) == 20);
  CERASTES_CHECK(cerastes_seq_of(int, 10, 20, 30) == cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_of(int, 20, 30)));
  CERASTES_CHECK(cerastes_seq_of(int, 1) != cerastes_seq_of(int, 2));
}
// end::ops[]
