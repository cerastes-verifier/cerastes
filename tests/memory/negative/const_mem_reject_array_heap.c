// expect: rejected cerastes-unsupported_expression @ L17
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_heap.c
// Pins: a heap view of two such structures (question 1546)
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

int f(void)
{
  struct item *p = (struct item *)malloc(2 * sizeof(struct item));  // <- here
  if (p == NULL) {
    return 0;
  }
  free(p);
  return 0;
}
