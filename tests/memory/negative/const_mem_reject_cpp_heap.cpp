// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L22
// mode: c++20
// twin: tests/memory/const_mem_heap.c
// Pins: C++: a structure with a `const` member in a heap block stays refused
// Pre-registered from record 0078 item 10 (Part M), before any run: UNSURE: the tag (`unsupported_declaration` or `_expression`) and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct item {
  const int id;
  int count;
};

int f(void)
{
  struct item *p = (struct item *)malloc(sizeof(struct item));  // <- here
  if (p == NULL) {
    return 0;
  }
  free(p);
  return 0;
}
