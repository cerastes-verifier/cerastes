// expect: rejected cerastes-ambiguous_source_text @ L14
// mode: c++20; platform: linux
// Pins: record 0011, amendment of 2026-12-28, (2) (question 2149): a declaration of a function that a file outside the program declares too is refused where the two differ in whether the function can throw: a declaration with C language linkage of the same name in a nested namespace, inside an `extern "C"` block, declares the same function. Pre-registered from record 0011, amendment of 2026-12-28 (record 0083 item 11), before edg-backend-B's rule stood.
// twin: tests/vlibc/exception_spec_same.cpp
#include <stdlib.h>
#include <cerastes.h>

namespace a
{
namespace b
{
extern "C"
{
void abort(void);  // <- here
}
}
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
