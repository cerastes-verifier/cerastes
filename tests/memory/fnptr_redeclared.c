// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1: two declarations that spell one plain type differently (`int (*)(int)` and a typedef of a pointer; `K p` and `K *p`) are accepted
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop(int);
typedef unop *unop_ptr;

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL);
int apply_adjusted(unop f, int x)
    CERASTES_REQUIRES(f != NULL);

int apply(unop_ptr f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int apply_adjusted(unop *f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int use(int x)
{
  int a = apply(inc, x);
  return apply_adjusted(inc, a);
}
