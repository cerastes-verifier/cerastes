// expect: error null-dereference @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_result_kept.c
// Pins: record 0076 item 8 (answer 715): the kept result is called without the null test
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(true);

int use(int x)
{
  unop p = get();
  return p(x);  // <- here
}
