// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_leaves.c
// Pins: M8: an owning member in a `const` structure
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct own {
  CERASTES_OWNING int *p;
};

static const struct own O = {NULL};  // <- here

int main(void)
{
  return O.p == NULL;
}
