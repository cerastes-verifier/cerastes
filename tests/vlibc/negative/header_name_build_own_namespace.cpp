// expect: rejected cerastes-verifier_header_name @ L8
// mode: c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 10 (3), F's text: the same route with the program's own `namespace cerastes`.  Native binary (clang++-21, g++-16 and g++): `arm()` returns 2; the claim is 1.  Tied to libstdc++: the program rests on that library's forwarder or guards.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#define _GLIBCXX_STDLIB_H 1
#include <vlibc/stdlib.h>
#undef _GLIBCXX_STDLIB_H
#include <stdlib.h>

namespace cerastes
{
int string(const void*);
}

int pick(bool) [[cerastes::ensures(r, r == 1)]]
{
  return 1;
}
int pick(int) [[cerastes::ensures(r, r == 2)]]
{
  return 2;
}

int arm(void) [[cerastes::ensures(r, r == 1)]]
{
  [[maybe_unused]] const char* s = "a"; decltype(cerastes::string(s)) q = 0;
  return pick(q);
}

int main()
{
  return arm();
}
