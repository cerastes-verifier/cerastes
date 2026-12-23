// expect: rejected cerastes-unsupported_type @ L26
// expect: rejected cerastes-unsupported_type @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: `K *const *const *` and `K *const **` are not `K *const *`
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

int three(unop const *const *t)  // <- here
{
  return t != NULL;
}

int under_a_pointer(unop const **t)  // <- also
{
  return t != NULL;
}

int main(void)
{
  return table[0] == inc;
}
