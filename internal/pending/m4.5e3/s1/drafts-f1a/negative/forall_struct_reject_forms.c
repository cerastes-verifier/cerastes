// expect: rejected cerastes-unsupported_annotation @ L27
// expect: rejected cerastes-unsupported_annotation @ L39
// mode: c23, c++20
// twin: tests/memory/forall_struct_two_leaves.c
// Pins: 0082 items 2 and 3 (F1a): the forms that stay rejected: a second index under a binder (p[i].a[0], M8) and a clause of more than 8 trigger sets (two classes of three members each, 9 sets, M8)
// Pre-registered from record 0082 items 2 and 3 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[2];
  int k;
};

struct T {
  int x;
  int y;
  int z;
};

CERASTES_PURE bool first_pos(int i, const struct S *p, int n)
{
  return !(0 <= i && i < n) || p[i].a[0] > 0;
}

void one(const struct S *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(first_pos, p, n)) // <- here
{
  (void)p;
  (void)n;
}

CERASTES_PURE bool step(int i, const struct T *p, int n)
{
  return !(0 <= i && i < n - 1) || (p[i].x <= p[i + 1].x && p[i].y <= p[i + 1].y && p[i].z <= p[i + 1].z);
}

void two(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(step, p, n)) // <- here
{
  (void)p;
  (void)n;
}
