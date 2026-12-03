// expect: error out-of-bounds @ L14
// expect: error out-of-bounds @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_arith_global.c
// Pins: 0065 item 2 (Flips A: the program of the retired row of global_array_reject_expressions.c L37, with the bound loosened by one): g + i with i == 5 on four elements is more than one past the end: out-of-bounds; and the address constant g + 5 on four elements (question 474): out-of-bounds
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

static int g[4] = {1, 2, 3, 4};

int *plus(int i)
    CERASTES_REQUIRES(0 <= i && i <= 5)
{
  return g + i;  // <- here
}

int *constant_past_end(void)
{
  return g + 5;  // <- here
}
