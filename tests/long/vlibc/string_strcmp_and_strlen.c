// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14: `strcmp(a, b) == 0 && strlen(a) > 0` in one full expression (two string calls over two string parameters): both calls' results are used, in order; a function that takes the strings as parameters, as the tutorial says to write it (question 617: the array form of this test did not finish in 1500 s, and the form over three string parameters took 276 s in C++20 and did not finish in 300 s in C23: both are left out)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>) and question 617, before any run: verifies in both modes [reasoned: `strlen`'s result is `cerastes_strlen(a)`, which the postcondition's right disjunct states] [moved to tests/long/vlibc/ (question 617: `strcmp` over this shape is too slow for the driver's 300 s under load; 102 s clean, twin 226 s clean; the array and three-string forms did not finish in 300 s; `// timeout: 900`); one blank line of the body dropped for the new timeout line, so no `expect:` line number moved]
// timeout: 900
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int both(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r == 0 || cerastes_strlen(a) > 0))
{
  if (strcmp(a, b) == 0 && strlen(a) > 0)
  {
    return 1;
  }
  return 0;
}
