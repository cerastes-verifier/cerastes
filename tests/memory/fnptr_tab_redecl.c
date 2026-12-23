// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R3: an incomplete `extern` declaration completed by the definition of the same K
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

extern unop_fn *tab[];
unop_fn *tab[2] = {inc, dec};

int main(void)
{
  if (tab[1] == NULL)
  {
    return 0;
  }
  return tab[1](1) == 0;
}
