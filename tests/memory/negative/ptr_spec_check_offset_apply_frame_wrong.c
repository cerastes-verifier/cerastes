// expect: error permission @ L29
// expect: error permission @ L37
// expect: error precondition @ L37
// expect: error lifetime @ L44
// expect: error null-dereference @ L44
// expect: error precondition @ L52
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_apply.c
// Pins: 0065 item 10 (audit round C-c, T2): the FRAMING rows of a reading application at an offset in a `check` over a parameter whose range is held at `p + 1` for two cells: the interval starts one below the range (`first(p, 2)`: permission), starts one past its first cell (`first(p + 2, 2)`: permission and the callee's precondition), a parameter with no range at all (`first(p + 1, 1)`: lifetime and null-dereference at the argument), and a pointer local `q = a + 1` whose offset interval ends past the array (`lastof(q + 1, 3)`: the callee's precondition)
// Pre-registered from the auditor's probe b2_apply_check of round C-c, before any run in this file: p_below one `permission`, p_past one `permission` and one `precondition`, p_null one `lifetime` and one `null-dereference`, p_local_w one `precondition` (both modes)
#include <cerastes.h>

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

CERASTES_PURE int lastof(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[n - 1];
}

int below_range(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6 && n == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(first(p, 2) == 7 || n >= 1);  // <- here
  return 0;
}

int past_range(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, 2) && p[1] == 5 && p[2] == 6 && n == 1)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, 2))
{
  CERASTES_CHECK(first(p + 2, 2) == 7 || n >= 1);  // <- here
  return 0;
}

int no_range(int *p, int n)
    CERASTES_REQUIRES(n == 1)
{
  CERASTES_CHECK(first(p + 1, 1) == 7 || n >= 1);  // <- here
  return 0;
}

int local_pointer_past(void)
{
  int a[4] = {1, 2, 3, 4};
  int *q = a + 1;
  CERASTES_CHECK(lastof(q + 1, 3) == 4 || a[0] == 1);  // <- here
  *q = 0;
  return a[0];
}
