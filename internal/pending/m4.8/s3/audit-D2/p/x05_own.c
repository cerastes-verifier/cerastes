#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; int id; };
struct s2 { CERASTES_OWNING struct node *list; CERASTES_OWNING int *x; };
struct rec { char name[16]; int id; };
struct srec { int id; };
struct ent { CERASTES_OWNING struct ent *next; CERASTES_OWNING struct rec *rec; }; //R
struct pent { CERASTES_OWNING struct pent *next; CERASTES_OWNING struct srec *rec; };
struct hold { struct stack *s; };
struct gg { int *p CERASTES_OWNING; };
struct stack gs; //R
struct item { CERASTES_OWNING int *a; int k; };
struct arrs { struct item v[2]; int n; }; //R
void o1(struct s2 *s) CERASTES_REQUIRES(cerastes_owns_block(s)) { } //R
void o2(struct pent *e) CERASTES_REQUIRES(cerastes_owns_block(e)) { } //R
void o3(void) { struct stack s; s.head = NULL; } //R
void o4(struct stack *s) CERASTES_REQUIRES(cerastes_owns(*s)) { } //R
void o5(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s->head)) { } //R
void o6(struct node *n CERASTES_OWNING) { } //R
void o7(void) { struct node *n CERASTES_OWNING = NULL; } //R
void o8(struct node *n, int *k) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(*k)) { } //R
void o9(struct node *n, int c) CERASTES_REQUIRES(c == 0 || cerastes_owns_block(n)) { } //R
void o10(struct stack s) { } //R
void o11(struct node *n);
struct node *ext(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)); //R
int o12(struct node *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h)) CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ struct node *p = h; struct node *found = NULL;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) { found = p; p = p->next; } //R
  return found != NULL; }
void o13(struct node **pp) CERASTES_REQUIRES(cerastes_owns(*pp) && (*pp == NULL || cerastes_owns_block(*pp))) { } //R
static int init = 3;
static CERASTES_OWNING int *go = &init; //R
void o14(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) { int *q = p; int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*q))
  do { *q = 1; } while (0); } //R
