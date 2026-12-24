#include <cerastes.h>
#include <cstdlib>
using std::abort; using std::malloc; using std::free;
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f()
{ node *a = static_cast<node*>(malloc(sizeof(node))); node *b = new node{nullptr, 2};
  if (a == nullptr) abort();
  a->next = b; a->value = 1;
  take(a);
  abort();
}
void g()
{ node *b = new node{nullptr, 2};
  take(b);
  abort();
}
