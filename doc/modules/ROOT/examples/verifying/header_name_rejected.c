// expect: rejected cerastes-verifier_header_name @ L7
// mode: c23, c++20
// Behind a bare <stdlib.h> cerastes reads <cerastes.h>, for vlibc's contracts, and your compiler does not: `CERASTES_H` is defined for cerastes alone, so reading it is rejected (record 0083 item 10). Pre-registered from the record, before the rule was built.
// tag::source[]
#include <stdlib.h>

#ifdef CERASTES_H
#define ARM 1
#else
#define ARM 2
#endif

int arm(void)
{
  return ARM;
}
// end::source[]
