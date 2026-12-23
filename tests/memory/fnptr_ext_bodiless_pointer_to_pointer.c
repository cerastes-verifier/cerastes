// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 8 and 9 (was `fnptr_ext_reject_pointer_to_pointer.c`): a function without a body that takes `K **`
#include <cerastes.h>
#include <stddef.h>

void fill(int (**pp)(int))
    CERASTES_ENSURES(true);

void use(void)
{
  fill(NULL);
}
