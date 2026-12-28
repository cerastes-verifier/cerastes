// expect: verified
// expect: native-ok
// mode: c23, c++20
// A structure with a const member: written by its initializer only; a function that owns the structure may write the other members.
// tag::source[]
#include <cerastes.h>

struct account {
  const int number;
  int balance;
};

void deposit(struct account *a, int amount)
    CERASTES_REQUIRES(cerastes_owns(*a) && amount >= 0 && a->balance <= 1000000 && amount <= 1000000)
    CERASTES_ENSURES(cerastes_owns(*a) && a->balance == cerastes_old(a->balance) + amount && a->number == cerastes_old(a->number))
{
  a->balance += amount;
}

int main(void)
{
  struct account mine = {4711, 0};
  deposit(&mine, 50);
  CERASTES_CHECK(mine.number == 4711 && mine.balance == 50);
  return 0;
}
// end::source[]
