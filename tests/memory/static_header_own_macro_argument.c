// expect: verified
// expect: native-ok
// mode: c23, c++20
// twin-exempt: the must-fail side is the rejected test static_header_macro.c, where the header's macro body names the `static`
// Pins: record 0076 item 8, question 841: an argument of a header's macro is written where the program writes it: the `.c` file's own `static` in it is accepted
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "headers/static_header_own_macro_argument.h"

static int slot;

int *where(void)
    GIVES(r == &slot);

int *where(void)
{
  return &slot;
}

int main(void)
{
  [[maybe_unused]] int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
