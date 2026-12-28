// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_reads.c
// Pins: record 0078 item 11: `&p` of a `const` pointer that stands for a block is refused
// Pre-registered from record 0078 item 11, before any run of this file: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>

static const int N = 7;
static const int *const p = &N;

int main(void)
{
  const int *const *q = &p;  // <- here
  return q == NULL;
}
