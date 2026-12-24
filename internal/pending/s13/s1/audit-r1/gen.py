import os
D='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s13/build/s13/s1/audit-r1/p/'
H='''#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) { (void)s; (void)r; }
'''
OPEN='struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();\n  struct record *mr = m->rec; if (mr == NULL) abort(); mr->id = 2;\n'
RQ='CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)'
FR='struct record *x = (struct record *)malloc(sizeof(struct record)); if (x == NULL) abort(); x->id = 1;\n'
P={}
# correct
P['c02_swapped']=H+f'void f(struct shelf *s) {RQ} CERASTES_ENSURES(cerastes_owns_block(s))\n{{ {OPEN}  {FR}  struct record *r = h->rec; h->rec = x; if (r == NULL) abort(); r->id = 7;\n  takes(s, r);\n  free(r);\n}}\n'
P['c03_null_payload']=H+f'void f(struct shelf *s) {RQ} CERASTES_ENSURES(cerastes_owns_block(s))\n{{ {OPEN}  {FR}  free(h->rec); h->rec = NULL;\n  takes(s, x);\n  free(x);\n}}\n'
P['c04_param_through']=H+f'''void f(struct shelf *s, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r) && s->entries != NULL) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r))
{{ {OPEN}  struct record *k = h->rec; if (k == NULL) abort(); k->id = 3; r->id = 4;
  takes(s, r);
}}
'''
I='''#include <cerastes.h>
#include <stdlib.h>
struct cell { CERASTES_OWNING struct cell *next; CERASTES_OWNING int *data; };
struct box { CERASTES_OWNING struct cell *head; };
'''
P['c05_int_taken_out']=I+'''int *g(struct box *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out) && *out == 4)
{ struct cell *h = s->head; struct cell *m = h->next; if (m == NULL) abort();
  int *e = m->data; if (e == NULL) abort(); *e = 2; int *d = h->data; if (d == NULL) abort();
  *d = 4; h->data = NULL;
  return d;
}
'''
T='''#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *a; CERASTES_OWNING struct record *b; CERASTES_OWNING int *k; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void takes2(struct shelf *s, struct record *r, int *q)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r) && cerastes_owns_block(q)) { (void)s; (void)r; (void)q; }
'''
OP2='struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();\n  struct record *mr = m->a; if (mr == NULL) abort(); mr->id = 2;\n'
FQ='  int *q = (int *)malloc(sizeof(int)); if (q == NULL) abort(); *q = 5;\n'
P['c01_two_payloads_two_sites']=T+f'void f(struct shelf *s) {RQ} CERASTES_ENSURES(cerastes_owns_block(s))\n{{ {OP2}  {FR}{FQ}  takes2(s, x, q);\n  free(x); free(q);\n}}\n'
P['x01_two_payloads_second']=T+f'void f(struct shelf *s) {RQ}\n{{ {OP2}{FQ}  struct record *r = h->b; if (r == NULL) abort(); r->id = 1;\n  takes2(s, r, q); /*ERR*/\n  abort();\n}}\n'
P['x02_two_sites_int']=T+f'void f(struct shelf *s) {RQ}\n{{ {OP2}  {FR}  int *q = h->k; if (q == NULL) abort(); *q = 5;\n  takes2(s, x, q); /*ERR*/\n  abort();\n}}\n'
L2='''struct entry2 { CERASTES_OWNING struct record *rec; int z; CERASTES_OWNING struct entry2 *nx; };
struct shelf2 { CERASTES_OWNING struct entry2 *top; };
void take3(struct shelf *s, struct shelf2 *t, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t) && cerastes_owns_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t) && cerastes_owns_block(r)) { (void)s; (void)t; (void)r; }
'''
RQ3='CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t) && s->entries != NULL && t->top != NULL)'
P['c06_other_node_type']=H+L2+f'void f(struct shelf *s, struct shelf2 *t) {RQ3} CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t))\n{{ {OPEN}  struct entry2 *g = t->top; struct record *r = g->rec; if (r == NULL) abort(); r->id = 1; g->rec = NULL; g->z = 3;\n  take3(s, t, r);\n  free(r);\n}}\n'
P['x03_second_list_root']=H+L2+f'void f(struct shelf *s, struct shelf2 *t) {RQ3}\n{{ {OPEN}  struct entry2 *g = t->top; struct record *r = g->rec; if (r == NULL) abort(); r->id = 1; g->z = 3;\n  take3(s, t, r); /*ERR*/\n  abort();\n}}\n'
W='''struct wrap { CERASTES_OWNING struct record *own; int z; };
void takew(struct shelf *s, struct wrap *w)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(w)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(w)) { (void)s; (void)w; }
'''
WN='struct wrap *w = (struct wrap *)malloc(sizeof(struct wrap)); if (w == NULL) abort(); w->z = 1;\n'
P['x04_wrapped_record_call']=H+W+f'void f(struct shelf *s) {RQ}\n{{ {OPEN}  {WN}  w->own = h->rec;\n  takew(s, w); /*ERR*/\n  abort();\n}}\n'
P['x05_wrapped_record_ret']=H+W+f'struct wrap *f(struct shelf *s) {RQ} CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))\n{{ {OPEN}  {WN}  w->own = h->rec;\n  return w; /*ERR*/\n}}\n'
P['x06_wrapped_second_ret']=H+W+f'struct wrap *f(struct shelf *s) {RQ} CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))\n{{ {OPEN}  {WN}  w->own = m->rec;\n  return w; /*ERR*/\n}}\n'
P['x16_param_stored']=H+f'''void f(struct shelf *s, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r) && s->entries != NULL) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r))
{{ {OPEN}  free(h->rec); h->rec = r;
}} /*ERR*/
'''
P['x17_null_site']=H+f'void f(struct shelf *s) {RQ}\n{{ {OPEN}  struct record *k = h->rec; if (k == NULL) abort(); k->id = 3;\n  takes(s, NULL); /*ERR*/\n  abort();\n}}\n'
P['x18_freed_site']=H+f'void f(struct shelf *s) {RQ}\n{{ {OPEN}  {FR}  struct record *k = h->rec; if (k == NULL) abort(); k->id = 3; free(x);\n  takes(s, x); /*ERR*/\n  abort();\n}}\n'
P['x19_root_freed_payload']=H+f'void f(struct shelf *s) {RQ}\n{{ {OPEN}  {FR}  free(h->rec);\n  takes(s, x); /*ERR*/\n  abort();\n}}\n'
P['x20_cond_payload']=H+f'struct record *f(struct shelf *s, int c) {RQ} CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))\n{{ {OPEN}  {FR}  if (c) {{ free(x); x = h->rec; if (x == NULL) abort(); }}\n  return x; /*ERR*/\n}}\n'
TR='''#include <cerastes.h>
#include <stdlib.h>
struct rec { int id; };
struct tn { CERASTES_OWNING struct tn *l; CERASTES_OWNING struct tn *r; CERASTES_OWNING struct rec *p; };
struct tree { CERASTES_OWNING struct tn *root; };
struct rec *f(struct tree *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->root != NULL) CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct tn *h = s->root; struct tn *m = h->r; if (m == NULL) abort(); m->l = NULL;
'''
P['x21_tree_ret']=TR+'  struct rec *x = h->p; if (x == NULL) abort(); x->id = 1;\n  return x; /*ERR*/\n}\n'
P['c21_tree_ret_ok']=TR+'  struct rec *x = h->p; if (x == NULL) abort(); x->id = 1; h->p = NULL;\n  return x;\n}\n'
MU='''#include <cerastes.h>
#include <stdlib.h>
struct rec { int id; };
struct B;
struct A { CERASTES_OWNING struct B *b; CERASTES_OWNING struct rec *p; };
struct B { CERASTES_OWNING struct A *a; int v; };
struct top { CERASTES_OWNING struct A *root; };
struct rec *f(struct top *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->root != NULL) CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{ struct A *h = s->root; struct B *m = h->b; if (m == NULL) abort(); m->v = 1;
'''
P['x22_mutual_ret']=MU+'  struct rec *x = h->p; if (x == NULL) abort(); x->id = 1;\n  return x; /*ERR*/\n}\n'
V='#include <vlibc/stdlib.h>\n#include <cerastes.h>\nstruct record { int id; };\nstruct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };\n'
P['s01_vlibc_payload_and_loop']=V+'''void take(struct entry *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void f(void)
{ struct entry *a = (struct entry *)malloc(sizeof *a); struct record *r = (struct record *)vlibc_malloc(sizeof *r);
  if (a == NULL || r == NULL) abort();
  a->next = NULL; a->rec = r; r->id = 1;
  take(a);
  abort();
}
struct entry *g(void) CERASTES_ENSURES(o, o == NULL || cerastes_owns_block(o))
{ struct entry *b = (struct entry *)vlibc_malloc(sizeof *b);
  if (b == NULL) abort();
  b->next = NULL; b->rec = NULL;
  return b;
}
void h(int k)
{ struct entry *c = (struct entry *)vlibc_malloc(sizeof *c);
  if (c == NULL) abort();
  c->next = NULL; c->rec = NULL;
  for (int i = 0; i < 3; ++i) CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c)) { (void)k; }
  abort();
}
'''
P['s02_vlibc_payload_site_ok']=V+'''struct shelf { CERASTES_OWNING struct entry *entries; };
void takev(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_vlibc_block(r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_vlibc_block(r)) { (void)s; (void)r; }
void f(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort();
  m->next = NULL; h->rec = NULL;
  struct record *r = (struct record *)vlibc_malloc(sizeof *r); if (r == NULL) abort(); r->id = 1;
  takev(s, r);
  abort();
}
'''
for n,t in P.items(): open(D+n+'.c','w').write(t)
print(len(P))
