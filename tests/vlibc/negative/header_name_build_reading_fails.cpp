// expect: rejected cerastes-verifier_header_name @ L13
// mode: c++20
// twin: tests/vlibc/header_name_build_library_header.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 10, question 2156, a build that the front end refuses is a refusal at that place: an `#if` that overflows only in the arm that the build takes.  Native binary (clang++-21, g++-16 and g++): `f()` returns 2; the claim is 1.  Tied to libstdc++: the program rests on that library's forwarder or guards.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <string>
#include <vlibc/cstdlib>

#ifdef VLIBC_CSTDLIB
#define ARM 1
#else
#if ('a' << 25) < 0
#define ARM 1
#else
#define ARM 2
#endif
#endif

int f() [[cerastes::ensures(r, r == 1)]]
{
  return ARM;
}

int main()
{
  return f();
}
