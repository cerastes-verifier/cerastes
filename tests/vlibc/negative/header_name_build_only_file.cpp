// expect: rejected cerastes-verifier_header_name @ L13
// mode: c++20
// twin: tests/vlibc/header_name_build_library_header.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0083 item 10 (2), Files: the build opens a header that cerastes's run did not (`#include` in the arm that cerastes skips), and its arm rests on a macro of the compiler's, so that the front end's reading of it gives the same tokens.  Native binary: `f()` returns 2 with g++-16 and g++ and 1 with clang++-21 (it says it is GNUC 4); the claim is 1.  Tied to libstdc++: the program rests on that library's forwarder or guards.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <string>
#include <vlibc/cstdlib>
#include <cerastes.h>
#ifdef VLIBC_CSTDLIB
#define ARM 1
#else
#include "../headers/header_name_build_b4.h"
#endif

int f() CERASTES_ENSURES(r, r == 1)
{
  return ARM;
}

int main()
{
  return f();
}
