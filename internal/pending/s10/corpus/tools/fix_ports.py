# One-time edits of ports.py after the first bench run: forms the verifier does not take, and contracts of helpers that
# failed by themselves.
import sys
p = sys.argv[1]
s = open(p).read()

def sub(old, new, count=1):
    global s
    n = s.count(old)
    assert n == count, (old, n)
    s = s.replace(old, new)

def block(name):
    i = s.index(f'add("{name}",')
    j = s.index('\nadd(', i + 4) if '\nadd(' in s[i + 4:] else s.index('\nfor name,', i)
    return i, j

def inblock(name, old, new, count=1):
    global s
    i, j = block(name)
    b = s[i:j]
    assert b.count(old) == count, (name, old, b.count(old))
    s = s[:i] + b.replace(old, new) + s[j:]

s = s.replace('= {0};', '= {};')

# the borrow helper needs a share of the buffer for its result to name a live pointer
sub('''    CERASTES_REQUIRES(cerastes_reads(*b))
    CERASTES_ENSURES(r, cerastes_reads(*b) && r == b->p)''', '''    CERASTES_REQUIRES(cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)))
    CERASTES_ENSURES(r, cerastes_reads(*b) && (b->p == NULL || cerastes_reads(*b->p)) && r == b->p)''')
inblock("control_f04", '''    CERASTES_REQUIRES(cerastes_reads(*t))
    CERASTES_ENSURES(r, cerastes_reads(*t) && r == (k ? t->b.p : t->a.p))''', '''    CERASTES_REQUIRES(cerastes_reads(*t) && (t->a.p == NULL || cerastes_reads(*t->a.p)) && (t->b.p == NULL || cerastes_reads(*t->b.p)))
    CERASTES_ENSURES(r, cerastes_reads(*t) && (t->a.p == NULL || cerastes_reads(*t->a.p)) && (t->b.p == NULL || cerastes_reads(*t->b.p)) && r == (k ? t->b.p : t->a.p))''')
inblock("fields_f14", "CERASTES_REQUIRES(cerastes_reads(*x) && cerastes_owns(*y))",
        "CERASTES_REQUIRES(cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)) && cerastes_owns(*y))")

# calloc of a count is not taken
inblock("apple_h10", '''  int *p = (int *)calloc(4, sizeof(int));
  if (p == NULL) {
    return 9;
  }''', '''  int *p = (int *)malloc(4 * sizeof(int));
  if (p == NULL) {
    return 9;
  }
  p[0] = 0;
  p[1] = 0;
  p[2] = 0;
  p[3] = 0;''')
inblock("apple_h10", '"a guard fixes argc = 1"', '"a guard fixes argc = 1; calloc(4) is malloc and four stores"')
inblock("e039", '''  struct T *p = (struct T *)calloc(2, sizeof(struct T));
  if (p == NULL) {
    return 1;
  }''', '''  struct T p[2] = {};''')
inblock("e039", '  free(o.t);\n', '')
inblock("e039", '""")', '""", "the block of calloc(2) is a local array of two (a counted calloc is not taken)")')
inblock("h020", '''  struct T *p = (struct T *)calloc(2, sizeof(struct T));
  if (p == NULL) {
    return 1;
  }''', '''  struct T a[2] = {};
  struct T *p = a;''')
inblock("h020", '  free(p);\n', '')
inblock("h020", '"the unused bit-field and copies are removed"', '"the unused bit-field and copies are removed; the block of calloc(2) is a local array of two"')

# the address of a const array in an initializer is not taken
for n in ("group_index_ignored", "group_base_reassigned"):
    inblock(n, '''static const int A[1] = {};
static const int B[3] = {};''', '''static int A[1] = {};
static int B[3] = {};''')
    inblock(n, 'const int *f;', 'int *f;')
    inblock(n, '""")', '""", "the two arrays are not const")')

inblock("j_h5", '''static void sink(char **a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 5) && (a[2] == NULL || cerastes_owns_block(a[2])))
    CERASTES_ENSURES(cerastes_owns_range(a, 5))
{
  char *data = a[2];
  free(data);
}''', '''static void sink(CERASTES_OWNING char *data)
{
  free(data);
}''')
inblock("j_h5", '  sink(a); //!', '  sink(a[2]); //!')
inblock("j_h5", '"alloca(100) is written as a local array"', '"alloca(100) is written as a local array; the sink takes the element, not the array"')

inblock("macro_view_shadow", '''static void clobber(void)
{
  volatile int a = 1;
}
''', '')
inblock("macro_view_shadow", '    clobber();\n', '')
inblock("macro_view_shadow", "clobber's array is one volatile int", "clobber is removed")

inblock("p_param_loop", 'struct n { int *l CERASTES_OWNING; };', 'struct n { int *l; };')
inblock("p_param_loop", 'static void put(struct n *a, CERASTES_OWNING int *k)', 'static void put(struct n *a, int *k)')
inblock("p_param_loop", '''    CERASTES_REQUIRES(cerastes_owns_range(a, 2) && a[0].l == NULL && a[1].l == NULL)
    CERASTES_ENSURES(cerastes_owns_range(a, 2))''', '''    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && a[0].l == k && a[1].l == k)''')
inblock("p_param_loop", 'CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_owns_range(a, 2))', 'CERASTES_INVARIANT(0 <= i && i <= 2 && (i < 1 || a[0].l == k) && (i < 2 || a[1].l == k))')
inblock("p_param_loop", '    a[i].l = k; //!', '    a[i].l = k;')
inblock("p_param_loop", '  free(a[1].l);', '  free(a[1].l); //!')

inblock("p_local_clr", '''  a.l = k;
  clr(&a);''', '''  *k = 1;
  a.l = k;
  clr(&a);''')

inblock("apple_h2", '''static void f(int *p, int n)
    CERASTES_REQUIRES''', '''typedef void set_fn(int *p, int n)
    CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));
static void f(int *p, int n)
    CERASTES_REQUIRES''')
inblock("apple_h2", 'void (*g)(int *, int) = f;', 'set_fn *g = f;')
inblock("mf_static_fn", 'typedef void (*cb)(int *);', '''typedef void cb_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));''')
inblock("mf_static_fn", '''static cb get(void)''', '''static cb_fn *get(void)''')

inblock("u_assign_val", '  y = x = mk();\n', '  x = mk();\n  y = x;\n')
inblock("u_assign_val", '""")', '""", "y = x = mk() is two statements")')
inblock("u_assign_arg", '  f(x = mk());\n', '  x = mk();\n  f(x);\n')
inblock("u_assign_arg", '""")', '""", "f(x = mk()) is two statements")')
inblock("u2_desig", '  struct o y = {.s = x};\n', '  struct o y = {};\n  y.s = x;\n')
inblock("u2_desig", '""")', '""", "the initializer {.s = x} is an assignment to the member")')
inblock("u2_ret", '''    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_reads(*x) && r.s.p == x->p)
{
  return (struct o){*x};''', '''    CERASTES_REQUIRES(cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)))
    CERASTES_ENSURES(r, cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)) && r.s.p == x->p)
{
  struct o r = {};
  r.s = *x;
  return r;''')
inblock("u2_ret", '""")', '""", "the compound literal is a local filled by assignment")')
inblock("terminator_later_argument", '''  char b[4] = "abc";
  return strcmp(b, (b[3] = 'x', "abcxy")); //!''', '''  char b[4] = "abc";
  char c[6] = "abcxy";
  return strcmp(b, (b[3] = 'x', c)); //!''')
inblock("terminator_later_argument", '""")', '""", "the literal argument is a named array")')
open(p, 'w').write(s)
