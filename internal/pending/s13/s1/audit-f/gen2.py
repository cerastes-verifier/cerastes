import os
import importlib.util
A=os.path.dirname(os.path.abspath(__file__))
src=open(os.path.join(A,'gen1.py')).read().split("P={}")[0]
exec(src.replace('__file__',"'%s/gen1.py'"%A))
Q={}
L2='''CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)'''
Q['e01_loop_entry_use_after.c']=LIST+f'''int f(struct node *n) {L2}
  CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{{ struct node *m = n->next; if (m == NULL) return 0;
  struct node *k = m->next; if (k == NULL) return 0;
  k->value = 1;
  int i = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ take(n); i++; }}
  return k->value; // <- permission: k is inside n's list again
}}
'''
Q['e02_loop_ret3.c']=LIST+f'''int f(struct node *n, int rounds) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= rounds)
  CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{{ int i = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) {{
    if (n != NULL) {{ struct node *m = n->next; if (m != NULL) {{ struct node *k = m->next;
      if (k != NULL) {{ k->value = i; if (i == 2) return 1; if (i == 3) break; if (i == 4) {{ i++; continue; }} }} }} }}
    i++;
  }}
  return 0;
}}
'''
Q['e03_loop_ret3_wrong.c']=Q['e02_loop_ret3.c'].replace('if (i == 2) return 1;','if (i == 2) { m->next = NULL; return 1; }')
Q['e04_loop_ret3_cycle.c']=Q['e02_loop_ret3.c'].replace('if (i == 3) break;','if (i == 3) { k->next = n; break; }')
Q['e05_ordinary_loop_return.c']=LIST+f'''int f(struct node *n, int rounds) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= rounds && n != NULL)
  CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{{ struct node *m = n->next; if (m == NULL) return 0;
  struct node *k = m->next; if (k == NULL) return 0;
  k->value = 1;
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  for (int i = 0; i < rounds; i++) {{ if (i == 5) return 1; }}
  return 0;
}}
'''
Q['e06_ordinary_loop_reads.c']=Q['e05_ordinary_loop_return.c'].replace('if (i == 5) return 1;','if (i == k->value) return 1;')
Q['e07_nested_loops_return.c']=LIST+f'''int f(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{{ int seen = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {{
    struct node *m = n->next;
    if (m != NULL) {{
      m->value = 0;
      CERASTES_INVARIANT(0 <= j && j <= 4)
      CERASTES_DECREASES(4 - j)
      for (int j = 0; j < 4; j++) {{ if (j == 3) {{ seen = 1; }} }}
    }}
    free(n);
    n = m;
  }}
  return seen;
}}
'''
Q['e08_loop_beside_site.c']=LIST+f'''void f(struct stack *s, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n))
  CERASTES_ENSURES(cerastes_owns_block(s))
{{ struct node *h = s->head;
  struct node *m = n->next;
  if (m != NULL) {{ m->value = 1; }}
  struct node *x = n;
  CERASTES_INVARIANT(x == NULL || cerastes_owns_block(x))
  while (x != NULL) {{ struct node *y = x->next; free(x); x = y; }}
  (void)h;
}}
'''
Q['p01_plain_ptr.c']=LIST+f'''int peek(struct stack *s, struct node *m) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(r, cerastes_owns_block(s)) {{ return m == NULL; }}
void f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  m->value = 1;
  int q = peek(s, m); (void)q;
  abort();
}}
'''
Q['p02_plain_ptr_first.c']=Q['p01_plain_ptr.c'].replace('peek(s, m);','peek(s, h);')
Q['p03_value_arg_second.c']=LIST+f'''void put(struct stack *s, int v) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {{ (void)s; (void)v; }}
void f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  put(s, m->value);
  abort();
}}
'''
Q['p04_int_ptr_into_node.c']=LIST+f'''int peek(struct stack *s, int *m) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(r, cerastes_owns_block(s)) {{ return m == NULL; }}
void f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  int *pv = &m->value;
  int q = peek(s, pv); (void)q;
  abort();
}}
'''
Q['p05_plain_ptr_compare_after.c']=LIST+f'''void f(struct node *n) {L2}
{{ struct node *m = n->next; if (m == NULL) abort();
  m->value = 1;
  take(n);
  if (m == NULL) abort();
  struct node *z = n->next;
  if (z == m) {{ abort(); }}
  abort();
}}
'''
Q['g01_owns_beside.c']=LIST+f'''void setv(struct node *n, int *p) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(p)) CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(p)) {{ *p = 1; }}
void f(struct node *n) {L2}
{{ struct node *m = n->next; if (m == NULL) abort();
  setv(n, &m->value);
  abort();
}}
'''
Q['g02_site_ints_beside.c']=LIST+f'''void seti(struct stack *s, int *p) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(p)) {{ *p = 1; (void)s; }}
void f(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  seti(s, &m->value);
  abort();
}}
'''
Q['g03_payload_int_ptr.c']=H+'''struct cell { CERASTES_OWNING struct cell *next; CERASTES_OWNING int *data; };
struct box { CERASTES_OWNING struct cell *head; };
void seti(struct box *s, int *p) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(p)) { *p = 1; (void)s; }
void f(struct box *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{ struct cell *h = s->head; struct cell *m = h->next; if (m == NULL) abort();
  int *d = m->data; if (d == NULL) abort();
  *d = 4;
  seti(s, d);
  abort();
}
int *g(struct box *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out) && *out == 4)
{ struct cell *h = s->head; struct cell *m = h->next; if (m == NULL) abort();
  int *d = m->data; if (d == NULL) abort();
  *d = 4;
  return d;
}
'''
Q['i01_unset_head_two_open.c']=LIST+f'''void drop(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {{ (void)s; }}
void f(struct node *n) {L2}
{{ struct node *m = n->next; if (m == NULL) abort(); m->value = 1;
  struct stack *s = malloc(sizeof *s); if (s == NULL) abort();
  drop(s);
  abort();
}}
'''
Q['i02_all_unset.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(sizeof *b); struct node *c = malloc(sizeof *c);
  if (a == NULL || b == NULL || c == NULL) abort();
  a->next = b; b->next = c;
  take(a);
  abort();
}
'''
Q['i03_dangling_and_unset.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(sizeof *b); struct node *c = malloc(sizeof *c);
  if (a == NULL || b == NULL || c == NULL) abort();
  a->next = b; b->next = c; a->value = 1;
  free(c);
  take(a);
  abort();
}
'''
Q['j01_three_links.c']=H+'''struct tri { CERASTES_OWNING struct tri *a; CERASTES_OWNING struct tri *b; CERASTES_OWNING struct tri *c; int v; };
void t3(struct tri *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void f(struct tri *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct tri *x = n->a; struct tri *y = n->b; struct tri *z = n->c;
  if (x == NULL || y == NULL || z == NULL) abort();
  x->v = 1; y->v = 2; z->v = 3;
  t3(n);
  abort();
}
'''
Q['j02_four_links.c']=H+'''struct tri { CERASTES_OWNING struct tri *a; CERASTES_OWNING struct tri *b; CERASTES_OWNING struct tri *c; CERASTES_OWNING struct tri *d; int v; };
void t3(struct tri *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void f(struct tri *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct tri *x = n->a; struct tri *y = n->d;
  if (x == NULL || y == NULL) abort();
  x->v = 1; y->v = 2;
  t3(n);
  abort();
}
'''
Q['j03_two_leaves_shared.c']=LIST+'''struct pair { CERASTES_OWNING struct node *a; CERASTES_OWNING struct node *b; };
void tp(struct pair *p) CERASTES_REQUIRES(cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(p)) { (void)p; }
void f(struct pair *p) CERASTES_REQUIRES(cerastes_owns_block(p) && p->a != NULL && p->b != NULL)
{ struct node *x = p->a; struct node *y = p->b;
  struct node *x2 = x->next; if (x2 == NULL) abort();
  if (x2->next != NULL) abort();
  x2->next = y; // y owned twice: under x2 and p->b
  tp(p);
  abort();
}
'''
Q['j04_two_leaves_shared_open.c']=Q['j03_two_leaves_shared.c'].replace('x2->next = y;','y->value = 1; x2->next = y;')
Q['j05_two_leaves_shared_rev.c']=Q['j03_two_leaves_shared.c'].replace('struct node *x = p->a; struct node *y = p->b;','struct node *x = p->b; struct node *y = p->a;')
Q['j06_swap_tails.c']=Q['j03_two_leaves_shared.c'].replace('''  struct node *x2 = x->next; if (x2 == NULL) abort();
  if (x2->next != NULL) abort();
  x2->next = y; // y owned twice: under x2 and p->b
''','''  struct node *x2 = x->next; struct node *y2 = y->next;
  if (x2 == NULL || y2 == NULL) abort();
  x2->value = 1; y2->value = 2;
  x->next = y2; y->next = x2;
''')
Q['m01_mutual.c']=H+'''struct folder;
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub; int size; };
struct folder { CERASTES_OWNING struct item *items; int id; };
void tf(struct folder *f) CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f)) CERASTES_ENSURES(f == NULL || cerastes_owns_block(f)) { (void)f; }
void ok(struct folder *f) CERASTES_REQUIRES((f == NULL || cerastes_owns_block(f)) && f != NULL)
{ struct item *i = f->items; if (i == NULL) abort();
  struct folder *g = i->sub; if (g == NULL) abort();
  struct item *j = g->items; if (j == NULL) abort();
  j->size = 1;
  tf(f);
  abort();
}
void cyc(struct folder *f) CERASTES_REQUIRES((f == NULL || cerastes_owns_block(f)) && f != NULL)
{ struct item *i = f->items; if (i == NULL) abort();
  if (i->sub != NULL) abort();
  i->sub = f;
  tf(f);
  abort();
}
void shared(struct folder *f) CERASTES_REQUIRES((f == NULL || cerastes_owns_block(f)) && f != NULL)
{ struct item *i = f->items; if (i == NULL) abort();
  struct item *j = i->next; if (j == NULL) abort();
  if (j->sub != NULL) abort();
  j->sub = i->sub;
  if (i->sub == NULL) abort();
  tf(f);
  abort();
}
'''
Q['n01_array_block_below.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(2 * sizeof *b);
  if (a == NULL || b == NULL) abort();
  b[0].next = NULL; b[0].value = 1; b[1].next = NULL; b[1].value = 2;
  a->next = b; a->value = 1;
  take(a);
  abort();
}
void g(void)
{ struct node *b = malloc(2 * sizeof *b);
  if (b == NULL) abort();
  b[0].next = NULL; b[0].value = 1; b[1].next = NULL; b[1].value = 2;
  take(b);
  abort();
}
'''
Q['n02_interior_below.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(2 * sizeof *b);
  if (a == NULL || b == NULL) abort();
  b[0].next = NULL; b[0].value = 1; b[1].next = NULL; b[1].value = 2;
  struct node *c = b + 1;
  struct node **pp = &a->next; *pp = c; a->value = 1;
  take(a);
  abort();
}
'''
Q['n03_calloc_below.c']=LIST+'''void f(void)
{ struct node *a = calloc(1, sizeof *a); struct node *b = calloc(1, sizeof *b);
  if (a == NULL || b == NULL) abort();
  a->next = b;
  take(a);
  abort();
}
'''
Q['n04_alias_store_local_below.c']=LIST+'''void f(void)
{ struct node *a = malloc(sizeof *a); struct node b;
  if (a == NULL) abort();
  b.next = NULL; b.value = 2; a->value = 1;
  struct node **pp = &a->next; *pp = &b;
  take(a);
  abort();
}
'''
Q['n05_param_foreign_below.c']=LIST+'''void f(struct node *q) CERASTES_REQUIRES(cerastes_owns(q))
  CERASTES_ENSURES(cerastes_owns(q))
{ struct node *a = malloc(sizeof *a);
  if (a == NULL) abort();
  a->value = 1;
  struct node **pp = &a->next; *pp = q;
  take(a);
  abort();
}
'''
CPP=LIST.replace('#include <stdlib.h>','#include <cstdlib>\nusing std::abort; using std::malloc; using std::free;')
Q['n06_new_below.cpp']=CPP+'''void f()
{ node *a = static_cast<node*>(malloc(sizeof(node))); node *b = new node{nullptr, 2};
  if (a == nullptr) abort();
  a->next = b; a->value = 1;
  take(a);
  abort();
}
void g()
{ node *b = new node{nullptr, 2};
  take(b);
  abort();
}
'''
Q['h01_after_caller.c']=LIST+f'''struct node *mk(int v) CERASTES_ENSURES(r, cerastes_owns_block(r) && r->next == NULL);
void f(void)
{{ struct node *a = mk(1); struct node *b = mk(2); struct node *c = mk(3);
  b->next = c; a->next = b;
  take(a);
  abort();
}}
struct node *mk(int v) {{ struct node *n = malloc(sizeof *n); if (n == NULL) abort(); n->next = NULL; n->value = v; return n; }}
'''
Q['c05_error_path_leak.c']=LIST+f'''int f(struct node *n) {L2}
  CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{{ struct node *a = malloc(sizeof *a); if (a == NULL) return 0;
  struct node *b = malloc(sizeof *b); if (b == NULL) return 0; // leaks a
  a->next = b; b->next = n->next; a->value = 1; b->value = 2; n->next = a;
  return 1;
}}
'''
Q['c06_null_stands_for_lost.c']=LIST+f'''void f(struct node *n) {L2}
  CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{{ struct node *m = n->next; if (m == NULL) return;
  struct node *k = m->next;
  m->next = NULL; n->next = NULL;
  (void)k;
}}
'''
for n,t in Q.items():
    open(os.path.join(A,'p',n),'w').write(t)
print(len(Q))
