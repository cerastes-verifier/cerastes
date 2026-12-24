for i,(n,e) in enumerate([('same','((struct node *)n->next)->value'),('const','((const struct node *)n->next)->value'),('volatile_no','((struct node *)(void *)n->next)->value'),('constconst','((struct node *)(const struct node *)n->next)->value')]):
    w('y%d_%s.c'%(i,n),'''
// OK a cast on the link
int y%da(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  return %s;
}
'''%(i,e))
