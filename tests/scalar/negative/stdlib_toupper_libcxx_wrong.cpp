// expect: error postcondition @ L19
// mode: c++20
// twin: tests/scalar/stdlib_toupper_libcxx.cpp
// verify-options: --stdlib=libc++
// Pins: record 0083 items 5 and 9, question 2041: the program's own `toupper(long)` is the one that is called, so a claim of another value is false.
// Pre-registered from question 2041 (the owner's "A": this row's switch closes it) and the measured outcome of the session's driver, before the harness ran the file.
#include <cerastes.h>
#include <stdexcept>

int toupper(long)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return toupper(1);  // <- here
}
int main() { return f(); }
