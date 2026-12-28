// expect: rejected cerastes-config_macro_read @ L13
// mode: c++20; platform: linux
// twin: tests/annotations/config_own_macro_cpp.cpp
// verify-options: --stdlib=libc++
// Pins: group H in C++ (Audit A's B3, question 675; record 0011 item 4): `isascii` is a public name that glibc's <ctype.h> defines for a g++ build and that the C++ library cerastes reads (libc++) suppresses, so its presence differs between the verifier and a native build; named in code after <cctype> it is a direct read of a listed name, refused at the token
// Pre-registered from record 0011 item 4 (the c5 build), before any run on c5: one error at the line of the call; UNSURE whether the encoder reports the call itself first (a function the front end does not declare): if so the test is re-registered with a `#ifdef isascii` line, the reason in this header (question 160). The test-mutator confirms the line on c5. Tied to libc++ (record 0083 item 9): the program reads `isascii`, which libc++ suppresses and libstdc++ does not, so the diagnostics differ.
#include <cerastes.h>
#include <cctype>
int f(int c)
    CERASTES_REQUIRES(0 <= c && c < 128)
    CERASTES_ENSURES(r, r == 1)
{
  return isascii(c) ? 1 : 0;
}
