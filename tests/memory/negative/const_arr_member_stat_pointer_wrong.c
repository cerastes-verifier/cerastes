// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_arr_member_stat_pointer.c
// Pins: a pointer element of an array member of a `static const` structure claimed null
#include <cerastes.h>
#include <stddef.h>

static int h;

struct table {
  int *p[2];
};

static const struct table T = {{&h, NULL}};

int main(void)
{
  CERASTES_CHECK(T.p[0] == NULL);  // <- here
  return T.p[1] == NULL;
}
