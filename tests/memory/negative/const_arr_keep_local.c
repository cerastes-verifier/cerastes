// expect: error lifetime @ L26
// expect: error lifetime @ L33
// expect: error lifetime @ L40
// mode: c23, c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: a callee keeps a share of one element's leaf of a frozen array of structures, of a matrix cell and of a `bool`
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

// Another unit defines them: each keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void keepb(const bool *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int leaf(void)
{
  const struct P t[2] = {{1, 2}, {3, 4}};
  keep(&t[1].y);
  return 0;  // <- here
}

int cell(void)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  keep(&m[1][1]);
  return 0;  // <- here
}

int flag(void)
{
  const bool b[2] = {true};
  keepb(&b[1]);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
