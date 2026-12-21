// expect: error function-type @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_plain.c
// Pins: record 0076 item 5: an implementer that reads memory the type does not grant (`reads(*p)`)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int first(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  return *p;
}

int use(void)
{
  int (*f)(int *) = first;  // <- here
  return f != NULL;
}
