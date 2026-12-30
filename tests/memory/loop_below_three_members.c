// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6, question 2267: a loop that writes three int members at the growing index gets the element line for each of them, so all three of v[0] keep their values (at most three leaves of one scalar type)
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
  CERASTES_CHECK(v[0].a == 1);
  CERASTES_CHECK(v[0].b == 2);
  CERASTES_CHECK(v[0].c == 3);
  return v[0].a * 0;
}

int main(void)
{
  return tail();
}
