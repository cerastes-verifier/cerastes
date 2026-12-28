// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_leaves.c
// Pins: a pointer member initialized with the address of another `const` object stays refused (M8, record 0078 items 5 and 11, question 1541)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct ref {
  const int *to;
};

static const int K = 1;
static const struct ref R = {&K};  // <- here

int main(void)
{
  return (int)sizeof R - (int)sizeof(const int *);
}
