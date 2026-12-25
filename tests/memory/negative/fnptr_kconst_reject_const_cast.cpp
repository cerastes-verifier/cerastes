// expect: error permission @ L28
// mode: c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: `const_cast` does not take the pointee's `const` away.  Since record 0078 item 3 (S15, question 1522): the `const_cast` is accepted and the store into the `const` table fails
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
  unop *q = const_cast<unop *>(table);
  q[0] = dec;
  return 0;
}
