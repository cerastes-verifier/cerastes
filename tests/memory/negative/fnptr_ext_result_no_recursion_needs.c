// expect: error function-type:precondition @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_result_no_recursion.c
// Pins: record 0076 item 8 (answer 715): the function passed on needs more than the type gives
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(true);

void set(unop f)
    CERASTES_ENSURES(true);

static int cb(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int use(void)
{
  set(cb);  // <- here
  return get() != NULL;
}
