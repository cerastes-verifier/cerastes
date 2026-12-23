// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R12: was `fnptr_fence_result.c` (retired)
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop pick(void)
{
  return NULL;
}
