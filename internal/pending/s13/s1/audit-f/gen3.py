import os
A=os.path.dirname(os.path.abspath(__file__))
src=open(os.path.join(A,'gen1.py')).read().split("P={}")[0]
exec(src.replace('__file__',"'%s/gen1.py'"%A))
Q={}
N='CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)'
Q['e05_ordinary_loop_return.c']=LIST+'''int f(struct node *n, int rounds) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= rounds && n != NULL)
  CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{ struct node *m = n->next; if (m == NULL) return 0;
  struct node *k = m->next; if (k == NULL) return 0;
  k->value = 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) { if (i == 5) return 1; i++; }
  return 0;
}
'''
Q['e06_ordinary_loop_reads.c']=Q['e05_ordinary_loop_return.c'].replace('if (i == 5) return 1;','if (i == k->value) return 1;')
Q['e07_nested_loops.c']=LIST+'''int f(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{ int seen = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *m = n->next;
    if (m != NULL) {
      struct node *k = m->next;
      if (k != NULL) { k->value = 0; }
      int j = 0;
      CERASTES_INVARIANT(m == NULL || cerastes_owns_block(m))
      CERASTES_INVARIANT(0 <= j && j <= 4)
      CERASTES_DECREASES(4 - j)
      while (j < 4) { if (m != NULL) { m->value = j; struct node *z = m->next; if (z != NULL) { z->value = 1; if (j == 2) break; } } j++; }
    }
    free(n);
    n = m;
  }
  return seen;
}
'''
Q['g01_owns_beside.c']=LIST+f'''void setv(struct node *n, int *p) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(*p)) CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(*p)) {{ *p = 1; }}
void f(struct node *n) {N}
{{ struct node *m = n->next; if (m == NULL) abort();
  int *q = &m->value; setv(n, q);
  abort();
}}
'''
Q['g02_site_ints_beside.c']=LIST+'''void seti(struct stack *s, int *p) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(p)) { *p = 1; (void)s; }
void f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  int *q = &m->value; seti(s, q);
  abort();
}
'''
Q['g04_site_is_payload_type_of_root_node_site.c']=SHELF+'''/* a node by its block site: the site is the node, its payload is the other site */
void give(struct entry *e, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(r) && (e == NULL || cerastes_owns_block(e))) { (void)e; free(r); abort(); }
void f(struct entry *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct entry *m = n->next; if (m == NULL) abort();
  struct record *r = m->rec; if (r == NULL) abort(); r->id = 1;
  give(n, r);
  abort();
}
'''
VL=LIST.replace('#include <cerastes.h>\n#include <stdlib.h>\n','#include <vlibc/stdlib.h>\n#include <cerastes.h>\n')
Q['v01_vlibc_ok.c']=VL+'''void f(void)
{ int *w = (int *)vlibc_malloc(sizeof(int)); if (w != NULL) { *w = 1; vlibc_free(w); }
  struct node *a = (struct node *)malloc(sizeof *a); struct node *b = (struct node *)malloc(sizeof *b); struct node *c = (struct node *)malloc(sizeof *c);
  if (a == NULL || b == NULL || c == NULL) abort();
  a->next = b; b->next = c; c->next = NULL; a->value = 1; b->value = 2; c->value = 3;
  take(a);
  abort();
}
void g(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  k->value = 1; m->next = k->next; k->next = m; n->next = k;
  take(n);
  abort();
}
'''
Q['v02_vlibc_node_below.c']=VL+'''void f(void)
{ struct node *a = (struct node *)malloc(sizeof *a); struct node *b = (struct node *)vlibc_malloc(sizeof *b);
  if (a == NULL || b == NULL) abort();
  a->next = b; b->next = NULL; a->value = 1; b->value = 2;
  take(a);
  abort();
}
void g(void)
{ struct node *b = (struct node *)vlibc_malloc(sizeof *b);
  if (b == NULL) abort();
  b->next = NULL; b->value = 2;
  take(b);
  abort();
}
'''
Q['k01_cond_alias.c']=LIST+f'''void f(struct node *n, int c) {N}
{{ struct node *m = n->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  struct node *p = c ? m : k;
  p->value = 7;
  take(n);
  abort();
}}
'''
Q['k02_cond_alias_link.c']=LIST+f'''void f(struct node *n, int c) {N}
{{ struct node *m = n->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  k->value = 1;
  struct node *p = c ? m : k;
  n->next = p; // c == 0 drops m
  take(n);
  abort();
}}
int g(struct node *n, int c) {N} CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{{ struct node *m = n->next; if (m == NULL) return 0;
  struct node *k = m->next; if (k == NULL) return 0;
  k->value = 1;
  struct node *p = c ? m : k;
  n->next = p; // c == 0 drops m: leak
  return 1;
}}
'''
Q['o01_own_result_and_param.c']=LIST+'''struct node *split(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
  CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && (r == NULL || cerastes_owns_block(r)))
{ if (n == NULL) return NULL;
  struct node *m = n->next; if (m == NULL) return NULL;
  struct node *k = m->next;
  if (k != NULL) { k->value = 1; }
  m->next = NULL;
  return k;
}
struct node *split_bad(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
  CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && (r == NULL || cerastes_owns_block(r)))
{ if (n == NULL) return NULL;
  struct node *m = n->next; if (m == NULL) return NULL;
  struct node *k = m->next;
  if (k != NULL) { k->value = 1; }
  return k; // k is still in n's list
}
'''
Q['o02_ensures_reads_site.c']=LIST+'''struct node *cut(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(r) && r->next == NULL && r->value == 9 && s->head != NULL)
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  m->next = k->next; k->next = NULL; k->value = 9;
  return k;
}
struct node *cut_bad(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(r) && r->next == NULL && r->value == 9 && s->head != NULL)
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  if (k->next != NULL) abort();
  k->value = 9;
  return k; // still linked
}
'''
Q['o03_root_is_site_and_result.c']=LIST+'''struct node *head_of(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(r))
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort(); m->value = 1; h->value = 2;
  return h;
}
'''
Q['o04_node_site_child_payload.c']=SHELF+'''/* the site is a NODE; the root of the fold is its link; the record is the node's OWN payload */
struct record *f(struct entry *e) CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
  CERASTES_ENSURES(out, (e == NULL || cerastes_owns_block(e)) && (out == NULL || cerastes_owns_block(out)))
{ (void)e; return NULL; }
'''
for n,t in Q.items():
    open(os.path.join(A,'q',n),'w').write(t)
print(len(Q))
