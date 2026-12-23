// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R1 R3: a global table with internal linkage: `main` knows its initializer, a short list leaves null
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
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

static unop ops[3] = {inc, dec};

int main(void)
{
  CERASTES_CHECK(ops[0] == inc && ops[1] == dec && ops[2] == NULL);
  ops[2] = dec;
  return ops[2](1) == 7;
}
