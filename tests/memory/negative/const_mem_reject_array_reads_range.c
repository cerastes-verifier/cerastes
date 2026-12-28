// expect: rejected cerastes-unsupported_annotation @ L16
// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_local_list.c
// Pins: `reads_range` over elements with a `const` member (question 1546)
// Pre-registered from record 0078 item 10 (Part M), before any run: the tag and the line are the first run's to confirm
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

void f(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))  // <- here
    CERASTES_ENSURES(cerastes_reads_range(p, 2))
{
  (void)p;
}
