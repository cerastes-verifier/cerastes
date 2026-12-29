// expect: rejected cerastes-verifier_header_name @ none
// expect: rejected cerastes-verifier_header_name @ L12
// mode: c23, c++20
// verify-options: -DARM=vlibc_abs
// Pins: record 0083 item 10: a command-line macro's body that names a name only cerastes sees is refused where no include line of the program names the header that declares it: once with no position (the body has no place) and once where the program expands the macro.  A bare <stdlib.h> brings the declaration to cerastes and not to the build, so it does not excuse the name; with no include at all an older rule refuses first (the name is undeclared).  The verified twin includes the header.
// Pre-registered from record 0083 item 10 and its line in "Tests", before edg-backend-B's rule stood.
// twin: tests/vlibc/header_name_command_line_included.c
#include <stdlib.h>

int arm(void)
{
  return ARM(1);
}
