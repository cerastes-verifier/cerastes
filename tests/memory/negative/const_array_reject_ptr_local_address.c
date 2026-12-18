// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a pointer local tied to K by its initializer whose address is taken (const int **pp = &p): the local could then be changed through pp, so the tie is not kept; refused at the local's initializer, unsupported_expression, by the encoder's own text (a pointer local whose address is taken, tied to the `const` array `K`: M8, record 0075 item 11)
// Pre-registered from record 0075 item 11 (c) (K2) (Audit C2's should-fix 6, probes m01_addr_taken_init.c, m02) (Part C2), before any run: rejected cerastes-unsupported_expression at the pointer local's initializer (where the encoder registers the tie and sees the address taken)
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  const int *p = K;  // <- here
  const int **pp = &p;
  const int *q = *pp;
  int v = q[1];
  CERASTES_CHECK(v == 3);
  return v - v;
}
