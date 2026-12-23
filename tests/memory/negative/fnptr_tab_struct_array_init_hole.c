// expect: error null-dereference @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_struct_array_init.c
// Pins: S2: an automatic array of structures with a table member takes an initializer, as with a table of enumerations: the hole of the list is null
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct tab
{
  unop t[2];
};

int main(void)
{
  struct tab a[2] = {{{inc, NULL}}, {{NULL, inc}}};
  struct tab b = a[0];
  return b.t[1](1);  // <- here
}
