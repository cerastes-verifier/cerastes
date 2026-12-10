// expect: error check @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_of.c
// Pins: 0074 item 2: a wrong element of `cerastes_seq_of` (index 1 is 20, not 30)
// Pre-registered from record 0074 (Part A), before any run: check at the check line
#include <cerastes.h>
#include <stddef.h>

void of_wrong(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 10, 20, 30), 1) == 30);  // <- here
}
