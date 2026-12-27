// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_lend_loaded.c
// Pins: the callee given the loaded pointer keeps its liveness: the holder cannot give it back at its closing brace
// The holder promises nothing about the pointer: with an `ensures` Silicon's own check ends in exit 3 (measured)
#include <cerastes.h>
#include <stddef.h>

struct triple {
  int m0;
  int m1;
  int m2;
};

static const struct triple A = {1, 2, 3};

// Another unit defines it: it keeps the liveness share it is given.
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p));

int holder(const struct triple *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_live(*pp))
{
  int v = A.m0;
  watch(*pp);
  return v;  // <- here
}

int main(void)
{
  return 0;
}
