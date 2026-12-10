// expect: error check @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 2: a strengthened claim about the empty sequence (its length is 1)
// Pre-registered from record 0074 (Part A), before any run: check at the check line
#include <cerastes.h>
#include <stddef.h>

void empty_wrong(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_empty(int)) == 1);  // <- here
}
