w('b1_loops.c','''
// W no progress, the chain is only written
void b1a(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) { if (n->next != NULL) { n->next->value = 0; } }
}
// W no progress, the chain is only read
void b1b(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n))
  while (n != NULL) { if (n->next != NULL) { c = n->next->value; } }
  (void)c;
}
// W the first two nodes are swapped for ever
void b1c(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) {
      struct node *m = n->next;
      n->next = n->next->next;
      m->next = n;
      n = m;
    } else { free(n); n = NULL; }
  }
}
// OK two nodes a round
void b1d(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next == NULL) { free(n); n = NULL; }
    else { struct node *r = n->next->next; free(n->next); free(n); n = r; }
  }
}
// OK drop a node, chain read first
void b1e(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) { c = n->next->value; }
    struct node *r = n->next; free(n); n = r;
  }
  (void)c;
}
''')
w('b2_loops2.c','''
// W the write into the rest gives a new list (a false alarm would be fine: it ends) -- marker W means an error is expected
void b2a(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) { n->next->value = 0; }
    struct node *r = n->next; free(n); n = r;
  }
}
// W the list grows by one each round
void b2b(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) { abort(); }
    m->value = 1;
    m->next = n->next;
    n->next = m;
    n->next->value = 2;
  }
}
// W one off, one on: the length stays
void b2c(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) { abort(); }
    int v = n->next != NULL ? n->next->value : 0;
    m->value = v;
    m->next = n->next;
    free(n);
    n = m;
  }
}
''')
w('b3_rec.c','''
// W the recursion on the whole tree
void b3a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t != NULL && t->left != NULL && t->left->right != NULL) { t->left->right->value = 0; b3a(t); }
}
// W the same, read only
int b3b(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(t)) {
  int v = 0;
  if (t != NULL && t->left != NULL && t->left->right != NULL) { v = t->left->right->value; b3b(t); }
  return v;
}
// W t->left made the parent of t, then the recursion on it
void b3c(struct tree *t) CERASTES_REQUIRES(L(t)) {
  if (t != NULL) {
    if (t->left != NULL) {
      struct tree *l = t->left;
      t->left = t->left->left;
      l->left = t;
      b3c(l);
    } else { tree_dispose(t); }
  }
}
// OK recursion on a grandchild that the chain opened the way to
void b3d(struct tree *t) CERASTES_REQUIRES(L(t)) {
  if (t != NULL) {
    if (t->left != NULL) {
      struct tree *g = t->left->right;
      t->left->right = NULL;
      b3d(g);
      tree_dispose(t);
    } else { tree_dispose(t); }
  }
}
// OK recursion on a child after a chain was read
int b3e(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(t)) {
  if (t == NULL) { return 0; }
  int v = t->left != NULL ? t->left->value : 0;
  b3e(t->left);
  return v;
}
// W recursion on a child after a grandchild was written (false alarm allowed)
void b3f(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t == NULL) { return; }
  if (t->left != NULL && t->left->right != NULL) { t->left->right->value = 7; }
  b3f(t->left);
}
''')
w('c1_guard.c','''
// OK a null holder behind a test
int c1a(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  return s->head != NULL && s->head->value > 0;
}
// W the head may be null
int c1b(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  return s->head->value;
}
// W a holder that the function does not own
int c1c(struct stack *s) { return s->head->value; }
// W a node that the function does not own
int c1d(struct node *n) { return n->next->value; }
// W an uninitialized node pointer
int c1e(void) { struct node *n; return n->next->value; }
// W an uninitialized holder pointer
int c1f(void) { struct stack *s; return s->head->value; }
// W a null holder
int c1g(void) { struct stack *s = NULL; return s->head->value; }
// W a null node
int c1h(void) { struct node *n = NULL; return n->next->value; }
// W the head was never written, two other lists held
int c1i(struct node *a, struct node *b) CERASTES_REQUIRES(L(a) && L(b)) CERASTES_ENSURES(r, L(a) && L(b)) {
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  int v = s->head->value;
  free(s);
  return v;
}
// OK the same behind a false flag, both lists handed back
int c1j(struct node *a, struct node *b, bool have) CERASTES_REQUIRES(L(a) && L(b)) CERASTES_ENSURES(r, L(a) && L(b)) {
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  struct node *h = NULL;
  if (have) { h = (struct node *)malloc(sizeof(struct node)); if (h == NULL) { abort(); } h->next = NULL; h->value = 3; s->head = h; }
  int v = have ? s->head->value : 0;
  if (have) { CERASTES_CHECK(v == 3); }
  if (have) { free(h); }
  free(s);
  return v;
}
// OK the same with a list whose nodes are read afterwards
int c1k(struct node *a, bool have) CERASTES_REQUIRES(L(a) && a != NULL) CERASTES_ENSURES(r, L(a)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  if (have) { n->next = NULL; }
  a->value = 4;
  int v = have && n->next != NULL && n->next->next != NULL ? n->next->next->value : 0;
  CERASTES_CHECK(a->value == 4);
  free(n);
  return v;
}
''')
w('c2_flagsite.c','''
// W behind a flag that can be true
int c1l(struct stack *s, bool have) CERASTES_REQUIRES(!have || cerastes_owns_block(s)) CERASTES_ENSURES(r, true) {
  return have ? s->head->value : 0;
}
''')
