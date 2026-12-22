// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_bodiless_result.c
// Pins: record 0076 item 8 (answer 715): nothing is known about a returned pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop get_hook(void)
    CERASTES_ENSURES(true);

int use(void)
{
  unop p = get_hook();
  CERASTES_CHECK(p == NULL);  // <- here
  return p != NULL;
}
