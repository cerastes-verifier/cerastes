// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/str_owned_calls_strlen.c
// Pins: 0075 item 6 (ii), the call's permission rows (owed.md rows with `acc(..., amt)` of the caller's own atom at a call): an owned string whose cells were handed to a callee that took them (owns_range) is passed as a string afterwards: the caller no longer holds the elements
// Pre-registered after the mutation run of Part B (owed.md families F2/F5), before any run on frozen/b2 (the category is read from the .vpr.map of frozen/b1: see the report)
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

void eat(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n));

size_t probe(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_strlen(s) < 100)
{
  size_t n = my_strlen(s);
  eat(s, n + 1);
  return my_strlen(s);  // <- here
}
