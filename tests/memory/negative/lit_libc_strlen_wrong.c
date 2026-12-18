// expect: error postcondition @ L13
// mode: c23
// c-only: (question 160, orchestrator's decision) C++ folds strlen("literal") (refused, go-c1.md D5, M8); the test was `mode: c23, c++20` (pre-registered)
// twin: tests/memory/lit_libc_strlen.c
// Pins: strlen("Hello, world!") is claimed to be 12
// Pre-registered from record 0075 items 6 (i), 10 and 14 (Part C1), before any run: postcondition at the marked line
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
size_t hello(void)
    CERASTES_ENSURES(r, r == 12)
{
  return strlen("Hello, world!");  // <- here
}
