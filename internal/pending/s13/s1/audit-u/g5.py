w('g2_flag_natural.c','''
// OK a second node linked only when `have`; read behind the same flag; then another list opened and closed by hand
int g2a(struct node *o, bool have) CERASTES_REQUIRES(L(o) && o != NULL) CERASTES_ENSURES(r, L(o)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->value = 1;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) { abort(); }
    m->next = NULL; m->value = 2;
    n->next = m;
  }
  int v = have && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) { free(m); }
  free(n);
  return v;
}
''')
w('j1_unset3.c','''
// W the link never written, three other lists and a tree held
int j1a(struct node *a, struct node *b, struct node *c, struct tree *t) CERASTES_REQUIRES(L(a) && L(b) && L(c) && L(t)) CERASTES_ENSURES(r, L(a) && L(b) && L(c) && L(t)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  int v = n->next->next->value;
  free(n);
  return v;
}
// OK behind a flag, all of them handed back
int j1b(struct node *a, struct node *b, struct node *c, bool have) CERASTES_REQUIRES(L(a) && L(b) && L(c)) CERASTES_ENSURES(r, L(a) && L(b) && L(c)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  if (have) { n->next = NULL; }
  int v = have && n->next != NULL && n->next->next != NULL ? n->next->next->value : 0;
  free(n);
  return v;
}
// W an unset link that is written through
void j1c(struct node *a) CERASTES_REQUIRES(L(a) && a != NULL) CERASTES_ENSURES(L(a)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->next->value = 5;
  free(n);
}
// W free of an unset link
void j1d(struct node *a) CERASTES_REQUIRES(L(a) && a != NULL) CERASTES_ENSURES(L(a)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  free(n->next);
  free(n);
}
''')
w('k1_payload.c','''
struct rec { int id; int k; };
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct rec *rec; int value; };
// OK a payload of the second node
int k1a(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL || n->next->rec == NULL) { return 0; }
  n->next->rec->id = 4;
  CERASTES_CHECK(n->next->rec->id == 4);
  return n->next->rec->id;
}
// W the payload freed and kept
void k1b(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->rec == NULL) { return; }
  free(n->next->rec);
}
// OK the payload freed and nulled
void k1c(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->rec == NULL) { return; }
  free(n->next->rec); n->next->rec = NULL;
}
// W the payload shared by two nodes
void k1d(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->rec == NULL || n->rec != NULL) { return; }
  n->rec = n->next->rec;
}
// W the node freed with its payload lost
void k1e(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->next != NULL) { return; }
  free(n->next); n->next = NULL;
}
// W a payload that may be null
int k1f(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  return n->next->rec->id;
}
''')
w('k2_mutual.c','''
struct kids;
struct dir { CERASTES_OWNING struct kids *kids; int value; };
struct kids { CERASTES_OWNING struct kids *next; CERASTES_OWNING struct dir *dir; };
// OK a mutual pair
int k2a(struct dir *d) CERASTES_REQUIRES(L(d) && d != NULL) CERASTES_ENSURES(r, L(d)) {
  if (d->kids == NULL || d->kids->dir == NULL) { return 0; }
  d->kids->dir->value = 4;
  CERASTES_CHECK(d->kids->dir->value == 4);
  return d->kids->dir->value;
}
// W the inner one made its own ancestor
void k2b(struct dir *d) CERASTES_REQUIRES(L(d) && d != NULL) CERASTES_ENSURES(L(d)) {
  if (d->kids == NULL || d->kids->dir != NULL) { return; }
  d->kids->dir = d;
}
// W the inner one lost
void k2c(struct dir *d) CERASTES_REQUIRES(L(d) && d != NULL) CERASTES_ENSURES(L(d)) {
  if (d->kids == NULL || d->kids->dir == NULL) { return; }
  d->kids->dir->value = 4; d->kids->dir = NULL;
}
''')
w('k3_ghost.c','''
// OK a ghost local reads through a chain
void k3a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) {
    CERASTES_GHOST(int g = n->next->value);
    n->value = 3;
    CERASTES_CHECK(n->next->value == g);
  }
}
// W
void k3b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) {
    CERASTES_GHOST(int g = n->next->value);
    n->next->value = 3;
    CERASTES_CHECK(n->next->value == g);
  }
}
''')
for v,(r,b) in {'l1':('free(t->left->right); t->left->right = NULL;',''),}.items():
    w('l1_goto.c','''
// OK a jump out after a chain was opened
int l1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n->next == NULL) { goto done; }
  v = n->next->value;
  if (v < 0) { goto done; }
  n->next->value = 0;
done:
  switch (n->value) { case 0: v = 1; break; default: break; }
  return v;
}
// W the second is lost on one path
int l1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n->next == NULL) { goto done; }
  v = n->next->value;
  if (v < 0) { n->next = NULL; goto done; }
  n->next->value = 0;
done:
  switch (n->value) { case 0: v = 1; break; default: break; }
  return v;
}
''')
