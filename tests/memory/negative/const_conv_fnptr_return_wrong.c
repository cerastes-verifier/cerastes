// expect: error permission @ L35
// expect: frontend-warning bad_return_value_type @ L17
// mode: c23
// c-only: C's front end only warns and the back end refuses; in C++ it is the front end's error, pinned in fnptr_kconst_reject_drop_const_return_cpp.cpp
// twin: tests/memory/const_conv_fnptr_return.c
// Pins: a write through the converted result into a `const` function-pointer local
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static unop *drop(unop const *t)
    CERASTES_REQUIRES(t == NULL || cerastes_live(t))
    CERASTES_ENSURES(r, (t == NULL || cerastes_live(t)) && r == t)
{
  return t;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int use(void)
{
  unop const fp = inc;
  unop *q = drop(&fp);
  if (q != NULL) {
    *q = dec;  // <- here
  }
  return 0;
}
