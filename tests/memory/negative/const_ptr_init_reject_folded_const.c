// expect: rejected cerastes-unsupported_type @ L12
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 and record 0084: the same for a `const` pointer, whose uses fold
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the declaration
// Corrected after the first run of the built code: a `const` pointer with a folded initializer keeps the old refusal of a pointer global
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int K2[3] = {7, 8, 9};
static const int *const p = (sizeof(int) == 4) ? K : K2;  // <- here

int main(void)
{
  return p[0] - 1;
}
