// expect: rejected bad_initializer_type @ L11
// expect: rejected bad_initializer_type @ L12
// expect: rejected bad_initializer_type @ L16
// mode: c23
// c-only: in C++ the same initializers are #144 as well, pinned by char_reject_too_long_cxx.cpp
// twin: tests/memory/char_strinit_global.c
// Pins: Audit A's should-fix 4 (record 0075 item 2): in C a too-long literal in static storage (a global, a static global, a static local) is EDG's error #144 (a value of type char [4] cannot be used to initialize char [2]), not #1828, which only automatic storage reaches
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected bad_initializer_type at each marked line
#include <cerastes.h>
#include <stddef.h>
char g[2] = "abc";  // <- here
static unsigned char h[1] = "ab";  // <- here

int main(void)
{
  static signed char s[3] = "abcd";  // <- here
  return g[0] + h[0] + s[0];
}
