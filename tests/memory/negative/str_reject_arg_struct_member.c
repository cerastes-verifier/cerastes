// expect: rejected cerastes-string @ L29
// mode: c23, c++20
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 (iii) and "Not built" (M8, the owner 2026-12-14): a member array is a string inside a structure: refused
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: rejected cerastes-string at the marked line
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

struct rec {
  char name[4];
};

size_t f(void)
{
  struct rec r = {{'a', 'b', 'c', 0}};
  return my_strlen(r.name);  // <- here
}
