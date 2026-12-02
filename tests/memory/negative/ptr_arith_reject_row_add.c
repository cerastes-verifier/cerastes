// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_type @ L36
// mode: c23, c++20
// twin: tests/memory/ptr_arith_add_param.c
// Pins: 0065 item 2 (row parameters; question 474, 478): m + i of a row parameter (int m[][3]) has no consumer: a row pointer is not a value today (record 0064 items 1 and 13), so every position that would take m + i, like &m[i], is rejected at its C line, M8: (*(m + i))[0] is a dereference of a row pointer (unsupported_expression, as *m is), ignore(m + i) a call argument (unsupported_expression: the pointee test refuses m + i itself before the call argument's type is read, question 479, edg-backend report 9; &m[i] is unsupported_type) and int (*r)[3] = m + i; a pointer-to-row local (unsupported_type at the declaration, measured with the frozen binary for &m[1]). Only the whole parameter passed to a row-taking callee, ignore(m), and m[i] + j (arithmetic on an int *) are accepted. Row_elem is the positive in tests/memory/ptr_arith_add_param.c. The tags are the joined run's to settle if the record lifts the rejection into one text of its own
// Pre-registered from record 0065 item 2 as amended by questions 474 and 478, edg-backend's report 7 and a frozen-binary measurement (build/m4.5e2/s6c/r1.c), before any run on the joined build: rejected
#include <cerastes.h>

int ignore(int m[][3])
{
  return 0;
}

int row_step(int m[][3], int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  return (*(m + i))[0];  // <- here
}

int row_arg(int m[][3], int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  return ignore(m + i);  // <- here
}

int row_local(int m[][3], int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(m, n))
{
  (void)n;
  int (*r)[3] = m + i;  // <- here
  return r[0][0];
}
