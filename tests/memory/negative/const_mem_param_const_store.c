// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_param.c
// Pins: a by-value parameter of `const struct item` is frozen whole: a store into its plain member behind a cast is refused (audit ML)
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static int sum(const struct item s)
    CERASTES_REQUIRES(0 <= s.id && s.id <= 100 && 0 <= s.count && s.count <= 100)
    CERASTES_ENSURES(r, r == s.id + s.count)
{
  const int *q = &s.id;
  CERASTES_CHECK(*q == s.id);
  *(int *)&s.count = s.count;  // <- here
  return *q + s.count;
}

int main(void)
{
  struct item a = {4, 5};
  int t = sum(a);
  CERASTES_CHECK(t == 9 && a.id == 4);
  if (t != 9 || a.id != 4) {
    return 1;
  }
  return 0;
}
