// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-unsupported_declaration @ L15
// c-only: `_Atomic` is C
// mode: c23
// twin: tests/memory/fnptr_cell_global_zero.c
// Pins: record 0076 item 9 (C6: as today): an `_Atomic` function-pointer global and member stay refused (UNSURE: the tags)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

[[maybe_unused]] static int (*_Atomic hook)(int);  // <- here

struct ops {
  int (*_Atomic cb)(int);  // <- here
};

int member(void)
{
  [[maybe_unused]] struct ops a;
  return 0;
}
