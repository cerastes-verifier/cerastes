// expect: error postcondition @ L17
// mode: c++20; platform: linux
// twin: tests/vlibc/exit_redeclared_after_cxx.cpp
// Pins: 0046 item 6 (question 116) in C++: the identical redeclaration adds no trust of its own; vlibc's contract is what ends the path. The exit call is removed: the path of x < 0 returns and r >= 0 fails.
// Pre-registered from question 2151 (the owner's (a)), record 0083 item 10 and record 0011's amendment of 2026-12-28, before edg-backend-B's rules stood.
#include <stdlib.h>
#include <cerastes.h>

void exit(int status) noexcept CERASTES_ENSURES(false);

int nonneg(int x)
    CERASTES_REQUIRES(-10 <= x && x <= 10)
    CERASTES_ENSURES(r, r == x && r >= 0)
{
  if (x < 0) {
  }
  return x;  // <- here
}
