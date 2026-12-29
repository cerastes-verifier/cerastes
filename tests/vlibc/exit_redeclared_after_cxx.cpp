// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: 0046 item 6 (question 116) in C++: a contract identical to vlibc's on a redeclaration after `<stdlib.h>` that says `noexcept`, as glibc's declaration does (the macOS SDK's does not), is accepted (the front end discards it); vlibc's own is the one that is read. The repeated `ensures(false)` changes nothing: the path of x < 0 still ends in exit. The C form is exit_redeclared_after.c.
// Pre-registered from question 2151 (the owner's (a)), record 0083 item 10 and record 0011's amendment of 2026-12-28, before edg-backend-B's rules stood.
#include <stdlib.h>
#include <cerastes.h>

void exit(int status) noexcept CERASTES_ENSURES(false);

int nonneg(int x)
    CERASTES_REQUIRES(-10 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x && r >= 0)
{
  if (x < 0) {
    exit(1);
  }
  return x;
}
