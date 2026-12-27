// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_stat_struct_reject_struct_array.c`): a `static const` structure with an array member of structures is read-only storage
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

struct pair {
  struct point p[2];
};

static const struct pair G = {{{1, 2}, {3, 4}}};

int main(void)
{
  return G.p[1].x;
}
