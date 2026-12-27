// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/array_rows_forward.c
// Pins: 0064 item 13 (question 361): forwarding with one row more than the function holds (n + 1) fails at the call (permission), once
// M4.5e1f flip F5: the second `permission @ L21` is gone: the marked row of the cells, "(every cell of every row)", fails first and ends the path (record 0081 item 4, order D: the marked rows of an owned range of structures, rows or matrices stand before its shape row), so one mistake is one error
// Pre-registered from record 0064 item 13 (Part E), before any run: permission at the call
#include <cerastes.h>

void g(int a[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && n < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[0][0] == 1)
{
  (void)n;
  a[0][0] = 1;
}

void f(int a[][3], int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n > 0 && n < 100)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && a[0][0] == 1)
{
  g(a, n + 1);  // <- here
}
