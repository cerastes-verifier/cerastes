// expect: error null-dereference @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_global_init.c
// Pins: R1: the element the short list left null is called
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop ops[3] = {inc, dec};

int main(void)
{
  return ops[2](1) == 7 && ops[0] != NULL && ops[1] != NULL;  // <- here
}
