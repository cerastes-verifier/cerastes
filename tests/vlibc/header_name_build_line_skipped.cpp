// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0083 item 10, Audit X1's l7.cpp with a function to prove: a `#line` in a group that no reading takes is no directive of the program, and is accepted.
// Written from Audit X1's program and the gate's tag, before instance D's build was run on it.
#include <string>
#include <cerastes.h>
#if 0
#line 6 "x.cpp"
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;  // <- fails
}

int main()
{
  return 0;
}
