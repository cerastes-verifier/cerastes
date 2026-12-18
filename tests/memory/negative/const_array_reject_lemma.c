// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a lemma that names K in its contract is refused
// Pre-registered from record 0075 item 11 (b), item 9 (Part C2), before any run: rejected cerastes-unsupported_expression at the clause (as lit_reject_lemma.c)
#include <cerastes.h>
#include <stddef.h>
const int K[3] = {1, 2, 3};

CERASTES_LEMMA(void k_lemma(int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && K[i] > 0)  // <- here
    CERASTES_ENSURES(true)
{
})

int main(void)
{
  return K[0] - 1;
}
