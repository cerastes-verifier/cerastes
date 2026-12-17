// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/long/vlibc/string_strcmp_and_strlen.c
// Pins: 0075 item 14: the second call's test is `strlen(a) < 100` for `strlen(a) > 0`, so equal empty `a` and `b` return 1 where the postcondition says `cerastes_strlen(a) > 0`: postcondition at the `return 1;`
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>) and question 617, before any run: postcondition at the return 1 [the array form and the three-string form of this twin did not finish in 300 s and are left out] [moved to tests/long/vlibc/ (question 617: `strcmp` over this shape is too slow for the driver's 300 s under load; 102 s clean, twin 226 s clean; the array and three-string forms did not finish in 300 s; `// timeout: 900`); one blank line of the body dropped for the new timeout line, so no `expect:` line number moved]
// timeout: 900
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int both(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r == 0 || cerastes_strlen(a) > 0))
{
  if (strcmp(a, b) == 0 && strlen(a) < 100)
  {
    return 1;  // <- here
  }
  return 0;
}
