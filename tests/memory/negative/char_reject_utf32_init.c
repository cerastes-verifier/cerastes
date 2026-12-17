// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2 (M8): an array initialized from a UTF-32 string literal stays refused
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
#include "../headers/char_wide_types.h"
int f(void)
{
  [[maybe_unused]] wide32_t s[] = U"abc";  // <- here
  return 0;
}
