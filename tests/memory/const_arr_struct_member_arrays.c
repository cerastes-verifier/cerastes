// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: an element structure with one-dimensional array members of `bool`, an enumeration and pointers
// Pre-registered from record 0078 item 7 (Part A, "Clarified in session 3"), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

struct rec {
  bool on[2];
  enum color c[2];
  int *p[2];
};

static int x = 3;
static const struct rec T[2] = {{{true, false}, {BLUE}, {&x}}, {{false, true}, {GREEN, BLUE}, {&x, &x}}};

int flag(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 2)
    CERASTES_ENSURES(r, r == (T[i].on[j] ? 1 : 0))
{
  return T[i].on[j] ? 1 : 0;
}

int main(void)
{
  int a = flag(1, 1);
  CERASTES_CHECK(a == 1 && T[0].on[0] && !T[1].on[0]);
  CERASTES_CHECK(T[0].c[0] == BLUE && T[0].c[1] == RED && T[1].c[0] == GREEN && T[1].c[1] == BLUE);
  int *q0 = T[0].p[0];
  int *q1 = T[0].p[1];
  int *q2 = T[1].p[1];
  CERASTES_CHECK(q0 == &x && q1 == NULL && q2 == &x);
  *T[1].p[0] = 7;
  CERASTES_CHECK(x == 7);
  return (a - 1) + (x - 7) + (q0 != &x) + (q1 != NULL) + (q2 != &x);
}
