// expect: verified
// expect: native-ok
// mode: c++20
// Pins: Audit A's should-fix 3 (record 0075 item 2): the C++ spellings of the same initializer: char t[4]("ab") and char u[8]{"x\xffz"} (the audit's probe s_cpp.cpp verified them; report 4 of the edg-backend decides whether they stay accepted)
// Pre-registered from record 0075 item 2 (Part A), before any run: verifies
#include <cerastes.h>
int forms()
    CERASTES_ENSURES(r, r == 0)
{
  char t[4]("ab");
  char u[8]{"x\xffz"};
  CERASTES_CHECK(t[0] == 97 && t[1] == 98 && t[2] == 0 && t[3] == 0);
  CERASTES_CHECK(u[0] == 120 && u[1] == -1 && u[2] == 122 && u[3] == 0 && u[7] == 0);
  return t[3] + u[7];
}
