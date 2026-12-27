// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_loop_two.c
// Pins: two blocks are distinct cells: after the loop, `*p` claimed to equal `*q` fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A = 1;
static const int B = 2;

int main(void)
{
  const int *p = &A;
  const int *q = &B;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  CERASTES_CHECK(*p == *q);  // <- here
  return (*p - *p) + (*q - *q);
}
