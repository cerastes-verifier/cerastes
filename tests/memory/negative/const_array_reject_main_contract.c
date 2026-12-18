// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: main's contract that names K is refused (main holds K from program_start, not from its contract)
// Pre-registered from record 0075 item 11 (b), item 9 (Part C2), before any run: rejected cerastes-unsupported_annotation at the clause
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int main(void)
    CERASTES_ENSURES(r, r >= 0 && K[r] > 0)  // <- here
{
  return K[0] - 1;
}
