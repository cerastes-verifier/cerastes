// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 6, question 2267, the range form: a helper that holds a global array under a guard stores four int members and one long member at the growing index in a nest; the four int leaves are more than three of one scalar type and get no element line, the long leaf is counted apart and ga[0].l keeps its value
#include <cerastes.h>

struct Q {
  int a;
  int b;
  int c;
  int d;
  long l;
};

struct Q ga[2];

void h(int c)
    CERASTES_REQUIRES(c != 1 || cerastes_owns(ga))
{
  if (c == 1) {
    ga[0].a = 3;
    ga[0].l = 8;
    int i = 1;
    int n = 0;
    CERASTES_INVARIANT(0 <= n && n <= 1 && 1 <= i && i <= 2 && c == 1)
    CERASTES_DECREASES(1 - n)
    while (n < 1) {
      CERASTES_INVARIANT(1 <= i && i <= 2 && n == 0 && c == 1)
      CERASTES_DECREASES(2 - i)
      while (i < 2) {
        ga[i].a = 5;
        ga[i].b = 5;
        ga[i].c = 5;
        ga[i].d = 5;
        ga[i].l = 5;
        i++;
      }
      n++;
    }
    CERASTES_CHECK(ga[0].l == 8);
  }
}

int main(void)
{
  h(0);
  h(1);
  return 0;
}
