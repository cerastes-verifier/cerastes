// expect: rejected cerastes-unsupported_type @ L8
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_bodiless_parameter.c
// Pins: record 0076 items 9 to 11: a pointer to a function pointer in the signature of a function without a body is refused until Part C
#include <cerastes.h>
#include <stddef.h>

void fill(int (**pp)(int))  // <- here
    CERASTES_ENSURES(true);

void use(void)
{
  fill(NULL);
}
