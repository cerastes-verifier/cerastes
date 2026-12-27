// expect: rejected cerastes-unsupported_declaration @ L19
// expect: rejected cerastes-unsupported_type @ L22
// expect: rejected cerastes-unsupported_declaration @ L23
// expect: rejected cerastes-unsupported_type @ L27
// expect: frontend-warning declared_but_not_referenced @ L22
// expect: frontend-warning declared_but_not_referenced @ L23
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a `const` matrix of structures, of static storage, as a local and as a member of a `const` structure, stays refused (record 0064: not built in any storage)
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
};

struct grid {
  struct P m[2][2];  // <- here
};

static const struct P M[2][2] = {{{1}, {2}}, {{3}, {4}}};  // <- here
static const struct grid G = {{{{1}, {2}}, {{3}, {4}}}};  // <- here

int frozen(void)
{
  const struct P m[2][2] = {{{1}, {2}}, {{3}, {4}}};  // <- here
  return m[1][1].x;
}

int main(void)
{
  return 0;
}
