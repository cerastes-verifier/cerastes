w('m1_atoms2.c','''
int node_get(struct node *p) CERASTES_REQUIRES(p != NULL && cerastes_reads(p->value)) CERASTES_ENSURES(r, cerastes_reads(p->value) && r == p->value) { return p->value; }
void node_set(struct node *p, int v) CERASTES_REQUIRES(p != NULL && cerastes_owns(p->value)) CERASTES_ENSURES(cerastes_owns(p->value) && p->value == v) { p->value = v; }
// OK a chain as the argument of a function that takes one member
int m1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  node_set(n->next, 4);
  CERASTES_CHECK(n->next->value == 4);
  return node_get(n->next);
}
// W a null link
int m1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) { return node_get(n->next); }
// W the value changed by the callee
int m1c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  n->next->value = 3;
  node_set(n->next, 4);
  CERASTES_CHECK(n->next->value == 3);
  return 0;
}
''')
w('m2_block.c','''
void node_free(struct node *p) CERASTES_REQUIRES(cerastes_owns_block(p)) { nodes_dispose(p->next); free(p); }
// OK? a link handed over to a function that takes the block
void m2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { struct node *m = n->next; n->next->value = 1; node_free(m); n->next = NULL; }
}
// W handed over twice
void m2b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL) { struct node *m = n->next; n->next->value = 1; node_free(m); }
  nodes_dispose(n);
}
''')
w('m3_stmt.c','''
// OK chains in several declarators, a conditional statement, a comma
int m3a(struct node *n, bool c) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  int a = n->next->value, b = n->next->value;
  c ? (void)(n->next->value = 1) : (void)(n->next->value = 2);
  CERASTES_CHECK(n->next->value == (c ? 1 : 2));
  CERASTES_CHECK(a == b);
  return a == b;
}
// W
int m3b(struct node *n, bool c) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  c ? (void)(n->next->value = 1) : (void)(n->next->value = 2);
  CERASTES_CHECK(n->next->value == 1);
  return 0;
}
// W the variable moves on in one declaration
int m3c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  int a = m == NULL ? 0 : n->next->next->value;
  nodes_dispose(n);
  return a;
}
''')
