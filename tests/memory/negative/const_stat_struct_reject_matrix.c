// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_nested.c
// Pins: M8: a matrix member
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct grid {
  int m[2][2];
};

static const struct grid G = {{{1, 2}, {3, 4}}};  // <- here

int main(void)
{
  return G.m[1][1];
}
