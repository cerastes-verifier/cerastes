// expect: rejected cerastes-unsupported_pragma @ tests/scalar/headers/pragma_named.h:L2
// mode: c23, c++20
// twin: tests/scalar/pragma_skipped_group_ok.c
// Pins: 0017, the amendment, item 3 (files are matched by identity, not by name): one header included by its name (the pragma skipped) and then by a second name, through `headers/..` (live). Matched by name, the skipped mark of the first name would exempt the live line. The front end does not fold the two names; a symbolic link would be a second name too, but the repository holds none (decision 0068 item 3). The report names the file by the name it was first included by (Part G's probe); the harness normalises the path, so which of the two names it is, and with it the matching by identity, is pinned by `PragmaSecondNameTests` in scripts/test_run_tests.py
// Pre-registered from record 0017 (the amendment of 2026-12-26) before the code
#include <cerastes.h>
#include "../headers/pragma_named.h"
#define PRAGMA_LIVE 1
#include "../headers/../headers/pragma_named.h"

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
