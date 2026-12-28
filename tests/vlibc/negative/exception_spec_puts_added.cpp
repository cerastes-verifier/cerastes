// expect: rejected cerastes-ambiguous_source_text @ L9
// expect: frontend-warning incompatible_exception_specification @ L9
// mode: c++20; platform: linux
// Pins: record 0011, amendment of 2026-12-28, (2) (question 2149): a declaration of a function that a file outside the program declares too is refused where the two differ in whether the function can throw: glibc's `puts` says nothing, the program's declaration adds `noexcept`. Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
// twin: tests/vlibc/exception_spec_same.cpp
#include <stdio.h>
#include <cerastes.h>

extern "C" int puts(const char *s) noexcept;  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
