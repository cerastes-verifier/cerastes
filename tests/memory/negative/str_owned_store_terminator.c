// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/str_owned_set_first.c
// Pins: 0075 item 3 (a way to change the length): the terminator cell s[n] is overwritten with a character
// Pre-registered from record 0075 item 3 (Part B), before any run: postcondition at the marked line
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

size_t set_first(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(r, cerastes_owns_string(s) && r == cerastes_strlen(s))
{
  size_t n = my_strlen(s);
  s[n] = 'x';
  return n;  // <- here
}
