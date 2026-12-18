// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_table.c
// Pins: ensures 2 <= r is false for T[1] == 1: the postcondition fails at the return (the table's value rows decide it); main's check follows from the ensures, so this is the only error
// Pre-registered from record 0075 item 11 (b) (S61 (b) s61_b_table_claim_fail) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 2 <= r && r <= 9)
{
  return T[i];  // <- here
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(2 <= v && v <= 9);
  (void)v;
  return 0;
}
