// expect: error null-dereference @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_result_at_once.c
// Pins: record 0076 item 8 (answer 715): the contract does not say the result is not null
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(true);

int use(int x)
{
  return get()(x);  // <- here
}
