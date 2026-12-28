// expect: error postcondition @ L15
// mode: c++20
// twin: tests/vlibc/header_name_build_line_skipped.cpp
// Pins: the twin of header_name_build_line_skipped: the claim is false, so the accepted program is really verified as written.
// Written from Audit X1's program and the gate's tag, before instance D's build was run on it.
#include <string>
#include <cerastes.h>
#if 0
#line 6 "x.cpp"
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- fails
}

int main()
{
  return 0;
}
