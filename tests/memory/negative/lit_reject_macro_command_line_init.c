// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// verify-options: '-DGREETING="hello"'
// twin: tests/memory/lit_macro_user_array_init.c
// Pins: a -D macro as an array initializer: char s[] = GREETING with -DGREETING="hello": no written position, refused (Part A's predicate)
// Pre-registered from record 0075 item 2 and question 637 (Part C1), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  [[maybe_unused]] char a[] = GREETING;  // <- here
  return 0;
}
