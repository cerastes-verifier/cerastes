// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const struct` table of callbacks, called through a member by name and through `&table`, from a function that holds it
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
  int b = p->down(5);
  int c = table.down(table.up(7));
  CERASTES_CHECK(a == 2 && b == 4 && c == 7);
  return (a - 2) + (b - 4) + (c - 7);
}
