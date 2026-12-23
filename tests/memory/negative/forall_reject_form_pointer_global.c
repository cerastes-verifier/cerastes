// expect: rejected cerastes-forall_function @ L20
// mode: c23, c++20
// F4 (record 0076 item 9): the global is accepted, so its `unsupported_type` line is gone; this line keeps the program where it was
// twin: tests/memory/forall_requires_read.c
// Pins: 0061 item 3 (audit round 1 S5): a function pointer variable is not `f` or `&f`: forall_function at the quantifier (the global itself is accepted since record 0076 item 9)
// Pre-registered from record 0061 item 3 (Part B), before the code
#include <cerastes.h>
#include <stddef.h>

bool other(int i, const int *a, int n)
{
  (void)i;
  (void)a;
  return n > 0;
}

bool (*gfp)(int, const int *, int) = other;

void use(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_forall(gfp, a, n))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
}
