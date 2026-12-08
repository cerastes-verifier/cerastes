// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 items 4, 5 and 12 (the plain-spelling twin of own_list_reject_vlibc_site_over_list.c, Audit C SF1): `cerastes_owns_block(s)` over a list holder and over a list node in a `requires` and an `ensures`: the site and the list closure under it are taken and handed back; nothing is read
// Pre-registered: record 0071 items 4, 5 and 12, before any run; verifies in both modes (UNSURE: a bodiless-in-effect function that only hands a holder or a node site back; own_list_borrow.c does it for the instance, the site forms are in own_list_call_stack_and_node.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void site_holder_plain(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)s;
}

void site_node_plain(struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(m))
    CERASTES_ENSURES(cerastes_owns_block(m))
{
  (void)m;
}
