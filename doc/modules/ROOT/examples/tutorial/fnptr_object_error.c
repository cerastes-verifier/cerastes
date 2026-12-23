// expect: error function-type:postcondition @ L38
// mode: c23, c++20
// `add_bonus` does not promise that the balance is not lowered, which `action_fn` promises to its callers.
// Derived from fnptr_object.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

struct account {
  int balance;
};

// An action may change the account, but it never lowers the balance.
typedef void action_fn(struct account *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && 0 <= a->balance && a->balance <= 1000)
    CERASTES_ENSURES(cerastes_owns(*a) && a->balance >= cerastes_old(a->balance));

void run_action(struct account *a, action_fn *action)
    CERASTES_REQUIRES(action != NULL)
    CERASTES_REQUIRES(cerastes_owns(*a) && 0 <= a->balance && a->balance <= 1000)
    CERASTES_ENSURES(cerastes_owns(*a) && a->balance >= cerastes_old(a->balance))
{
  action(a);
}

void add_bonus(struct account *a)
    CERASTES_REQUIRES(cerastes_owns(*a) && 0 <= a->balance && a->balance <= 1000)
    CERASTES_ENSURES(cerastes_owns(*a))
{
  if (a->balance < 500) {
    a->balance += 10;
  }
}

int main(void)
{
  struct account acc = {100};
  run_action(&acc, add_bonus);
  CERASTES_CHECK(acc.balance >= 100);
  return 0;
}
// end::source[]
