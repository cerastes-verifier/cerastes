// expect: rejected cerastes-unsupported_expression @ L23
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg.c
// Pins: __func__ as a string argument: an implicit static const char array local with no written initializer (as char_reject_func_value.c); refused (M8)
// Pre-registered from record 0075 items 8 and 10 (M8: __func__ read as a value) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t name_length(void)
{
  return my_strlen(__func__);  // <- here
}
