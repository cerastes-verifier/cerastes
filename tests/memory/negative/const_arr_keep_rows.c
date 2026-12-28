// expect: error permission @ L24
// expect: error permission @ L30
// mode: c23, c++20
// twin: tests/memory/const_arr_rows.c
// Pins: a callee keeps the share of one cell of a matrix and of a member matrix
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct grid {
  int g[2][2];
};

static const int M[2][2] = {{1, 2}, {3, 4}};
static const struct grid S = {{{5, 6}, {7, 8}}};

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int cell(void)
{
  keep(&M[1][1]);
  return 0;  // <- here
}

int member(void)
{
  keep(&S.g[1][0]);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
