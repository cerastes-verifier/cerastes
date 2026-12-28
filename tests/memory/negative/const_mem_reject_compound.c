// expect: rejected cerastes-unsupported_expression @ L16
// c-only: a compound literal is C only
// twin: tests/memory/const_mem_local_list.c
// Pins: `&(struct item){..}`: a hidden object with a `const` member (M8, record 0078 item 9)
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(void)
{
  const int *q = &(struct item){1, 2}.id;  // <- here
  return *q;
}
