// expect: rejected cerastes-unsupported_pragma @ tests/scalar/headers/pragma_twice.h:L2
// mode: c23, c++20
// twin: tests/scalar/pragma_skipped_group_ok.c
// Pins: 0017, the amendment, item 3: a header included twice, the pragma skipped the first time and live the second: a line is exempt only when the front end skips it at EVERY occurrence. Exempting by the first occurrence would accept it
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code
#include <cerastes.h>
#include "../headers/pragma_twice.h"
#define PRAGMA_LIVE 1
#include "../headers/pragma_twice.h"

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
