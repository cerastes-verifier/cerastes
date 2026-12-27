// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 items 2 and 7: a by-value `const` parameter whose structure has a `bool` array, a matrix and an array of structures: the frozen copy's matrix and array of structures are read and lent for reading, and its bool array keeps the values of the precondition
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
  CERASTES_CHECK(s.b[0] && !s.b[1] && a == s.m[1][0] && c == s.v[0].y);
  return (a - s.m[1][0]) + (c - s.v[0].y);
}

int main(void)
{
  struct S s = {{true, false}, {{1}, {3}}, {{5, 6}}};
  return use(s);
}
