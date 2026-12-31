// expect: verified
// expect: native-ok
// mode: c23
// c-only: <stdatomic.h> is C's
// Pins: record 0011 (6): `ATOMIC_INT_LOCK_FREE` reaches a listed name through its definition, and no value, type or spelling of it differs: it is read.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <stdatomic.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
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
