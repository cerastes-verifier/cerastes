// expect: error uninitialized @ L16
// expect: error lifetime @ L16
// mode: c23, c++20
// twin: tests/memory/main_args_global_reload.c
// Pins: 0075 item 17 (S7 test-mutator-m3), the flag row of the load of a `char *` GLOBAL (the row `loc(GB_saved, 0).d_ptr_schar`): `f` is given `saved` without a value (`p == &saved`, `CERASTES_REF_TO_UNINIT`) and reads it: uninitialized at the load (the flag row, the permission being owned), and the use row of the unvalued pointer, lifetime, at the same line
// Pre-registered from record 0075 item 17 (Part M), before any run: uninitialized and lifetime at the marked line (the probe printed those two, the two rows of the load)
#include <cerastes.h>
#include <stddef.h>

static char *saved = NULL;

int f(char **p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns(*p) && p == &saved)
    CERASTES_ENSURES(r, cerastes_owns(*p))
{
  char *x = saved;  // <- here
  return x != NULL;
}

int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;
  return 0;
}
