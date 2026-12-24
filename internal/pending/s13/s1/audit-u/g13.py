w('u1_two_parents.c','''
// W the left child put below the right one too
void u1a(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->right->left == NULL) { t->right->left = t->left; }
}
''')
w('u2_two_parents_list.c','''
struct two { CERASTES_OWNING struct node *a; CERASTES_OWNING struct node *b; };
// W the second node of one list put below the first of the other
void u2a(struct two *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->a != NULL && s->b != NULL && s->a->next != NULL && s->b->next == NULL) { s->b->next = s->a->next; s->b->next->value = 3; }
}
// OK moved over
void u2b(struct two *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->a != NULL && s->b != NULL && s->a->next != NULL && s->b->next == NULL) { s->b->next = s->a->next; s->a->next = NULL; s->b->next->value = 3; }
}
''')
