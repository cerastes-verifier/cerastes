// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/char_strinit_typedef.c
// Pins: Audit A's should-fix 3: the second byte of "ab" is 'b' (98), not 'a'
// Pre-registered from record 0075 item 2 (Part A), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
typedef char byte_t;

int typedefs(void)
    CERASTES_ENSURES(r, r == 0)
{
  byte_t b[] = "ab";
  CERASTES_CHECK(b[1] == 'a');  // <- here
  return b[2];
}
