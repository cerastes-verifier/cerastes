// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_result_designators.c
// Pins: record 0076 item 8 (answer 715): the result may be the other function
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(r, r == inc || r == dec);

int use(void)
{
  unop p = get();
  CERASTES_CHECK(p == inc);  // <- here
  return p(1);
}
