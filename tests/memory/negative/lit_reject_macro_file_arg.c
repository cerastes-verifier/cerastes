// expect: rejected cerastes-string @ L23
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg.c
// Pins: __FILE__ as a string argument: the bytes are the path the compiler was given, a fact about the compiler run and not about the program; the written-literal test refuses it at the value site (as char_reject_macro_file.c at an array initializer)
// Pre-registered from record 0075 items 8 and 10 (P93 (a), Audit A's B1) (Part C1), before any run: rejected cerastes-string at the marked line (the base binary's tag for a literal argument; calibrated)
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

size_t path_length(void)
{
  return my_strlen(__FILE__);  // <- here
}
