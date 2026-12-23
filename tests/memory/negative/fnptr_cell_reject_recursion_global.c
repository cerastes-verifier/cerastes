// expect: rejected cerastes-function_pointer_recursion @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 item 7: a static initializer is a conversion site of a cycle edge: the cycle through the global is refused at the declaration
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int self(int x);

static int (*hook)(int) = self;  // <- here

static int self(int x)
    CERASTES_REQUIRES(cerastes_reads(hook))
    CERASTES_ENSURES(r, cerastes_reads(hook))
{
  if (x > 0 && hook != NULL) {
    return hook(x - 1);
  }
  return 0;
}

int main(void)
{
  return self(3);
}
