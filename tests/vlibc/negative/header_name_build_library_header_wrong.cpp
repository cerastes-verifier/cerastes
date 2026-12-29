// expect: error postcondition @ L12
// mode: c++20
// twin: tests/vlibc/header_name_build_library_header.cpp
// Pins: the twin of header_name_build_library_header: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <string>
#include <cerastes.h>

int f()
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- fails
}
