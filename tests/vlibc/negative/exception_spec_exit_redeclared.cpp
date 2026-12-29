// expect: rejected cerastes-ambiguous_source_text @ L9
// mode: c++20; platform: linux
// twin: tests/vlibc/exit_redeclared_after_cxx.cpp
// Pins: record 0011, amendment of 2026-12-28, (2) (question 2149): a redeclaration of glibc's `exit` that leaves out `noexcept` after `<stdlib.h>`: g++ takes `noexcept` out of the function's type and clang keeps it, so the declaration is refused where it stands.
// Pre-registered from question 2151 (the owner's (a)), record 0083 item 10 and record 0011's amendment of 2026-12-28, before edg-backend-B's rules stood.
#include <stdlib.h>
#include <cerastes.h>

void exit(int status) CERASTES_ENSURES(false);  // <- here

int nonneg(int x)
    CERASTES_REQUIRES(-10 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x && r >= 0)
{
  if (x < 0) {
    exit(1);
  }
  return x;
}
