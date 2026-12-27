// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_nested.c
// Pins: M8: an array member of an enumeration (Part A, session 3)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN };

struct flags {
  enum color c[2];
};

static const struct flags F = {{RED, GREEN}};  // <- here

int main(void)
{
  return F.c[0];
}
