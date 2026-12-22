// expect: rejected cerastes-unsupported_type @ L8
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_bodiless_parameter.c
// Pins: record 0076 "Not built": a function type whose parameter is a function pointer, on a function without a body
#include <cerastes.h>
#include <stddef.h>

void hof(void (*f)(int (*)(int)))  // <- here
    CERASTES_ENSURES(true);

void use(void)
{
  hof(NULL);
}
