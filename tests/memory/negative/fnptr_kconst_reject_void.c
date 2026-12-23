// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_type @ L36
// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: the `const` table does not leave through `void *` and come back without its `const`
// Written from record 0076 item 10's last point (question 749) after its code, to pin forms that no test held (Audit K, S2)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const table[2] = {inc, dec};

int in_one_expression(void)
{
  unop *q = (unop *)(void const *)table;  // <- here
  q[0] = dec;
  return 0;
}

int main(void)
{
  void const *v = table;  // <- second
  unop *q = (unop *)v;  // <- third
  q[0] = dec;
  return 0;
}
