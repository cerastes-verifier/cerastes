#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

struct st2 { CERASTES_OWNING struct node *head;
  int top() CERASTES_REQUIRES(head != nullptr) { return head->value; }
};
// OK? a C++ reference to a holder
int x1a(st2 &s) CERASTES_REQUIRES(s.head != nullptr) { return s.head->value; }
