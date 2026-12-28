// expect: rejected cerastes-unsupported_type @ L37
// expect: rejected cerastes-unsupported_type @ L38
// expect: rejected cerastes-unsupported_type @ L39
// expect: frontend-warning declared_but_not_referenced @ L37
// expect: frontend-warning declared_but_not_referenced @ L38
// expect: frontend-warning declared_but_not_referenced @ L39
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_member_arrays.c
// Pins: a matrix, an array of structures and an array of function pointers inside an element structure stay refused
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

static int same(int x)
{
  return x;
}

struct inner {
  int a;
};

struct grid {
  int g[2][2];
};

struct list {
  struct inner v[2];
};

struct ops {
  unop f[2];
};

static const struct grid G[1] = {{{{1, 2}, {3, 4}}}};  // <- here
static const struct list L[1] = {{{{1}, {2}}}};  // <- here
static const struct ops O[1] = {{{same, same}}};  // <- here

int main(void)
{
  return 0;
}
