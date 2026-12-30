// expect: rejected cerastes-unsupported_type @ L19
// mode: c23
// c-only: in C++ the same initializer verifies; only the C front end's IL is refused
// twin: tests/memory/matrix_member_cell_assigned.c
// Pins: R10 (question 2209), kept for M8: `int v = S.g[1][1];`, an initializer that reads a cell of a global structure's
// matrix member, is refused as `unsupported_type`
// Pre-registered (M4.8 session 1, pairs) from a probe of this program on the frozen base, before this file's first run
#include <cerastes.h>

struct grid {
  int n;
  int g[2][2];
};

static struct grid S = {0, {{1, 2}, {3, 4}}};

int main(void)
{
  int v = S.g[1][1];  // <- here
  return v - 4;
}
