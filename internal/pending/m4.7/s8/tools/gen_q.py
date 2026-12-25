# Writes the drafts of Part Q's commits Q1 and Q2 (record 0076 item 24).  `// <- here` marks the line of an expectation.
# A twin is its positive with exactly the listed replacements; each replacement must match once.
import os
S = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8/test-mutator/'
PRE = "// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction\n"
INC = "#include <cerastes.h>\n#include <limits.h>\n#include <stddef.h>\n#include <stdlib.h>\n"

def edit(body, edits, name):
    for old, new in edits:
        assert body.count(old) == 1, (name, old, body.count(old))
        body = body.replace(old, new)
    return body

def write(part, path, expects, pins, body, mode='c23, c++20', twin=None, native=False, extra=()):
    head_len = len(expects) + (1 if native else 0) + 1 + len(extra) + (1 if twin else 0) + 2
    lines = body.split('\n')
    marks = [i for i, x in enumerate(lines) if '// <- here' in x]
    heads = []
    for e in expects:
        if '{L}' in e:
            assert len(marks) == 1, (path, marks)
            e = e.replace('{L}', str(head_len + marks[0] + 1))
        for k, m in enumerate(marks):
            e = e.replace('{L%d}' % k, str(head_len + m + 1))
        heads.append('// expect: ' + e)
    if native:
        heads.append('// expect: native-ok')
    heads.append('// mode: ' + mode)
    heads += list(extra)
    if twin:
        heads.append('// twin: tests/memory/' + twin)
    heads.append('// Pins: record 0076 item 24: ' + pins)
    out = S + part + '/tests/memory/' + path
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'w') as f:
        f.write('\n'.join(heads) + '\n' + PRE + body)

# ---------------------------------------------------------------- Q1: p->cb == NULL
Q1 = INC + """
struct handler {
  int (*cb)(int);
  int fired;
};

CERASTES_PREDICATE bool idle(struct handler *h)
{
  return cerastes_owns_block(h) && h->cb == NULL;
}

CERASTES_PREDICATE bool armed(struct handler *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static struct handler *handler_create(void)
    CERASTES_ENSURES(r, idle(r))
{
  struct handler *h = (struct handler *)calloc(1, sizeof(struct handler));
  if (h == NULL) {
    abort();
  }
  CERASTES_FOLD(idle(h));
  return h;
}

static void handler_set(struct handler *h, int (*f)(int))
    CERASTES_REQUIRES(idle(h) && f != NULL)
    CERASTES_ENSURES(armed(h))
{
  CERASTES_UNFOLD(idle(h));
  CERASTES_CHECK(h->cb == NULL);
  h->cb = f;
  CERASTES_FOLD(armed(h));
}

static int handler_fire(struct handler *h, int x)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(r, armed(h))
{
  CERASTES_UNFOLD(armed(h));
  int r = h->cb(x);
  CERASTES_FOLD(armed(h));
  return r;
}

static void handler_clear(struct handler *h)
    CERASTES_REQUIRES(armed(h))
    CERASTES_ENSURES(idle(h))
{
  CERASTES_UNFOLD(armed(h));
  h->cb = NULL;
  CERASTES_FOLD(idle(h));
}

static void handler_destroy(struct handler *h)
    CERASTES_REQUIRES(idle(h))
{
  CERASTES_UNFOLD(idle(h));
  free(h);
}

int main(void)
{
  struct handler *h = handler_create();
  handler_set(h, inc);
  int r = handler_fire(h, 1);
  handler_clear(h);
  handler_destroy(h);
  return r > 0 ? 0 : 1;
}
"""
BASE1 = 'fnptr_pred_clause_null.c'
write('Q1', BASE1, ['verified'], "a clause `h->cb == NULL` (the `idle` state) beside `!= NULL` (the `armed` state): `fold` of a `calloc`ed block, `unfold` gives the null, set, call, clear", Q1, native=True)
write('Q1', 'negative/fnptr_pred_clause_null_fold.c', ['error fold @ L{L}'], "`fold` of the `idle` predicate with the callback still set",
      edit(Q1, [("  h->cb = NULL;\n  CERASTES_FOLD(idle(h));\n", "  CERASTES_FOLD(idle(h));  // <- here\n")], 'fold'), twin=BASE1)
write('Q1', 'negative/fnptr_pred_clause_null_call.c', ['error null-dereference @ L{L}'], "what `unfold` of the `idle` predicate gives is null, so a call of the member is refused",
      edit(Q1, [("  CERASTES_CHECK(h->cb == NULL);\n", "  h->cb(0);  // <- here\n")], 'call'), twin=BASE1)
write('Q1', 'negative/fnptr_pred_clause_null_uninit.c', ['error fold @ L{L}', 'error uninitialized @ L{L}'], "a `malloc`ed block's member was never written: the clause `== NULL` is not read from an unwritten cell",
      edit(Q1, [("calloc(1, sizeof(struct handler))", "malloc(sizeof(struct handler))"), ("  CERASTES_FOLD(idle(h));\n  return h;\n", "  h->fired = 0;\n  CERASTES_FOLD(idle(h));  // <- here\n  return h;\n")], 'uninit'), twin=BASE1)

FORMS = INC + """
typedef int fn_t(int);

struct ops {
  fn_t *a;
  fn_t *b;
  fn_t *c;
  fn_t *d;
  fn_t *run;
};

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return o == NULL || (cerastes_owns_block(o) && o->a == 0 && NULL == o->b && o->c == (fn_t *)0 && 0 == o->d && o->run != NULL);
}

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  if (o == NULL) {
    return x;
  }
  CERASTES_UNFOLD(ops(o));
  CERASTES_CHECK(o->a == NULL && o->b == NULL && o->c == NULL && o->d == NULL);
  int r = o->run(x);
  CERASTES_FOLD(ops(o));
  return r;
}

int main(void)
{
  struct ops *none = NULL;
  CERASTES_FOLD(ops(none));
  int x = use(none, 1);
  CERASTES_UNFOLD(ops(none));
  struct ops *o = (struct ops *)calloc(1, sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->run = inc;
  CERASTES_FOLD(ops(o));
  int y = use(o, x);
  CERASTES_UNFOLD(ops(o));
  free(o);
  return y > 0 ? 0 : 1;
}
"""
FB = 'fnptr_pred_clause_null_forms.c'
write('Q1', FB, ['verified'], "the spellings `== 0`, `NULL ==`, `== (fn_t *)0`, `0 ==`, under a nullable predicate's guard, beside `!= NULL` over another member", FORMS, native=True)
write('Q1', 'negative/fnptr_pred_clause_null_forms_fold.c', ['error fold @ L{L}'], "the last of the four null members is set: each clause owes its own `fold` row",
      edit(FORMS, [("  o->run = inc;\n  CERASTES_FOLD(ops(o));\n", "  o->run = inc;\n  o->d = inc;\n  CERASTES_FOLD(ops(o));  // <- here\n")], 'forms'), twin=FB)

CPP = INC + """
struct hook {
  int (*cb)(int);
  int (*other)(int);
  int k;
};

CERASTES_PREDICATE bool quiet(struct hook *h)
{
  return cerastes_owns_block(h) && h->cb == nullptr && nullptr == h->other;
}

int use(struct hook *h)
    CERASTES_REQUIRES(quiet(h))
    CERASTES_ENSURES(r, quiet(h))
{
  CERASTES_UNFOLD(quiet(h));
  CERASTES_CHECK(h->cb == nullptr && h->other == nullptr);
  int r = h->k;
  CERASTES_FOLD(quiet(h));
  return r;
}
"""
write('Q1', 'fnptr_pred_clause_null_cpp.cpp', ['verified'], "`== nullptr` and `nullptr ==` as the null constant of the clause", CPP, mode='c++20', native=True)

with open(S + 'Q1/DELETE.txt', 'w') as f:
    f.write('tests/memory/negative/fnptr_pred_reject_clause_equal_null.c\n')

# ---------------------------------------------------------------- Q2: p->cb == f, != f
FN = INC + """
struct ops {
  int (*a)(int);
  int (*b)(int);
  int (*c)(int);
  int (*d)(int);
  int (*e)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int ext(int x)
    CERASTES_ENSURES(r, r == 0);

int later(int x);

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return cerastes_owns_block(o) && o->a == inc && later == o->b && o->c == &inc && &ext == o->d && o->e == ext;
}

int later(int x)
{
  return x > 0 ? x - 1 : 0;
}

struct ops *create(void)
    CERASTES_ENSURES(r, ops(r))
{
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->a = inc;
  o->b = later;
  o->c = inc;
  o->d = ext;
  o->e = ext;
  CERASTES_FOLD(ops(o));
  return o;
}

int run(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  CERASTES_UNFOLD(ops(o));
  CERASTES_CHECK(o->a == inc && o->b == later && o->c == inc && o->d == ext && o->e == ext);
  CERASTES_CHECK(o->a != o->b);
  int a = o->a(x);
  int b = o->b(a);
  int c = o->c(b);
  int d = o->d(c);
  int e = o->e(d);
  CERASTES_FOLD(ops(o));
  return e;
}

void refill(struct ops *o, int (*g)(int))
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(ops(o))
{
  CERASTES_UNFOLD(ops(o));
  if (g == inc) {
    o->a = g;
  }
  CERASTES_FOLD(ops(o));
}
"""
FNB = 'fnptr_pred_clause_fn.c'
write('Q2', FNB, ['verified'], "clauses `== f`: either side, `f` and `&f`, a function only declared, one defined after the predicate; after `unfold` each call needs no null test and the identity is known", FN, native=True)
# the `static` function, in a file of its own
STF = INC + """
struct holder {
  int (*cb)(int);
};

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

// `static`, since C refuses a `static` function in an inline function that is not; `maybe_unused`, since only annotations apply it
[[maybe_unused]] CERASTES_PREDICATE static bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_CHECK(h->cb == &inc);
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}
"""
write('Q2', 'fnptr_pred_clause_fn_static_function.c', ['verified'], "a clause that names a `static` function, in a `static` predicate", STF, native=True)
write('Q2', 'negative/fnptr_pred_clause_fn_fold_other.c', ['error fold @ L{L}'], "`fold` with another function of the type in the member",
      edit(FN, [("  o->a = inc;\n", "  o->a = later;\n"), ("  CERASTES_FOLD(ops(o));\n  return o;\n", "  CERASTES_FOLD(ops(o));  // <- here\n  return o;\n")], 'other'), twin=FNB)
write('Q2', 'negative/fnptr_pred_clause_fn_fold_unknown.c', ['error fold @ L{L}'], "`fold` of `== f` over a value that this unit does not know",
      edit(FN, [("  if (g == inc) {\n    o->a = g;\n  }\n  CERASTES_FOLD(ops(o));\n", "  o->a = g;\n  CERASTES_FOLD(ops(o));  // <- here\n")], 'unknown'), twin=FNB)
write('Q2', 'negative/fnptr_pred_clause_fn_fold_null.c', ['error fold @ L{L}'], "`fold` with null in a member whose clause names a function",
      edit(FN, [("  o->b = later;\n", "  o->b = NULL;\n"), ("  CERASTES_FOLD(ops(o));\n  return o;\n", "  CERASTES_FOLD(ops(o));  // <- here\n  return o;\n")], 'null'), twin=FNB)

CT = INC + """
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
  return cerastes_owns_block(h) && h->cb == step;
}

int run(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(3);
  CERASTES_CHECK(r > 3);
  CERASTES_FOLD(holder(h));
  return r;
}
"""
CTB = 'fnptr_pred_clause_fn_ct.c'
write('Q2', CTB, ['verified'], "a member of a contract type and a clause naming a function that promises more: the call after `unfold` gives the type's `ensures`", CT, native=True)
write('Q2', 'negative/fnptr_pred_clause_fn_ct_own_contract.c', ['error check @ L{L}'], "the clause gives identity only: the named function's own stronger `ensures` is not learned at the call",
      edit(CT, [("  CERASTES_CHECK(r > 3);\n", "  CERASTES_CHECK(r == 4);  // <- here\n")], 'own'), twin=CTB)
write('Q2', 'negative/fnptr_pred_clause_fn_ct_weak_ensures.c', ['error function-type:postcondition @ L{L}'], "a function named in the clause only, whose `ensures` is weaker than the type's: the conversion is at the clause",
      edit(CT, [("    CERASTES_ENSURES(r, r == x + 1)\n{\n  return x + 1;\n}", "    CERASTES_ENSURES(r, r >= x)\n{\n  return x + 1;\n}"), ("h->cb == step;\n", "h->cb == step;  // <- here\n")], 'weak'), twin=CTB)
write('Q2', 'negative/fnptr_pred_clause_fn_ct_strong_requires.c', ['error function-type:precondition @ L{L}'], "a function named in the clause only, which needs more than the type's `requires` gives",
      edit(CT, [("int step(int x)\n    CERASTES_REQUIRES(0 <= x && x < 100)", "int step(int x)\n    CERASTES_REQUIRES(0 < x && x < 100)"), ("h->cb == step;\n", "h->cb == step;  // <- here\n")], 'strong'), twin=CTB)

NE = INC + """
struct holder {
  int (*cb)(int);
};

int stop(int x)
{
  return x;
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != stop;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_CHECK(h->cb != stop);
  if (h->cb != NULL) {
    x = h->cb(x);
  }
  CERASTES_FOLD(holder(h));
  return x;
}

void put(struct holder *h, int (*g)(int))
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(holder(h))
{
  CERASTES_UNFOLD(holder(h));
  if (g != stop) {
    h->cb = g;
  }
  CERASTES_FOLD(holder(h));
}

int main(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(holder(h));
  int r = run(h, 1);
  CERASTES_UNFOLD(holder(h));
  h->cb = NULL;
  CERASTES_FOLD(holder(h));
  r = run(h, r);
  CERASTES_UNFOLD(holder(h));
  free(h);
  return r > 0 ? 0 : 1;
}
"""
NEB = 'fnptr_pred_clause_fn_ne.c'
write('Q2', NEB, ['verified'], "a clause `!= f`: `fold` with another function and with null; the call after `unfold` has its own null test", NE, native=True)
write('Q2', 'negative/fnptr_pred_clause_fn_ne_no_test.c', ['error null-dereference @ L{L}'], "`!= f` does not say that the member is not null",
      edit(NE, [("  if (h->cb != NULL) {\n    x = h->cb(x);\n  }\n", "  x = h->cb(x);  // <- here\n")], 'test'), twin=NEB)
write('Q2', 'negative/fnptr_pred_clause_fn_ne_fold_unknown.c', ['error fold @ L{L}'], "`fold` of `!= f` over a value that this unit does not know: it may be `f`",
      edit(NE, [("  if (g != stop) {\n    h->cb = g;\n  }\n  CERASTES_FOLD(holder(h));\n", "  h->cb = g;\n  CERASTES_FOLD(holder(h));  // <- here\n")], 'neunknown'), twin=NEB)
write('Q2', 'negative/fnptr_pred_clause_fn_ne_fold.c', ['error fold @ L{L}'], "`fold` of a `!= f` clause with `f` in the member",
      edit(NE, [("  h->cb = NULL;\n  CERASTES_FOLD(holder(h));\n", "  h->cb = stop;\n  CERASTES_FOLD(holder(h));  // <- here\n")], 'nefold'), twin=NEB)

# a function that only a clause converts is escaped (item 8 (a)): the control has no conversion of it at all
ESC = INC + """
struct holder {
  int (*cb)(int);
};

typedef void hook_fn(void);

hook_fn *get_hook(void)
    CERASTES_ENSURES(1 == 1);

static int tick(int x)
{
  static int n;
  hook_fn *hook = get_hook();
  n = x;
  if (hook != NULL) {
    hook();
  }
  CERASTES_CHECK(n == x);
  return n;
}

[[maybe_unused]] CERASTES_PREDICATE static bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb != NULL;
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int r = h->cb(1);
  CERASTES_FOLD(holder(h));
  return r + 0 * tick(0);
}
"""
ESCB = 'fnptr_pred_clause_fn_static.c'
# No function calls `tick`: a contract that holds an instance cannot stand beside the atom of a `static` local that its function may reach (record 0069 item 4; record 0076, "Two limits"), and an exported caller of `tick` would be a function that `hook` may call (item 8 (a))
ESCOK = edit(ESC, [('static int tick(int x)', '[[maybe_unused]] static int tick(int x)'),
                   ('int use(struct holder *h)\n', 'void touch([[maybe_unused]] struct holder *h)\n'),
                   ('    CERASTES_ENSURES(r, holder(h))\n{\n  CERASTES_UNFOLD(holder(h));\n  int r = h->cb(1);\n  CERASTES_FOLD(holder(h));\n  return r + 0 * tick(0);\n}\n',
                    '    CERASTES_ENSURES(holder(h))\n{\n  CERASTES_UNFOLD(holder(h));\n  CERASTES_FOLD(holder(h));\n}\n')], 'escape-base')
write('Q2', ESCB, ['verified'], "the control of `negative/fnptr_pred_clause_fn_static_escaped.c`: no clause names `tick`, so no function of another file can reach its `static` local", ESCOK, native=True)
ESC_N = edit(ESCOK,
             [("h->cb != NULL;", "h->cb == tick;"), ("  CERASTES_CHECK(n == x);\n", "  CERASTES_CHECK(n == x);  // <- here\n")], 'escape')
write('Q2', 'negative/fnptr_pred_clause_fn_static_escaped.c', ['error check @ L{L}'], "a function that a clause names is converted and so escaped (item 8 (a)): a call through a pointer that this unit does not know may reach it, and its `static` local is unknown after that call",
      ESC_N, twin=ESCB)

REC = edit(CT, [("int step(int x)\n    CERASTES_REQUIRES(0 <= x && x < 100)\n    CERASTES_ENSURES(r, r == x + 1)\n{\n  return x + 1;\n}",
                 "int step(int x)\n    CERASTES_REQUIRES(0 <= x && x < 100)\n    CERASTES_ENSURES(r, r == x + 1)\n{\n  step_fn *again = NULL;\n  if (again != NULL) {\n    (void)again(x);\n  }\n  return x + 1;\n}"),
                ("h->cb == step;\n", "h->cb == step;  // <- here\n")], 'rec')
write('Q2', 'negative/fnptr_pred_clause_fn_recursion.c', ['rejected cerastes-function_pointer_recursion @ L{L}'], "a recursion that closes through the named function: the only conversion on the cycle is the clause",
      REC, twin=CTB)

header = """// The holder of `fnptr_pred_clause_fn_header.c`: a predicate of a program's own header that names a function.
#include <cerastes.h>

struct holder {
  int (*cb)(int);
};

int inc(int x);

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}
"""
os.makedirs(S + 'Q2/tests/memory/headers', exist_ok=True)
open(S + 'Q2/tests/memory/headers/fnptr_pred_clause.h', 'w').write(header)
HDR = INC + """#include "headers/fnptr_pred_clause.h"

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  CERASTES_CHECK(h->cb == inc);
  int r = h->cb(x);
  CERASTES_FOLD(holder(h));
  return r;
}
"""
write('Q2', 'fnptr_pred_clause_fn_header.c', ['verified'], "the predicate and its clause `== f` stand in a header of the program", HDR, native=True)

write('Q1', 'negative/fnptr_pred_clause_null_cpp_check.cpp', ['error check @ L{L}'], "`unfold` of a `== nullptr` clause gives the null, so the contrary `check` fails",
      edit(CPP, [("  CERASTES_CHECK(h->cb == nullptr && h->other == nullptr);\n", "  CERASTES_CHECK(h->cb != nullptr);  // <- here\n")], 'cpp'), mode='c++20', twin='fnptr_pred_clause_null_cpp.cpp')
write('Q2', 'negative/fnptr_pred_clause_fn_header_check.c', ['error check @ L{L}'], "the header's clause gives the identity, so the contrary `check` fails",
      edit(HDR, [('#include "headers/fnptr_pred_clause.h"\n', '#include "../headers/fnptr_pred_clause.h"\n'), ("  CERASTES_CHECK(h->cb == inc);\n", "  CERASTES_CHECK(h->cb != inc);  // <- here\n")], 'header'), twin='fnptr_pred_clause_fn_header.c')
write('Q2', 'negative/fnptr_pred_clause_fn_static_function_check.c', ['error check @ L{L}'], "the identity of a `static` function after `unfold`: the contrary `check` fails",
      edit(STF, [("  CERASTES_CHECK(h->cb == &inc);\n", "  CERASTES_CHECK(h->cb != &inc);  // <- here\n")], 'stf'), twin='fnptr_pred_clause_fn_static_function.c')

# ---- named only as a nested instance
NEST = INC + '''
typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r > x);

struct inner {
  step_fn *cb;
};

struct outer {
  struct inner *in;
  int k;
};

int step(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

// no contract, `fold` or `unfold` names `inner`: it is read for `outer`'s body only
CERASTES_PREDICATE bool inner(struct inner *i)
{
  return cerastes_owns_block(i) && i->cb == step;
}

CERASTES_PREDICATE bool outer(struct outer *o)
{
  return cerastes_owns_block(o) && inner(o->in);
}

int run(struct outer *o)
    CERASTES_REQUIRES(outer(o))
    CERASTES_ENSURES(r, outer(o))
{
  CERASTES_UNFOLD(outer(o));
  int k = o->k;
  CERASTES_FOLD(outer(o));
  return k;
}
'''
NESTB = 'fnptr_pred_clause_fn_nested.c'
write('Q2', NESTB, ['verified'], "a predicate named only as a nested instance: its clause's conversion is read before the dispatchers are written", NEST, native=True)
write('Q2', 'negative/fnptr_pred_clause_fn_nested_weak.c', ['error function-type:postcondition @ L{L}'], "the function that only the nested predicate's clause names does not satisfy the type",
      edit(NEST, [("    CERASTES_ENSURES(r, r == x + 1)\n{", "    CERASTES_ENSURES(r, r >= x)\n{"), ("i->cb == step;\n", "i->cb == step;  // <- here\n")], 'nested'), twin=NESTB)

def pin(name, tag, pins, members, pred, funcs, mode='c23, c++20', extra=(), warn=()):
    body = INC + "\n" + funcs + "\nstruct holder {\n" + members + "};\n\n" + pred + """
int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  return 0;
}
"""
    write('Q2', 'negative/fnptr_pred_clause_fn_reject_' + name + '.c', ['rejected ' + tag + ' @ L{L}'] + ['frontend-warning ' + w + ' @ L{L}' for w in warn], pins, body, mode=mode, twin=FNB, extra=extra)

INCF = "int inc(int x)\n{\n  return x < INT_MAX ? x + 1 : x;\n}\n"
def pred(expr, mark_decl=False):
    return ("CERASTES_PREDICATE bool holder(struct holder *h)" + ("  // <- here" if mark_decl else "") +
            "\n{\n  return cerastes_owns_block(h) && " + expr + ";" + ("" if mark_decl else "  // <- here") + "\n}\n")

pin('cast', 'cerastes-unsupported_expression', "a designator under a written cast is at no conversion site (item 4)",
    "  int (*cb)(int);\n", pred("h->cb == (int (*)(int))inc"), INCF)
pin('signature', 'incompatible_operands', "a function of another signature than the member's type: the front end refuses the comparison (the check of item 4 is reached by `..._reject_enum.c`)",
    "  int (*cb)(int);\n", pred("h->cb == wide"), "long wide(long x)\n{\n  return x;\n}\n", mode='c23', extra=['// c-only: in C++ the comparison is an error of the front end'])
pin('enum', 'cerastes-unsupported_expression', "C's compatible types are not one type: a function that takes an enumeration, named for a member of type `void (*)(unsigned)` (item 4)",
    "  void (*cb)(unsigned);\n", pred("h->cb == paint"), "enum color { RED, GREEN };\n\nvoid paint(enum color x)\n{\n}\n", mode='c23', extra=["// c-only: C's compatible enumeration types"])
pin('main', 'cerastes-unsupported_expression', "a clause that names `main` (item 4, \"Not built\")",
    "  int (*cb)(void);\n", pred("h->cb == main"), "int main(void)\n{\n  return 0;\n}\n", mode='c23', extra=['// c-only: C++ forbids the address of `main` in the front end or has its own rules'])
pin('pure', 'cerastes-unsupported_expression', "a clause that names a `pure` function (item 4)",
    "  bool (*cb)(int);\n", pred("h->cb == positive"), "CERASTES_PURE bool positive(int x)\n{\n  return x > 0;\n}\n")
pin('twice', 'cerastes-predicate', "two clauses over one member",
    "  int (*cb)(int);\n", pred("h->cb == inc && h->cb != NULL", True), INCF)
pin('or', 'cerastes-predicate', "`||` of two clauses",
    "  int (*cb)(int);\n", pred("(h->cb == inc || h->cb == NULL)", True), INCF)
pin('star', 'cerastes-predicate', "`(*h).cb == f` is another node than `h->cb == f` and is refused",
    "  int (*cb)(int);\n", pred("(*h).cb == inc", True), INCF)
pin('two_members', 'cerastes-predicate', "`==` of two members is no clause",
    "  int (*cb)(int);\n  int (*other)(int);\n", pred("h->cb == h->other", True), INCF)

# the body that nothing applies (item 8, question 834; item 24, "The unread body")
UN = INC + """
struct holder {
  int (*cb)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}
"""
UNB = 'fnptr_pred_clause_fn_unread.c'
write('Q2', UNB, ['verified'], "a predicate that nothing applies compares its member with a function: the scan of unread bodies lets the designator pass", UN, native=True,
      extra=['// twin-exempt: the twins are the rejected tests negative/fnptr_pred_clause_fn_unread_*.c: a predicate that nothing applies has no row to fail'])
write('Q2', 'negative/fnptr_pred_clause_fn_unread_comma.c', ['rejected cerastes-call_in_annotation @ L{L0}', 'rejected cerastes-call_in_annotation @ L{L1}'],
      "in an unread body a designator that is not the operand itself (a comma) is refused, on its own line beside the refusal of the call",
      edit(UN, [("int inc(int x)", "void steal(void)\n{\n}\n\nint inc(int x)"), ("h->cb == inc;\n", "h->cb == (steal(),  // <- here\n      inc);  // <- here\n")], 'comma'), twin=UNB)
write('Q2', 'negative/fnptr_pred_clause_fn_unread_local.c', ['rejected cerastes-call_in_annotation @ L{L}'],
      "in an unread body a function stored in a local first is refused",
      edit(UN, [("  return cerastes_owns_block(h) && h->cb == inc;\n", "  int (*f)(int) = inc;  // <- here\n  return cerastes_owns_block(h) && h->cb == f;\n")], 'local'), twin=UNB)

CLAUSE = "  return cerastes_owns_block(h) && h->cb == inc;\n"
def unread(name, pins, new, expects=['rejected cerastes-call_in_annotation @ L{L}']):
    write('Q2', 'negative/fnptr_pred_clause_fn_unread_' + name + '.c', expects, pins,
          edit(UN, [(CLAUSE, new)], name), twin=UNB)
unread('cast', "in an unread body a designator under a cast is not the operand", "  return cerastes_owns_block(h) && h->cb == (int (*)(int))inc;  // <- here\n")
unread('other_read', "in an unread body the other operand is a member of a local, not of a parameter",
       "  struct holder *q = h;\n  return cerastes_owns_block(h) && q->cb == inc;  // <- here\n")
unread('assign', "in an unread body the other operand is a store, not a read: the designator that is compared is refused as the stored one is (each on a line of its own)",
       "  return cerastes_owns_block(h) && (h->cb = inc)  // <- here\n      == inc;  // <- here\n", ['rejected cerastes-call_in_annotation @ L{L0}', 'rejected cerastes-call_in_annotation @ L{L1}'])
unread('call_beside', "in an unread body the exemption is by the node: a call of the same function beside the comparison is refused",
       "  return cerastes_owns_block(h) && h->cb == inc && inc(1) > 0;  // <- here\n")
UNG = UN + """
CERASTES_PURE bool holds_inc(struct holder *h)
{
  return cerastes_unfolding(holder(h), h->cb == inc);
}
"""
write('Q2', 'fnptr_pred_clause_fn_unread_getter.c', ['verified'], "a comparing getter that nothing applies passes the scan", UNG, native=True,
      extra=['// twin-exempt: the twins are the rejected tests negative/fnptr_pred_clause_fn_unread_*.c: a body that nothing applies has no row to fail'])

SELF = INC + """
struct holder;
CERASTES_PREDICATE bool holder(struct holder *h);

struct holder {
  int (*cb)(struct holder *);
  int n;
};

int count(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h));

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == count;  // <- here
}

int count(struct holder *h)
{
  CERASTES_UNFOLD(holder(h));
  h->n = 1;
  CERASTES_FOLD(holder(h));
  return 0;
}

int use(struct holder *h)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  CERASTES_UNFOLD(holder(h));
  int (*f)(struct holder *) = h->cb;
  CERASTES_FOLD(holder(h));
  return f(h);
}
"""
write('Q2', 'negative/fnptr_pred_clause_fn_self_contract.c', ['error function-type:permission @ L{L}'], "the named function's own contract applies the predicate that names it: it is read after the predicate's body, and a plain function type gives no instance", SELF, twin=FNB)

NUL = INC + """
struct ops {
  int (*on)(int);
  int (*off)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PREDICATE bool ops(struct ops *o)
{
  return o == NULL || (cerastes_owns_block(o) && o->on == inc && o->off != dec);
}

int use(struct ops *o, int x)
    CERASTES_REQUIRES(ops(o))
    CERASTES_ENSURES(r, ops(o))
{
  if (o == NULL) {
    return x;
  }
  CERASTES_UNFOLD(ops(o));
  CERASTES_CHECK(o->on == inc && o->off != dec);
  int r = o->on(x);
  CERASTES_FOLD(ops(o));
  return r;
}

int main(void)
{
  struct ops *none = NULL;
  CERASTES_FOLD(ops(none));
  int x = use(none, 1);
  CERASTES_UNFOLD(ops(none));
  struct ops *o = (struct ops *)calloc(1, sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->on = inc;
  o->off = inc;
  CERASTES_FOLD(ops(o));
  int y = use(o, x);
  CERASTES_UNFOLD(ops(o));
  free(o);
  return y > 0 ? 0 : 1;
}
"""
NULB = 'fnptr_pred_clause_fn_nullable.c'
write('Q2', NULB, ['verified'], "clauses `== f` and `!= f` under a nullable predicate's guard: `fold` of the null object owes neither", NUL, native=True)
write('Q2', 'negative/fnptr_pred_clause_fn_nullable_fold_eq.c', ['error fold @ L{L}'], "the guarded `== f` clause owes its `fold` row for an object",
      edit(NUL, [("  o->on = inc;\n  o->off = inc;\n  CERASTES_FOLD(ops(o));\n", "  o->on = dec;\n  o->off = inc;\n  CERASTES_FOLD(ops(o));  // <- here\n")], 'nulleq'), twin=NULB)
write('Q2', 'negative/fnptr_pred_clause_fn_nullable_fold_ne.c', ['error fold @ L{L}'], "the guarded `!= f` clause owes its `fold` row for an object",
      edit(NUL, [("  o->off = inc;\n  CERASTES_FOLD(ops(o));\n", "  o->off = dec;\n  CERASTES_FOLD(ops(o));  // <- here\n")], 'nullne'), twin=NULB)

with open(S + 'Q2/DELETE.txt', 'w') as f:
    f.write('tests/memory/negative/fnptr_pred_reject_clause_equal_designator.c\ntests/memory/negative/fnptr_pred_reject_clause_designator.c\n')
