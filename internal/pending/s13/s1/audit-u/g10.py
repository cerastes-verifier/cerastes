w('p1_tree_locals.c','''
// W the same as b3a with locals in place of the chain
void p1a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t != NULL) {
    struct tree *l = t->left;
    if (l != NULL) { struct tree *r = l->right; if (r != NULL) { r->value = 0; p1a(t); } }
  }
}
''')
w('p2_tree_chain_ok.c','''
// OK a chain of two links in a tree, no recursion
void p2a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t != NULL && t->left != NULL && t->left->right != NULL) { t->left->right->value = 0; }
}
''')
w('p3_tree_locals_ok.c','''
// OK the same with locals
void p3a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t != NULL) {
    struct tree *l = t->left;
    if (l != NULL) { struct tree *r = l->right; if (r != NULL) { r->value = 0; } }
  }
}
''')
