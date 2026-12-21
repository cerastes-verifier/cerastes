// expect: error function-type @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_declared_only.c
// Pins: record 0076 item 4, 5: a declared-only function whose contract needs more than the type gives
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int ext(int x)
    CERASTES_REQUIRES(x > 0);

int use(void)
{
  int (*p)(int) = ext;  // <- here
  return p(1);
}
