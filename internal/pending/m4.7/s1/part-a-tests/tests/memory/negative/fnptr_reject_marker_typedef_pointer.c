// expect: rejected cerastes-unsupported_type @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_plain_types.c
// Pins: record 0076 item Not built (0042 item 4): a marker in the parameter list of a function type, used as a pointer (typedef of a pointer)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef void (*callback)(int *p CERASTES_MUST_INIT);

int use(callback f)  // <- here
{
  return f != NULL;
}
