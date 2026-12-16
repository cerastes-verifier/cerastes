// expect: error uninitialized @ L26
// mode: c23, c++20
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 (iii), the call's init row (record 0075 item 5's value rows; mutation owed.md rows with `.d_schar` at a string argument): an array whose last element is the only one stored is passed as a string: the elements up to the first zero may not have a value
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

size_t probe(void)
{
  char buf[4];
  buf[3] = 0;
  return my_strlen(buf);  // <- here
}
