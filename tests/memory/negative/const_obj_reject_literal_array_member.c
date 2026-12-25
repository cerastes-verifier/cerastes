// expect: rejected cerastes-unsupported_expression @ L24
// c-only: C++ has no compound literal
// twin: tests/memory/const_obj_local_struct.c
// Pins: an array member of a `const` compound literal that decays stays refused (C only: a compound literal)
// Pre-registered from record 0078 item 3 (objects still refused at this commit), before any run
#include <cerastes.h>
#include <stddef.h>

struct R {
  int a[3];
  int n;
};

static int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0])
{
  (void)n;
  return a[0];
}

int f(void)
{
  return first(((const struct R){{1, 2, 3}, 4}).a, 3);  // <- here
}
