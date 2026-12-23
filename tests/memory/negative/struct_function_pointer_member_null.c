// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/struct_function_pointer_member.c
// Pins: record 0076 item 9: the call of a null member of the structure
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct F {
  int (*fn)(int);
  int d;
};

int use(void)
{
  struct F f = {NULL, 0};

  return f.fn(f.d);  // <- here
}
