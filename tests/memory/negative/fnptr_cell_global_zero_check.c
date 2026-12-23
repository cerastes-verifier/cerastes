// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_zero.c
// Pins: record 0076 item 9: a global without an initializer is null, not unknown, in `main`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int (*hook)(int);

int main(void)
{
  CERASTES_CHECK(hook != NULL);  // <- here
  return hook == NULL;
}
