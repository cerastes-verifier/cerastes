// expect: rejected cerastes-spec_call_in_code @ L15
// expect: rejected cerastes-spec_call_in_code @ L16
// expect: rejected cerastes-spec_call_in_code @ L17
// expect: rejected cerastes-spec_call_in_code @ L22
// expect: rejected cerastes-spec_call_in_code @ L31
// expect: rejected cerastes-spec_call_in_code @ L37
// c-only: `__typeof__` keeps a qualifier in C only, and a comma's operand does not decay there
// twin: tests/memory/sizeof_operand_old_const.c
// Pins: record 0084 C7 (re-read T2: T2-1, T2-3): in code, `cerastes_old`, `cerastes_old_value`, `cerastes_whole` and `cerastes_unfolding` are refused in a type too. `__typeof__(cerastes_old(*gp)) x` is no `const` object for the front end and one for both
// compilers, and the compilers read `cerastes_unfolding(P, e)` as `(e)`. Each program was verified with a value that no binary has
#include <cerastes.h>

const int* gp;

typedef __typeof__(cerastes_old(*gp)) OfOld;  // <- here
typedef __typeof__(cerastes_old_value(*gp)) OfOldValue;  // <- here
typedef __typeof__(cerastes_whole(*gp)) OfWhole;  // <- here

int of_a_local_of_old(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(cerastes_old(*gp)) x = 5;  // <- here
  *(int*)&x = 6;
  return x;
}

int of_a_size_of_an_unfolding(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] int g[3] = {1, 2, 3};
  return (int)sizeof(__typeof__(cerastes_unfolding(1, g)));  // <- here
}

int of_a_local_of_an_unfolding(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(cerastes_unfolding(1, *gp)) x = 5;  // <- here
  *(int*)&x = 6;
  return x;
}
