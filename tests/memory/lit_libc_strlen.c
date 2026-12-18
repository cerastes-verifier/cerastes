// expect: verified
// expect: native-ok
// mode: c23
// c-only: (question 160, orchestrator's decision) C++ folds strlen("literal") to a constant before the verifier sees a call, and that fold is refused (go-c1.md D5, M8); the test was `mode: c23, c++20` (pre-registered)
// Pins: vlibc's strlen with a literal argument: the trusted contract's atom is supplied from the literal (13)
// Pre-registered from record 0075 items 6 (i), 10 and 14 (Part C1), before any run: verifies in both modes
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
size_t hello(void)
    CERASTES_ENSURES(r, r == 13)
{
  return strlen("Hello, world!");
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  return strlen(&"Hello, world!"[10]);
}
