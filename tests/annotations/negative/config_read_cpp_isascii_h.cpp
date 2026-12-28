// expect: rejected cerastes-config_macro_read @ L13
// mode: c++20; platform: linux
// twin: tests/annotations/config_own_macro_cpp.cpp
// Pins: group H in C++ (record 0011 item 4): `isascii` behind `<ctype.h>` is a macro for one build and none for another, so it is refused at the token. Under libstdc++ `<cctype>` defines none (there the call has no contract), which is why config_read_cpp_isascii.cpp stays tied to libc++; this one reads the header that makes the macro under both libraries, so it is not tied.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
#include <ctype.h>

int f(int c)
    CERASTES_REQUIRES(0 <= c && c < 128)
    CERASTES_ENSURES(r, r == 1)
{
  return isascii(c) ? 1 : 0;  // <- here
}
