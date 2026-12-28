// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/const_arr_member_param.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail beside the frozen copy of a by-value `const` parameter's array members
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct S {
  bool b[2];
  int m[2][1];
  struct P v[1];
};

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

static int use(const struct S s)
    CERASTES_REQUIRES(s.b[0] && !s.b[1])
    CERASTES_ENSURES(r, r == 0)
{
  int a = get(&s.m[1][0]);
  int c = get(&s.v[0].y);
  CERASTES_CHECK(false);  // <- here
  return (a - s.m[1][0]) + (c - s.v[0].y);
}

int main(void)
{
  struct S s = {{true, false}, {{1}, {3}}, {{5, 6}}};
  return use(s);
}
