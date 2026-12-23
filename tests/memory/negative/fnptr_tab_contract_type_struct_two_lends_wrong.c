// expect: error check @ L45
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_contract_type_struct_two_lends.c
// Pins: the wrong member claimed after the two calls
// From Re-read R3's probes (M4.7 session 5, question 749)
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

struct ops
{
  unop a;
  unop b;
};

typedef int visit_fn(struct ops *t, int b)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2));

static int visit(struct ops *t, int b)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return b != 0 && t[0].a != NULL;
}

static int apply_twice(visit_fn *v)
    CERASTES_REQUIRES(v != NULL)
{
  struct ops o[2] = {{inc, dec}, {inc, dec}};
  int r = (v(o, 1) == 1) == (v(o, 1) == 2);
  CERASTES_CHECK(o[0].a == inc);
  CERASTES_CHECK(o[1].b == inc);  // <- here
  return r;
}

int main(void)
{
  return apply_twice(visit);
}
