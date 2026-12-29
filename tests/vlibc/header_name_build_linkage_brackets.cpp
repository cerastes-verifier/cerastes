// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// Pins: record 0083 item 10 (4), question 2156: cerastes's headers inside `extern "C++" {` stand in no bracket of the program's that changes what they declare, so the program is accepted.  The platform's header is included by its path first (glibc's, Linux only).
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include </usr/include/stdlib.h>
extern "C++" {
#include <stdlib.h>
}
#include <cerastes.h>

int f(int x)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == x)
{
  return abs(x);  // <- fails
}

int main()
{
  return 0;
}
