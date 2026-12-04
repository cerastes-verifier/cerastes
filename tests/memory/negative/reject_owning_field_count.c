// expect: rejected cerastes-unsupported_annotation @ L9
// mode: c23, c++20
// twin: tests/memory/owning_field_lifecycle.c
// Pins: 0055 item 2 (as reject_owning_global_count.c): owning(n), a count, on a field (sent to M8 by record 0065 items 1 and 22; earlier lifted by M4.5e2, record 0060 items 1 and 13, flip B: the message names M8)
// Pre-registered from record 0055 item 2: rejected unsupported_annotation at the field
#include <cerastes.h>

struct S {
  [[cerastes::owning(2)]] int *q;  // <- here
  int k;
};

int ident(int a)
{
  return a;
}
