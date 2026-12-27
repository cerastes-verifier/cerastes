// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_nested.c
// Pins: M8: an array member of structures (Part A)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

struct pair {
  struct point p[2];
};

static const struct pair G = {{{1, 2}, {3, 4}}};  // <- here

int main(void)
{
  return G.p[1].x;
}
