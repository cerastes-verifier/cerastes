// expect: verified
// expect: native-ok
// mode: c23
// c-only: C++ under -Wextra warns on every omitted member (the empty-list forms are in fnptr_cell_zero_fill_empty.c)
// Pins: record 0076 item 9: `{0}`, an omitted member of a designated list and an omitted nested structure are null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

struct outer {
  int n;
  struct ops in;
};

int use(int x)
{
  struct ops a = {0};
  struct ops b = {.k = x};
  struct outer c = {.n = 1};
  CERASTES_CHECK(a.cb == NULL);
  CERASTES_CHECK(b.cb == NULL);
  CERASTES_CHECK(c.in.cb == NULL);
  a.cb = inc;
  return a.cb(b.k) > 0 && c.n == 1 && a.k == 0;
}
