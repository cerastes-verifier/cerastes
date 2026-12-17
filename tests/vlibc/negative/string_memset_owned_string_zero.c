// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_memset_owned_string.c
// Pins: 0075 item 14: `memset(s, 0, strlen(s))` stores a zero below the terminator, so the atom handed back no longer says the string ends at `strlen(s)` (the precedent is str_owned_alias_zero.c): postcondition at the closing brace
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the closing brace
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


void blank(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  memset(s, 0, strlen(s));
}  // <- here
