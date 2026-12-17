#include <stdlib.h>
#ifndef VLIBC_STDLIB_H
#error "the shim was skipped"
#endif
#ifndef UL_STDLIB
#error "usr/local stdlib.h was not reached"
#endif

int f(int x)
{
  return x;
}
