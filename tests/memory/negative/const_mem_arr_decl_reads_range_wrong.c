// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_decl_reads_range.c
// Pins: a value of an `id` that the callee does not know
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(cerastes_reads_range(p, 2) && p[0].id == 1)
{
  (void)p;
}  // <- here
