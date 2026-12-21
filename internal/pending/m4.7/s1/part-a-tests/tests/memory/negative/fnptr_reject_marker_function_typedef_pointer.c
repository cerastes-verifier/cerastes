// expect: rejected cerastes-unsupported_type @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_plain_types.c
// Pins: record 0076 item Not built (0042 item 4): the same typedef of a function type, used as a pointer's type (a function DECLARED through it stays as 0042 has it: init_typedef.c)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void fn_t(int *p CERASTES_MUST_INIT);

int use(fn_t *f)  // <- here
{
  return f != NULL;
}
