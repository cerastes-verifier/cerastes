// expect: rejected cerastes-function_pointer_recursion @ L23
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_result_no_recursion.c
// Pins: record 0076 item 8 (answer 715), item 7: a result counts as a mention of the type: an implementer that calls the function without a body closes a cycle
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(true);

void set(unop f)
    CERASTES_ENSURES(true);

static int cb(int x)
{
  return get() != NULL ? x : 0;
}

int use(void)
{
  set(cb);  // <- here
  return get() != NULL;
}
