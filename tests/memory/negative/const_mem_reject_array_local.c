// expect: rejected cerastes-unsupported_declaration @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: a local array of structures with a `const` member that is not `const` (question 1546; S15 session 6)
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

int f(void)
{
  struct item a[2] = {{1, 2}, {3, 4}};  // <- here
  return a[0].id;
}
