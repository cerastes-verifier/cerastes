// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/const_arr_member_stat_bool.c
// Pins: a wrong value of an element of a `bool` array member of a `static const` structure
#include <cerastes.h>
#include <stddef.h>

struct flags {
  bool on[2];
};

static const struct flags F = {{true, false}};

int main(void)
{
  CERASTES_CHECK(!F.on[0]);  // <- here
  return F.on[0];
}
