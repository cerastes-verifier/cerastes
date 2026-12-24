R='CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 0 <= k)\n    CERASTES_ENSURES(r, cerastes_owns_block(s))'
I='  int v = 0;\n  int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= k)\n  CERASTES_DECREASES(k - i)\n'
w('n1_copy_inside.c','''
// OK? the page's advice: copy `s->head` into a local, in the loop
int n1a(struct stack *s, int k) '''+R+''' {
'''+I+'''  while (i < k) { struct node *h = s->head; v = h->value; i = i + 1; }
  return v;
}
''')
w('n2_copy_before.c','''
// OK? copy before the loop
int n2a(struct stack *s, int k) '''+R+''' {
  struct node *h = s->head;
'''+I+'''  while (i < k) { v = h->value; i = i + 1; }
  return v;
}
''')
w('n3_open_before.c','''
// OK? the head opened before the loop, then read in the loop through the holder
int n3a(struct stack *s, int k) '''+R+''' {
  int first = s->head->value;
'''+I+'''  while (i < k) { v = s->head->value; i = i + 1; }
  return v + (first > 0 ? 0 : 0);
}
''')
w('n4_value_before.c','''
// OK? the value read before the loop
int n4a(struct stack *s, int k) '''+R+''' {
  int first = s->head->value;
'''+I+'''  while (i < k) { v = first; i = i + 1; }
  return v;
}
''')
w('n5_held_local.c','''
// OK? the local's list held by the invariant
int n5a(struct stack *s, int k) '''+R+''' {
  struct node *h = s->head;
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(L(h) && h != NULL && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) { v = h->value; i = i + 1; }
  return v;
}
''')
