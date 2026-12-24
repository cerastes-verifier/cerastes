import os,sys
A=os.path.dirname(os.path.abspath(__file__))
H='#include <cerastes.h>\n#include <stdlib.h>\n'
LIST=H+'''struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
'''
TREE=H+'''struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
void taket(struct tree *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void twot(struct tree *a, struct tree *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
'''
SHELF=H+'''struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
void takee(struct entry *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
'''
P={}
def fix(name,body):
    if name.startswith(('a','b02','d')) and 'ret_' not in name:
        i=body.index('void f(')
        h,b=body[:i],body[i:]
        b=b.replace('return;','abort();').replace(' free(s);','')
        j=b.rindex('}')
        b=b[:j]+'  abort();\n}\n'
        return h+b
    return body
# 1. sharing / cycles
P['a01_shared_levels_lr.c']=TREE+'''void f(struct tree *t) CERASTES_REQUIRES(cerastes_owns_block(t))
{ struct tree *x = t->left; struct tree *y = t->right;
  if (x == NULL || y == NULL) abort();
  if (y->left != NULL) abort();
  y->left = x;
  taket(t); // sharing: x under t and y
}
'''
P['a02_shared_levels_rl.c']=TREE+'''void f(struct tree *t) CERASTES_REQUIRES(cerastes_owns_block(t))
{ struct tree *x = t->left; struct tree *y = t->right;
  if (x == NULL || y == NULL) abort();
  if (x->right != NULL) abort();
  x->right = y;
  taket(t); // sharing: y under t and x
}
'''
P['a03_shared_two_grandparents.c']=TREE+'''void f(struct tree *t) CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{ struct tree *x = t->left; struct tree *y = t->right;
  if (x == NULL || y == NULL) abort();
  struct tree *z = x->left;
  if (z == NULL || y->left != NULL) abort();
  z->value = 3;
  y->left = z;
  taket(t); // z open under x and y
}
'''
P['a04_cycle1.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k != NULL) return;
  m->next = m;
  take(n);
}
'''
P['a05_cycle3.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k == NULL) return;
  if (k->next != NULL) return;
  k->next = n;
  take(n);
}
'''
P['a06_cycle3_into_middle.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k == NULL) return;
  if (k->next != NULL) return;
  k->next = m;
  take(n);
}
'''
P['a07_two_reach.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k == NULL) return;
  k->value = 1;
  two(n, k);
}
'''
P['a08_two_reach_rev.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k == NULL) return;
  k->value = 1;
  two(k, n);
}
'''
P['a09_two_cross.c']=LIST+'''void f(struct node *a, struct node *b)
 CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)) && a != NULL && b != NULL)
{ struct node *x = a->next; struct node *y = b->next; if (x != NULL || y != NULL) return;
  a->next = b; b->next = a;
  two(a, b);
}
'''
P['a10_both_site_below3.c']=LIST+'''void f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  k->value = 1;
  both(s, k);
}
'''
P['a11_ret_site_below3.c']=LIST+'''struct node *f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(r))
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  k->value = 1;
  return k;
}
'''
P['a12_freed_below.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k == NULL) return;
  if (k->next != NULL) return;
  free(k);
  take(n);
}
'''
P['a13_unset_value_below.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(sizeof *b); struct node *c = malloc(sizeof *c);
  if (a == NULL || b == NULL || c == NULL) abort();
  a->next = b; b->next = c; c->next = NULL; a->value = 1; b->value = 2;
  take(a);
}
'''
P['a14_unset_next_below.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(sizeof *b); struct node *c = malloc(sizeof *c);
  if (a == NULL || b == NULL || c == NULL) abort();
  a->next = b; b->next = c; a->value = 1; b->value = 2; c->value = 3;
  take(a);
}
'''
P['a15_ok3new.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(sizeof *b); struct node *c = malloc(sizeof *c);
  if (a == NULL || b == NULL || c == NULL) abort();
  a->next = b; b->next = c; c->next = NULL; a->value = 1; b->value = 2; c->value = 3;
  take(a);
}
'''
P['a16_stack_node_below.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node b;
  if (a == NULL) abort();
  b.next = NULL; b.value = 2; a->next = &b; a->value = 1;
  take(a);
}
'''
P['a17_payload_shared2.c']=SHELF+'''void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct entry *k = m->next; if (k == NULL) abort();
  if (k->rec != NULL) abort();
  k->rec = h->rec;
  takee(h); free(s);
}
'''
P['a18_payload_freed2.c']=SHELF+'''void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct entry *k = m->next; if (k == NULL) abort();
  free(k->rec);
  takee(h); free(s);
}
'''
# root payload, second open: base = permission at held row; new = exit 3?
P['b01_root_payload_ret.c']=SHELF+'''struct record *f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  m->next = NULL;
  struct record *r = h->rec; if (r == NULL) abort();
  r->id = 1;
  return r;
}
'''
P['b02_root_payload_call.c']=SHELF+'''void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *q = m->rec; if (q == NULL) abort(); q->id = 2;
  struct record *r = h->rec; if (r == NULL) abort();
  r->id = 1;
  takes(s, r);
}
'''
P['b03_root_payload_ret_second_open.c']=SHELF+'''struct record *f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *q = m->rec; if (q == NULL) abort(); q->id = 2;
  struct record *r = h->rec; if (r == NULL) abort();
  r->id = 1;
  return r;
}
'''
P['b04_nested_payload_ret.c']=SHELF+'''struct record *f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *r = m->rec; if (r == NULL) abort();
  r->id = 1;
  return r;
}
'''
# leaks
P['c01_drop_below.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k == NULL) return;
  k->value = 1; m->next = NULL;
  take(n);
}
'''
P['c02_drop_middle.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
 CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next;
  n->next = k;
}
'''
P['c03_fold_then_drop.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(sizeof *b);
  if (a == NULL || b == NULL) abort();
  a->next = b; b->next = NULL; a->value = 1; b->value = 2;
  CERASTES_FOLD(cerastes_owns_block(b))
  CERASTES_FOLD(cerastes_owns_block(a))
}
'''
P['c04_keep_closed_rest.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  m->next = NULL;
  take(n);
}
'''
# feasibility
P['d01_check0_call.c']=LIST+'''void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next; if (k == NULL) return;
  k->value = 1;
  take(n);
  CERASTES_CHECK(0)
  take(n);
  CERASTES_CHECK(0)
}
'''
P['d02_check0_tree.c']=TREE+'''void f(struct tree *t) CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && t != NULL)
{ struct tree *x = t->left; struct tree *y = t->right;
  if (x == NULL || y == NULL) abort();
  x->value = 1; y->value = 2;
  taket(t);
  CERASTES_CHECK(0)
}
'''
P['d03_check0_two.c']=LIST+'''void f(struct node *a, struct node *b)
 CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)) && a != NULL && b != NULL)
{ struct node *x = a->next; struct node *y = b->next; if (x == NULL || y == NULL) abort();
  x->value = 1; y->value = 1;
  two(a, b);
  CERASTES_CHECK(0)
}
'''
P['d04_check0_shelf.c']=SHELF+'''void f(struct shelf *s, struct record *q) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(q) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  struct record *r = m->rec; if (r == NULL) abort(); r->id = 1;
  takes(s, q);
  CERASTES_CHECK(0)
}
'''
import inspect
for n,t in P.items():
    t=fix(n,t)
    open(os.path.join(A,'p',n),'w').write(t)
print(len(P))
