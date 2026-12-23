// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_owns.c
// Pins: record 0076 item 9 (question 743 (a)): a global function pointer read with no atom of it: `permission` at the read
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*hook)(int);

int use(void)
{
  return hook != NULL;  // <- here
}
