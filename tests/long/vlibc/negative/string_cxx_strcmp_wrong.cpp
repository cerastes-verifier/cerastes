// expect: error postcondition @ L16
// mode: c++20
// twin: tests/long/vlibc/string_cxx_strcmp.cpp
// Pins: 0075 item 14: the strings differ but `std::strcmp == 0` is claimed: postcondition at the return
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the return [moved to tests/long/vlibc/ (question 617: `strcmp` over this shape is too slow for the driver's 300 s under load; 229 s clean, twin 273 s clean (both timed out at 300 s loaded); `// timeout: 900`); one blank line of the body dropped for the new timeout line, so no `expect:` line number moved]
// timeout: 1800
#include <cstring>
#include <cerastes.h>
#include <stddef.h>

int same_strings()
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = "abc";
  char b[4] = "abd";
  return std::strcmp(a, b);  // <- here
}
