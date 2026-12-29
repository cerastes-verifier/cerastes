// expect: rejected cerastes-program_macro_in_system_file @ L8
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_feature_libstdcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: 0011 item 4 (question 624; the C++ library's own text): libstdc++'s <bits/c++config.h> guards `_GLIBCXX_NORETURN` with `#ifndef` and writes it in front of declarations (code, not a directive): the program's empty macro of that name is invoked from the library's text and is refused at the `#define`. The counterpart of macro_channel_libcxx_code.cpp.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
#define _GLIBCXX_NORETURN  // <- here
#include <new>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
