// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (S15, question 1532; was `negative/const_stat_struct_reject_matrix.c`): a `static const` structure with a matrix member is read-only storage
#include <cerastes.h>
#include <stddef.h>

struct grid {
  int m[2][2];
};

static const struct grid G = {{{1, 2}, {3, 4}}};

int main(void)
{
  return G.m[1][1];
}
