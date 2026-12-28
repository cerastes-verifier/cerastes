// expect: error lifetime @ L27
// mode: c23, c++20
// twin: tests/memory/const_arr_member_param.c
// Pins: a callee keeps the share of one member of an element of a by-value `const` parameter's array of structures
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

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

static int use(const struct S s)
{
  keep(&s.v[0].y);
  return s.m[0][0];  // <- here
}

int main(void)
{
  struct S s = {{true, false}, {{1}, {3}}, {{5, 6}}};
  return use(s);
}
