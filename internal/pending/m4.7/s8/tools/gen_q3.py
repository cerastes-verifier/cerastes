# Writes the drafts of Part Q's Q3 (the getter, record 0076 item 24) and the page examples of Q1 and Q3.
import os
S = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8/test-mutator/'
# the helpers of gen_q.py (PRE, INC, edit, write), without its files
exec(open(S + 'gen_q.py').read().split('# ---------------------------------------------------------------- Q1')[0])

HEAD = INC + """
typedef int fn_t(int);

struct holder {
  fn_t *cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}
"""
GETTER = """
CERASTES_PURE fn_t *holder_cb(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(holder(h), h->cb);
}
"""
FUNCS = """
int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}
"""
CREATE = """
struct holder *create(fn_t *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, holder(r) && holder_cb(r) == f)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = f;
  CERASTES_FOLD(holder(h));
  return h;
}

void dispose(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  free(h);
}
"""

MAIN = HEAD + GETTER + FUNCS + CREATE + """
void set(struct holder *h, fn_t *cb)
    CERASTES_REQUIRES(holder(h) && cb != NULL)
    CERASTES_ENSURES(holder(h) && holder_cb(h) == cb)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = cb;
  CERASTES_FOLD(holder(h));
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}

int run_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h) && holder_cb(h) == inc)
    CERASTES_ENSURES(r, holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  return run(h, 1);
}

int main(void)
{
  struct holder *a = create(inc);
  struct holder *b = create(dec);
  CERASTES_CHECK(holder_cb(a) == inc && holder_cb(b) != inc);
  int r = run_inc(a);
  r = run(b, r);
  CERASTES_CHECK(holder_cb(b) == dec);
  set(b, inc);
  CERASTES_CHECK(holder_cb(b) == holder_cb(a));
  dispose(a);
  dispose(b);
  return r > INT_MIN ? 0 : 1;
}
"""
B = 'fnptr_pred_getter_cb.c'
write('Q3', B, ['verified'], "a getter that returns the callback: a setter's `ensures`, `cerastes_old_value` across a call, a `requires`, `check`s, the result never null", MAIN, native=True)

def bad(name, category, pins, edits, base=MAIN, twin=B):
    write('Q3', 'negative/' + name + '.c', ['error ' + category + ' @ L{L}'], pins, edit(base, edits, name), twin=twin)

bad('fnptr_pred_getter_cb_set_other', 'postcondition', "the setter stores another function than the one its `ensures` names",
    [("  h->cb = cb;\n  CERASTES_FOLD(holder(h));\n}\n", "  h->cb = dec;\n  CERASTES_FOLD(holder(h));\n}  // <- here\n")])
bad('fnptr_pred_getter_cb_old', 'postcondition', "the callback is set between the entry and the return, so it is not the one of before",
    [("  int r = h->cb(x);\n  CERASTES_FOLD(holder(h));\n  return r;\n", "  int r = h->cb(x);\n  h->cb = inc;\n  CERASTES_FOLD(holder(h));\n  return r;  // <- here\n")])
bad('fnptr_pred_getter_cb_check', 'check', "`holder_cb(h) == inc` where the member holds `dec`",
    [("  CERASTES_CHECK(holder_cb(b) == dec);\n", "  CERASTES_CHECK(holder_cb(b) == inc);  // <- here\n")])
bad('fnptr_pred_getter_cb_requires', 'precondition', "a `requires` over the getter at a call whose holder has another callback",
    [("  int r = run_inc(a);\n", "  int r = run_inc(b);  // <- here\n")])
bad('fnptr_pred_getter_cb_unfolded', 'permission', "the getter where the instance is not held: it was unfolded",
    [("  int r = h->cb(x);\n", "  CERASTES_CHECK(holder_cb(h) != NULL);  // <- here\n  int r = h->cb(x);\n")])

# the result never null, and what says so
NN = HEAD + GETTER + """
int look(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_CHECK(holder_cb(h) != NULL);
  return h != NULL ? 1 : 0;
}
"""
NNB = 'fnptr_pred_getter_cb_nonnull.c'
write('Q3', NNB, ['verified'], "the getter's `ensures(r, r != NULL)` over a predicate with the clause: a caller that holds the folded instance knows the callback is there", NN, native=True)
bad('fnptr_pred_getter_cb_nonnull_no_clause', 'postcondition', "the predicate does not say that the member is not null, so the getter cannot",
    [("  return cerastes_owns_block(h) && h->cb != NULL;\n", "  return cerastes_owns_block(h);\n"),
     ("  return cerastes_unfolding(holder(h), h->cb);\n", "  return cerastes_unfolding(holder(h), h->cb);  // <- here\n")], base=NN, twin=NNB)
bad('fnptr_pred_getter_cb_nonnull_no_ensures', 'check', "without the getter's `ensures` the caller does not know that the callback is there",
    [("    CERASTES_REQUIRES(holder(h))\n    CERASTES_ENSURES(r, r != NULL)\n", "    CERASTES_REQUIRES(holder(h))\n"),
     ("  CERASTES_CHECK(holder_cb(h) != NULL);\n", "  CERASTES_CHECK(holder_cb(h) != NULL);  // <- here\n")], base=NN, twin=NNB)

# a predicate loop
LOOP = HEAD + GETTER + FUNCS + """
int repeat(struct holder *h, int n)
    CERASTES_REQUIRES(holder(h) && 0 <= n)
    CERASTES_ENSURES(r, holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(holder(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_UNFOLD(holder(h));
    x = h->cb(x);
    CERASTES_FOLD(holder(h));
    ++i;
  }
  return x;
}
"""
LB = 'fnptr_pred_getter_cb_loop.c'
write('Q3', LB, ['verified'], "a loop whose invariant keeps the callback over calls through it", LOOP, native=True)
bad('fnptr_pred_getter_cb_loop_changes', 'invariant-preserved', "an iteration sets another callback, so the invariant does not keep it",
    [("    x = h->cb(x);\n", "    x = h->cb(x);\n    h->cb = inc;\n"), ("0 <= i && i <= n)\n", "0 <= i && i <= n)  // <- here\n")], base=LOOP, twin=LB)

# a nullable predicate
NUL = INC + """
typedef int fn_t(int);

struct holder {
  fn_t *cb;
  fn_t *spare;
};

CERASTES_PREDICATE bool slot(struct holder *h)
{
  return h == NULL || (cerastes_owns_block(h) && h->spare == NULL);
}

CERASTES_PURE fn_t *slot_cb(struct holder *h)
    CERASTES_REQUIRES(slot(h))
{
  return cerastes_unfolding(slot(h), h == NULL ? NULL : h->cb);
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void slot_set(struct holder *h, fn_t *f)
    CERASTES_REQUIRES(slot(h) && h != NULL)
    CERASTES_ENSURES(slot(h) && slot_cb(h) == f)
{
  CERASTES_UNFOLD(slot(h));
  h->cb = f;
  CERASTES_FOLD(slot(h));
}

int main(void)
{
  [[maybe_unused]] struct holder *none = NULL;
  CERASTES_FOLD(slot(none));
  CERASTES_CHECK(slot_cb(none) == NULL);
  CERASTES_UNFOLD(slot(none));
  struct holder *h = (struct holder *)calloc(1, sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  CERASTES_FOLD(slot(h));
  CERASTES_CHECK(slot_cb(h) == NULL);
  slot_set(h, inc);
  CERASTES_CHECK(slot_cb(h) == &inc);
  CERASTES_UNFOLD(slot(h));
  free(h);
  return 0;
}
"""
NB = 'fnptr_pred_getter_cb_nullable.c'
write('Q3', NB, ['verified'], "a getter over a nullable predicate, `p == NULL ? NULL : p->cb`: null for no object and for a `calloc`ed one, the function after a set", NUL, native=True)
bad('fnptr_pred_getter_cb_nullable_check', 'check', "the getter's value for the null holder is null",
    [("  CERASTES_CHECK(slot_cb(none) == NULL);\n", "  CERASTES_CHECK(slot_cb(none) != NULL);  // <- here\n")], base=NUL, twin=NB)

# two values of one type: `g(p) == g(q)`
TWO = HEAD + GETTER + FUNCS + CREATE + """
void copy(struct holder *from, struct holder *to)
    CERASTES_REQUIRES(holder(from) && holder(to))
    CERASTES_ENSURES(holder(from) && holder(to) && holder_cb(to) == holder_cb(from) && holder_cb(from) == cerastes_old_value(holder_cb(from)))
{
  CERASTES_UNFOLD(holder(from));
  CERASTES_UNFOLD(holder(to));
  to->cb = from->cb;
  CERASTES_FOLD(holder(from));
  CERASTES_FOLD(holder(to));
}

int main(void)
{
  struct holder *a = create(inc);
  struct holder *b = create(dec);
  copy(a, b);
  CERASTES_CHECK(holder_cb(b) == inc);
  dispose(a);
  dispose(b);
  return 0;
}
"""
TB = 'fnptr_pred_getter_cb_two.c'
write('Q3', TB, ['verified'], "one getter over two instances: `holder_cb(to) == holder_cb(from)`", TWO, native=True)
bad('fnptr_pred_getter_cb_two_other', 'postcondition', "the copy stores another function than the source's",
    [("  to->cb = from->cb;\n", "  to->cb = dec;\n"), ("  CERASTES_FOLD(holder(to));\n}\n", "  CERASTES_FOLD(holder(to));\n}  // <- here\n")], base=TWO, twin=TB)

# `bool` and `int` getters that compare
CMP = INC + """
typedef int fn_t(int);

struct holder {
  fn_t *cb;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE int holds_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb == inc);
}

CERASTES_PURE int has_cb(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb != NULL ? 1 : 0);
}

void set_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h) && holds_inc(h) && has_cb(h) == 1)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = inc;
  CERASTES_FOLD(holder(h));
}

void clear(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h) && !holds_inc(h) && has_cb(h) == 0)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = NULL;
  CERASTES_FOLD(holder(h));
}

int main(void)
{
  struct holder *h = (struct holder *)calloc(1, sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  CERASTES_FOLD(holder(h));
  CERASTES_CHECK(!holds_inc(h) && has_cb(h) == 0);
  set_inc(h);
  clear(h);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return dec(1);
}
"""
CB = 'fnptr_pred_getter_cb_compare.c'
write('Q3', CB, ['verified'], "`int` getters `h->cb == f` and `h->cb != NULL ? 1 : 0`", CMP, native=True)
write('Q3', 'fnptr_pred_getter_cb_compare_bool.cpp', ['verified'], "a `bool` getter `h->cb == f` (C++ only: in C a comparison is an `int`, which a `bool` getter's value does not read, record 0069 item 8)", edit(CMP, [("CERASTES_PURE int holds_inc(", "CERASTES_PURE bool holds_inc(")], 'bool'), mode='c++20', native=True)
bad_cpp = edit(CMP, [("CERASTES_PURE int holds_inc(", "CERASTES_PURE bool holds_inc("), ("  h->cb = inc;\n  CERASTES_FOLD(holder(h));\n}\n", "  h->cb = dec;\n  CERASTES_FOLD(holder(h));\n}  // <- here\n")], 'bool-other')
write('Q3', 'negative/fnptr_pred_getter_cb_compare_bool_other.cpp', ['error postcondition @ L{L}'], "another function is stored than the one the `bool` getter names", bad_cpp, mode='c++20', twin='fnptr_pred_getter_cb_compare_bool.cpp')
bad('fnptr_pred_getter_cb_compare_other', 'postcondition', "another function is stored than the one the comparing getter names",
    [("  h->cb = inc;\n  CERASTES_FOLD(holder(h));\n}\n", "  h->cb = dec;\n  CERASTES_FOLD(holder(h));\n}  // <- here\n")], base=CMP, twin=CB)

# the getter's designator is a conversion site
CTG = INC + """
typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r > x);

struct holder {
  step_fn *cb;
};

int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE int holds_step(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb == step);
}
"""
CTB = 'fnptr_pred_getter_cb_compare_ct.c'
write('Q3', CTB, ['verified'], "a comparing getter names a function that only it converts, to a contract type", CTG, native=True)
bad('fnptr_pred_getter_cb_compare_ct_weak', 'function-type:postcondition', "the function that only the getter names does not satisfy the type",
    [("    CERASTES_ENSURES(r, r == x + 1)\n{", "    CERASTES_ENSURES(r, r >= x)\n{"), ("h->cb == step);\n", "h->cb == step);  // <- here\n")], base=CTG, twin=CTB)

# ---------------------------------------------------------------- the pins: record 0076 item 24, "Refused, each at its C line" (M8)
def pin(name, tag, pins, after, getter=GETTER, head=HEAD, mode='c23, c++20'):
    write('Q3', 'negative/fnptr_pred_getter_cb_reject_' + name + '.c', ['rejected cerastes-' + tag + ' @ L{L}'], pins,
          head + getter + after, mode=mode, twin=B)

def leaf(name, tag, pins, ret, expr, extra_head=''):
    pin(name, tag, pins, '', getter="""
CERASTES_PURE %s(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), %s);  // <- here
}
""" % (ret, expr), head=HEAD.replace('  fn_t *cb;\n', '  fn_t *cb;\n  fn_t *other;\n') + extra_head)

leaf('bare_member', 'pure_function', "in a getter the bare member as a condition", 'int has_other', 'h->other ? 1 : 0')
leaf('not_member', 'pure_function', "in a getter `!` over the member", 'int no_other', '!h->other ? 1 : 0')
leaf('two_members', 'pure_function', "in a getter two members compared", 'int same', 'h->cb == h->other ? 1 : 0')
leaf('designator_result', 'pure_function', "a designator as the getter's result", 'fn_t *the_inc', 'inc', extra_head="\nint inc(int x)\n{\n  return x < INT_MAX ? x + 1 : x;\n}\n")

OUTER = """
struct outer {
  struct holder *in;
};

CERASTES_PREDICATE bool outer(struct outer *o)
{
  return cerastes_owns_block(o) && holder(o->in);
}
"""
def over_outer(name, pins, expr):
    pin(name, 'pure_function', pins, OUTER + """
CERASTES_PURE fn_t *outer_cb(struct outer *o)
    CERASTES_REQUIRES(outer(o))
{
  return cerastes_unfolding(outer(o), %s);  // <- here
}
""" % expr)
over_outer('nested_member', "a member of the nested instance's structure", 'o->in->cb')
over_outer('other_getter', "the application of another getter of the type as a getter's value", 'holder_cb(o->in)')

pin('self_application', 'pure_function', "a getter of a callback that applies itself", """
struct link {
  struct link *next;
  fn_t *cb;
};

CERASTES_PREDICATE bool chain(struct link *l)
{
  return l == NULL || (cerastes_owns_block(l) && chain(l->next) && l->cb != NULL);
}

CERASTES_PURE fn_t *last_cb(struct link *l)
    CERASTES_REQUIRES(chain(l))
    CERASTES_DECREASES(chain(l))
{
  return cerastes_unfolding(chain(l), l == NULL ? NULL : l->next == NULL ? l->cb : last_cb(l->next));  // <- here
}
""")

def use(name, tag, pins, contract='', body='  return 0;', before='', mode='c23, c++20'):
    pin(name, tag, pins, before + """
int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
%s    CERASTES_ENSURES(r, holder(h))
{
%s
}
""" % (contract, body), mode=mode)

use('direct_form', 'unsupported_type', "the direct form `cerastes_unfolding` over the callback in a contract",
    contract="    CERASTES_REQUIRES(cerastes_unfolding(holder(h), h->cb) != NULL)  // <- here\n")
pin('value_clause', 'predicate', "a getter of a callback in a value clause of another predicate", """
struct pair {
  struct holder *a;
};

CERASTES_PREDICATE bool pair(struct pair *p)  // <- here
{
  return cerastes_owns_block(p) && holder(p->a) && holder_cb(p->a) != NULL;
}

int use(struct pair *p)
    CERASTES_REQUIRES(pair(p))
    CERASTES_ENSURES(r, pair(p))
{
  return 0;
}
""")
use('measure', 'unsupported_annotation', "a getter of a callback in a measure",
    body="  int i = 0;\n  CERASTES_INVARIANT(holder(h) && 0 <= i && i <= 1)\n  CERASTES_DECREASES(holder_cb(h))  // <- here\n  while (i < 1) {\n    ++i;\n  }\n  return i;")
use('ghost', 'ghost', "a ghost variable of a callback's type",
    body="  CERASTES_GHOST(fn_t *before = holder_cb(h));  // <- here\n  return 0;")
use('spec_argument', 'pure_function', "a getter of a callback as a specification function's argument: the function that would take it is refused for its parameter",
    before="""
CERASTES_PURE bool is_set(fn_t *f)
{
  return f != NULL;
}
""", body="  CERASTES_CHECK(is_set(holder_cb(h)));  // <- here\n  return 0;")
use('condition', 'unsupported_annotation', "a getter of a callback as a bare condition", body="  CERASTES_CHECK(holder_cb(h));  // <- here\n  return 0;")
use('condition_not', 'unsupported_annotation', "a getter of a callback under `!`", body="  CERASTES_CHECK(!holder_cb(h));  // <- here\n  return 0;")
use('call', 'spec_call_in_code', "a call in code through the getter's value", body="  return holder_cb(h)(1);  // <- here")
use('call_contract', 'call_in_annotation', "a call in a contract through the getter's value",
    body="  CERASTES_CHECK(holder_cb(h)(0) == 0);  // <- here\n  return 0;")

OTHER = """
typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);
"""
pin('other_type', 'unsupported_expression', "a getter of another function type than the member's, of the same signature", '', getter=OTHER + """
CERASTES_PURE other_fn *holder_other(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb);  // <- here
}
""")
pin('other_type_compare', 'unsupported_expression', "a getter's value compared with a value of another function type", OTHER + """
void use(struct holder *h, other_fn *g)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h))
{
  CERASTES_CHECK(holder_cb(h) != g);  // <- here
}
""")
pin('redeclared_type', 'annotation_mismatch', "two declarations of one getter that give different function types", OTHER + """
CERASTES_PURE other_fn *holder_two(struct holder *h)
    CERASTES_REQUIRES(holder(h));

CERASTES_PURE fn_t *holder_two(struct holder *h)  // <- here
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), h->cb);
}
""")
INCF = """
int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}
"""
pin('ensures_designator', 'unsupported_annotation', "`r == f` in the `ensures` of a getter of a callback", '', getter=INCF + """
CERASTES_PURE fn_t *holder_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, r == inc)  // <- here
{
  return cerastes_unfolding(holder(h), h->cb);
}
""")
use('lemma', 'unsupported_annotation', "a getter of a callback in a lemma's contract", before="""
CERASTES_LEMMA(void keeps(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h) && holder_cb(h) != NULL)  // <- here
{
})
""", body="  return 0;")
use('pure_contract', 'unsupported_annotation', "a getter of a callback in a `pure` function's contract", before="""
CERASTES_PURE int flag(struct holder *h)
    CERASTES_REQUIRES(holder(h) && holder_cb(h) != NULL)  // <- here
{
  return cerastes_unfolding(holder(h), h->cb != NULL ? 1 : 0);
}
""", body="  return 0;")

# A getter that compares with a function whose own contract applies that getter.  Item 24 leaves the outcome open ("refused, or read once
# and right, never read half"): the contract needs the instance, which the member's type cannot give, so the prediction is a refused conversion.
CYC = INC + """
struct node {
  bool (*cb)(struct node *n);
};

CERASTES_PREDICATE bool cell(struct node *n)
{
  return cerastes_owns_block(n);
}

bool probe(struct node *n);

CERASTES_PURE int is_probe(struct node *n)
    CERASTES_REQUIRES(cell(n))
{
  return cerastes_unfolding(cell(n), n->cb == probe);  // <- here
}

bool probe(struct node *n)
    CERASTES_REQUIRES(cell(n) && is_probe(n))
    CERASTES_ENSURES(r, cell(n))
{
  return true;
}
"""
write('Q3', 'negative/fnptr_pred_getter_cb_self_contract.c', ['error function-type:permission @ L{L}'], "a getter compares with a function whose own contract applies that getter (pinned as it turns out)", CYC, twin=B)

# the getter's value beside another value of K, here the function's own result
RES = HEAD + GETTER + FUNCS + CREATE + """
fn_t *current(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h) && r == holder_cb(h) && holder_cb(h) == cerastes_old_value(holder_cb(h)))
{
  CERASTES_UNFOLD(holder(h));
  fn_t *f = h->cb;
  CERASTES_FOLD(holder(h));
  return f;
}

int main(void)
{
  struct holder *h = create(inc);
  fn_t *f = current(h);
  CERASTES_CHECK(f == inc);
  int r = f(1);
  dispose(h);
  return r > 0 ? 0 : 1;
}
"""
RESB = 'fnptr_pred_getter_cb_result.c'
write('Q3', RESB, ['verified'], "a function's result compared with the getter's value: the caller gets the callback and calls it", RES, native=True)
bad('fnptr_pred_getter_cb_result_other', 'postcondition', "the function returns another function than the one held",
    [("  fn_t *f = h->cb;\n  CERASTES_FOLD(holder(h));\n  return f;\n", "  CERASTES_FOLD(holder(h));\n  return dec;  // <- here\n")], base=RES, twin=RESB)

# a comparing getter's value inside a sequence
SEQ = INC + """
typedef int fn_t(int);

struct holder {
  fn_t *cb;
  int k;
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE cerastes_seq(int) vals(struct holder *h)
    CERASTES_REQUIRES(holder(h))
{
  return cerastes_unfolding(holder(h), cerastes_seq_of(int, h->cb == inc ? 1 : 0, h->k));
}

void set_inc(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h) && cerastes_seq_len(vals(h)) == 2 && cerastes_seq_at(vals(h), 0) == 1)
{
  CERASTES_UNFOLD(holder(h));
  h->cb = inc;
  CERASTES_FOLD(holder(h));
}
"""
SEQB = 'fnptr_pred_getter_cb_compare_seq.c'
write('Q3', SEQB, ['verified'], "a comparison with a function as an element of `cerastes_seq_of` in a getter", SEQ, native=True)
bad('fnptr_pred_getter_cb_compare_seq_other', 'postcondition', "the element is 0 where another value is stored than the function the getter names",
    [("  h->cb = inc;\n  CERASTES_FOLD(holder(h));\n}\n", "  h->cb = NULL;\n  CERASTES_FOLD(holder(h));\n}  // <- here\n")], base=SEQ, twin=SEQB)
write('Q3', 'negative/fnptr_pred_getter_cb_reject_seq_concat.c', ['rejected cerastes-call_in_annotation @ L{L}'],
      "a function's name compared inside an argument of `cerastes_seq_concat` (and of `_take`, `_drop`, `_at`: the macros repeat the argument under `__typeof__`; M8)",
      edit(SEQ, [("cerastes_seq_of(int, h->cb == inc ? 1 : 0, h->k));\n",
                  "cerastes_seq_concat(cerastes_seq_of(int, h->cb == inc ? 1 : 0), cerastes_seq_of(int, h->k)));  // <- here\n")], 'seqconcat'), twin=SEQB)

pin('two_ensures', 'unsupported_annotation', "a getter of a callback with a second `ensures` beside the null comparison (one clause at most: M8)", '',
    getter=GETTER.replace('    CERASTES_ENSURES(r, r != NULL)\n', '    CERASTES_ENSURES(r, r != NULL)\n    CERASTES_ENSURES(r, h != NULL)  // <- here\n'))

# the other form of a getter's `ensures`: the callback is not set
ISN = INC + """
typedef int fn_t(int);

struct holder {
  fn_t *cb;
};

CERASTES_PREDICATE bool idle(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == NULL;
}

CERASTES_PURE fn_t *idle_cb(struct holder *h)
    CERASTES_REQUIRES(idle(h))
    CERASTES_ENSURES(r, r == NULL)
{
  return cerastes_unfolding(idle(h), h->cb);
}

int look(struct holder *h)
    CERASTES_REQUIRES(idle(h))
    CERASTES_ENSURES(r, idle(h))
{
  CERASTES_CHECK(idle_cb(h) == NULL);
  return h != NULL ? 1 : 0;
}
"""
ISB = 'fnptr_pred_getter_cb_is_null.c'
write('Q3', ISB, ['verified'], "the getter's `ensures(r, r == NULL)` over a predicate with the clause `== NULL`", ISN, native=True)
bad('fnptr_pred_getter_cb_is_null_no_clause', 'postcondition', "the predicate does not say that the member is null, so the getter cannot",
    [("  return cerastes_owns_block(h) && h->cb == NULL;\n", "  return cerastes_owns_block(h);\n"),
     ("  return cerastes_unfolding(idle(h), h->cb);\n", "  return cerastes_unfolding(idle(h), h->cb);  // <- here\n"),
     ("  CERASTES_CHECK(idle_cb(h) == NULL);\n", "")], base=ISN, twin=ISB)

with open(S + 'Q3/DELETE.txt', 'w') as f:
    f.write('tests/memory/negative/fnptr_pred_reject_getter_reads_callback.c\n')

# ---------------------------------------------------------------- the page examples
def doc(part, name, text):
    out = S + part + '/doc/modules/ROOT/examples/memory/' + name
    os.makedirs(os.path.dirname(out), exist_ok=True)
    open(out, 'w').write(text)

PAGE_HEAD = """#include <cerastes.h>
#include <stdlib.h>

typedef int handler_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

struct widget {
  handler_fn *on_click;
};

CERASTES_PREDICATE bool idle(struct widget *w)
{
  return cerastes_owns_block(w) && w->on_click == NULL;
}

CERASTES_PREDICATE bool armed(struct widget *w)
{
  return cerastes_owns_block(w) && w->on_click != NULL;
}
"""
MAKE = """
struct widget *widget_make(void)
    CERASTES_ENSURES(r, idle(r))
{
  struct widget *w = (struct widget *)calloc(1, sizeof(struct widget));
  if (w == NULL) {
    abort();
  }
  CERASTES_FOLD(idle(w));
  return w;
}
"""
DISARM = """
void widget_disarm(struct widget *w)
    CERASTES_REQUIRES(armed(w))
    CERASTES_ENSURES(idle(w))
{
  CERASTES_UNFOLD(armed(w));
  w->on_click = NULL;
  CERASTES_FOLD(idle(w));
}
"""
DESTROY = """
void widget_destroy(struct widget *w)
    CERASTES_REQUIRES(idle(w))
{
  CERASTES_UNFOLD(idle(w));
  free(w);
}
"""
POSITIVE = """
int positive_part(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x > 0 ? x : 0;
}
"""
ARM_BODY = """{
  CERASTES_UNFOLD(idle(w));
  w->on_click = f;
  CERASTES_FOLD(armed(w));
}
"""
PRESS_BODY = """  CERASTES_UNFOLD(armed(w));
  int r = w->on_click(x);
  CERASTES_FOLD(armed(w));
  return r;
}
"""
doc('Q1', 'predicate_callback_idle.c', """// expect: verified
// expect: native-ok
// mode: c23, c++20
// A widget in two states, each with its own predicate: `idle` has no handler, `armed` has one.
// tag::source[]
""" + PAGE_HEAD + MAKE + """
void widget_arm(struct widget *w, handler_fn *f)
    CERASTES_REQUIRES(idle(w) && f != NULL)
    CERASTES_ENSURES(armed(w))
""" + ARM_BODY + """
int widget_press(struct widget *w, int x)
    CERASTES_REQUIRES(armed(w))
    CERASTES_ENSURES(r, armed(w) && r >= 0)
{
""" + PRESS_BODY + DISARM + DESTROY + """// end::source[]
""" + POSITIVE + """
int main(void)
{
  struct widget *w = widget_make();
  widget_arm(w, positive_part);
  int r = widget_press(w, 3);
  widget_disarm(w);
  widget_destroy(w);
  return r >= 0 ? 0 : 1;
}
""")

GET = """
// tag::getter[]
CERASTES_PURE handler_fn *armed_handler(struct widget *w)
    CERASTES_REQUIRES(armed(w))
    CERASTES_ENSURES(r, r != NULL)
{
  return cerastes_unfolding(armed(w), w->on_click);
}
// end::getter[]
"""
ARM = """void widget_arm(struct widget *w, handler_fn *f)
    CERASTES_REQUIRES(idle(w) && f != NULL)
    CERASTES_ENSURES(armed(w) && armed_handler(w) == f)
""" + ARM_BODY
PRESS_CONTRACT = """int widget_press(struct widget *w, int x)
    CERASTES_REQUIRES(armed(w))
    CERASTES_ENSURES(r, armed(w) && armed_handler(w) == cerastes_old_value(armed_handler(w)) && r >= 0)
"""
PAGE_MAIN = """
// tag::main[]
int main(void)
{
  struct widget *w = widget_make();
  widget_arm(w, positive_part);
  int r = widget_press(w, 3);
  CERASTES_CHECK(armed_handler(w) == positive_part);
  widget_disarm(w);
  widget_destroy(w);
  return r >= 0 ? 0 : 1;
}
// end::main[]
"""
ok = (PAGE_HEAD + GET + MAKE + DISARM + DESTROY + POSITIVE + "\n// tag::arm[]\n" + ARM + "\n" + PRESS_CONTRACT + "{\n" + PRESS_BODY +
      "// end::arm[]\n" + PAGE_MAIN)
doc('Q3', 'predicate_callback_getter.c', """// expect: verified
// expect: native-ok
// mode: c23, c++20
// The widget of predicate_callback_idle.c with a getter that names its handler: arming sets it and a press leaves it.
""" + ok)
err = (PAGE_HEAD + GET + MAKE + DISARM + DESTROY + POSITIVE + "\n" + ARM + """
int one_if_positive(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x > 0 ? 1 : 0;
}

// tag::press[]
""" + PRESS_CONTRACT + """{
  widget_disarm(w);
  widget_arm(w, one_if_positive);
""" + PRESS_BODY.replace('  return r;\n', '  return r;  // <- here\n') + """// end::press[]
""" + PAGE_MAIN)
head = """// expect: error postcondition @ L{L}
// mode: c23, c++20
// A press that arms the widget with another function and still promises the old handler. Derived from predicate_callback_getter.c.
"""
n = [i for i, x in enumerate(err.split('\n')) if '// <- here' in x]
assert len(n) == 1
# the page shows the function, so the marker does not stay in it
doc('Q3', 'predicate_callback_getter_error.c', head.replace('{L}', str(head.count('\n') + n[0] + 1)) + err.replace('  // <- here', ''))
