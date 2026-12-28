// expect: rejected cerastes-verifier_header_name @ L14
// mode: c23
// c-only: C++ has no linkage specification in a block, which <vlibc/stdlib.h> writes there
// twin: tests/vlibc/header_name_build_guarded_headers.c
// Pins: record 0083 item 10 (4), Place: `<vlibc/stdlib.h>` inside a block of the program: the build's declaration of `abs` hides the local `abs` there.  Native binary (clang-21 and gcc-16): `f()` returns 1; the claim is 2.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <cerastes.h>
#include <stdlib.h>

int f(void) CERASTES_ENSURES(r, r == 2)
{
  int abs = 0;
  {
#include <vlibc/stdlib.h>
    if (abs)
    {
      return 1;
    }
  }
  return 2;
}

int main(void)
{
  return f();
}
