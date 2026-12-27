// expect: error check @ L54
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_fn_value.c
// Pins: the member `none` is null, so the comparison with `inc` is false
#include <cerastes.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < 100 ? x + 1 : x;
}

struct inner {
  unop g;
};

struct ops {
  unop f;
  unop none;
  struct inner in;
};

static const struct ops T = {inc, 0, {inc}};

static int app(unop g)
{
  (void)g;
  return 0;
}

static unop get(void)
    CERASTES_ENSURES(r, r == inc)
{
  return T.f;
}

int main(void)
{
  unop a = T.f;
  unop b = NULL;
  b = T.in.g;
  unop table[2] = {T.f, T.in.g};
  struct inner w = {T.f};
  static const struct ops L = {inc, 0, {inc}};
  unop c = L.in.g;
  CERASTES_CHECK(a == inc && b == inc && c == inc && w.g == inc);
  CERASTES_CHECK(table[1] == inc);
  unop h = get();
  CERASTES_CHECK(h == inc);
  int v = T.f == inc;
  int n = T.none != NULL;
  CERASTES_CHECK(v == 1 && n == 0 && T.none == inc);  // <- here
  int used = (a != NULL) + (b != NULL) + (c != NULL) + (w.g != NULL) + (table[0] != NULL) + (h != NULL);
  return app(T.f) + (v - 1) + n + (used - used);
}
