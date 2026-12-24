w('f1_depth.c','''
// OK three links
void f1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL && n->next->next->next != NULL) { n->next->next->next->value = 1; }
}
// OK a local in the middle, chains around it
void f1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL && m->next != NULL && n->next->next->next != NULL) { m->next->next->value = 1; n->next->value = 2; }
}
// W the third is cut off and lost after a deep open
void f1c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL && n->next->next->next != NULL) { n->next->next->next->value = 1; n->next->next = NULL; }
}
''')
w('f2_calldeep.c','''
// W the tail handed over by itself, then again within the list
void f2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next != NULL) { n->next->next->value = 1; struct node *k = n->next->next; nodes_dispose(k); }
  nodes_dispose(n);
}
// OK
void f2b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next != NULL) { n->next->next->value = 1; struct node *k = n->next->next; n->next->next = NULL; nodes_dispose(k); }
  nodes_dispose(n);
}
// OK a tree, two levels on both sides
void f2c(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; }
  if (t->right != NULL) { t->right->value = 2; }
}
// W the right one replaced
void f2d(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; }
  if (t->right != NULL) { t->right->value = 2; t->right = NULL; }
}
''')
w('g1_written.c','''
// OK written unfolds and folds around a chain
void g1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  CERASTES_UNFOLD(cerastes_owns_block(n));
  struct node *m = n->next;
  if (m != NULL) {
    CERASTES_UNFOLD(cerastes_owns_block(m));
    n->next->value = 1;
    CERASTES_CHECK(m->value == 1);
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  CERASTES_FOLD(cerastes_owns_block(n));
}
// OK a switch over a written open node
void g1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  CERASTES_UNFOLD(cerastes_owns_block(n));
  switch (n->value) { case 1: n->value = 2; break; default: break; }
  CERASTES_FOLD(cerastes_owns_block(n));
}
// OK an unset link behind a false flag, then a written unfold of another list (the read is never reached)
int g1e(struct node *o, bool have) CERASTES_REQUIRES(L(o) && o != NULL) CERASTES_ENSURES(r, L(o)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->value = 1;
  if (have) { n->next = NULL; }
  int v = have && n->next != NULL ? n->next->value : 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  free(n);
  return v;
}
// OK the same with a chain of two and a written fold of a list whose first node is open
int g1f(struct node *o, bool have) CERASTES_REQUIRES(L(o) && o != NULL) CERASTES_ENSURES(r, L(o)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->value = 1;
  if (have) { n->next = NULL; }
  o->value = 3;
  int v = have && n->next != NULL && n->next->next != NULL ? n->next->next->value : 0;
  CERASTES_FOLD(cerastes_owns_block(o));
  free(n);
  return v;
}
''')
w('i1_loopframe.c','''
// OK the head open before an ordinary loop that loads it
int i1a(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  if (s->head != NULL) { s->head->value = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) { struct node *p = s->head; c = p == NULL; i = i + 1; }
  if (s->head != NULL) { CERASTES_CHECK(s->head->value == 1); }
  return c;
}
// W
int i1b(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  if (s->head != NULL) { s->head->value = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) { struct node *p = s->head; c = p == NULL; i = i + 1; }
  if (s->head != NULL) { CERASTES_CHECK(s->head->value == 2); }
  return c;
}
// W the loop drops the open head
int i1c(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  if (s->head != NULL) { s->head->value = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) { s->head = NULL; i = i + 1; }
  return i;
}
''')
w('h1_forms.c','''
// W one past the node
int h1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL && n->value == 0) CERASTES_ENSURES(r, L(n)) { return n->next[1].value; }
''')
w('h2_forms.c','''
// OK spellings of one chain
int h2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if ((*n).next == NULL) { return 0; }
  (*n->next).value = 1; (*(*n).next).value = 3; n->next->value = 4;
  CERASTES_CHECK(n->next->value == 4);
  return n->next->value;
}
// W a null link behind sizeof is not read, the next one is
int h2c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int k = (int)sizeof(n->next->value);
  return k + (n->next->value > 0);
}
// W division by the value read through a chain
int h2d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  return 100 / n->next->value;
}
// W overflow
int h2e(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  return n->next->value++;
}
// OK const views
int h2f(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  const struct node *c = n;
  struct node *const k = n;
  if (c->next == NULL) { return 0; }
  return c->next->value > k->next->value;
}
// OK parameter reassigned
int h2g(struct stack *s, struct stack *q) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(q)) CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(q)) {
  struct stack *p = s;
  if (p->head != NULL) { p->head->value = 1; }
  p = q;
  if (p->head != NULL) { p->head->value = 2; }
  if (s->head != NULL) { CERASTES_CHECK(s->head->value == 1); }
  return 0;
}
''')
w('h3_struct_copy.c','''
// W a node copied over another one: two owners
void h3a(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n) && L(m)) {
  if (n->next != NULL) { m->value = 0; *n->next = *m; }
}
''')
w('h4_value_holder.c','''
// OK? a holder that is a local object
int h4a(void) {
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) { abort(); }
  h->next = NULL; h->value = 1;
  struct stack s;
  s.head = h;
  int v = s.head->value;
  nodes_touch(h);
  v = s.head->value;
  free(h);
  return v;
}
''')
w('h5_ptr_to_local.c','''
// OK? a pointer to a local holder
int h5a(void) {
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) { abort(); }
  h->next = NULL; h->value = 1;
  struct stack s;
  struct stack *p = &s;
  p->head = h;
  nodes_touch(h);
  int v = p->head->value;
  free(p->head);
  return v;
}
''')
w('h6_store_call.c','''
// OK? a call stored through a chain
void h6a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next->value = nodes_len(n->next); }
}
''')
w('h7_cast.c','''
struct other { CERASTES_OWNING struct node *next; int value; int extra; };
// W a cast between two structures
int h7a(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o) && o->next != NULL) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  return ((struct node *)o)->next->value;
}
''')
w('h8_other.c','''
struct other { int k; CERASTES_OWNING struct node *first; CERASTES_OWNING struct node *second; };
// OK two leaves of one holder
int h8a(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->second == NULL) { return 0; }
  o->first->value = 1; o->second->value = 2;
  CERASTES_CHECK(o->first->value == 1);
  return o->first->value;
}
// W one leaf put in both
int h8b(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->second != NULL) { return 0; }
  o->second = o->first; o->second->value = 2;
  return 0;
}
// OK the leaves swapped
int h8c(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->second == NULL) { return 0; }
  o->first->value = 1; o->second->value = 2;
  struct node *x = o->first; o->first = o->second; o->second = x;
  CERASTES_CHECK(o->first->value == 2);
  return 0;
}
// W a leaf freed, the other read
int h8d(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->first->next != NULL) { return 0; }
  free(o->first);
  return o->second->value;
}
''')
