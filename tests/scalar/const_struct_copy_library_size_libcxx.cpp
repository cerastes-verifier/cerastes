// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libc++
// Pins: record 0083 item 7 (question 2161), record 0084 C1 (e): the twin: with libc++ `sizeof(std::string)` is 24, and the copy of the `const` structure holds it.
#include <string>
#include <cerastes.h>

struct S { int x; int y; };

int of_a_copy()
    CERASTES_ENSURES(r, r == 24)
{
  const S u = {(int)sizeof(std::string), 2};
  S t = u;
  return t.x;
}
