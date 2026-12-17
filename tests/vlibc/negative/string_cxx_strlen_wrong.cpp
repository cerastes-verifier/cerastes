// expect: error postcondition @ L15
// mode: c++20
// twin: tests/vlibc/string_cxx_strlen.cpp
// Pins: 0075 item 14: `std::strlen("abc")` is claimed to be 4: postcondition at the return
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the return
#include <cstring>
#include <cerastes.h>
#include <stddef.h>


size_t length()
    CERASTES_ENSURES(r, r == 4)
{
  char s[4] = "abc";
  return std::strlen(s);  // <- here
}
