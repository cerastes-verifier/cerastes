// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/loop_static_struct_array.c
// Pins: a `static` structure with an array member read in a loop (E18, record 0085 item 1): the structure key is a liveness-only place, the array is a range place whose values the loop keeps; the loop writes the element and the check asks for the value it had before
#include <cerastes.h>

struct box {
  int n[2];
};

int sum(void)
{
  static struct box B;
  int x = B.n[1];
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(i >= 0 && i <= 2 && s >= 0 && s <= i)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    if (B.n[i] == 1) {
      s = s + 1;
    }
    B.n[1] = 5;
    i = i + 1;
  }
  CERASTES_CHECK(B.n[1] == x);
  return s + (x - x);
}

int main(void)
{
  int r = sum();
  return r - r;
}
