// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: no cast takes the pointee's `const` away: of the table, and of a parameter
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

int of_table(void)
{
  unop *q = (unop *)table;  // <- here
  return q != NULL;
}

int of_parameter(unop const *t)
{
  unop *q = (unop *)t;  // <- also
  return q != NULL;
}

int main(void)
{
  return of_table();
}
