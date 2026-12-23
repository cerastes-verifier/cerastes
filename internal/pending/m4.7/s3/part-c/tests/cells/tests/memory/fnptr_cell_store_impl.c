// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: conversion sites on a member assignment and on a store through `K **` with a contract type
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1);

static int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

struct slot {
  step_fn *f;
};

int use(void)
{
  struct slot s;
  s.f = step;
  step_fn *p = NULL;
  step_fn **pp = &p;
  *pp = &step;
  int a = s.f(1);
  int b = p(a);
  CERASTES_CHECK(a == 2 && b == 3);
  return a + b;
}
