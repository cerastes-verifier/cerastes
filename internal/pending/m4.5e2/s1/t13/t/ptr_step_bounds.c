// expect: error out-of-bounds @ L32
// expect: error out-of-bounds @ L41
// expect: error out-of-bounds @ L51
// expect: error out-of-bounds @ L61
// expect: error out-of-bounds @ L70
// expect: error out-of-bounds @ L80
// expect: error out-of-bounds @ L90
// expect: error out-of-bounds @ L101
// expect: error out-of-bounds @ L111
// expect: error out-of-bounds @ L120
// expect: error out-of-bounds @ L130
// expect: error permission @ L147
// mode: c23, c++20
// twin: tests/memory/ptr_step_local.c
// Pins: 0065 item 6: one step too many is out-of-bounds at the update, on each target (a local after one past the end, before the start, += and -= beyond, a parameter under a range, through a cell, an address-taken local, a structure's member through a pointer and by name, a global pointer, an element of an array of pointers), and a loop that walks the whole array leaves q one past its end, and the write through it after the loop is permission at the write (a plain *q keeps its rows); the loop itself steps no further, so the write is the one error of its function
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int *p;
};

static int garr[3] = {1, 2, 3};
static int *gp = NULL;

int local_past(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a + 3;
  q++;  // <- here
  return a[0];
}

int local_before(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  q--;  // <- here
  return a[0];
}

int local_add_far(int i)
    CERASTES_REQUIRES(0 <= i && i <= 4)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  q += i;  // <- here
  return a[0];
}

int local_sub_far(int i)
    CERASTES_REQUIRES(0 <= i && i <= 4)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a + 3;
  q -= i;  // <- here
  return a[0];
}

int param_past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 0)
{
  p = p + n;
  p++;  // <- here
  return 0;
}

int cell_past(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a + 3;
  int **pp = &q;
  (*pp)++;  // <- here
  return a[0];
}

int taken_past(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a + 3;
  [[maybe_unused]] int **pp = &q;
  q++;  // <- here
  return a[0];
}

int member_ps_past(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 3;
  struct S *ps = &s;
  ps->p++;  // <- here
  return a[0];
}

int member_s_past(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  struct S s;
  s.p = a + 3;
  s.p++;  // <- here
  return a[0];
}

int global_past(void)
    CERASTES_REQUIRES(cerastes_owns(gp) && cerastes_owns(garr))
    CERASTES_ENSURES(r, cerastes_owns(gp) && cerastes_owns(garr) && r == 0)
{
  gp = garr + 3;
  gp++;  // <- here
  return 0;
}

int element_past(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *ps[2] = {NULL, NULL};
  ps[1] = a + 3;
  ps[1]++;  // <- here
  return a[0];
}

int loop_past(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[2] = {1, 2};
  int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(q == &a[i])
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    q++;
    i += 1;
  }
  *q = 7;  // <- here
  return 0;
}
