// expect: rejected cerastes-call_without_contract @ L19
// mode: c++20; platform: linux
// twin: tests/scalar/stdlib_toupper_libcxx.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 items 5 and 9, question 2041: libstdc++'s `<stdexcept>` brings in `<ctype.h>`, so `toupper(1)` picks the C library's `toupper(int)`, which has no contract, and not the program's `toupper(long)`. cerastes read libc++, which did not bring it in, and verified 7 while the libstdc++ builds return 1.
// Pre-registered from question 2041 (the owner's "A": this row's switch closes it) and the measured outcome of the session's driver, before the harness ran the file.
#include <cerastes.h>
#include <stdexcept>

int toupper(long)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int f()
    CERASTES_ENSURES(r, r == 7)
{
  return toupper(1);  // <- here
}
int main() { return f(); }
