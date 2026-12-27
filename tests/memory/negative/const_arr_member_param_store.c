// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/const_arr_member_param.c
// Pins: a store through a cast into the frozen copy of a by-value `const` parameter's matrix member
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

static int use(const struct S s)
{
  *(int *)&s.m[1][0] = 0;  // <- here
  return s.m[0][0];
}

int main(void)
{
  struct S s = {{true, false}, {{1}, {3}}, {{5, 6}}};
  return use(s);
}
