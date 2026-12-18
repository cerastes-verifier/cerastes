// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a literal stored in a structure member (a pointer in memory): the literal read back from memory is not readable there; refused (M8). UNCERTAIN: tag and line (the initializer, or the member read)
// Pre-registered from record 0075 item 10 (M8: a string behind a pointer in memory) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>
struct named {
  const char *name;
};

int first(void)
{
  struct named n = {"abc"};  // <- here
  return n.name[0];
}
