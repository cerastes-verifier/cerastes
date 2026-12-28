// expect: rejected cerastes-verifier_header_name @ L10
// mode: c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// Pins: record 0083 item 10 (5), Names: `vlibc_abs` formed from three pieces above `<vlibc/stdlib.h>`, with a two-piece spelling below it.  Native binary (clang++-21, g++-16 and g++): `arm()` returns 7; the claim is 1.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <stdlib.h>
#define CAT(a, b) a##b
#define CATX(a, b) CAT(a, b)

int CATX(CAT(vl, ibc_), abs)(long x) [[cerastes::ensures(r, r == 7)]]
{
  return x == 0 ? 7 : 7;
}
int arm(void) [[cerastes::ensures(r, r == 1)]]
{
  return CATX(CAT(vl, ibc_), abs)(1);
}
#include <vlibc/stdlib.h>

int other(int vlibc, int _abs)
{
  return vlibc < _abs ? 1 : 0;
}

int main()
{
  return arm();
}
