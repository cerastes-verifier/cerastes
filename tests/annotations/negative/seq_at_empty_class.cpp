// expect: error out-of-bounds @ L11
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 12 (the class counterpart of negative/seq_at_empty.c, line for line): `operator[]` of the empty sequence at 0: no element (the row of `_at`); Pre-registered from record 0074 (Part X), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int none(void)
{
  return cerastes::seq<int>()[0];  // <- here
}

void use_none(void)
{
  CERASTES_CHECK(none() < 1000);
}
