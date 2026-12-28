// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: a wrong value of the `const` member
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
  CERASTES_CHECK(sum == 3 && *q == 1 && a.id == 2 && a.count == 3);  // <- here
  if (sum != 3 || *q != 1 || a.id != 1 || a.count != 3) {
    return 1;
  }
  return 0;  // end
}
