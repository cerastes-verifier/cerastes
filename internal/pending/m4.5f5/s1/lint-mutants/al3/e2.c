// probe: a plain block site twice in a requires
#include <cerastes.h>
#include <stdlib.h>

struct account {
  int balance;
};

void account_twice(struct account *a, struct account *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a))
{
  (void)a;
  (void)b;
}
