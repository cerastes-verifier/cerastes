// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/const_mem_array.c
// Pins: `memset` over a `const char` array member asks for `write` of its range
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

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
  memset((char *)r.name, 0, 8);  // <- here
  CERASTES_CHECK(t == 1 && r.tag[3] == 4 && r.name[1] == 'b' && r.name[3] == 0 && r.name[7] == 0);
  CERASTES_CHECK(r.n == 3 + 'a');
  if (t != 1 || r.tag[3] != 4 || r.name[1] != 'b' || r.name[7] != 0 || r.n != 3 + 'a') {
    return 1;
  }
  return 0;  // end
}
