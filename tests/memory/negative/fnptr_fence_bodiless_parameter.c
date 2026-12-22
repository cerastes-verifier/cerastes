// expect: rejected cerastes-unsupported_type @ L9
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 items 8 to 11 (question 723): a function pointer as a parameter of a function without a body is refused until Part X
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void hook(int (*cb)(int))  // <- here
    CERASTES_ENSURES(true);

void use(void)
{
  hook(NULL);
}
