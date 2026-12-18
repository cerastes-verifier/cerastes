// expect: error postcondition @ L25
// mode: c++20
// twin: tests/memory/lit_cpp_auto.cpp
// Pins: C++: the length of an auto pointer to "abc" is claimed to be 4
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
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

size_t length(void)
    CERASTES_ENSURES(r, r == 4)
{
  auto p = "abc";
  return my_strlen(p);  // <- here
}
