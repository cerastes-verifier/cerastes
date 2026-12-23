// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715) (was fnptr_fence_bodiless_result.c): a function without a body returns a function pointer: any function, or null
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get_hook(void)
    CERASTES_ENSURES(true);

int use(void)
{
  unop p = get_hook();
  return p != NULL;
}
