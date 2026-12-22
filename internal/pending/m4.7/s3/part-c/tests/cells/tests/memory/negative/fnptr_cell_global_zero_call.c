// expect: error null-dereference @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_zero.c
// Pins: record 0076 item 9: the known null of an uninitialized static-storage pointer: its call fails (the value is known, the condition picks the null arm)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*hook)(int);

int main(void)
{
  return hook != NULL ? 0 : hook(1);  // <- here
}
