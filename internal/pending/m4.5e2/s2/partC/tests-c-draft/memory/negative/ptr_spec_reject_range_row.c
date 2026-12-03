// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_spec_range_offset_get_set.c
// Pins: 0065 item 1 and question 492: a pointer to an array (a row pointer) is refused before any offset form is read: `m + 1` and `&m[1]` of a row parameter
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes r06, r06b (gate open))
#include <cerastes.h>

int f1(int (*m)[3], int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(m + 1, n))  // <- here
{
  (void)m;
  return n;
}

int f2(int (*m)[3], int n)
    CERASTES_REQUIRES(n > 2 && cerastes_owns_range(&m[1], n))  // <- here
{
  (void)m;
  return n;
}
