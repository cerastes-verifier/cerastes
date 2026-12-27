// expect: error out-of-bounds @ L32
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_nested.c
// Pins: a symbolic index that may be one past the array member is refused at the read
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct inner {
  int a;
  int b;
};

struct outer {
  struct inner in;
  int arr[3];
  char name[4];
};

static const struct outer O = {{1, 2}, {10, 20}, {97, 98}};

int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == O.arr[i])
{
  return O.arr[i];
}

int past(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
{
  return O.arr[i];  // <- here
}

static int second(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p[1])
{
  return p[1];
}

static int low(const struct inner *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->b)
{
  return p->b;
}

static struct outer copy_of(void)
    CERASTES_ENSURES(r, r.in.a == 1 && r.arr[1] == 20)
{
  return O;
}

int main(void)
{
  const int *a = O.arr;
  const struct inner *in = &O.in;
  int w = second(O.arr);
  int u = low(&O.in);
  struct outer c = O;
  c.arr[1] = 5;
  struct outer d = copy_of();
  CERASTES_CHECK(w == 20 && u == 2 && a[1] == 20 && in->b == 2);
  CERASTES_CHECK(c.arr[1] == 5 && c.arr[0] == 10 && d.arr[1] == 20);
  int v = at(1);
  CERASTES_CHECK(O.in.a == 1 && O.in.b == 2 && v == 20 && O.arr[2] == 0);
  CERASTES_CHECK(O.name[0] == 'a' && O.name[1] == 'b' && O.name[2] == 0 && O.name[3] == 0);
  return (w - 20) + (u - 2) + (a[0] - 10) + (in->a - 1) + (c.arr[1] - 5) + (d.in.a - 1) + (v - 20);
}
