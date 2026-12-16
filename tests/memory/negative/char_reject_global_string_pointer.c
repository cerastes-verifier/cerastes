// expect: rejected cerastes-unsupported_expression @ L8
// mode: c23, c++20
// twin: tests/memory/char_strinit_global.c
// Pins: Commit R's audit (should-fix 2; record 0075 item 10, Part C): a string literal as the initial value of a file-scope pointer is refused today ("the address of a string literal (M4.6) or of a constant (S15)"); Part C flips it
// Pre-registered from record 0075 "Not built", before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
const char *g = "glob";  // <- here

int f(void)
{
  return 0;
}
