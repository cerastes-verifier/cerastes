// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/loop_below_three_members.c
// Pins: record 0085 item 6, question 2267: with the element lines of three int members in place, a check of v[1].c, which the loop wrote (v[1] is at the index's entry value, not below it), is reported
#include <cerastes.h>

struct T {
  int a;
  int b;
  int c;
};

int tail(void)
{
  struct T v[3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].a = 10;
    v[i].b = 11;
    v[i].c = 12;
    i++;
  }
  CERASTES_CHECK(v[1].c == 6);  // <- here
  return v[0].a * 0;
}

int main(void)
{
  return tail();
}
