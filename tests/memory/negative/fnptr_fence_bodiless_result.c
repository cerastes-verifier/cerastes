// expect: rejected cerastes-unsupported_type @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 items 8 to 11 (question 723): a function pointer as the result of a function without a body is refused until Part X
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get_hook(void)  // <- here
    CERASTES_ENSURES(true);

int use(void)
{
  unop p = get_hook();
  return p != NULL;
}
