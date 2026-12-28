// expect: verified
// expect: native-ok
// mode: c++20
// verify-options: --stdlib=libc++
// Pins: record 0083 items 5 and 9, question 2041: under libc++ the same program's claim is the build's: `<stdexcept>` brings in no `toupper`, so the program's own is called and returns 7. The twin is negative/stdlib_toupper_libcxx_wrong.cpp.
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
  return toupper(1);
}
int main() { return f(); }
