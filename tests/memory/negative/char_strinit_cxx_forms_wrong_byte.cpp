// expect: error check @ L11
// mode: c++20
// twin: tests/memory/char_strinit_cxx_forms.cpp
// Pins: Audit A's should-fix 3: the fourth element of char t[4]("ab") is zero
// Pre-registered from record 0075 item 2 (Part A), before any run: check at the marked line
#include <cerastes.h>
int forms()
    CERASTES_ENSURES(r, r == 0)
{
  char t[4]("ab");
  CERASTES_CHECK(t[3] == 1);  // <- here
  return t[2];
}
