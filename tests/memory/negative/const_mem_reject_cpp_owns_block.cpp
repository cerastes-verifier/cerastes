// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// mode: c++20
// twin: tests/memory/const_mem_heap.c
// Pins: C++: `owns_block` over a type with a `const` member
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(struct item *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))  // <- here
    CERASTES_ENSURES(cerastes_owns_block(p))
{
  (void)p;
}
