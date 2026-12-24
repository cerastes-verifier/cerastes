w('d1_switch.c','''
// OK a switch opens the held variable, `continue` closes it
int d1a(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    struct node *next = n->next;
    switch (n->value) {
      case 0: free(n); n = next; continue;
      case 1: c = 1; break;
      default: break;
    }
    free(n); n = next;
  }
  return c;
}
// W the node is lost on one case
int d1b(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    struct node *next = n->next;
    switch (n->value) {
      case 0: n = next; continue;
      case 1: c = 1; break;
      default: break;
    }
    free(n); n = next;
  }
  return c;
}
// W no progress on one case
int d1c(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    struct node *next = n->next;
    switch (n->value) {
      case 0: continue;
      case 1: c = 1; break;
      default: break;
    }
    free(n); n = next;
  }
  return c;
}
// OK return out of a switch over a chain
struct node *d1d(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) {
      switch (n->next->value) {
        case 3: return n;
        default: break;
      }
    }
    struct node *next = n->next;
    free(n); n = next;
  }
  return NULL;
}
// W return of the second, the first lost
struct node *d1e(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) {
      switch (n->next->value) {
        case 3: return n->next;
        default: break;
      }
    }
    struct node *next = n->next;
    free(n); n = next;
  }
  return NULL;
}
// OK do-while(0) in the loop
int d1f(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    do {
      switch (n->value) { case 1: c = 1; break; default: c = 0; break; }
      if (n->next != NULL && n->next->value == 2) { c = 0; }
    } while (0);
    struct node *next = n->next; free(n); n = next;
  }
  return c;
}
// W a null link in a switch in the loop
int d1g(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    switch (n->next->value) { case 1: c = 1; break; default: c = 0; break; }
    struct node *next = n->next; free(n); n = next;
  }
  return c;
}
''')
w('d2_nested.c','''
// OK? the inner loop does not hold n
int d2a(struct node *n, int k) CERASTES_REQUIRES(L(n) && 0 <= k) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
    CERASTES_DECREASES(k - i)
    while (i < k) {
      switch (n->value) { case 1: c = 1; break; default: c = 0; break; }
      i = i + 1;
    }
    struct node *next = n->next; free(n); n = next;
  }
  return c;
}
''')
w('d2_two.c','''
// OK? a held and a not held variable in one switch
int d2b(struct node *n) CERASTES_REQUIRES(L(n)) {
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) { abort(); }
  m->next = NULL; m->value = 1;
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    switch (n->value == 1 ? m->value : 0) { case 1: c = 1; break; default: c = 0; break; }
    struct node *next = n->next; free(n); n = next;
  }
  free(m);
  return c;
}
''')
w('d2_two_held.c','''
// OK two held variables
int d2c(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && L(m)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && L(m) && 0 <= c && c <= 1)
  CERASTES_DECREASES(L(n))
  while (n != NULL) {
    if (m != NULL) {
      switch (n->value == 1 ? m->value : 0) { case 1: c = 1; break; default: c = 0; break; }
    }
    struct node *next = n->next; free(n); n = next;
  }
  nodes_dispose(m);
  return c;
}
// OK the outer loop holds m, the inner n; the switch in the inner opens n, m not
int d2d(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && L(m)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && L(m) && 0 <= c && c <= 1)
  CERASTES_DECREASES(L(m))
  while (m != NULL) {
    CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
    while (n != NULL) {
      switch (n->value) { case 1: c = 1; break; default: c = 0; break; }
      struct node *next = n->next; free(n); n = next;
    }
    struct node *q = m->next; free(m); m = q;
  }
  return c;
}
''')
w('d3_for.c','''
// OK the first clause reads through a holder
int d3a(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  int i;
  CERASTES_INVARIANT(0 <= c && c <= 1)
  CERASTES_DECREASES(i < 0 ? 0 : i)
  for (i = s->head->value; i > 0; i--) { c = 1; }
  return c;
}
// OK a declaration in the first clause
int d3b(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= c && c <= 1 && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (int lim = s->head->value > 0 ? 1 : 2; i < 3; i++) { c = lim > 1; }
  return c;
}
// OK a node chain in the first clause of a loop over the list
int d3c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL && n->next != NULL) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  for (c = n->next->value == 1; n != NULL; ) { struct node *q = n->next; free(n); n = q; }
  return c;
}
''')
w('d4_nested_for_holder.c','''
// OK? a holder chain in the first clause of an inner loop: not opened (limit), permission
int d4a(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  int j;
  int i;
  CERASTES_INVARIANT(0 <= j && j <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - j)
  for (j = 0; j < k; j++) {
    CERASTES_INVARIANT(0 <= c && c <= 1)
    CERASTES_DECREASES(i < 0 ? 0 : i)
    for (i = s->head->value; i > 0; i--) { c = 1; }
  }
  return c;
}
''')
w('d5_switch_in_case.c','''
// OK a switch behind a case label, each over a node
int d5a(struct node *n, int k) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int c = 0;
  switch (k) {
    case 0:
      switch (n->value) { case 1: c = 1; break; default: break; }
      break;
    case 1:
    case 2:
      if (n->next != NULL) {
        switch (n->next->value) { case 1: c = 2; break; default: n->next->value = 1; break; }
      }
      // fall through is not used
      break;
    default: break;
  }
  return c;
}
// W the switch reads a null link behind a label
int d5b(struct node *n, int k) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int c = 0;
  switch (k) {
    case 0:
    case 2:
      switch (n->next->value) { case 1: c = 2; break; default: break; }
      break;
    default: break;
  }
  return c;
}
// OK switch over a holder's chain
int d5c(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  switch (s->head->value) { case 1: s->head->value = 2; return s->head->value; default: return 0; }
}
// W the same with a wrong value
int d5d(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= 1) {
  switch (s->head->value) { case 1: s->head->value = 2; return s->head->value; default: return 0; }
}
''')
w('e1_calls.c','''
// OK dispose of a child after a chain was read
void e1a(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  int v = 0;
  if (t->left != NULL) { v = t->left->value; }
  tree_dispose(t->left);
  t->left = NULL;
  t->value = v;
}
// W then read through the dangling link
int e1b(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  int v = 0;
  if (t->left != NULL) { t->left->value = 1; tree_dispose(t->left); v = t->left->value; }
  tree_dispose(t->right); free(t);
  return v;
}
// W then hand over the whole
void e1c(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  if (t->left != NULL) { t->left->value = 1; tree_dispose(t->left); }
  tree_dispose(t);
}
// OK store the result, then a chain
void e1d(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->left->right != NULL) { t->left->right->value = 1; }
  t->left = tree_map(t->left);
  if (t->left != NULL) { t->left->value = 2; CERASTES_CHECK(t->left->value == 2); }
}
// W the result's link may be null
void e1e(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; t->left = tree_map(t->left); t->left->value = 2; }
}
// W the result dropped: the old child is still linked
void e1f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; struct tree *x = tree_map(t->left); if (x != NULL) { x->value = 3; } }
}
// OK a chain read again after the call gave the list back
int e1g(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n->next != NULL) { struct node *m = n->next; m->value = 1; nodes_touch(m); v = n->next->value; }
  return v;
}
// OK two declarators, the chain before and after the call
int e1h(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL && n->next != NULL) CERASTES_ENSURES(r, L(n)) {
  int a = n->next->value;
  int b = nodes_len(n);
  return a > b;
}
// OK push on the holder's list, then the chain
void e1i(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  s->head = nodes_push(s->head, 3);
  s->head->value = 4;
  if (s->head->next != NULL) { s->head->next->value = 5; }
  s->head = nodes_push(s->head, 3);
}
// W the list pushed on is lost
void e1j(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL) { s->head->value = 4; }
  s->head = nodes_push(NULL, 3);
}
// OK the opened holder handed to a call that takes the holder
void e1k_take(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) { s->head = nodes_push(s->head, 1); }
// OK
void e1k(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; }
  e1k_take(s);
  if (s->head != NULL) { s->head->value = 1; }
}
// W the open second node cut, then the holder handed over
void e1l(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; s->head->next = NULL; }
  e1k_take(s);
}
// W the open second node cut after the call
void e1m(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; }
  e1k_take(s);
  if (s->head != NULL) { s->head->next = NULL; }
}
''')
