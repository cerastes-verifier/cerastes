// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: an `extern const` structure without a definition
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

extern const struct point E;  // <- here

int main(void)
{
  return E.x;
}
