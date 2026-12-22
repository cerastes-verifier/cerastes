// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 "Not built" (an `owning` `static` local): the owner has internal linkage, is converted nowhere and is reached only from `main`, so it is not escaped: it stays accepted beside a call through a pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

static void keep(void)
{
  CERASTES_OWNING static int* p = NULL;
  free(p);
  p = NULL;
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  return f(1);
}

int main(void)
{
  keep();
  return use(inc);
}
