// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_unchecked_ways_out.c
// Pins: the twin: a wrong value of `id` behind `reads_range` without a body
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

// Another unit defines it.
int total(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == p[0].id);

int main(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  int r = total(a);
  CERASTES_CHECK(r == 2);  // <- here
  return 0;
}
