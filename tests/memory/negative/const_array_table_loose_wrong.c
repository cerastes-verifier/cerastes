// expect: error out-of-bounds @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_table.c
// Pins: requires i < 9 reads T[8], a cell the block does not hold: the bound row of the read fails (out-of-bounds) at the read
// Pre-registered from record 0075 item 11 (b) (S61 (b) s61_b_table_loose_fail) (Part C2), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 9)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];  // <- here
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(1 <= v && v <= 9);
  (void)v;
  return 0;
}
