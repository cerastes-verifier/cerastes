// expect: error null-dereference @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_struct.c
// Pins: record 0076 item 9: a member of a global structure without an initializer is null: its call fails
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*up)(int);
  int k;
};

static struct ops empty;

int main(void)
{
  return empty.up(empty.k);  // <- here
}
