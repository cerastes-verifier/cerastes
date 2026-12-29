// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_static.c
// Pins: a store through a cast into a `static` local array's `id`
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};

int main(void)
{
  static struct item s[2] = {{1, 2}, {3, 4}};
  s[0].count = 5;
  *(int *)&s[0].id = 9;  // <- here
  return 0;
}
