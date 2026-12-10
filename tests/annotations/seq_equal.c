// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 2 (`==`, `!=`): reflexive, symmetric, extensional (associativity of `_concat`), and distinct sequences differ
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool equality_facts(cerastes_seq(int) a, cerastes_seq(int) b, cerastes_seq(int) c)
    CERASTES_ENSURES(r, r)
{
  return a == cerastes_seq_concat(a, cerastes_seq_empty(int)) && (!(a == b) || b == a) && cerastes_seq_concat(cerastes_seq_concat(a, b), c) == cerastes_seq_concat(a, cerastes_seq_concat(b, c));
}

void inequality_concrete(void)
{
  CERASTES_CHECK(cerastes_seq_of(int, 1) != cerastes_seq_of(int, 2));
  CERASTES_CHECK(cerastes_seq_of(int, 1, 2) == cerastes_seq_concat(cerastes_seq_of(int, 1), cerastes_seq_of(int, 2)));
  CERASTES_CHECK(cerastes_seq_of(int, 1, 2) != cerastes_seq_of(int, 2, 1));
}
