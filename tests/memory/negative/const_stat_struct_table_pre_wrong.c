// expect: error precondition @ L48
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_table.c
// Pins: the function type's precondition is asked of a call through a member of the table
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

typedef int up_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1);

typedef int down_fn(int x)
    CERASTES_REQUIRES(0 < x && x <= 100)
    CERASTES_ENSURES(r, r == x - 1);

static int inc(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int dec(int x)
    CERASTES_REQUIRES(0 < x && x <= 100)
    CERASTES_ENSURES(r, r == x - 1)
{
  return x - 1;
}

struct ops {
  up_fn *up;
  down_fn *down;
};

static const struct ops table = {inc, dec};

int holder(void)
    CERASTES_ENSURES(r, r == 2)
{
  return table.up(1);
}

int main(void)
{
  const struct ops *p = &table;
  int a = holder();
  int d = p->up(100);  // <- here
  int b = p->down(5);
  int c = table.down(table.up(7));
  CERASTES_CHECK(a == 2 && c == 7);
  return (a - 2) + (b - b) + (d - d) + (c - 7);
}
