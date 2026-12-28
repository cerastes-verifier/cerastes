// expect: rejected cerastes-verifier_header_name @ L33
// mode: c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 10, a name that the platform declares only later: the guards are defined around a bare <stdlib.h> and a later <string> reads the platform's header.  Condition (1), Program, refuses it first, at that include: inside <string> the two builds read other text, so condition (5) is not reached.  Native binary (clang++-21, g++-16 and g++): `arm()` returns 2; the claim is 1.  Tied to libstdc++: the program rests on that library's forwarder or guards.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#define _STDLIB_H 1
#define _GLIBCXX_STDLIB_H 1
#include <stdlib.h>
#undef _STDLIB_H
#undef _GLIBCXX_STDLIB_H

namespace M
{
int labs(int x) [[cerastes::ensures(r, r == x)]] { return x; }
}
using namespace M;

int pick(int) [[cerastes::ensures(r, r == 2)]]
{
  return 2;
}
int pick(long) [[cerastes::ensures(r, r == 1)]]
{
  return 1;
}

int arm(void) [[cerastes::ensures(r, r == 1)]]
{
  auto q = labs(1L);
  return pick(q);
}
#include <string>

int main()
{
  return arm();
}
