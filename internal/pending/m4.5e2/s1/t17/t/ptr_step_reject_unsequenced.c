// expect: rejected cerastes-unsequenced_modification @ L12
// expect: rejected cerastes-unsequenced_modification @ L18
// expect: rejected cerastes-unsequenced_modification @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_step_store.c
// Pins: 0065 item 6 and record 0039 item 3: *p++ = *p, p = p++ and *q++ + *q are rejected in both modes like their integer analogues (GCC's -Wsequence-point at -Wall in both modes, clang's -Wunsequenced in C; compiler cells c03, c28 and c26)
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>

int store_read(int *p)
{
  *p++ = *p;  // <- here
  return 0;
}

int self_assign(int *p)
{
  p = p++;  // <- here
  return 0;
}

int sum(int *p)
{
  int *q = p;
  return *q++ + *q;  // <- here
}
