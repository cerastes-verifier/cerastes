// expect: rejected cerastes-unsupported_annotation @ L14
// c-only: C++ refuses the owning block first
// twin: tests/memory/const_mem_arr_unchecked_ways_out.c
// Pins: 1552 (a): the range of a counted `owning` parameter of a function without a body
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

// Another unit defines it.
void f_owning(CERASTES_OWNING_N(2) struct item *p);  // <- here

int ident(int a)
{
  return a;
}
