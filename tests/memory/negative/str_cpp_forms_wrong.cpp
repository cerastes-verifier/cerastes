// expect: error postcondition @ L19
// mode: c++20
// twin: tests/memory/str_cpp_forms.cpp
// Pins: 0075 item 4 (C++ spelling): the ensures says cerastes::strlen(s) + 1
// Pre-registered from record 0075 item 4 (Part B), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes::string(s))
    CERASTES_ENSURES(r, cerastes::string(s) && r == cerastes::strlen(s) + 1)
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes::strlen(s))
  CERASTES_DECREASES(cerastes::strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;  // <- here
}
