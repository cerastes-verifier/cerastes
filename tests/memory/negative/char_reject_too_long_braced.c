// expect: rejected excess_characters_in_literal_ignored @ L11
// mode: c23
// c-only: in C++ a too-long literal is error #144 (char_reject_too_long_cxx.cpp)
// twin: tests/memory/char_strinit_braced.c
// Pins: Audit A's should-fix 4 (record 0075 item 2): a braced too-long literal in C is #1828 (the front end cuts it, the driver makes it an error)
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected excess_characters_in_literal_ignored at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  [[maybe_unused]] char s[2] = {"abc"};  // <- here
  return 0;
}
