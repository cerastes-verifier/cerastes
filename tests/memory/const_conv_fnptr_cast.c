// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/fnptr_kconst_reject_cast.c`: `(unop *)` takes `const` off a table and off a parameter; the parameter is said to be null or alive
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
  unop *q = (unop *)table;
  return q != NULL;
}

int of_parameter(unop const *t)
    CERASTES_REQUIRES(t == NULL || cerastes_live(t))
{
  unop *q = (unop *)t;
  return q != NULL;
}

int main(void)
{
  return of_table();
}
