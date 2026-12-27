// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 2's clause shape for a frozen local array of a structure with an array member: every cell's value is kept, the last one's too, and a cell is lent for reading
// Pre-registered from record 0078 item 2 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct E {
  int a;
  int v[3];
};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int use(void)
    CERASTES_ENSURES(r, r == 8)
{
  const struct E t[2] = {{1, {2, 3, 4}}, {5, {6, 7, 8}}};
  int v = get(&t[1].v[2]);
  CERASTES_CHECK(v == 8 && t[0].a == 1);
  return v;
}

int main(void)
{
  return use() - 8;
}
