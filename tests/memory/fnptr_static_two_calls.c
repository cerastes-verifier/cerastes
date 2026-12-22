// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 and 0041 item 12: a call through a pointer and a direct call of an escaped function with a `static` local, in two statements
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int g(int y)
{
  static int n = 0;
  n = y;
  return n;
}

int sum(int (*p)(int), int x)
    CERASTES_REQUIRES(p != NULL)
{
  int a = p(x);
  int b = g(x);
  return a < b;
}
