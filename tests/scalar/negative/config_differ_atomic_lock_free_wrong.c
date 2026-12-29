// expect: error postcondition @ L14
// mode: c23
// c-only: <stdatomic.h> is C's
// twin: tests/scalar/config_differ_atomic_lock_free.c
// Pins: the twin of config_differ_atomic_lock_free: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <stdatomic.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
#if ATOMIC_INT_LOCK_FREE == 2
  return 1;  // <- fails
#else
  return 2;
#endif
}

int main(void)
{
  return f();
}
