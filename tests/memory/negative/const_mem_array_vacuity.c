// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/const_mem_array.c
// Pins: `check(false)` at the end of `main`
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[4];
  const char name[8];
  int n;
};

static int first(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && r == a[0])
{
  return a[0];
}

int main(void)
{
  struct rec r = {{1, 2, 3, 4}, {'a', 'b', 'c'}, 0};
  r.n = r.tag[2] + r.name[0];
  int t = first(r.tag);
  CERASTES_CHECK(t == 1 && r.tag[3] == 4 && r.name[1] == 'b' && r.name[3] == 0 && r.name[7] == 0);
  CERASTES_CHECK(r.n == 3 + 'a');
  if (t != 1 || r.tag[3] != 4 || r.name[1] != 'b' || r.name[7] != 0 || r.n != 3 + 'a') {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
