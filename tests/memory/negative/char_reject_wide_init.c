// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2 (M8): an array initialized from a wide string literal stays refused (wchar_t is int-sized in C and its own type in C++)
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  [[maybe_unused]] wchar_t s[] = L"abc";  // <- here
  return 0;
}
