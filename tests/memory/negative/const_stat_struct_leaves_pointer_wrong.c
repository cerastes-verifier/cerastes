// expect: error check @ L43
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_leaves.c
// Pins: a pointer leaf to a mutable global: `T.to` is not null
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>

enum color { RED, GREEN, BLUE };

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int cell = 3;

struct ops {
  int n;
  unsigned u;
  long l;
  bool on;
  char c;
  enum color hue;
  int *none;
  int *to;
  unop f;
};

static const struct ops T = {-7, 8U, 9L, true, 'q', BLUE, NULL, &cell, inc};

int main(void)
{
  int *to = T.to;
  int *none = T.none;
  const struct ops *p = &T;
  unop f = p->f;
  CERASTES_CHECK(T.n == -7 && T.u == 8U && T.l == 9L);
  CERASTES_CHECK(T.on && T.c == 'q' && T.hue == BLUE);
  CERASTES_CHECK(to == NULL);  // <- here
  int v = f(1);
  return (v - v) + (*to - 3) + (none != NULL);
}
