// expect: rejected cerastes-unsupported_declaration @ L11
// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_self_struct.c
// Pins: C9.9: a function type that takes or returns by value the structure it is a member of is refused (M8) (UNSURE: the tag, and whether the line is the member's)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct taken; typedef int take_fn(struct taken v); struct taken { take_fn *cb; };  // <- here
struct made; typedef struct made make_fn(void); struct made { make_fn *cb; };  // <- here

int use(void)
{
  [[maybe_unused]] struct taken a = {NULL};
  [[maybe_unused]] struct made b = {NULL};
  return 0;
}
