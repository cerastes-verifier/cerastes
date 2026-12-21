// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1: a typedef of a pointer, a typedef of a function type and a parameter declared with a function type are one plain type by signature
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

typedef int (*unop)(int);
typedef int unop_fn(int);

int by_typedef(unop f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int by_function_type(unop_fn *f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return by_typedef(f, x);
}

int by_adjusted(int f(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return by_function_type(f, x);
}

int use(int x)
{
  unop p = inc;
  return by_adjusted(p, x);
}
