// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global_blocks.c
// Pins: record 0078 item 11: the block's address behind a round trip through an integer is not the address as written (a cast other than one that adds or drops `const`)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration; UNSURE: the tag
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;
static const int *gp = (const int *)(size_t)&K;  // <- here

int main(void)
{
  return gp == NULL;
}
