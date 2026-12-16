// expect: rejected excess_characters_in_literal_ignored @ L11
// mode: c23
// c-only: in C++ a literal longer than the array is a front-end error of its own (#144)
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2: a string literal longer than the array is refused at its line: in C the front end cuts it (warning #1828, which the driver makes an error beside #1162, record 0020 item 5's union rule: gcc warns with no option); in C++ it is EDG's own error #144 (this test is C only)
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected excess_characters_in_literal_ignored at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  [[maybe_unused]] char s[2] = "abc";  // <- here
  return 0;
}
