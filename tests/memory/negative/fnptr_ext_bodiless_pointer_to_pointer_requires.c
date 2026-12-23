// expect: error precondition @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_bodiless_pointer_to_pointer.c
// Pins: record 0076 item 8: the declared-only function's `requires` over its `K **` is asked at the call
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

void fill(int (**pp)(int))
    CERASTES_REQUIRES(pp != NULL)
    CERASTES_ENSURES(true);

void use(void)
{

  fill(NULL);  // <- here
}
