// expect: rejected cerastes-config_macro_read @ L13
// mode: c23
// c-only: ATOMIC_CHAR8_T_LOCK_FREE is C's <stdatomic.h>
// twin: tests/scalar/config_differ_atomic_lock_free.c
// Pins: record 0011 (6): `ATOMIC_CHAR8_T_LOCK_FREE`, which the front end alone gives another value.  Native binary: `f()` returns 1 with gcc-16 and clang-21; the claim is 2.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <stdatomic.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
#if ATOMIC_CHAR8_T_LOCK_FREE == 2
  return 1;
#else
  return 2;
#endif
}

int main(void)
{
  return f();
}
