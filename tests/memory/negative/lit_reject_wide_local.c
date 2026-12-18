// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a wide string literal as a pointer local's initializer: refused (M8), as char_reject_wide_init.c refuses it as an array initializer
// Pre-registered from record 0075 item 10 (M8: wide and UTF literals) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  const wchar_t *p = L"abc";  // <- here
  return p[0];
}
