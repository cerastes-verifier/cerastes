// expect: error out-of-bounds @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 5: `cerastes_seq_at` of the empty sequence at 0: no element
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int none(void)
{
  return cerastes_seq_at(cerastes_seq_empty(int), 0);  // <- here
}

void use_none(void)
{
  CERASTES_CHECK(none() < 1000);
}
