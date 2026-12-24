N='CERASTES_REQUIRES(L(n) && n != NULL)\n'
E='CERASTES_ENSURES(L(n))\n'
w('a1_same_stmt.c','''
// W old next lost
void a1w(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  n->next = m, n->next->value = 1;
}
// OK? (limit: the chain is read before the store)
void a1b(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { n->next = m, n->next->value = 1; } else { nodes_dispose(m); }
}
// OK m opened by a local first
void a1c(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { m->value = 0; n->next = m, n->next->value = 1; CERASTES_CHECK(m->value == 1); } else { nodes_dispose(m); }
}
// W wrong value after the store
void a1d(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { m->value = 0; n->next = m, n->next->value = 1; CERASTES_CHECK(m->value == 0); } else { nodes_dispose(m); }
}
// W old second node kept open and lost
void a1e(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { m->value = 0; n->next = m, n->next->value = 1; } else { nodes_dispose(m); }
}
// W old second node's value read through the new link
void a1f(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) {
  if (n->next != NULL) {
    struct node *o = n->next;
    o->value = 3; m->value = 4;
    n->next = m, n->next->value = 1;
    CERASTES_CHECK(o->value == 1);
    nodes_dispose(o);
  } else { nodes_dispose(m); }
  nodes_dispose(n);
}
// OK the same, right
void a1g(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) {
  if (n->next != NULL) {
    struct node *o = n->next;
    o->value = 3; m->value = 4;
    n->next = m, n->next->value = 1;
    CERASTES_CHECK(o->value == 3);
    nodes_dispose(o);
  } else { nodes_dispose(m); }
  nodes_dispose(n);
}
''')
w('a2_unseq.c','''
// W unsequenced (C) or wrong target
void a2a(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { m->value = 0; n->next = m; n->next->value = (n->next = NULL, 1); }  else { nodes_dispose(m); }
}
''')
w('a2_compound.c','''
// W the right side changes the link
void a2b(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { m->value = 0; n->next->value += (n->next = m, 1); }  else { nodes_dispose(m); }
}
''')
w('a3_cycles.c','''
// W cycle of two
void a3a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n; }
}
// W self loop of the second
void a3b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n->next; }
}
// W self loop of the third
void a3c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL && n->next->next->next == NULL) { n->next->next->next = n->next->next; }
}
// W the second node is lost
void a3d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next = n->next->next; }
}
// OK the second node is freed
void a3e(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { struct node *m = n->next; n->next = n->next->next; free(m); }
}
// W the cycle handed over to a call
void a3f(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n; }
  nodes_dispose(n);
}
// W the second handed over while the cycle stands, then the first
void a3g(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n; nodes_dispose(n->next); } else { nodes_dispose(n); }
}
// OK swap of the first two nodes
struct node *a3h(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(r)) {
  if (n->next == NULL) { return n; }
  struct node *m = n->next;
  n->next = n->next->next;
  m->next = n;
  return m;
}
// W swap that keeps a wrong root
struct node *a3i(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(r)) {
  if (n->next == NULL) { return n; }
  struct node *m = n->next;
  n->next = n->next->next;
  m->next = n;
  return n;
}
''')
w('a4_alias.c','''
// W m aliases n->next
void a4a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; n->next->value = 2; CERASTES_CHECK(m->value == 1); }
}
// OK
void a4b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; n->next->value = 2; CERASTES_CHECK(m->value == 2); }
}
// OK m closed when the chain opens it
void a4c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; CERASTES_CHECK(m->value == 2); }
}
// W m disposed of, then read through the chain
int a4d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; nodes_dispose(m); int v = n->next->value; free(n); return v; }
  free(n);
  return 0;
}
// W double dispose
void a4e(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; nodes_dispose(m); }
  nodes_dispose(n);
}
// OK two subtrees of one tree are distinct
void a4f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL) { t->left->value = 1; t->right->value = 2; CERASTES_CHECK(t->left->value == 1); }
}
// W
void a4g(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL) { t->left->value = 1; t->right->value = 2; CERASTES_CHECK(t->left->value == 2); }
}
// W both links to one node
void a4h(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right == NULL) { t->left->value = 1; t->right = t->left; t->right->value = 2; }
}
// W two levels, one node
void a4i(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->left->right != NULL && t->right->left == NULL) { t->right->left = t->left->right; t->right->left->value = 3; }
}
// OK moved over
void a4j(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->left->right != NULL && t->right->left == NULL) { t->right->left = t->left->right; t->left->right = NULL; t->right->left->value = 3; }
}
// OK two stacks
void a4k(struct stack *a, struct stack *b) CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b)) {
  a->head->value = 1; b->head->value = 2; CERASTES_CHECK(a->head->value == 1);
}
// W
void a4l(struct stack *a, struct stack *b) CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b)) {
  a->head->value = 1; b->head = a->head; b->head->value = 2;
}
// W the callee may change it
void a4m(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) {
    int x = n->next->value; nodes_touch(n);
    if (n->next != NULL) { CERASTES_CHECK(n->next->value == x); }
  }
}
// OK
void a4n(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { int x = n->next->value; n->value = 5; CERASTES_CHECK(n->next->value == x); }
}
''')
w('a4l_lists.c','''
// W m aliases n->next
void a4a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; n->next->value = 2; CERASTES_CHECK(m->value == 1); }
}
// OK
void a4b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; n->next->value = 2; CERASTES_CHECK(m->value == 2); }
}
// OK m closed when the chain opens it
void a4c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; CERASTES_CHECK(m->value == 2); }
}
// W m disposed of, then read through the chain
int a4d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; nodes_dispose(m); int v = n->next->value; free(n); return v; }
  free(n);
  return 0;
}
// W double dispose
void a4e(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; nodes_dispose(m); }
  nodes_dispose(n);
}
// OK two stacks
void a4k(struct stack *a, struct stack *b) CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b)) {
  a->head->value = 1; b->head->value = 2; CERASTES_CHECK(a->head->value == 1);
}
// W
void a4l(struct stack *a, struct stack *b) CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b)) {
  a->head->value = 1; b->head = a->head; b->head->value = 2;
}
// W the callee may change it
void a4m(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) {
    int x = n->next->value; nodes_touch(n);
    if (n->next != NULL) { CERASTES_CHECK(n->next->value == x); }
  }
}
// OK
void a4n(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { int x = n->next->value; n->value = 5; CERASTES_CHECK(n->next->value == x); }
}
''')
w('a4t_trees.c','''
// OK two subtrees of one tree are distinct
void a4f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL) { t->left->value = 1; t->right->value = 2; CERASTES_CHECK(t->left->value == 1); }
}
// W
void a4g(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL) { t->left->value = 1; t->right->value = 2; CERASTES_CHECK(t->left->value == 2); }
}
''')
w('a4u_trees.c','''
// W both links to one node
void a4h(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right == NULL) { t->left->value = 1; t->right = t->left; t->right->value = 2; }
}
// W two levels, one node
void a4i(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->left->right != NULL && t->right->left == NULL) { t->right->left = t->left->right; t->right->left->value = 3; }
}
// OK moved over
void a4j(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->left->right != NULL && t->right->left == NULL) { t->right->left = t->left->right; t->left->right = NULL; t->right->left->value = 3; }
}
''')
w('a5_free.c','''
// W the freed node is read through the link
int a5a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  int v = 0;
  if (n->next != NULL && n->next->next == NULL) { free(n->next); v = n->next->value; }
  free(n);
  return v;
}
// W the freed node's link is read
int a5b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  int v = 0;
  if (n->next != NULL && n->next->next != NULL) { struct node *r = n->next->next; free(n->next); v = n->next->next == r; nodes_dispose(r); }
  free(n);
  return v;
}
// W dangling link handed over
void a5c(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  if (t->left != NULL && t->left->left == NULL && t->left->right == NULL) { free(t->left); }
  tree_dispose(t);
}
// W the children of the freed one are lost
void a5d(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { free(t->left); t->left = NULL; }
}
// W one child is lost
void a5e(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->left->right == NULL) { free(t->left); t->left = NULL; }
}
// OK the child takes its parent's place
void a5f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->left->right == NULL) { struct tree *k = t->left->left; free(t->left); t->left = k; }
}
// W double free through the chain
void a5g(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  if (t->left != NULL && t->left->right == NULL && t->left->left == NULL) { free(t->left); free(t->left); t->left = NULL; }
  tree_dispose(t);
}
// W the root is freed, then the chain read
int a5h(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next; free(n); int v = n->next->value; nodes_dispose(m); return v;
}
// W the holder's head is freed and handed back
void a5i(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next == NULL) { free(s->head); }
}
// OK pop through the holder
void a5j(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL) { struct node *r = s->head->next; free(s->head); s->head = r; }
}
// W pop that loses the rest
void a5k(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL) { free(s->head); s->head = NULL; }
}
// W the holder is freed, its head read
int a5l(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) {
  struct node *h = s->head; free(s); int v = s->head->value; nodes_dispose(h); return v;
}
// OK free in a comma
void a5m(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { free(n->next), n->next = NULL; }
}
// W free in a comma, then read
void a5n(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { free(n->next), n->next->value = 1, n->next = NULL; }
}
''')
