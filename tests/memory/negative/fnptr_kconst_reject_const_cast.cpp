// expect: rejected cerastes-unsupported_expression @ L27
// mode: c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: `const_cast` does not take the pointee's `const` away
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

int main()
{
  unop *q = const_cast<unop *>(table);  // <- here
  q[0] = dec;
  return 0;
}
