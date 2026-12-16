// expect: rejected bad_initializer_type @ L9
// mode: c++20
// twin: tests/memory/char_strinit_local.c
// Pins: Audit A's should-fix 4 (record 0075 item 2): in C++ a string literal longer than the array is EDG's error #144 in every storage
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected bad_initializer_type at the marked line
#include <cerastes.h>
int f()
{
  [[maybe_unused]] char s[2] = "abc";  // <- here
  return 0;
}
