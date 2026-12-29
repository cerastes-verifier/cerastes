// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_arr_tag.c
// Pins: a store through a cast into an element's own `const` array member
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int tag[2];
  int count;
};

int main(void)
{
  struct item a[2] = {{{1, 2}, 0}, {{3, 4}, 0}};
  *(int *)&a[1].tag[1] = 9;  // <- here
  return a[0].count;
}
