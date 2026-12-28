// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_reads.c
// Pins: record 0078 item 11: `(p + 1)->m` is not `p` as the operand of `->`: it keeps its refusal
// Pre-registered from record 0078 item 11, before any run of this file: rejected cerastes-unsupported_expression at the marked line
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a;
};

static const struct S V = {3};
static const struct S *const p = &V;

int main(void)
{
  int a = 0;
  a = (p + 1)->a;  // <- here
  return a;
}
