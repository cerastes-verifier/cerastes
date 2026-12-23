// expect: rejected cerastes-unsupported_type @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 item 10 (C6): a global array of function pointers stays Part R's when a global pointer is accepted (UNSURE: the tag)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*table[2])(int);  // <- here

int main(void)
{
  return table[0] != NULL;
}
