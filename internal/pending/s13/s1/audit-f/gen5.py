import os
A=os.path.dirname(os.path.abspath(__file__))
src=open(os.path.join(A,'gen1.py')).read().split("P={}")[0]
exec(src.replace('__file__',"'%s/gen1.py'"%A))
Q={}
BASE=H+'''struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
'''
Q['w01_site_via_load.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; struct record *cur; };
void use(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(s->cur)) CERASTES_ENSURES(cerastes_owns_block(s)) { (void)s; abort(); }
'''
Q['w02_guarded_site.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; };
void use(struct shelf *s, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s) && (r == NULL || cerastes_owns_block(r))) CERASTES_ENSURES(cerastes_owns_block(s)) { (void)s; (void)r; abort(); }
'''
Q['w03_two_kinds_of_leaf.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; CERASTES_OWNING struct record *cur; };
void use(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) { (void)s; }
'''
Q['w04_owns_member_beside.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; };
void use(struct shelf *s, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns(*r)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns(*r)) { (void)s; r->id = 1; }
'''
Q['w05_reads_beside.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; };
int use(struct shelf *s, struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_reads(*r)) CERASTES_ENSURES(x, cerastes_owns_block(s) && cerastes_reads(*r)) { (void)s; return r->id; }
'''
Q['w06_owning_param.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; };
void use(struct shelf *s, CERASTES_OWNING struct record *r) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) { (void)s; free(r); }
'''
Q['w07_owning_result.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; };
CERASTES_OWNING struct record *use(struct shelf *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL) CERASTES_ENSURES(cerastes_owns_block(s))
{ struct entry *h = s->entries; struct entry *m = h->next; if (m == NULL) abort(); struct record *r = m->rec; if (r == NULL) abort(); r->id = 1; return r; }
'''
Q['w08_written_instance_and_site.c']=BASE+'''struct record *use(struct entry *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && cerastes_owns_block(r))
{ struct entry *m = n->next; if (m == NULL) abort(); struct record *r = m->rec; if (r == NULL) abort(); r->id = 1; return r; }
'''
Q['w09_user_pred_beside.c']=BASE+'''struct shelf { CERASTES_OWNING struct entry *entries; };
struct box { int a; struct record *r; };
[[cerastes::predicate]] bool boxed(struct box *b) { return cerastes_owns_block(b) && cerastes_owns_block(b->r); }
void use(struct shelf *s, struct box *b) CERASTES_REQUIRES(cerastes_owns_block(s) && boxed(b)) CERASTES_ENSURES(cerastes_owns_block(s) && boxed(b)) { (void)s; (void)b; }
'''
Q['l01_dll.c']=H+'''struct dn { CERASTES_OWNING struct dn *next; struct dn *prev; int v; };
void td(struct dn *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void ins(struct dn *n, int v) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{ struct dn *m = n->next;
  struct dn *x = (struct dn *)malloc(sizeof(struct dn)); if (x == NULL) return;
  x->v = v; x->next = m; x->prev = n; n->next = x; if (m != NULL) m->prev = x;
}
void ins_bad(struct dn *n, int v) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{ struct dn *m = n->next;
  struct dn *x = (struct dn *)malloc(sizeof(struct dn)); if (x == NULL) return;
  x->v = v; x->next = m; n->next = x; if (m != NULL) m->prev = x;
}
'''
os.makedirs(os.path.join(A,'w'),exist_ok=True)
for n,t in Q.items():
    open(os.path.join(A,'w',n),'w').write(t)
