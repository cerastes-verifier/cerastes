// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcmp(a, b) == 0 && strlen(c) > 0` in one full expression (two string calls over three string parameters): both calls' results are used, in order; a function that takes the strings as parameters, as the tutorial says to write it (question 617: the array form of this test did not finish in 1500 s and is left out)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>) and question 617, before any run: verifies in both modes [reasoned: `strlen`'s result is `cerastes_strlen(c)`, which the postcondition's right disjunct states]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>


int both(const char *a, const char *b, const char *c)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b) && cerastes_string(c))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && cerastes_string(c) && (r == 0 || cerastes_strlen(c) > 0))
{
  if (strcmp(a, b) == 0 && strlen(c) > 0)
  {
    return 1;
  }
  return 0;
}
