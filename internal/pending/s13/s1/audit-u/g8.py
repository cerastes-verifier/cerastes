w('g3_unset_var.c','''
// OK the same with an unset VARIABLE (0071 item 6's own unfold, before S13)
int g3a(struct node *o, bool have) CERASTES_REQUIRES(L(o) && o != NULL) CERASTES_ENSURES(r, L(o)) {
  struct node *m;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) { abort(); }
    m->next = NULL; m->value = 2;
  }
  int v = have && m->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) { free(m); }
  return v;
}
''')
