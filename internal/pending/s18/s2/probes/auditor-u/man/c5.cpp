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

struct obj {
  CERASTES_OWNING struct node *head;
  int size;
  int top(int have)
    CERASTES_REQUIRES(cerastes_owns_block(this))
    CERASTES_ENSURES(r, cerastes_owns_block(this))
  {
    int v = have && head != nullptr && head->value > 0;
    return v;
  }
};
