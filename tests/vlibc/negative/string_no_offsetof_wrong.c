// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/vlibc/string_no_offsetof.c
// Pins: 0083 item 4 (c): until the row this program verified, `#ifdef offsetof` taking an arm that no build takes
// Pre-registered from record 0083 item 4 (c), before any run of this file: postcondition at the `return 0`
#include <string.h>
#include <cerastes.h>

int which(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef offsetof
  return 1;
#else
  return 0;  // <- here
#endif
}
