// expect: verified
// expect: native-ok
// mode: c23, c++20
// A loop invariant that names a structure with a const member: the loop keeps the const member while a pointer moves between two objects.
// tag::source[]
#include <cerastes.h>

struct account {
  const int number;
  int balance;
};

int main(void)
{
  struct account mine = {4711, 0};
  struct account yours = {4712, 0};
  struct account *c = &mine;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &mine || c == &yours) && 0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    c->balance = i;
    c = c == &mine ? &yours : &mine;
    i++;
  }
  CERASTES_CHECK(mine.number == 4711 && yours.number == 4712);
  return 0;
}
// end::source[]
