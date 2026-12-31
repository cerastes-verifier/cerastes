// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/loop_below_three_members.c
// Pins: record 0085 item 6, question 2267 (the owner's answer (b)), a FALSE ALARM that stays: four int members are written at the growing index, more than three leaves of one scalar type, so the int members get no element line and v[0].a, which is never written, is not kept; the long member is counted apart, so v[0].l is kept. A written quantified invariant is the way out
#include <cerastes.h>

struct F {
  int a;
  int b;
  int c;
  int d;
  long l;
};

int tail(void)
{
  struct F v[2] = {{1, 2, 3, 4, 5}, {6, 7, 8, 9, 10}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    v[i].a = 10;
    v[i].b = 11;
    v[i].c = 12;
    v[i].d = 13;
    v[i].l = 14;
    i++;
  }
  CERASTES_CHECK(v[0].l == 5);
  CERASTES_CHECK(v[0].a == 1);  // <- here
  return v[0].a * 0;
}

int main(void)
{
  return tail();
}
