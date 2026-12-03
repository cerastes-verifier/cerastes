// expect: rejected cerastes-unsupported_annotation @ L19
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_annotation @ L33
// expect: rejected cerastes-unsupported_annotation @ L40
// expect: rejected cerastes-unsupported_annotation @ L47
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 item 8 (questions 494, 495): the offset `k` is held to the count's rule: no result, no memory read, no call; a cast pointer is not the parameter's own elements; `owns_range` of a `const` pointee takes `reads_range`
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r07, r19, r20, r23, r15 (gate open))
#include <cerastes.h>

CERASTES_PURE int one(void)
{
  return 1;
}

int f_result(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p + r, n))  // <- here
{
  (void)p;
  return 0;
}

int f_memory(int *p, int *q, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns(*q) && cerastes_owns_range(p + *q, n))  // <- here
{
  (void)p;
  return 0;
}

int f_call(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + one(), n))  // <- here
{
  (void)p;
  return 0;
}

int f_cast(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range((int *)(p + 1), n))  // <- here
{
  (void)p;
  return 0;
}

int f_const(const int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(p + 1, n))  // <- here
{
  (void)p;
  return 0;
}
