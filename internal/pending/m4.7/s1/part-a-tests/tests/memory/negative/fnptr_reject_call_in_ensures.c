// expect: rejected cerastes-call_in_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item 6: a call through a pointer in a contract
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: tag: `unsupported_expression` ("does not name a function") is possible
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int use(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == f(x) || r != 0)  // <- here
{
  return 1;
}
