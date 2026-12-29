// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0083 item 10 (4), question 2156: a C++ library header above `#include <cerastes.h>`; libc++'s ends with `_Pragma(..)` (the second pass reads it).
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;  // <- fails
}
