// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: `check(false)` at the end of `main`: the facts about the frozen member are consistent
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int main(void)
{
  struct item a = {1, 2};
  const int *q = &a.id;
  int sum = a.id + a.count;
  a.count++;
  CERASTES_CHECK(sum == 3 && *q == 1 && a.id == 1 && a.count == 3);
  if (sum != 3 || *q != 1 || a.id != 1 || a.count != 3) {
    return 1;
  }
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
