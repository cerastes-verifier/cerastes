// expect: error null-dereference @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_address.c
// Pins: record 0076 item 9: a write through `&hook` reaches the global
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int (*hook)(int) = inc;

static void clear(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == NULL)
{
  *pp = NULL;
}

int main(void)
{
  clear(&hook);
  return hook(1);  // <- here
}
