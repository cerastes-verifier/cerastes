// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R7: the C front end folds `table[1]` to the constant: read as the element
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

static unop const table[2] = {inc, dec};
static unop copy = NULL;

int main(void)
{
  copy = table[1];
  CERASTES_CHECK(copy == dec && table[1] != NULL);
  return copy != NULL && table[1](5) == 4;
}
