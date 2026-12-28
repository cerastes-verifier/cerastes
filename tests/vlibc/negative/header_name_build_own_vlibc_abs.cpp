// expect: rejected cerastes-verifier_header_name @ L8
// mode: c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 10 (3), F's text: a guard of the platform's defined around `<vlibc/stdlib.h>` makes cerastes read other text of its headers than the build; the program's own `vlibc_abs(long)` is then what the build calls.  Native binary (clang++-21, g++-16 and g++): `arm()` returns 7; the claim is 1.  Tied to libstdc++: the program rests on that library's forwarder or guards.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#define _GLIBCXX_STDLIB_H 1
#include <vlibc/stdlib.h>
#undef _GLIBCXX_STDLIB_H
#include <cstdlib>

int vlibc_abs(long x) [[cerastes::ensures(r, r == 7)]]
{
  return x == 0 ? 7 : 7;
}

int arm(void) [[cerastes::ensures(r, r == 1)]]
{
  return vlibc_abs(1);
}

int main()
{
  return arm();
}
