// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_member_contract.c
// Pins: record 0076 item 2: ordering and a conversion of a member's value are refused as on a parameter
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

bool ordered(struct ops a, struct ops b)
{
  return a.cb < b.cb;  // <- here
}

bool truthy(struct ops a)
{
  return (long)a.cb != 0;  // <- here
}
