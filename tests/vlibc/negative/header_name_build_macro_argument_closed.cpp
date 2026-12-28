// expect: rejected cerastes-verifier_header_name @ L11
// mode: c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// Pins: record 0083 item 10 (5), Names: the same with the `]]` closed as a third argument, so that asking for a closing `]]` is not enough.  The report stands at the line where the invocation that yields the token closes, where the preprocessed reading places it, not at the line of the written name.  Native binary (clang++-21, g++-16 and g++): `arm()` returns 2; the claim is 1.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <stdlib.h>
#define MID(a, b, c) b

MID([[,
namespace cerastes { int string(const void*); }
, ]])
namespace Z { MID([[, using namespace cerastes; , ]]) }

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
  [[maybe_unused]] const char* s = "a"; decltype(Z::string(s)) q = 0;
  return pick(q);
}

int main()
{
  return arm();
}
