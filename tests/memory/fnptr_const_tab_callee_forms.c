// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R7: a `const` table's element called behind a comma and behind an index expression is read as the element in a `return` (the front end folds neither there)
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

static unop const ct[3] = {inc, dec, NULL};

int behind_comma(int x)
{
  return (((void)0, ct[0]))(x);
}

int behind_index(int x)
{
  return (ct[2 - 1])(x);
}
