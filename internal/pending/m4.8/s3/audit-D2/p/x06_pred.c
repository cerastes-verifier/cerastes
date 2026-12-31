#include <cerastes.h>
#include <stdlib.h>
struct node { struct node *next; int value; };
struct tree { struct tree *left; struct tree *right; int value; };
struct cell { int x; };
CERASTES_PREDICATE bool cell(struct cell *c) { return cerastes_owns_block(c); }
CERASTES_PREDICATE bool nodes(struct node *n) { return n == NULL || (cerastes_owns_block(n) && nodes(n->next)); }
CERASTES_PREDICATE bool trees(struct tree *t) { return t == NULL || (cerastes_owns_block(t) && trees(t->left) && trees(t->right)); } //R
CERASTES_PREDICATE bool pos(struct cell *c) { return cerastes_owns_block(c) && c->x > 0; } //R
CERASTES_PREDICATE bool two(struct cell *c, int v) { return cerastes_owns_block(c); } //R
CERASTES_PURE int count(struct node *n) CERASTES_REQUIRES(nodes(n)) CERASTES_ENSURES(r, 0 <= r) { return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1); }
void p1(struct tree *t) CERASTES_REQUIRES(trees(t)) { }
void p2(struct cell *c) CERASTES_REQUIRES(pos(c)) { }
void p3(struct cell *c) CERASTES_REQUIRES(two(c, 1)) { }
void p4(struct cell *c, int *k) CERASTES_REQUIRES(cell(c) && cerastes_owns(*k)) CERASTES_ENSURES(cell(c)) { } //R
void p5(struct cell *c, int k) CERASTES_REQUIRES(k == 0 || cell(c)) { } //R
void p6(struct cell *c) CERASTES_REQUIRES(cell(c)); //R
int p7(struct node *n) CERASTES_REQUIRES(nodes(n) && cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value) == 0) CERASTES_ENSURES(nodes(n)) { return 1; } //R
void p8(void) { CERASTES_UNFOLD(nodes(NULL)); } //R
void p9(struct node *n) CERASTES_REQUIRES(nodes(n)) CERASTES_ENSURES(nodes(n)) { int x = 0; int *q = &x; *q = 1;
  CERASTES_INVARIANT(nodes(n) && count(n) >= 0) CERASTES_DECREASES(count(n))
  while (x > 5) { x = 0; } } //R
struct st { struct node *head; };
void p10(struct st *s) CERASTES_REQUIRES(cerastes_owns(*s) && nodes(s->head)) { } //R
void p11(struct node **n) CERASTES_REQUIRES(cerastes_reads(*n) && nodes(*n)) { } //R
void p12(struct node *a, struct node *b, struct node *c) CERASTES_REQUIRES(nodes(a) && nodes(b) && nodes(c)) CERASTES_ENSURES(nodes(a) && nodes(b) && nodes(c)) { }
