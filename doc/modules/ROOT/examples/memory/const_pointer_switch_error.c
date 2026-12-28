// expect: error precondition @ L24
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/const_pointer_switch.c
// The same function called after current has moved to the other array: it requires current == small.
// tag::source[]
#include <cerastes.h>

static const int small[3] = {1, 2, 3};
static const int large[3] = {10, 20, 30};
static const int *current = small;

int second_of_small(void)
    CERASTES_REQUIRES(cerastes_reads(current) && current == small)
    CERASTES_ENSURES(r, cerastes_reads(current) && r == 2)
{
  return current[1];
}

int main(void)
{
  int a = second_of_small();
  const int *next = large;
  current = next;
  int b = second_of_small();
  return a + b - 4;
}
// end::source[]
