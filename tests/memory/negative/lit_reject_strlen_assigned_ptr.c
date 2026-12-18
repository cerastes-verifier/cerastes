// expect: rejected cerastes-string @ L25
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_strlen.c
// Pins: a pointer local assigned after its initialization is not 'never assigned' (item 6 (iv)): as a string argument it is refused (the shape of str_reject_arg_untied_local.c). UNCERTAIN: 0065 item 13's tie may admit a literal assignment; then this pin is retired for a positive
// Pre-registered from record 0075 items 6 (iv) and 10 (Part C1), before any run: rejected cerastes-string at the marked line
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

size_t moved(void)
{
  const char *p = "abc";
  p = "bc";
  return my_strlen(p);  // <- here
}
