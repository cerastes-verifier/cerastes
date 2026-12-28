#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};

int constexprs(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  constexpr int c = 3;
  static constexpr int d = 0;
  const bool b = have;
  auto a = have;
  decltype(auto) z = 3L;
  int v = c && n->next != nullptr && n->next->value > 0;
  v = d || (n->next != nullptr && n->next->value > 0);
  v = b && n->next != nullptr && n->next->value > 0;
  v = a && n->next != nullptr && n->next->value > 0;
  v = z && n->next != nullptr && n->next->value > 0;
  v = have and not(n->next == nullptr or n->next->value > 0);
  v = have <= 0 ? 0 : have > c ? n->next != nullptr && n->next->value > 0 : 5;
  return v;
}
