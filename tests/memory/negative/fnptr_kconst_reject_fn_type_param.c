// expect: rejected cerastes-unsupported_type @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: a parameter of type `K *const *` in a function type (a function's and a `pure` function's only)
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

typedef int (*reader)(unop const *t);

int use(reader f)  // <- here
{
  return f != NULL;
}

int main(void)
{
  return table[0] == inc;
}
