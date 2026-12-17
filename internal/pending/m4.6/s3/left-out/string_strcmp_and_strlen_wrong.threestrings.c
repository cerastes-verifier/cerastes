// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/vlibc/string_strcmp_and_strlen.c
// Pins: 0075 item 14: the second call measures the wrong string (`strlen(a) > 0` for `strlen(c) > 0`), so equal non-empty `a` and `b` with an empty `c` return 1 where the postcondition says `cerastes_strlen(c) > 0`: postcondition at the `return 1;`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>) and question 617, before any run: postcondition at the return 1 [the array form of this twin did not finish in 1500 s with its positive and is left out]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int both(const char *a, const char *b, const char *c)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && cerastes_string(c))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && cerastes_string(c) && (r == 0 || cerastes_strlen(c) > 0))
{
  if (strcmp(a, b) == 0 && strlen(a) > 0)
  {
    return 1;  // <- here
  }
  return 0;
}
