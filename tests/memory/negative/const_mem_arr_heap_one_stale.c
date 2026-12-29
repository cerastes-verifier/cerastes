// expect: error check @ L31
// c-only: C++ refuses a heap block of a structure with a `const` member
// twin: tests/memory/const_mem_arr_heap_one.c
// Pins: after the lend of a heap block of one, its owner writes `id` again and still claims the old value
// Record 0078 item 10 (clarified in session 6)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct item {
  const int id;
  int count;
};

static void count_one(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 1))
    CERASTES_ENSURES(cerastes_owns_range(p, 1))
{
  p[0].count = 2;
}

int main(void)
{
  struct item *b = malloc(sizeof(struct item));
  if (b == NULL)
    return 0;
  *(int *)&b->id = 1;
  b->count = 0;
  count_one(b);
  CERASTES_CHECK(b->id == 1);
  *(int *)&b->id = 5;
  CERASTES_CHECK(b->id == 1);  // <- here
  free(b);
  return 0;
}
