// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 Not built: a marker on a global function pointer (UNSURE: the tag, as `reject_owning_global_function_pointer.c`)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_REF_TO_UNINIT void (*g)(void) = NULL;  // <- here

int main(void)
{
  return g != NULL;
}
