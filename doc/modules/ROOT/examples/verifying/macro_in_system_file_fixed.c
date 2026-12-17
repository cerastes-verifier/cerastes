// expect: verified
// expect: native-ok
// mode: c23, c++20
// The same program with the macro deleted: no macro of the program is expanded by a system header, and the program verifies.
// The twin of macro_in_system_file_rejected.c (the `#define const` line removed).
// tag::source[]
#include <cerastes.h>

#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
// end::source[]
