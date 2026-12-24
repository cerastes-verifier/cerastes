import os
A=os.path.dirname(os.path.abspath(__file__))
src=open(os.path.join(A,'gen1.py')).read().split("P={}")[0]
exec(src.replace('__file__',"'%s/gen1.py'"%A))
Q={}
N='CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)'
Q['r01_return_value_deep.c']=LIST+f'''int f(struct node *n) {N} CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{{ struct node *m = n->next; if (m == NULL) return n->value;
  struct node *k = m->next; if (k == NULL) return m->value;
  k->value = 1;
  return k->value == m->value;
}}
'''
Q['r02_rec_walk.c']=LIST+'''int count(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{ if (n == NULL) return 0;
  struct node *m = n->next; if (m == NULL) return 1;
  struct node *k = m->next;
  int a = m->value;
  int c = count(k); (void)c;
  return a == 0;
}
'''
Q['r03_rec_walk_whole.c']=LIST+'''int count(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{ if (n == NULL) return 0;
  struct node *m = n->next; if (m == NULL) return 1;
  int a = m->value;
  int c = count(m); (void)c;
  return a == 0;
}
int bad(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{ if (n == NULL) return 0;
  struct node *m = n->next; if (m == NULL) return 1;
  int a = m->value;
  int c = bad(n); (void)c; // <- termination
  return a == 0;
}
'''
Q['r04_loop_no_progress.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{ CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *m = n->next;
    if (m == NULL) { free(n); n = m; }
    else { struct node *k = m->next; if (k != NULL) { k->value = 1; } n->value = 2; }
  }
}
'''
Q['r05_loop_swap_forever.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{ CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *m = n->next;
    if (m == NULL) { free(n); n = m; }
    else { struct node *k = m->next; m->next = n; n->next = k; n = m; }
  }
}
'''
Q['s01_two_new_result_site.c']=LIST+'''struct node *mk2(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{ struct node *a = malloc(sizeof *a); if (a == NULL) return NULL;
  struct node *b = malloc(sizeof *b); if (b == NULL) { free(a); return NULL; }
  a->next = b; b->next = NULL; a->value = 1; b->value = 2;
  return a;
}
struct node *mk2_wrong(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{ struct node *a = malloc(sizeof *a); if (a == NULL) return NULL;
  struct node *b = malloc(sizeof *b); if (b == NULL) { free(a); return NULL; }
  a->next = b; b->next = a; a->value = 1; b->value = 2;
  return a;
}
'''
Q['s02_stack_and_node_of_it_as_holder_leaf.c']=LIST+'''struct pair { CERASTES_OWNING struct node *a; CERASTES_OWNING struct node *b; };
void pn(struct pair *p, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_block(n)) { (void)p; (void)n; }
void f(struct pair *p) CERASTES_REQUIRES(cerastes_owns_block(p) && p->a != NULL && p->b != NULL)
{ struct node *x = p->a; struct node *y = p->b; struct node *y2 = y->next; if (y2 == NULL) abort();
  x->value = 1; y2->value = 3;
  pn(p, y2); // second node of the second leaf
  abort();
}
void g(struct pair *p, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_block(n) && p->a != NULL)
{ struct node *x = p->a; struct node *x2 = x->next; if (x2 == NULL) abort();
  struct node *t = n->next; if (t == NULL) abort(); t->value = 1;
  if (x2->next != NULL) abort();
  x2->next = t; // t below p->a and below n
  pn(p, n);
  abort();
}
'''
Q['s03_site_node_cycle.c']=LIST+'''void nn(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(n)) { (void)n; }
void f(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n))
{ struct node *m = n->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  if (k->next != NULL) abort();
  k->next = n;
  nn(n);
  abort();
}
'''
for n,t in Q.items():
    open(os.path.join(A,'q',n),'w').write(t)
