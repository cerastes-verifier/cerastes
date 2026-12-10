// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 2 and 4 (M4.6's consumer): a sequence of `char`: `_of`, `_at` against a character constant, `_concat`, `_len`, as `pure` parameter and result
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(char) hello(void)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == 2)
{
  return cerastes_seq_of(char, 'h', 'i');
}

CERASTES_PURE char first_char(cerastes_seq(char) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
{
  return cerastes_seq_at(s, 0);
}

CERASTES_PURE cerastes_seq(char) greet(cerastes_seq(char) s)
    CERASTES_ENSURES(r, cerastes_seq_len(r) >= 2)
{
  return cerastes_seq_concat(hello(), s);
}

void use_chars(void)
{
  CERASTES_CHECK(cerastes_seq_at(hello(), 0) == 'h');
  CERASTES_CHECK(first_char(hello()) == 'h');
}
