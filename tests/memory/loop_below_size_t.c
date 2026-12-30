// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6, question 2260: an index of type size_t, moved in the step of a for statement from 1, keeps v[0].x (the first clause of the for statement is outside the loop)
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int tail(void)
{
  struct P v[4] = {{0, 2}, {0, 4}, {0, 6}, {0, 8}};
  size_t i;
  CERASTES_INVARIANT(1U <= i && i <= 4U)
  CERASTES_DECREASES(4U - i)
  for (i = 1U; i < 4U; i++) {
    v[i].x = 7;
  }
  CERASTES_CHECK(v[0].x == 0);
  return v[0].x;
}

int main(void)
{
  return tail();
}
