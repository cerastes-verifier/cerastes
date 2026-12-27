// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_nested.c
// Pins: M8: an array member of `bool` (Part A, session 3)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct flags {
  bool on[2];
};

static const struct flags F = {{true, false}};  // <- here

int main(void)
{
  return F.on[0];
}
