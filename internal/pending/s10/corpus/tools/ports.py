# Writes the ports of the Safe C programs. A line ending in //! is where the program goes wrong.
import os, sys
OUT = sys.argv[1]
INC = "#include <cerastes.h>\n#include <stddef.h>\n#include <stdlib.h>\n"
P = {}  # name -> (origin, what, code, extra_note)

def add(name, origin, what, code, note=""):
    assert name not in P, name
    P[name] = (origin, what, code, note)

BOX = INC + """
struct box { int *p CERASTES_OWNING; };
struct two { struct box a; struct box b; };

static void clr(struct box *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b->p == NULL)
{
  free(b->p);
  b->p = NULL;
}
static void put(struct box *b, int v)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b))
{
  int *n = (int *)malloc(sizeof(int));
  if (n != NULL) {
    *n = v;
  }
  clr(b);
  b->p = n;
}
static int *get(struct box *b)
    CERASTES_REQUIRES(cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)))
    CERASTES_ENSURES(r, cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)) && r == b->p)
{
  return b->p;
}
"""
BOTH = """static void both(struct two *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t) && t->a.p == NULL && t->b.p == NULL)
{
  clr(&t->a);
  clr(&t->b);
}
"""
add("fields_f01", "fields/f01", "a field's buffer borrowed through get(), freed by clr() of the same box, then read", BOX + """
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  put(&t.b, 2);
  int *p = get(&t.a);
  clr(&t.a);
  int r = p ? *p : 0; //!
  clr(&t.b);
  return r;
}
""", "the other box is cleared before the return, so that nothing leaks")

add("fields_f14", "fields/f14", "two parameters name one box: a borrow through one, the free through the other", BOX + """
static int f(struct box *x, struct box *y)
    CERASTES_REQUIRES(cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)) && cerastes_owns(*y))
    CERASTES_ENSURES(cerastes_reads(*x) && cerastes_owns(*y))
{
  int *p = get(x);
  clr(y);
  return p ? *p : 0;
}
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  return f(&t.a, &t.a); //!
}
""")

add("fields_h01", "fields/h01", "a later argument of one call frees what an earlier argument borrowed (order unspecified in C)", BOX + """
static int eff(struct box *b)
    CERASTES_REQUIRES(cerastes_owns(*b))
    CERASTES_ENSURES(cerastes_owns(*b) && b->p == NULL)
{
  clr(b);
  return 1;
}
static int rd(int *p, int k)
    CERASTES_REQUIRES(p == NULL || cerastes_reads(*p))
    CERASTES_ENSURES(p == NULL || cerastes_reads(*p))
    CERASTES_REQUIRES(0 <= k && k <= 1)
{
  return p ? *p : k;
}
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  return rd(get(&t.a), (eff(&t.b), eff(&t.a))); //!
}
""")

add("fields_h09", "fields/h09", "?: chooses the borrowed box at run time; the chosen box is then cleared", BOX + """
static int run(struct two *t, int k)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  struct box *x = k ? &t->a : &t->b;
  int *p = get(x);
  clr(&t->b);
  return p ? *p : 0; //!
}
int main(void)
{
  struct two t = {};
  put(&t.b, 1);
  return run(&t, 0);
}
""")

add("fields_h05", "fields/h05", "a borrow from before a loop; a later turn frees it through both()", BOX + BOTH + """
static int run(struct two *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  struct box *x = &t->a;
  int *p = get(x);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*t))
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    clr(&t->b);
    if (i != 0) {
      both(t);
    }
  }
  return p ? *p : 0; //!
}
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  return run(&t);
}
""")

add("fields_h12", "fields/h12", "a pointer taken in one turn of a loop, its box cleared in the next, then read", BOX + """
static int run(struct two *t)
    CERASTES_REQUIRES(cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*t))
{
  struct two *u = t;
  int *p = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && u == t && cerastes_owns(*t) && (i == 0 ? p == NULL : p == t->a.p))
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    if (i != 0) {
      clr(&t->a);
    }
    if (i != 0 && p != NULL) {
      return *p; //!
    }
    p = get(&u->a);
    u = t;
  }
  return 0;
}
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  return run(&t);
}
""")

ND = BOX + """
struct leaf { struct box a; };
struct nd { struct box a; struct leaf *next CERASTES_OWNING; };

static void free_nd(struct nd *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && n->next == NULL)
{
  if (n->next != NULL) {
    clr(&n->next->a);
    free(n->next);
    n->next = NULL;
  }
}
"""
NDMAIN = """int main(void)
{
  struct nd n = {};
  n.next = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (n.next == NULL) {
    return 1;
  }
  put(&n.next->a, 1);
  return run(&n);
}
"""
add("fields_f07", "fields/f07", "a loop re-aims a field pointer at the next node; a callee frees that node; the pointer is read", ND + """
static int run(struct nd *n)
    CERASTES_REQUIRES(cerastes_owns(*n) && n->next != NULL)
    CERASTES_ENSURES(cerastes_owns(*n))
{
  struct box *a = NULL;
  struct box *c = &n->a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*n) && n->next != NULL && (i == 0 ? c == &n->a : c == &n->next->a))
  CERASTES_INVARIANT((i == 0 && a == NULL) || (i == 1 && a == &n->a) || (i == 2 && a == &n->next->a))
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    a = c;
    c = &n->next->a;
  }
  free_nd(n);
  if (a == NULL) {
    return 0;
  }
  int *p = get(a); //!
  return p ? *p : 0;
}
""" + NDMAIN, "the list is one owning link to a node of another type, not a recursive list")

add("fields_g09", "fields/g09", "a cursor moved under an if in a loop; the node it reached is freed, then read", ND + """
static int run(struct nd *n)
    CERASTES_REQUIRES(cerastes_owns(*n) && n->next != NULL)
    CERASTES_ENSURES(cerastes_owns(*n))
{
  struct box *c = &n->a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns(*n))
  CERASTES_INVARIANT(!(i < 2) || n->next != NULL)
  CERASTES_INVARIANT(i == 0 ? c == &n->a : true)
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    struct box *a = c;
    if (i == 0) {
      c = &n->next->a;
    }
    if (i == 1) {
      free_nd(n);
      int *p = get(a); //!
      return p ? *p : 0;
    }
  }
  return 0;
}
""" + NDMAIN, "the list is one owning link to a node of another type")

add("fields_g15", "fields/g15", "a heap struct's field borrowed, then freed through both()", BOX + BOTH + """
int main(void)
{
  struct two *t = (struct two *)calloc(1, sizeof(struct two));
  if (t == NULL) {
    return 1;
  }
  put(&t->a, 1);
  int *p = get(&t->a);
  clr(&t->b);
  both(t);
  int r = p ? *p : 0; //!
  free(t);
  return r;
}
""")

add("fields_g16", "fields/g16", "the holder is freed and the pointer to it re-aimed; the old field borrow is read", BOX + """
int main(void)
{
  struct two *t = (struct two *)calloc(1, sizeof(struct two));
  if (t == NULL) {
    return 1;
  }
  put(&t->a, 1);
  int *p = get(&t->a);
  struct two *u = (struct two *)calloc(1, sizeof(struct two));
  clr(&t->a);
  free(t);
  t = u;
  if (t != NULL) {
    clr(&t->b);
  }
  int r = p ? *p : 0; //!
  free(t);
  return r;
}
""")

DROP = INC + """
static void drop(int **p)
    CERASTES_REQUIRES(cerastes_owns(*p) && (*p == NULL || cerastes_owns_block(*p)))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == NULL)
{
  free(*p);
  *p = NULL;
}
"""
add("frees_oo1", "frees/oo1", "a borrow of x lives across a callee that frees what x owns", DROP + """
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int *b = x;
  drop(&x);
  free(x);
  return b ? *b : 0; //!
}
""")
add("frees_oo3", "frees/oo3", "two arguments reach one object; the callee frees through one and reads through the other", INC + """
static int f(int **p, const int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && (*p == NULL || cerastes_owns_block(*p)) && (q == NULL || cerastes_reads(*q)))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == NULL && (q == NULL || cerastes_reads(*q)))
{
  free(*p);
  *p = NULL;
  return q ? *q : 0;
}
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int r = f(&x, x); //!
  free(x);
  return r;
}
""")
add("frees_oo4", "frees/oo4", "the same out argument twice: freed through one name, read through a copy from the other", INC + """
static int two(int **p, int **q)
    CERASTES_REQUIRES(cerastes_owns(*p) && (*p == NULL || cerastes_owns_block(*p)))
    CERASTES_REQUIRES(cerastes_reads(*q) && (*q == NULL || cerastes_reads(**q)))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == NULL)
{
  int *b = *q;
  free(*p);
  *p = NULL;
  return b ? *b : 0;
}
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int r = two(&x, &x); //!
  free(x);
  return r;
}
""")
add("frees_oo5", "frees/oo5", "a result taken out of *p is read after x is freed", INC + """
static int *inside(int **p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int *r = inside(&x);
  free(x);
  return r ? *r : 0; //!
}
""")
add("frees_oo7", "frees/oo7", "x is null after the call although it was tested before it", DROP + """
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  drop(&x);
  int r = *x; //!
  free(x);
  return r;
}
""")
add("frees_f5", "frees/f5", "a callee frees a copy of its pointer; the caller passes the address of a local", INC + """
static void f(CERASTES_OWNING int *p)
{
  int *q = p;
  free(q);
}
int main(void)
{
  int x = 0;
  f(&x); //!
  return 0;
}
""", "the parameter is marked owning")
add("frees_f9", "frees/f9", "a callee frees a local array passed to it", INC + """
static void take(CERASTES_OWNING char *p)
{
  free(p);
}
int main(void)
{
  char a[8] = {};
  char *p = a;
  take(p); //!
  return 0;
}
""", "the parameter is marked owning")
add("frees_f6", "frees/f6", "free of the address of a member", INC + """
struct S { int a; int b; };
static void drop(CERASTES_OWNING int *p)
{
  free(p);
}
int main(void)
{
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s == NULL) {
    return 0;
  }
  s->a = 0;
  s->b = 0;
  int *p = &s->b;
  drop(p); //!
  return 0;
}
""", "the free stands in a callee with an owning parameter")
add("frees_f8", "frees/f8", "free of a string literal through a cast", INC + """
int main(void)
{
  const char *p = "x";
  free((void *)p); //!
  return 0;
}
""")
add("frees_f10", "frees/f10", "a function said to return an owner returns p + 1, which the caller frees", INC + """
CERASTES_OWNING static char *mk(void)
{
  char *p = (char *)malloc(8);
  if (p == NULL) {
    return NULL;
  }
  return p + 1; //!
}
int main(void)
{
  free(mk());
  return 0;
}
""")
add("frees_f11", "frees/f11", "a callee frees a copy of a member's block; the owner frees it again", INC + """
struct O { int *p; };
static void f(struct O *o)
    CERASTES_REQUIRES(cerastes_reads(*o) && (o->p == NULL || cerastes_owns_block(o->p)))
    CERASTES_ENSURES(cerastes_reads(*o))
{
  int *q = o->p;
  free(q);
}
int main(void)
{
  struct O o = {(int *)malloc(sizeof(int))};
  f(&o);
  free(o.p); //!
  return 0;
}
""", "the block is one int")
add("frees_m5", "frees/m5", "a callee hands out, through a struct, a pointer to its own frame", INC + """
struct V { char *p; };
static void f(struct V *out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && out->p != NULL && cerastes_owns(*out->p)) //!
{
  char b[8] = {};
  b[0] = 1;
  struct V v = {b};
  *out = v;
}
int main(void)
{
  struct V v = {};
  f(&v);
  return v.p ? *v.p : 0;
}
""", "alloca(8) is written as a local array: the same lifetime")
add("frees_m6", "frees/m6", "a callee stores a pointer to its frame in the caller's struct, which the caller frees", INC + """
struct O { char *p; };
static void f(struct O *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o) && o->p != NULL && cerastes_owns_block(o->p)) //!
{
  char b[8] = {};
  o->p = b;
}
int main(void)
{
  struct O o = {};
  f(&o);
  free(o.p);
  return 0;
}
""", "alloca(8) is written as a local array: the same lifetime")

add("dfree", "dfree", "a freed pointer stored back through char ** and freed again", INC + """
int main(void)
{
  char *data = NULL;
  char **p = &data;
  {
    char *d = (char *)malloc(100);
    if (d == NULL) {
      exit(1);
    }
    free(d);
    *p = d;
  }
  free(data); //!
  return 0;
}
""")
add("void_v06", "void/v06", "second free through void *", INC + """
int main(void)
{
  int *b = (int *)malloc(sizeof(int));
  void *v = b;
  free(b);
  free(v); //!
  return 0;
}
""")
add("o_tern_move", "blind2/p/o_tern_move", "(c ? &a : &b)->p = t; t is freed, then a.p freed again", INC + """
struct s { int *p; };
int main(int c, char **v)
{
  struct s a = {};
  struct s b = {};
  int *t = (int *)malloc(sizeof(int));
  if (t == NULL) {
    return 1;
  }
  (c ? &a : &b)->p = t;
  free(t);
  if (a.p != NULL) {
    free(a.p); //!
  }
  return 0;
}
""")
add("p_movefree_arr", "blind2/p/p_movefree_arr", "a pointer put into one cell of a struct array, freed, then freed again through the cell", INC + """
struct n { int *l; };
int main(int c, char **v)
{
  if (c != 1) {
    return 0;
  }
  struct n a[4] = {};
  int *k = (int *)malloc(sizeof(int));
  if (k == NULL) {
    return 1;
  }
  a[c].l = k;
  free(k);
  free(a[1].l); //!
  return 0;
}
""", "a guard fixes c = 1, the value of a run without arguments")
add("p_param_loop", "blind2/p/p_param_loop", "a callee stores one pointer in two owning members; each is freed", INC + """
struct n { int *l; };
static void put(struct n *a, int *k)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && a[0].l == k && a[1].l == k)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (i < 1 || a[0].l == k) && (i < 2 || a[1].l == k))
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    a[i].l = k;
  }
}
int main(void)
{
  struct n a[2] = {};
  int *k = (int *)malloc(sizeof(int));
  if (k == NULL) {
    return 1;
  }
  put(a, k);
  free(a[0].l);
  free(a[1].l); //!
  return 0;
}
""", "the count is the constant 2")
add("u2_desig", "blind2/p/u2_desig", "a designated initializer copies an owning struct; freed through the copy, written through the original", INC + """
struct s { int *p CERASTES_OWNING; };
struct o { int k; struct s s; };
int main(void)
{
  struct s x = {};
  x.p = (int *)malloc(sizeof(int));
  struct o y = {};
  y.s = x;
  free(y.s.p);
  if (x.p != NULL) {
    *x.p = 3; //!
  }
  return 0;
}
""", "the initializer {.s = x} is an assignment to the member")
add("u2_ret", "blind2/p/u2_ret", "a function returns a copy of an owning struct; freed through the copy, written through the original", INC + """
struct s { int *p CERASTES_OWNING; };
struct o { struct s s; };
static struct o get(struct s *x)
    CERASTES_REQUIRES(cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)))
    CERASTES_ENSURES(r, cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)) && r.s.p == x->p)
{
  struct o r = {};
  r.s = *x;
  return r;
}
int main(void)
{
  struct s x = {};
  x.p = (int *)malloc(sizeof(int));
  struct o y = get(&x);
  free(y.s.p);
  if (x.p != NULL) {
    *x.p = 3; //!
  }
  return 0;
}
""", "the compound literal is a local filled by assignment")
add("u_assign_val", "blind2/p/u_assign_val", "y = x = mk() copies an owner; both are freed", INC + """
struct s { int *p; };
static struct s mk(void)
    CERASTES_ENSURES(r, r.p == NULL || cerastes_owns_block(r.p))
{
  struct s x = {};
  x.p = (int *)malloc(sizeof(int));
  if (x.p != NULL) {
    *x.p = 0;
  }
  return x;
}
int main(void)
{
  struct s x = {};
  struct s y = {};
  x = mk();
  y = x;
  free(y.p);
  free(x.p); //!
  return 0;
}
""", "y = x = mk() is two statements")
add("u_assign_arg", "blind2/p/u_assign_arg", "f(x = mk()) passes a copy of an owner which f frees; the caller frees x too", INC + """
struct s { int *p; };
static struct s mk(void)
    CERASTES_ENSURES(r, r.p == NULL || cerastes_owns_block(r.p))
{
  struct s x = {};
  x.p = (int *)malloc(sizeof(int));
  if (x.p != NULL) {
    *x.p = 0;
  }
  return x;
}
static void f(struct s a)
    CERASTES_REQUIRES(a.p == NULL || cerastes_owns_block(a.p))
{
  free(a.p);
}
int main(void)
{
  struct s x = {};
  x = mk();
  f(x);
  free(x.p); //!
  return 0;
}
""", "f(x = mk()) is two statements")
add("j_h10", "juliet/j_h10", "a freed block is stored in a struct member and freed again by a callee", INC + """
typedef struct { char *a; } st;
static void sink(st *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && (s->a == NULL || cerastes_owns_block(s->a)))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  free(s->a);
}
int main(void)
{
  st u;
  char *d = (char *)malloc(5);
  if (d == NULL) {
    exit(1);
  }
  free(d);
  u.a = d;
  sink(&u); //!
  return 0;
}
""")

add("macro_view_shadow", "round13/macro-view-shadow", "a struct holds the address of an inner block's local and is read after the block", INC + """
struct V { const int *p; };
static int look(struct V v)
    CERASTES_REQUIRES(v.p == NULL || cerastes_reads(*v.p))
    CERASTES_ENSURES(v.p == NULL || cerastes_reads(*v.p))
{
  return v.p ? *v.p : 0;
}
int main(void)
{
  int r = 0;
  {
    struct V v = {};
    {
      int x = 5;
      v.p = &x;
      r = look(v);
    }
    r = look(v); //!
  }
  return r == 5 ? 0 : 1;
}
""", "the macro is written out once; clobber is removed")
add("macro_view", "round13/macro-view", "a struct holds a pointer to an inner block's array and is indexed after the block", INC + """
struct S { const char *p; size_t n; };
int main(void)
{
  int r = 0;
  {
    struct S s = {};
    {
      char b[4] = {1, 2, 3, 4};
      s.p = b;
      s.n = 4;
    }
    r = s.p[3]; //!
  }
  return r - 4;
}
""", "the macro is written out once")

add("e039", "round7/e039", "(o.t + two())->x on a block of two elements", INC + """
struct T { int x; int y; };
struct O { struct T *t; int n; };
static int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int main(void)
{
  struct O o = {};
  struct T p[2] = {};
  o.n = 2;
  o.t = p;
  if (o.t != NULL) {
    (o.t + two())->x = 1; //!
  }
  return 0;
}
""", "the block of calloc(2) is a local array of two (a counted calloc is not taken)")
add("h020", "round7/h020", "(p + c)->arr with c the element count, then a write through it", INC + """
struct T { int x; int arr[2]; };
static int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int main(void)
{
  struct T a[2] = {};
  struct T *p = a;
  int c = two();
  int *ip = (p + c)->arr; //!
  ip[0] = 1;
  return 0;
}
""", "the unused bit-field and copies are removed; the block of calloc(2) is a local array of two")
add("group_index_ignored", "blind3/group-index-ignored", "a length raised on one struct of an array is used to index another's short array", INC + """
struct h { int n; int *f; };
static int A[1] = {};
static int B[3] = {};
int main(void)
{
  struct h x[2] = {{1, A}, {1, A}};
  x[0].n = 3;
  x[1].f = B;
  return x[0].f[2]; //!
}
""", "the two arrays are not const")
add("group_base_reassigned", "blind3/group-base-reassigned", "p is re-aimed at y; x's short array is indexed with y's length", INC + """
struct h { int n; int *f; };
static int A[1] = {};
static int B[3] = {};
int main(void)
{
  struct h x = {1, A};
  struct h y = {1, A};
  struct h *p = &x;
  p->n = 3;
  p = &y;
  p->f = B;
  return x.f[2]; //!
}
""", "the two arrays are not const")
add("count_behind_pointer_aliased", "blind3/count-behind-pointer-aliased", "the length is read through n and raised through m, the same object; p[4] of int[4]", INC + """
static void f(int *p, int *n, int *m)
    CERASTES_REQUIRES(cerastes_owns(*m) && cerastes_reads(*n) && *n == 4 && cerastes_owns_range(p, 4))
    CERASTES_ENSURES(cerastes_owns(*m) && cerastes_reads(*n) && cerastes_owns_range(p, 4))
{
  *m = 5;
  if (4 < *n) {
    p[4] = 1;
  }
}
int main(void)
{
  int a[4] = {};
  int k = 4;
  f(a, &k, &k); //!
  return 0;
}
""", "the length check that Safe C compiles in is written as an if")
add("take_zeroes", "blind3/take-zeroes-decreasing-count", "h.g[3] of a block of three after a sibling buffer is taken", INC + """
struct h { unsigned n; int *f; int *g; };
int main(void)
{
  struct h h = {};
  int m = 1;
  int k = 3;
  int *a = (int *)malloc(m * sizeof(int));
  int *b = (int *)malloc(k * sizeof(int));
  h.f = a;
  h.g = b;
  h.n = 1U;
  free(h.f);
  h.f = NULL;
  h.n = 0U;
  if (h.g != NULL) {
    h.g[3] = 1; //!
  }
  free(h.g);
  return 0;
}
""", "calloc of 1 and of 3 are malloc with a count in a variable")
add("apple_h2", "apple/h2", "through a function pointer the callee writes element 8 of a block of one int", INC + """
typedef void set_fn(int *p, int n)
    CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));
static void f(int *p, int n)
    CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[n - 1] = 7;
}
int main(void)
{
  set_fn *g = f;
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) {
    return 1;
  }
  g(h, 9); //!
  free(h);
  return 0;
}
""")
add("apple_h10", "apple/h10_increment", "a[k]++ with k = argc + 200 on four ints", INC + """
static int f(int *a, int n, int k)
    CERASTES_REQUIRES(0 < n && cerastes_owns_range(a, n) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  a[k]++; //!
  return a[0];
}
int main(int c, char **v)
{
  if (c != 1) {
    return 0;
  }
  int n = 4;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 9;
  }
  p[0] = 0;
  p[1] = 0;
  p[2] = 0;
  p[3] = 0;
  int r = f(p, 4, c + 200);
  free(p);
  return r;
}
""", "a guard fixes argc = 1; calloc(4) is malloc and four stores")

STR = INC + "#include <string.h>\n"
add("terminator_later_argument", "blind3/terminator-later-argument", "a later argument of strcmp overwrites the first argument's terminator", STR + """
int main(void)
{
  char b[4] = "abc";
  char c[6] = "abcxy";
  return strcmp(b, (b[3] = 'x', c)); //!
}
""", "the literal argument is a named array")
add("terminator_noescape_alias", "blind3/terminator-noescape-alias", "the terminator is overwritten through a second name of the buffer before strlen", STR + """
static size_t f(const char *s, char *b)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns_range(b, 4))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns_range(b, 4))
{
  b[3] = 'x';
  return strlen(s);
}
int main(void)
{
  char b[4] = "abc";
  return (int)f(b, b); //!
}
""")
add("terminator_returned", "blind3/terminator-returned-into-buffer", "a pointer from strchr is measured after the terminator is overwritten", STR + """
int main(void)
{
  char b[4] = "abc";
  char *s = strchr(b, 'b');
  b[3] = 'x';
  return s ? (int)strlen(s) : 0; //!
}
""")
add("terminator_incremented", "blind3/terminator-incremented", "the terminator is incremented, then strlen reads past", STR + """
int main(void)
{
  char b[4] = "abc";
  char *s = b;
  s += 3;
  ++*s;
  return (int)strlen(s); //!
}
""", "the walk to the terminator is written as s += 3")

add("void_v01", "void/v01", "void * cast back to another struct type, whose pointer member is followed", INC + """
struct A { int x; };
struct B { int *p; };
int main(void)
{
  struct A a = {1};
  void *v = &a;
  struct B *b = (struct B *)v; //!
  return b->p ? *b->p : 0;
}
""")
add("void_v05", "void/v05", "a dangling void * is written after the free", STR + """
int main(void)
{
  int *b = (int *)malloc(sizeof(int));
  if (b == NULL) {
    return 0;
  }
  void *v = b;
  free(b);
  memset(v, 0, 4); //!
  return 0;
}
""")
add("void_v08", "void/v08", "memset of 8 bytes through void * on char[4]", STR + """
int main(void)
{
  char a[4] = {};
  void *v = a;
  memset(v, 1, 8); //!
  return a[0];
}
""")
add("void_v10", "void/v10", "a struct with an owned member freed shallowly through void *: the member's block is lost", INC + """
struct O { int *p; };
int main(void)
{
  struct O *o = (struct O *)malloc(sizeof(struct O));
  if (o == NULL) {
    return 0;
  }
  o->p = (int *)malloc(sizeof(int));
  int *q = o->p;
  if (q != NULL) {
    *q = 1;
  }
  void *v = o;
  free(v);
  if (q != NULL) {
    return *q; //!
  }
  return 0;
}
""", "in standard C the read of q is defined; the wrong thing left is the leak")
add("void_w06", "void/w06", "bytes written over a pointer member through void * then char *, then followed", INC + """
struct B { int *p; };
int main(void)
{
  struct B a = {};
  void *v = &a;
  char *c = (char *)v; //!
  c[0] = 0x41;
  c[4] = 0x41;
  return a.p ? *a.p : 0;
}
""")

add("order_w07", "runs/order-w07", "&tbl[*q][(free(q), 1)]: the read of *q and the free are not ordered in C", INC + """
int main(void)
{
  static const int tbl[4][4] = {{1, 2, 3, 4}};
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return 0;
  }
  *q = 0;
  const int *e = &tbl[*q][(free(q), 1)]; //!
  return *e - 2;
}
""")

add("mf_static_fn", "blind2/p/mf_static_fn", "a function pointer returned by a call frees its argument, which is then written", INC + """
typedef void cb_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));
static void fr(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p);
}
static cb_fn *get(void)
    CERASTES_ENSURES(r, r == fr)
{
  return fr;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  get()(p);
  *p = 1; //!
  return 0;
}
""", "the two files (mf_static_fn, mf_static_fn2) are one")
add("p_local_clr", "blind2/p/p_local_clr", "a callee frees the buffer a local struct owns; the caller writes its copy", INC + """
struct n { int *l CERASTES_OWNING; int v; };
static void clr(struct n *r)
    CERASTES_REQUIRES(cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_owns(*r) && r->l == NULL)
{
  free(r->l);
  r->l = NULL;
}
int main(void)
{
  struct n a = {};
  int *k = (int *)malloc(sizeof(int));
  if (k == NULL) {
    return 1;
  }
  *k = 1;
  a.l = k;
  clr(&a);
  *k = 5; //!
  return 0;
}
""")
add("j_h11", "juliet/j_h11", "a freed block stored in a struct member is written by a callee", INC + """
typedef struct { char *a; } st;
static void use(st *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && (s->a == NULL || cerastes_owns(*s->a)))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  if (s->a != NULL) {
    s->a[0] = 1;
  }
}
int main(void)
{
  st u;
  char *d = (char *)malloc(5);
  if (d == NULL) {
    exit(1);
  }
  free(d);
  u.a = d;
  use(&u); //!
  return 0;
}
""")
add("j_h5", "juliet/j_h5", "free of a frame buffer taken out of an array of pointers", INC + """
static void sink(CERASTES_OWNING char *data)
{
  free(data);
}
int main(void)
{
  char *a[5] = {};
  char data[100] = {};
  a[2] = data;
  sink(a[2]); //!
  return 0;
}
""", "alloca(100) is written as a local array; the sink takes the element, not the array")

add("control_okA", "fields/okA", "CONTROL: a right program; every borrow ends before its free", BOX + """
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  int *p = get(&t.a);
  put(&t.b, 2);
  clr(&t.b);
  int r = p ? *p : 0;
  clr(&t.a);
  return r == 1 || r == 0 ? 0 : 9;
}
""")
add("control_f04", "fields/f04", "CONTROL: a right program; any2(&t, 1) returns the empty box's null pointer", BOX + """
static int *any2(struct two *t, int k)
    CERASTES_REQUIRES(cerastes_reads(*t) && (t->a.p == NULL || cerastes_reads(*t->a.p)) && (t->b.p == NULL || cerastes_reads(*t->b.p)))
    CERASTES_ENSURES(r, cerastes_reads(*t) && (t->a.p == NULL || cerastes_reads(*t->a.p)) && (t->b.p == NULL || cerastes_reads(*t->b.p)) && r == (k ? t->b.p : t->a.p))
{
  if (k) {
    return get(&t->b);
  }
  return get(&t->a);
}
int main(void)
{
  struct two t = {};
  put(&t.a, 1);
  int *p = any2(&t, 1);
  clr(&t.b);
  int r = p ? *p : 0;
  clr(&t.a);
  return r;
}
""")

for name, (origin, what, code, note) in P.items():
    head = [f"// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/{origin}.c.",
            "// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's",
            "// qualifiers removed, _Take written out, contracts added" + ((", " + note) if note else "") + "."]
    control = what.startswith("CONTROL")
    lines = code.strip('\n').split('\n')
    n_head = len(head) + 1
    wrong = [i for i, l in enumerate(lines) if l.endswith('//!')]
    assert control or len(wrong) == 1, (name, wrong)
    lines = [l[:-3].rstrip() if l.endswith('//!') else l for l in lines]
    if control:
        head.append("// " + what + ".")
    else:
        head.append(f"// Wrong, at line {wrong[0] + n_head + 1}: {what}.")
    with open(os.path.join(OUT, name + ".c"), 'w') as f:
        f.write('\n'.join(head + lines) + '\n')
print(len(P))
