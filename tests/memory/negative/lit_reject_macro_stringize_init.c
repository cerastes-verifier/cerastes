// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23, c++20
// twin: tests/memory/lit_macro_user_array_init.c
// Pins: stringizing as an array initializer: char s[] = STR(abc): refused at the declaration, as the other macros Part A refuses
// Pre-registered from record 0075 item 2 and question 637 (Part A's array initializer shares the predicate) (Part C1), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
#define STR(x) #x
int f(void)
{
  [[maybe_unused]] char a[] = STR(abc);  // <- here
  return 0;
}
