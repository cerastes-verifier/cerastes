// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/const_array_table.c
// Pins: vacuity of program_start's group: CERASTES_CHECK(false) at the end of main must fail (the group is satisfiable: no inconsistent fact)
// Pre-registered from record 0075 item 11 (b) (S61 (b) s61_b_table_vacuity_fail) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(1 <= v && v <= 9);
  (void)v;
  CERASTES_CHECK(false);  // <- here
  return 0;
}
