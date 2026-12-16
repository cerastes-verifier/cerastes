// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: Audit A's B1 (record 0075 item 2: a literal that a macro expansion produces is refused, M8): a user macro that expands to a string literal is refused too (the encoder cannot tell it from the built-in ones; the check is on the macro expansion, not on the literal)
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
#define S "abc"

int f(void)
{
  [[maybe_unused]] char a[] = S;  // <- here
  return 0;
}
