#include <cerastes.h>
#include <stddef.h>

struct account { int balance; };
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
void nothing(struct account *a) CERASTES_REQUIRES(cerastes_reads(*a)) CERASTES_ENSURES(cerastes_reads(*a)) { (void)a; }
int main(void)
{
  struct account acc = {100};
  run_action(&acc, nothing);
  CERASTES_CHECK(acc.balance >= 100);
  return 0;
}
