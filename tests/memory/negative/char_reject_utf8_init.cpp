// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c++20
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2 (M8): a C++20 char8_t array initialized from a u8 string literal stays refused
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
int f()
{
  [[maybe_unused]] char8_t s[] = u8"abc";  // <- here
  return 0;
}
