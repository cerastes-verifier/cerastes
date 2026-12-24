w('d6_for_node.c','''
// OK a node chain in the first clause of a loop over the list
int d6a(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n == NULL || n->next == NULL) { nodes_dispose(n); return 0; }
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  for (c = n->next->value == 1; n != NULL; ) { struct node *q = n->next; free(n); n = q; }
  return c;
}
// W the same, the second node cut off in the first clause
int d6b(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n == NULL || n->next == NULL) { nodes_dispose(n); return 0; }
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  for (c = n->next->value == 1, n->next = NULL; n != NULL; ) { struct node *q = n->next; free(n); n = q; }
  return c;
}
''')
w('x1_method.cpp','''
struct st2 { CERASTES_OWNING struct node *head;
  int top() CERASTES_REQUIRES(head != nullptr) { return head->value; }
};
// OK? a C++ reference to a holder
int x1a(st2 &s) CERASTES_REQUIRES(s.head != nullptr) { return s.head->value; }
''')
w('x2_nullptr.cpp','''
// OK C++ spellings
int x2a(node *n) CERASTES_REQUIRES(L(n) && n != nullptr) CERASTES_ENSURES(r, L(n)) {
  if (n->next == nullptr) { return 0; }
  auto *m = n->next;
  n->next->value = 4;
  const node *c = m;
  CERASTES_CHECK(c->value == 4);
  if (bool b = n->next->value > 3; b) { return 1; }
  return static_cast<const node *>(n->next)->value;
}
''')
w('x3_cpp.cpp','''
// OK C++ spellings
int x3a(node *n) CERASTES_REQUIRES(L(n) && n != nullptr) CERASTES_ENSURES(r, L(n)) {
  if (n->next == nullptr) { return 0; }
  auto *m = n->next;
  n->next->value = 4;
  CERASTES_CHECK(m->value == 4);
  return static_cast<const node *>(n->next)->value;
}
''')
