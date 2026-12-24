w('t1_treerec.c','''
// W the recursion on the whole tree after a child was written through its link
void t1a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t != NULL && t->left != NULL) { t->left->value = 0; t1a(t); }
}
''')
w('t2_treerec.c','''
// W the same, only read
int t2a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(t)) {
  int v = 0;
  if (t != NULL && t->left != NULL) { v = t->left->value; t2a(t); }
  return v;
}
''')
w('t3_treerec.c','''
// W the recursion on a child after it was written (it ends: a false alarm is the listed limit)
void t3a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t == NULL) { return; }
  if (t->left != NULL) { t->left->value = 7; }
  t3a(t->left);
}
''')
w('e2_result.c','''
struct node *nodes_map(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r)) { return n; }
// W the result dropped while the old link stays
void e2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next->value = 1; struct node *x = nodes_map(n->next); if (x != NULL) { x->value = 3; } }
}
// W the result's link may be null
void e2b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next->value = 1; n->next = nodes_map(n->next); n->next->value = 2; }
}
// OK stored, tested, read through the chain
void e2c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL) { n->next->next->value = 1; }
  n->next = nodes_map(n->next);
  if (n->next != NULL) { n->next->value = 2; CERASTES_CHECK(n->next->value == 2); }
}
// W handed over, then the whole
void e2d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL) { n->next->value = 1; nodes_dispose(n->next); }
  nodes_dispose(n);
}
''')
