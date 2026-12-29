// expect: rejected cerastes-unsupported_annotation @ L13
// c-only: C++ refuses the owning block first
// twin: tests/memory/const_mem_arr_unchecked_ways_out.c
// Pins: a counted `cerastes_owning(n)` over elements with a `const` member stays refused with a body (question 1561; a heap block of several structures is M8)
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

void take(CERASTES_OWNING_N(2) struct item *p)
{
  if (p != NULL) {
    p[1].count = 1;
  }
}
