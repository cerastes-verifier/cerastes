// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: Audit A's should-fix 3 (record 0075 item 2): the parenthesized char s[] = ("abc"); is not the initializer the rule names (C: a constraint violation in the standard's grammar, accepted by the compilers as an extension); the encoder refuses it
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  [[maybe_unused]] char s[] = ("abc");  // <- here
  return 0;
}
