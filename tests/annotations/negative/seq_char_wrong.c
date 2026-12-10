// expect: error check @ L17
// mode: c23, c++20
// twin: tests/annotations/seq_char.c
// Pins: 0074 items 2 and 4: a sequence of `char`: the first element of "hi" is not 'i'
// Pre-registered from record 0074 (Part A), before any run: check at the check line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(char) hello(void)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == 2)
{
  return cerastes_seq_of(char, 'h', 'i');
}

void use_chars(void)
{
  CERASTES_CHECK(cerastes_seq_at(hello(), 0) == 'i');  // <- here
}
