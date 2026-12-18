// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23
// c-only: in C++ a const extern declaration is the same refusal; kept to C for one text
// twin: tests/memory/const_array_global_int.c
// Pins: M8: extern const int K[3]; with no definition in the unit (a read-only block with unknown values has no rows)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: rejected cerastes-unsupported_declaration at the declaration
#include <cerastes.h>
#include <stddef.h>
extern const int K[3];  // <- here

int f(void)
{
  return K[0];
}
