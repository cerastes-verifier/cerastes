// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_leaves.c
// Pins: M8: an array member of pointers (Part A)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

static int h;

struct table {
  int *p[2];
};

static const struct table T = {{&h, NULL}};  // <- here

int main(void)
{
  return T.p[1] == NULL;
}
