// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 6, compound assignment, `++` and `--` on `n->value` (a store used as an expression and a load of the same cell in one statement): `n->value &= 7;` and `n->value |= 1;` are each the first use of `n` in their function (no overflow row for those operators); `n->value = 0, n->value++;` and `n->value = 0, --n->value;` bound the cell inside the one statement (the unfold stands before the statement), since `++` and `--` of a cell the function has not yet seen overflow (see the `_incr_fails` and `_decr_fails` twins)
// Pre-registered from record 0071 item 6 (Audit B, SF1), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_and(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value &= 7;
  CERASTES_CHECK(0 <= n->value && n->value <= 7);
}

void node_or(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value |= 1;
  CERASTES_CHECK((n->value & 1) == 1);
}

void node_incr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value = 0, n->value++;
  CERASTES_CHECK(n->value == 1);
}

void node_decr(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  n->value = 0, --n->value;
  CERASTES_CHECK(n->value == -1);
}
