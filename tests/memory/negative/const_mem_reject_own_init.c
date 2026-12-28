// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: a structure with a `const` member names itself in its own initializer (item 2)
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
int peek(const int *p)
    CERASTES_ENSURES(true);

int f(void)
{
  struct item a = {1, peek(&a.id)};  // <- here
  return a.count;
}
