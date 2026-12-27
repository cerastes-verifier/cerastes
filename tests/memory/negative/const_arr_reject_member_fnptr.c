// expect: rejected cerastes-unsupported_declaration @ L21
// expect: frontend-warning declared_but_not_referenced @ L21
// mode: c23, c++20
// twin: tests/memory/const_arr_member_scalars.c
// Pins: an array member of function pointers in a `const` structure of static storage stays refused
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

static int same(int x)
{
  return x;
}

struct ops {
  unop f[2];
};

static const struct ops G = {{same, same}};  // <- here

int main(void)
{
  return 0;
}
