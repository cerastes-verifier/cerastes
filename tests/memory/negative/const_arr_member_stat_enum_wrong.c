// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_arr_member_stat_enum.c
// Pins: a wrong value of an element of an enumeration array member of a `static const` structure
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN };

struct flags {
  enum color c[2];
};

static const struct flags F = {{RED, GREEN}};

int main(void)
{
  CERASTES_CHECK(F.c[1] == RED);  // <- here
  return F.c[0];
}
