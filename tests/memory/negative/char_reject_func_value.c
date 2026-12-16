// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: Commit R's audit (should-fix 2; record 0075 "Not built", home M8): __func__ read as a value by the program's own code: an implicit static const char array local with no written initializer, not item 11's const array; today's text is "an element of "?", which is not an array local of this function"
// Pre-registered from record 0075 "Not built", before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  return __func__[0];  // <- here
}
