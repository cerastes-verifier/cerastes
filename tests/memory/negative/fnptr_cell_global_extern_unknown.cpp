// expect: error null-dereference @ L19
// mode: c++20
// twin: tests/memory/fnptr_cell_global_extern_init.c
// Pins: record 0076 item 9: record 0041 item 3: a C++ external is unknown in `main` though it has an initializer: its call needs a null test
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int (*hook)(int) = inc;

int main(void)
{
  return hook(1) > 0;  // <- here
}
