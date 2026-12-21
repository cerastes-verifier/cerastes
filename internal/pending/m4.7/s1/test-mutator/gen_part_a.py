#!/usr/bin/env python3
# Writes Part A's pre-registered tests and INDEX.md under $S/part-a-tests/.
# A line of a body that ends in "//!" is an expected error line; "//!w" also a
# front-end warning at that line.  Expect line numbers are computed from them.
import os, sys, textwrap
ROOT = os.path.dirname(os.path.abspath(__file__)) + "/../part-a-tests"
T = []   # (name, negative, items, kind, cats, twin, mode, pins, unsure, body)

PREG = "Pre-registered from record 0076 (draft of 2026-12-21), before any run"

def pos(name, items, pins, body, mode="c23, c++20", unsure=None):
    T.append((name, False, items, "verified", [], None, mode, pins, unsure, body))

def err(name, items, cats, twin, pins, body, mode="c23, c++20", unsure=None):
    T.append((name, True, items, "error", cats, twin, mode, pins, unsure, body))

def rej(name, items, cats, twin, pins, body, mode="c23, c++20", unsure=None):
    T.append((name, True, items, "rejected", cats, twin, mode, pins, unsure, body))

HDR = "#include <cerastes.h>\n#include <limits.h>\n#include <stddef.h>\n"
INC = """
int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}
"""
DEC = """
int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}
"""
APPLY = """
int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}
"""
POSF = """
int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}
"""

# ---- calls and null ---------------------------------------------------------
pos("fnptr_call", "3, 4, 6",
    "a call through a pointer parameter under `f != NULL`, and a designator passed as an argument (one implementer)",
    HDR + INC + APPLY + """
int use(int x)
{
  return apply(inc, x);
}
""")
err("fnptr_call_no_null_check", "6", ["null-dereference"], "fnptr_call",
    "the `fp != NULL` row of a call through a pointer, at the call",
    HDR + INC + """
int apply(int (*f)(int), int x)
{
  return f(x);  //!
}
""")
err("fnptr_call_passes_null", "3, 6", ["precondition"], "fnptr_call",
    "a null constant passed where the callee requires `f != NULL`: an ordinary `precondition` at that call",
    HDR + APPLY + """
int use(int x)
{
  return apply(NULL, x);  //!
}
""")
pos("fnptr_call_spellings", "6",
    "the three spellings of a call through a pointer: `f(x)`, `(*f)(x)`, `(f)(x)`",
    HDR + INC + """
int plain(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return (f)(x);
}

int starred(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return (*f)(x);
}

int use(int x)
{
  int a = plain(inc, x);
  return starred(inc, a);
}
""")
err("fnptr_call_spellings_starred_null", "6", ["null-dereference"], "fnptr_call_spellings",
    "`(*f)(x)` has the same `fp != NULL` row as `f(x)`",
    HDR + """
int starred(int (*f)(int), int x)
{
  return (*f)(x);  //!
}
""")
pos("fnptr_call_void", "1, 6",
    "a `void (*)(void)` pointer called as a statement",
    HDR + """
void noop(void)
{
}

void run(void (*op)(void))
    CERASTES_REQUIRES(op != NULL)
{
  op();
}

void use(void)
{
  void (*p)(void) = noop;
  p();
  run(p);
}
""")
err("fnptr_call_void_null", "6", ["null-dereference"], "fnptr_call_void",
    "a call of a local that holds the null constant",
    HDR + """
void use(void)
{
  void (*p)(void) = NULL;
  p();  //!
}
""")
GUARDS = HDR + INC + """
int by_compare(int (*f)(int), int x)
{
  if (f != NULL) {
    return f(x);
  }
  return 0;
}

int by_truth(int (*f)(int), int x)
{
  if (f) {
    return f(x);
  }
  return 0;
}

int by_not(int (*f)(int), int x)
{
  if (!f) {
    return 0;
  }
  return f(x);
}

int by_arm(int (*f)(int), int x)
{
  return f ? f(x) : 0;
}

int by_and(int (*f)(int), int x)
{
  return f != NULL && f(x) > 0;
}

int use(int x)
{
  return by_compare(inc, x) != 0 && by_truth(NULL, x) == 0 && by_not(inc, x) != 0 && by_arm(NULL, x) == 0 && by_and(inc, x) != 0;
}
"""
pos("fnptr_null_guards", "2, 6",
    "`f != NULL`, `f` as a condition, `!f`, `f ? f(x) : 0` and `f != NULL && f(x)` each give the call its `fp != NULL`",
    GUARDS)
err("fnptr_null_guard_inverted", "2, 6", ["null-dereference"], "fnptr_null_guards",
    "the call in the branch where the pointer IS null",
    HDR + """
int by_compare(int (*f)(int), int x)
{
  if (f == NULL) {
    return f(x);  //!
  }
  return 0;
}
""")
err("fnptr_null_guard_not", "2, 6", ["null-dereference"], "fnptr_null_guards",
    "`if (!f)` calls on the null path",
    HDR + """
int by_not(int (*f)(int), int x)
{
  if (!f) {
    return f(x);  //!
  }
  return 0;
}
""")
err("fnptr_null_guard_arm", "2, 6", ["null-dereference"], "fnptr_null_guards",
    "the arms of `?:` swapped",
    HDR + """
int by_arm(int (*f)(int), int x)
{
  return f ? 0 : f(x);  //!
}
""")
err("fnptr_null_guard_order", "2, 6", ["null-dereference"], "fnptr_null_guards",
    "the test after the call: `f(x) > 0 && f != NULL`",
    HDR + """
int by_and(int (*f)(int), int x)
{
  return f(x) > 0 && f != NULL;  //!
}
""")
pos("fnptr_uninit_assigned", "6",
    "a pointer local without an initializer, assigned on both branches and then called",
    HDR + INC + DEC + """
int pick(int c, int x)
{
  int (*p)(int);
  if (c != 0) {
    p = inc;
  } else {
    p = dec;
  }
  return p(x);
}
""")
err("fnptr_uninit_one_branch", "6", ["uninitialized"], "fnptr_uninit_assigned",
    "the callee expression is a read of the local (record 0019): assigned on one branch only",
    HDR + INC + """
int pick(int c, int x)
{
  int (*p)(int);
  if (c != 0) {
    p = inc;
  }
  return p(x);  //!
}
""", unsure="exactly one error: the `fp != NULL` row on the unassigned value could add `null-dereference` at the same line (pointer_uninit_read.c reports only `uninitialized`)")

# ---- values: == != assignment ?: passing ------------------------------------
pos("fnptr_equal_designator", "2, 4",
    "a pointer compared with `f` and `&f`: the same function has one number, two functions have two, both are not null",
    HDR + INC + DEC + """
int identity_of(void)
{
  int (*p)(int) = inc;
  CERASTES_CHECK(p == inc);
  CERASTES_CHECK(&inc == p);
  CERASTES_CHECK(p != dec);
  CERASTES_CHECK(p != NULL);
  return p(0);
}
""")
err("fnptr_equal_designator_wrong", "2, 4", ["check"], "fnptr_equal_designator",
    "two functions never have one number",
    HDR + INC + DEC + """
int identity_of(void)
{
  int (*p)(int) = inc;
  CERASTES_CHECK(p == dec);  //!
  return p(0);
}
""")
err("fnptr_equal_designator_null", "2", ["check"], "fnptr_equal_designator",
    "a converted function is never the null pointer",
    HDR + INC + """
int identity_of(void)
{
  int (*p)(int) = inc;
  CERASTES_CHECK(p == NULL);  //!
  return p(0);
}
""")
pos("fnptr_equal_params", "2, 3",
    "`==` and `!=` between two pointer values of one type",
    HDR + """
int same(int (*f)(int), int (*g)(int))
    CERASTES_REQUIRES(f == g)
    CERASTES_ENSURES(r, r == 1)
{
  return f == g;
}

int differ(int (*f)(int), int (*g)(int))
    CERASTES_REQUIRES(f != g)
    CERASTES_ENSURES(r, r == 1)
{
  return f != g;
}
""")
err("fnptr_equal_params_unknown", "2, 3", ["postcondition"], "fnptr_equal_params",
    "nothing is known about two pointer parameters",
    HDR + """
int same(int (*f)(int), int (*g)(int))
    CERASTES_ENSURES(r, r == 1)
{
  return f == g;  //!
}
""")
pos("fnptr_contract_designator", "4, 6",
    "a designator as an operand of `==` in `requires` and `ensures`; `f == inc || f == dec` gives the call its `fp != NULL`",
    HDR + INC + DEC + """
int either(int (*f)(int), int x)
    CERASTES_REQUIRES(f == inc || f == dec)
{
  return f(x);
}

int is_inc(int (*f)(int))
    CERASTES_ENSURES(r, r == (f == inc))
{
  return f == inc;
}

int use(int x)
{
  int a = either(inc, x);
  int b = either(dec, a);
  return is_inc(inc) == 1 && b != 0;
}
""")
err("fnptr_contract_designator_or_null", "4, 6", ["null-dereference"], "fnptr_contract_designator",
    "a `requires` that also admits null does not give the call its `fp != NULL`",
    HDR + INC + """
int either(int (*f)(int), int x)
    CERASTES_REQUIRES(f == inc || f == NULL)
{
  return f(x);  //!
}
""")
err("fnptr_contract_designator_unmet", "4", ["precondition"], "fnptr_contract_designator",
    "a caller that passes another function than the one the `requires` names",
    HDR + INC + DEC + """
int only_inc(int (*f)(int), int x)
    CERASTES_REQUIRES(f == inc)
{
  return f(x);
}

int use(int x)
{
  return only_inc(dec, x);  //!
}
""")
pos("fnptr_local_reassign", "2",
    "a pointer local assigned a designator, another one and the null constant",
    HDR + INC + DEC + """
int walk(int x)
{
  int (*p)(int) = inc;
  int a = p(x);
  p = dec;
  CERASTES_CHECK(p == dec);
  int b = p(a);
  p = NULL;
  CERASTES_CHECK(p == NULL);
  return p == NULL ? b : p(b);
}
""")
err("fnptr_local_reassign_stale", "2", ["check"], "fnptr_local_reassign",
    "the value of the first assignment is gone after the second",
    HDR + INC + DEC + """
int walk(int x)
{
  int (*p)(int) = inc;
  int a = p(x);
  p = dec;
  CERASTES_CHECK(p == inc);  //!
  return p(a);
}
""")
err("fnptr_local_reassign_null_call", "2, 6", ["null-dereference"], "fnptr_local_reassign",
    "a call after the local was set to null",
    HDR + INC + """
int walk(int x)
{
  int (*p)(int) = inc;
  int a = p(x);
  p = NULL;
  return p(a);  //!
}
""")
pos("fnptr_conditional", "2, 4",
    "`?:` whose arms are two designators, and a designator against a pointer value",
    HDR + INC + DEC + """
int choose(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : dec;
  CERASTES_CHECK(p == inc || p == dec);
  return p(x);
}

int fallback(int (*f)(int), int x)
{
  int (*p)(int) = f != NULL ? f : inc;
  return p(x);
}
""")
err("fnptr_conditional_null_arm", "2, 6", ["null-dereference"], "fnptr_conditional",
    "one arm of `?:` is the null constant",
    HDR + INC + """
int choose(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : NULL;
  return p(x);  //!
}
""")
err("fnptr_conditional_one_arm", "2", ["check"], "fnptr_conditional",
    "after `?:` the value is either arm's",
    HDR + INC + DEC + """
int choose(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : dec;
  CERASTES_CHECK(p == inc);  //!
  return p(x);
}
""")
pos("fnptr_pass_through", "3, 6",
    "a pointer parameter and a pointer local passed on to another function",
    HDR + INC + APPLY + """
int apply2(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  int a = apply(f, x);
  return apply(f, a);
}

int use(int x)
{
  int (*p)(int) = inc;
  return apply2(p, x);
}
""")
err("fnptr_pass_through_unchecked", "3, 6", ["precondition"], "fnptr_pass_through",
    "passed on without the callee's `f != NULL`: the `precondition` is at the inner call",
    HDR + APPLY + """
int apply2(int (*f)(int), int x)
{
  return apply(f, x);  //!
}
""")
pos("fnptr_designator_forms", "4",
    "`f`, `&f`, `(f)` and `(&f)` at an argument and at an initializer; a `static` implementer declared before its conversion and defined after",
    HDR + INC + APPLY + """
static int later(int x);

int use(int x)
{
  int (*p)(int) = &inc;
  int (*q)(int) = (later);
  int a = apply(inc, x);
  a = apply(&inc, a);
  a = apply((inc), a);
  a = apply((&inc), a);
  a = apply(p, a);
  return apply(q, a);
}

static int later(int x)
{
  return x;
}
""")
err("fnptr_designator_forms_null", "4", ["precondition"], "fnptr_designator_forms",
    "the integer constant 0 is the null pointer at an argument",
    HDR + APPLY + """
int use(int x)
{
  return apply(0, x);  //!
}
""")
pos("fnptr_plain_types", "1",
    "a typedef of a pointer, a typedef of a function type and a parameter declared with a function type are one plain type by signature",
    HDR + INC + """
typedef int (*unop)(int);
typedef int unop_fn(int);

int by_typedef(unop f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int by_function_type(unop_fn *f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return by_typedef(f, x);
}

int by_adjusted(int f(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return by_function_type(f, x);
}

int use(int x)
{
  unop p = inc;
  return by_adjusted(p, x);
}
""")
err("fnptr_plain_types_null", "1, 6", ["precondition"], "fnptr_plain_types",
    "a value of one spelling passed to another spelling carries no non-null fact",
    HDR + """
typedef int (*unop)(int);
typedef int unop_fn(int);

int by_function_type(unop_fn *f, int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int by_typedef(unop f, int x)
{
  return by_function_type(f, x);  //!
}
""")

# ---- what a caller learns ---------------------------------------------------
pos("fnptr_bool_predicate", "1, 6",
    "a `bool (*)(int)` pointer: the result is used as a condition",
    HDR + """
bool is_zero(int x)
{
  return x == 0;
}

int count_one(bool (*pred)(int), int x)
    CERASTES_REQUIRES(pred != NULL)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  if (pred(x)) {
    return 1;
  }
  return 0;
}

int use(int x)
{
  return count_one(is_zero, x);
}
""")
err("fnptr_bool_predicate_unknown", "1, 6", ["check"], "fnptr_bool_predicate",
    "a plain type has the empty contract: the caller learns nothing about the result",
    HDR + """
bool is_zero(int x)
{
  return x == 0;
}

int probe(void)
{
  bool (*pred)(int) = is_zero;
  bool b = pred(0);
  CERASTES_CHECK(b);  //!
  return b;
}
""")
pos("fnptr_result_range", "2, 6",
    "the one fact a plain call gives is the result type's range",
    HDR + """
unsigned char seven(void)
{
  return 7;
}

int read(unsigned char (*f)(void))
    CERASTES_REQUIRES(f != NULL)
{
  unsigned char r = f();
  CERASTES_CHECK(r <= 255);
  return r + 1;
}

int use(void)
{
  return read(seven);
}
""")
err("fnptr_result_range_off_by_one", "2, 6", ["check"], "fnptr_result_range",
    "one below the type's bound does not hold",
    HDR + """
unsigned char seven(void)
{
  return 7;
}

int read(void)
{
  unsigned char (*f)(void) = seven;
  unsigned char r = f();
  CERASTES_CHECK(r < 255);  //!
  return r;
}
""")
pos("fnptr_result_guarded", "6",
    "the result of a call through a pointer, tested before arithmetic on it",
    HDR + INC + """
int next(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  int r = f(x);
  return r < INT_MAX ? r + 1 : r;
}

int use(int x)
{
  return next(inc, x);
}
""")
err("fnptr_result_overflow", "6", ["overflow"], "fnptr_result_guarded",
    "the result may be INT_MAX: the addition is not guarded",
    HDR + """
int next(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x) + 1;  //!
}
""")
err("fnptr_result_one_implementer", "3, 5", ["check"], "fnptr_result_guarded",
    "one implementer in the unit does not make the pointer's function known: a call through it is a call of the dispatcher with K's contract",
    HDR + """
int two(int x)
{
  (void)x;
  return 2;
}

int probe(void)
{
  int (*p)(int) = two;
  int r = p(1);
  CERASTES_CHECK(r == 2);  //!
  return r;
}
""")
pos("fnptr_arg_conversion", "6",
    "the arguments of a call through a pointer are converted by the type's parameter types",
    HDR + """
unsigned char low(unsigned char c)
{
  return c;
}

int pass(unsigned char (*f)(unsigned char), int x)
    CERASTES_REQUIRES(f != NULL && 0 <= x && x <= 255)
{
  return f(x);
}

int use(void)
{
  return pass(low, 200);
}
""")
err("fnptr_arg_conversion_unbounded", "6", ["conversion"], "fnptr_arg_conversion",
    "an `int` argument for an `unsigned char` parameter of the type, with no bound",
    HDR + """
int pass(unsigned char (*f)(unsigned char), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);  //!
}
""")
pos("fnptr_signatures", "1, 5",
    "types that differ in arity, in parameter and result types and by an enumeration are separate types with their own dispatchers",
    HDR + """
enum color { RED, GREEN, BLUE };

long long widen(long long x, unsigned n)
{
  (void)n;
  return x;
}

char echo(char c)
{
  return c;
}

int zero(void)
{
  return 0;
}

int rank(enum color c)
{
  return c == RED ? 0 : 1;
}

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  long long (*w)(long long, unsigned) = widen;
  char (*e)(char) = echo;
  int (*z)(void) = zero;
  int (*k)(enum color) = rank;
  long long a = w(x + 1, 0U);
  char c = e('a');
  int d = z();
  int f = k(GREEN);
  return a == 0 && c == 'a' && d == 0 && f == 0;
}
""")
err("fnptr_signatures_arg_overflow", "6", ["overflow"], "fnptr_signatures",
    "an argument of a call through a pointer has its own rows: `x + 1` may overflow",
    HDR + """
int run(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x + 1);  //!
}
""")

# ---- what a call leaves alone ----------------------------------------------
pos("fnptr_frame_memory", "5, 6",
    "a plain type grants nothing, so a call through it leaves the caller's memory as it was: an owned cell and a local whose address is passed",
    HDR + """
void noop(void)
{
}

void ignore(int *p)
{
  (void)p;
}

void keep(void (*op)(void), int *p)
    CERASTES_REQUIRES(op != NULL && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 5)
{
  *p = 5;
  op();
}

int local(void)
    CERASTES_ENSURES(r, r == 1)
{
  void (*f)(int *) = ignore;
  int x = 1;
  f(&x);
  return x;
}

void use(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  keep(noop, p);
}
""")
err("fnptr_frame_memory_wrong", "5, 6", ["postcondition"], "fnptr_frame_memory",
    "the cell holds what the caller wrote, not another value",
    HDR + """
void keep(void (*op)(void), int *p)
    CERASTES_REQUIRES(op != NULL && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 6)
{
  *p = 5;
  op();
}  //!
""")
pos("fnptr_frame_global", "5, 6",
    "a mutable global the caller owns is unchanged by a call through a plain type",
    HDR + """
static int g = 0;

int keep(void (*op)(void))
    CERASTES_REQUIRES(op != NULL && cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 3 && r == 3)
{
  g = 3;
  op();
  return g;
}
""")
err("fnptr_frame_global_wrong", "5, 6", ["postcondition"], "fnptr_frame_global",
    "the global holds what the caller wrote",
    HDR + """
static int g = 0;

int keep(void (*op)(void))
    CERASTES_REQUIRES(op != NULL && cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && g == 4)
{
  g = 3;
  op();
  return g;  //!
}
""")

# ---- loops ------------------------------------------------------------------
pos("fnptr_loop_call", "6",
    "a call through a pointer in a loop; the parameter's `f != NULL` holds in the body",
    HDR + """
void visit(int i)
{
  (void)i;
}

void each(void (*f)(int), int n)
    CERASTES_REQUIRES(f != NULL && 0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    f(i);
  }
}

void use(void)
{
  each(visit, 3);
}
""")
err("fnptr_loop_call_unchecked", "6", ["null-dereference"], "fnptr_loop_call",
    "the same loop without `f != NULL`",
    HDR + """
void each(void (*f)(int), int n)
    CERASTES_REQUIRES(0 <= n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    f(i);  //!
  }
}
""")
err("fnptr_loop_call_nulled", "6", ["null-dereference"], "fnptr_loop_call",
    "the pointer is set to null in an iteration: the loop knows nothing about it at its head without an invariant",
    HDR + """
void visit(int i)
{
  (void)i;
}

void each(int n)
    CERASTES_REQUIRES(0 <= n)
{
  void (*f)(int) = visit;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    f(i);  //!
    f = NULL;
  }
}
""")
SWITCH = HDR + INC + DEC + """
int alternate(int n, int x)
    CERASTES_REQUIRES(0 <= n)
{
  int (*p)(int) = inc;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && @P@)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    x = p(x);@M@
    p = x > 0 ? dec : inc;
  }
  return x;
}
"""
pos("fnptr_loop_switch", "2, 6",
    "a pointer that changes in a loop, with `p != NULL` in the invariant",
    SWITCH.replace("@P@", "p != NULL").replace("@M@", ""))
err("fnptr_loop_switch_no_invariant", "2, 6", ["null-dereference"], "fnptr_loop_switch",
    "without `p != NULL` in the invariant the call at the head is unproved (no fact is added by itself)",
    SWITCH.replace(" && @P@", "").replace("@M@", "  //!"))
pos("fnptr_while_condition", "2, 6",
    "`while (p)` gives the body its `fp != NULL`; the body sets the pointer to null",
    HDR + """
void once(void)
{
}

void drain(void (*p)(void))
{
  while (p) {
    p();
    p = NULL;
  }
}

void use(void)
{
  drain(once);
}
""")
err("fnptr_while_condition_after", "2, 6", ["null-dereference"], "fnptr_while_condition",
    "the call after the loop, where the condition is false",
    HDR + """
void drain(void (*p)(void))
{
  while (p) {
    p = NULL;
  }
  p();  //!
}
""")

# ---- implementers -----------------------------------------------------------
pos("fnptr_impl_plain", "1, 5",
    "implementers that need nothing: two of one type, one whose parameter is `const` at the top level, one with a pointer parameter it does not read",
    HDR + INC + """
int keep(const int x)
{
  return x;
}

void ignore(int *p)
{
  (void)p;
}

int use(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : keep;
  void (*q)(int *) = ignore;
  q(NULL);
  return p(x);
}
""")
pos("fnptr_impl_returns_pointer", "1, 5",
    "implementers with a pointer result that hand back nothing the caller must own",
    HDR + """
int *none(int *p)
{
  (void)p;
  return NULL;
}

int *same(int *p)
{
  return p;
}

int use(int c)
{
  int *(*f)(int *) = c != 0 ? none : same;
  int *r = f(NULL);
  return r == NULL;
}
""", unsure="`r == NULL` on a returned pointer the caller holds nothing on")
def impl(name, pins, body, items="5", cats=("function-type",), twin="fnptr_impl_plain", unsure=None):
    err(name, items, list(cats), twin, pins, body, unsure=unsure)
impl("fnptr_impl_needs_value",
     "an implementer that needs more than the plain type gives (a value `requires`): `function-type` at the conversion",
     HDR + POSF + """
int use(void)
{
  int (*p)(int) = pos;  //!
  return p(1);
}
""")
impl("fnptr_impl_needs_owns",
     "an implementer that writes memory the type does not grant (`owns(*p)`)",
     HDR + """
void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 0;
}

void use(int *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  void (*f)(int *) = set;  //!
  f(q);
}
""")
impl("fnptr_impl_needs_reads",
     "an implementer that reads memory the type does not grant (`reads(*p)`)",
     HDR + """
int first(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  return *p;
}

int use(void)
{
  int (*f)(int *) = first;  //!
  return f != NULL;
}
""")
impl("fnptr_impl_needs_global",
     "an implementer that writes a global the type does not grant",
     HDR + """
static int g = 0;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g = g < 1000 ? g + 1 : g;
}

void use(void)
{
  void (*f)(void) = bump;  //!
  f();
}
""")
impl("fnptr_impl_needs_block",
     "an implementer that frees what the type does not give it",
     HDR + """
#include <stdlib.h>

void destroy(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p);
}

int use(void)
{
  void (*f)(int *) = destroy;  //!
  return f != NULL;
}
""")
impl("fnptr_impl_leaks",
     "an implementer that hands its caller a block the type cannot pass on: the dispatcher leaks it",
     HDR + """
#include <stdlib.h>

int *make(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 0;
  }
  return q;
}

int use(void)
{
  int *(*f)(void) = make;  //!
  return f != NULL;
}
""", twin="fnptr_impl_returns_pointer")
impl("fnptr_impl_one_of_two",
     "of two implementers of one type only the one that needs more is reported, at its own conversion",
     HDR + INC + POSF + """
int use(int c)
{
  int (*p)(int) = inc;
  if (c != 0) {
    p = pos;  //!
  }
  return p(1);
}
""")
impl("fnptr_impl_two_bad",
     "two implementers that need more: one `function-type` each, at each one's conversion",
     HDR + POSF + """
int small(int x)
    CERASTES_REQUIRES(x < 10)
{
  return x;
}

int use(int c)
{
  int (*p)(int) = pos;  //!
  if (c != 0) {
    p = small;  //!
  }
  return p(1);
}
""", cats=("function-type", "function-type"))
impl("fnptr_impl_first_site",
     "a function converted twice is reported once, at its first conversion",
     HDR + POSF + """
int use(void)
{
  int (*p)(int) = pos;  //!
  int (*q)(int) = pos;
  int a = p(1);
  int b = q(1);
  return a == b;
}
""")
impl("fnptr_impl_uncalled",
     "the dispatcher is proved for a function that is converted and never called through a pointer",
     HDR + POSF + """
int use(void)
{
  int (*p)(int) = pos;  //!
  return p != NULL;
}
""")
pos("fnptr_impl_two_types", "1, 5",
    "implementers of two types in one unit",
    HDR + INC + """
long same(long x)
{
  return x;
}

long use(int x)
{
  int (*p)(int) = inc;
  long (*q)(long) = same;
  int a = p(x);
  return q(a);
}
""")
impl("fnptr_impl_two_types_bad",
     "the bad implementer of the second type is reported at its own conversion, the first type verifies",
     HDR + INC + """
long positive(long x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

long use(int x)
{
  int (*p)(int) = inc;
  long (*q)(long) = positive;  //!
  int a = p(x);
  return q(a);
}
""", twin="fnptr_impl_two_types")
pos("fnptr_impl_declared_only", "4, 5",
    "a function declared and not defined, with no contract, as an implementer: its trusted method is called",
    HDR + """
int ext(int x);

int use(void)
{
  int (*p)(int) = ext;
  return p(1);
}
""", unsure="whether the declared-only function as an implementer is Part A or Part X")
impl("fnptr_impl_declared_only_needs",
     "a declared-only function whose contract needs more than the type gives",
     HDR + """
int ext(int x)
    CERASTES_REQUIRES(x > 0);

int use(void)
{
  int (*p)(int) = ext;  //!
  return p(1);
}
""", items="4, 5", twin="fnptr_impl_declared_only")
ATOMS = HDR + """
static const int table[3] = {1, 2, 3};

int from_table(int i)
{
  return 0 <= i && i < 3 ? table[i] : 0;
}

int from_literal(int i)
{
  const char *s = "ab";
  return i == 0 ? s[0] : s[1];
}

int counted(int i)
{
  static int n = 0;
  if (n < 100) {
    n = n + 1;
  }
  return i < n ? i : n;
}

int run(int (*f)(int), int x)
    CERASTES_REQUIRES(f == from_table || f == from_literal || f == counted)
{
  int r = f(x);@M@
  return r;
}

int use(void)
{
  int a = run(from_table, 1);
  int b = run(from_literal, a);
  return run(counted, b);
}
"""
pos("fnptr_impl_implicit_atoms", "5, 7",
    "implementers that use a `const` global array, a string literal and a `static` local: the implicit atoms reach the dispatcher and its callers",
    ATOMS.replace("@M@", ""))
err("fnptr_impl_implicit_atoms_unknown", "5, 7", ["check"], "fnptr_impl_implicit_atoms",
    "the same unit; the caller learns nothing about the result, whichever of the three it is",
    ATOMS.replace("@M@", "\n  CERASTES_CHECK(r <= 100);  //!"))
impl("fnptr_impl_static_local_needs",
     "an implementer with a `static` local and a value `requires`",
     HDR + """
int counted(int i)
    CERASTES_REQUIRES(i > 0)
{
  static int n = 0;
  if (n < 100) {
    n = n + 1;
  }
  return i < n ? i : n;
}

int use(void)
{
  int (*p)(int) = counted;  //!
  return p(1);
}
""", items="5, 7", twin="fnptr_impl_implicit_atoms")
pos("fnptr_impl_measured_recursion", "5, 7",
    "an implementer that is directly recursive with a measure",
    HDR + """
unsigned down(unsigned n)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  return down(n - 1U);
}

unsigned use(unsigned n)
{
  unsigned (*p)(unsigned) = down;
  return p(n);
}
""")
impl("fnptr_impl_measured_recursion_needs",
     "the recursive implementer also needs a bound on its argument, which its own calls satisfy and the type does not give",
     HDR + """
unsigned down(unsigned n)
    CERASTES_REQUIRES(n < 10U)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  return down(n - 1U);
}

unsigned use(void)
{
  unsigned (*p)(unsigned) = down;  //!
  return p(3U);
}
""", items="5, 7", twin="fnptr_impl_measured_recursion")

# ---- conversion sites -------------------------------------------------------
pos("fnptr_conv_sites", "4",
    "every conversion site of Part A with a function that needs nothing",
    HDR + INC + DEC + APPLY + """
int sites(int c, int x, int (*f)(int))
    CERASTES_REQUIRES(f == inc || f != dec || f == &dec)
    CERASTES_ENSURES(r, r == (f == inc))
{
  int (*p)(int) = &inc;
  int (*q)(int) = (dec);
  p = dec;
  p = c != 0 ? inc : q;
  CERASTES_CHECK(f == inc || f != inc);
  int never = 0;
  if (never != 0) {
    q = inc;
  }
  int a = p(x);
  a = apply(inc, a);
  (void)a;
  return f == inc;
}
""")
def site(name, what, body, unsure=None):
    impl("fnptr_site_" + name, "the conversion site %s is read: the implementer needs `x > 0`" % what,
         HDR + INC + POSF + body, items="4, 5", twin="fnptr_conv_sites", unsure=unsure)
site("argument", "of an argument", APPLY + """
int use(void)
{
  return apply(pos, 1);  //!
}
""")
site("initializer", "of an automatic initializer", """
int use(void)
{
  int (*p)(int) = pos;  //!
  return p(1);
}
""")
site("assignment", "of the right side of an assignment", """
int use(void)
{
  int (*p)(int) = inc;
  p = pos;  //!
  return p(1);
}
""")
site("conditional", "of an arm of `?:`", """
int use(int c)
{
  int (*p)(int) = c != 0 ? inc : pos;  //!
  return p(1);
}
""")
site("equality", "of an operand of `==`", """
int use(int (*f)(int))
{
  return f == pos;  //!
}
""")
site("inequality", "of the left operand of `!=`", """
int use(int (*f)(int))
{
  return pos != f;  //!
}
""")
site("address_of", "written `&f`", """
int use(void)
{
  int (*p)(int) = &pos;  //!
  return p(1);
}
""")
site("parenthesized", "written `(f)`", """
int use(void)
{
  int (*p)(int) = (pos);  //!
  return p(1);
}
""")
site("requires", "in a `requires`", """
int use(int (*f)(int))
    CERASTES_REQUIRES(f != pos)  //!
{
  return f != NULL;
}
""")
site("ensures", "in an `ensures`", """
int use(int (*f)(int))
    CERASTES_ENSURES(r, r == (f == pos) || r != 0)  //!
{
  return 1;
}
""")
site("check", "in a `check`", """
int use(int (*f)(int))
{
  CERASTES_CHECK(f == pos || f != pos);  //!
  return f != NULL;
}
""", unsure="whether a `check` is one of item 4's contracts")
site("dead_code", "in a branch that never runs", """
int use(int c)
{
  int (*p)(int) = inc;
  int never = 0;
  if (never != 0) {
    p = pos;  //!
  }
  return p(1);
}
""")

# ---- recursion through a pointer -------------------------------------------
pos("fnptr_no_cycle", "7",
    "calls through pointers that close no cycle: a function of one type calls through another, and a measured recursion calls through a pointer whose implementers call nothing",
    HDR + INC + """
long through(long x)
{
  int (*p)(int) = inc;
  int r = p(0);
  return r > 0 ? x : 0L;
}

long use_long(long x)
{
  long (*q)(long) = through;
  return q(x);
}

unsigned rec(int (*f)(int), unsigned n)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  int r = f(1);
  if (r > 0) {
    return rec(f, n - 1U);
  }
  return 0U;
}

unsigned start(unsigned n)
{
  return rec(inc, n);
}
""")
err("fnptr_no_cycle_unchecked", "7", ["null-dereference"], "fnptr_no_cycle",
    "the measured recursion without `f != NULL`",
    HDR + """
unsigned rec(int (*f)(int), unsigned n)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  int r = f(1);  //!
  if (r > 0) {
    return rec(f, n - 1U);
  }
  return 0U;
}
""")
def cyc(name, pins, body, twin="fnptr_no_cycle"):
    rej("fnptr_reject_recursion_" + name, "7", ["cerastes-function_pointer_recursion"], twin, pins, body,
        unsure="one diagnostic per cycle, and no `cerastes-missing_decreases` beside it for the unmeasured functions of the cycle")
cyc("direct", "a function converts itself and calls through the pointer", HDR + """
int self(int x)
{
  int (*p)(int) = self;  //!
  if (x > 0) {
    return p(x - 1);
  }
  return 0;
}
""")
cyc("mutual", "one edge through a pointer, one direct", HDR + """
int even(int x);

int odd(int x)
{
  if (x > 0) {
    return even(x - 1);
  }
  return 0;
}

int even(int x)
{
  int (*p)(int) = odd;  //!
  if (x > 0) {
    return p(x - 1);
  }
  return 1;
}
""")
cyc("passed_on", "a function passes itself to a function that calls its argument", HDR + APPLY + """
int down(int x)
{
  if (x <= 0) {
    return 0;
  }
  return apply(down, x - 1);  //!
}
""", twin="fnptr_pass_through")
cyc("wrapper", "no run recurses (the wrapper passes another function on), and it is refused all the same: an implementer calls through the type", HDR + INC + APPLY + """
int wrap(int x)
{
  return apply(inc, x);
}

int use(int x)
{
  return apply(wrap, x);  //!
}
""", twin="fnptr_pass_through")
cyc("measured", "a measure does not cover a recursion through a pointer (the dispatcher has none)", HDR + """
unsigned self(unsigned n)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  unsigned (*p)(unsigned) = self;  //!
  return p(n - 1U);
}
""", twin="fnptr_impl_measured_recursion")

# ---- not built --------------------------------------------------------------
def nb(name, pins, cats, twin, body, mode="c23, c++20", unsure=None, items="Not built"):
    rej("fnptr_reject_" + name, items, cats, twin, pins, body, mode=mode, unsure=unsure)
X = "cerastes-unsupported_expression"
Ty = "cerastes-unsupported_type"
W = "frontend-warning nonobject_pointer_arithmetic"
nb("cast_to_other_type", "a cast of a designator to another function type", [X], "fnptr_conv_sites", HDR + INC + """
int use(void)
{
  long (*p)(long) = (long (*)(long))inc;  //!
  return p != NULL;
}
""", unsure="tag")
nb("cast_to_same_type", "a written cast, even to the type itself: a designator under a cast is at no conversion site", [X], "fnptr_conv_sites", HDR + INC + """
int use(void)
{
  int (*p)(int) = (int (*)(int))inc;  //!
  return p(0);
}
""", unsure="tag")
nb("cast_value", "a cast of a pointer value to another function type: a value of one type never reaches another", [X], "fnptr_pass_through", HDR + """
int use(int (*f)(int))
{
  long (*p)(long) = (long (*)(long))f;  //!
  return p != NULL;
}
""", unsure="tag")
nb("to_void_pointer", "a conversion to `void *`", [X], "fnptr_equal_params", HDR + """
int use(int (*f)(int))
{
  return (void *)f == NULL;  //!
}
""", unsure="tag (`unsupported_type` is possible); ISO C forbids the cast, which `-Wpedantic` reports and EDG may warn on")
nb("to_integer", "a conversion to an integer", [X], "fnptr_equal_params", HDR + """
int use(int (*f)(int))
{
  long n = (long)f;  //!
  return n == 0;
}
""", unsure="tag")
nb("from_integer", "an integer cast to a function pointer", [X], "fnptr_equal_params", HDR + """
int use(void)
{
  int (*p)(int) = (int (*)(int))42;  //!
  return p != NULL;
}
""", unsure="tag")
nb("bool_conversion", "a pointer stored into a `bool` (a conversion to another type, not a condition)", [X], "fnptr_null_guards", HDR + """
int use(int (*f)(int))
{
  bool b = f;  //!
  return b;
}
""", unsure="item 2 accepts `p` as a condition and refuses every conversion to another type: which one this is")
nb("deref_value", "`*f` as a value", [X], "fnptr_pass_through", HDR + """
int use(int (*f)(int))
{
  int (*p)(int) = *f;  //!
  return p != NULL;
}
""", unsure="tag; EDG may fold `*f` under the decay, in which case no reader sees a `*`")
nb("ordering", "an ordering of two pointers", [X], "fnptr_equal_params", HDR + """
int use(int (*f)(int), int (*g)(int))
{
  return f < g;  //!
}
""", mode="c23", unsure="tag (the front end prints nothing in C23)")
nb("arithmetic", "`f + 1`", [X, W], "fnptr_equal_params", HDR + """
int use(int (*f)(int))
{
  return f + 1 != f;  //!w
}
""")
nb("increment", "`f++`", [X, W], "fnptr_local_reassign", HDR + """
int use(int (*f)(int))
{
  f++;  //!w
  return f != NULL;
}
""", mode="c23", unsure="C++ refuses `f++` in the front end (#852), so C only")
nb("designator_main", "a designator of `main` (program_start is reached once)", [X], "fnptr_conv_sites", HDR + """
int main(void)
{
  int (*p)(void) = main;  //!
  return p == NULL;
}
""", mode="c23", unsure="tag; recursion through the pointer is also here, only the designator is reported")
nb("designator_pure", "a designator of a `pure` function: a specification name in code", ["cerastes-spec_call_in_code"], "fnptr_conv_sites", HDR + """
CERASTES_PURE bool positive(int x)
{
  return x > 0;
}

int use(void)
{
  bool (*p)(int) = positive;  //!
  return p != NULL;
}
""")
nb("designator_predicate", "a designator of a predicate", ["cerastes-spec_call_in_code"], "fnptr_conv_sites", HDR + """
struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

int use(void)
{
  bool (*p)(struct cell *) = cell;  //!
  return p != NULL;
}
""")
nb("designator_library", "a designator of a library routine", [X], "fnptr_conv_sites", HDR + """
#include <stdlib.h>

int use(void)
{
  int (*p)(const char *) = atoi;  //!
  return p != NULL;
}
""", unsure="tag")
nb("designator_noreturn", "a designator of a `noreturn` function", [X], "fnptr_conv_sites", HDR + """
#include <stdlib.h>

[[noreturn]] void die(void)
{
  abort();
}

int use(void)
{
  void (*p)(void) = die;  //!
  return p != NULL;
}
""", unsure="tag")
nb("designator_discarded", "a designator that stands at no conversion site", [X], "fnptr_conv_sites", HDR + INC + """
void use(void)
{
  (void)inc;  //!
}
""", unsure="tag; EDG may say nothing or warn about the unused value", items="4")
nb("designator_against_null", "a designator compared with a null constant: no operand gives it a type K", [X], "fnptr_conv_sites", HDR + INC + """
int use(void)
{
  return inc != NULL;  //!
}
""", unsure="whether item 4 accepts it; a front-end warning about an address that is never null is possible", items="4")
nb("variadic_type", "a variadic function type", [Ty], "fnptr_pass_through", HDR + """
int use(int (*f)(int, ...))  //!
{
  return f != NULL;
}
""")
nb("higher_order_parameter", "a function type whose parameter is a function pointer", [Ty], "fnptr_pass_through", HDR + """
int use(int (*f)(int (*)(int)))  //!
{
  return f != NULL;
}
""")
nb("higher_order_result", "a function type whose result is a function pointer", [Ty], "fnptr_pass_through", HDR + """
int use(int (*(*f)(void))(int))  //!
{
  return f != NULL;
}
""")
nb("higher_order_designator", "a function that takes a function pointer, converted to a pointer", [Ty], "fnptr_pass_through", HDR + APPLY + """
int use(void)
{
  int (*p)(int (*)(int), int) = apply;  //!
  return p != NULL;
}
""", unsure="whether the designator is reported too")
nb("marker_typedef_pointer", "a marker in the parameter list of a function type, used as a pointer (typedef of a pointer)", [Ty], "fnptr_plain_types", HDR + """
typedef void (*callback)(int *p CERASTES_MUST_INIT);

int use(callback f)  //!
{
  return f != NULL;
}
""", items="Not built (0042 item 4)")
nb("marker_function_typedef_pointer", "the same typedef of a function type, used as a pointer's type (a function DECLARED through it stays as 0042 has it: init_typedef.c)", [Ty], "fnptr_plain_types", HDR + """
typedef void fn_t(int *p CERASTES_MUST_INIT);

int use(fn_t *f)  //!
{
  return f != NULL;
}
""", items="Not built (0042 item 4)")
nb("owning_declarator", "`owning` in a written function pointer's parameter list", [Ty], "fnptr_plain_types", HDR + """
int use(void (*f)(int *p CERASTES_OWNING))  //!
{
  return f != NULL;
}
""", unsure="tag (`unsupported_annotation` is possible)", items="Not built")
nb("pure_parameter", "a `pure` function with a function pointer parameter", ["cerastes-pure_function"], "fnptr_pass_through", HDR + """
CERASTES_PURE bool is_set(int (*f)(int))  //!
{
  return f != NULL;
}

int use(int (*g)(int))
    CERASTES_REQUIRES(is_set(g))
{
  return g != NULL;
}
""", unsure="that one diagnostic is printed: the application in the `requires` may be reported too")
nb("predicate_parameter", "a predicate with a function pointer parameter", ["cerastes-predicate"], "fnptr_pass_through", HDR + """
CERASTES_PREDICATE bool is_set(int (*f)(int))  //!
{
  return f != NULL;
}

int use(int (*g)(int))
    CERASTES_REQUIRES(is_set(g))
{
  return g != NULL;
}
""", unsure="tag (predicate_refused's, by the reader at encode.cpp 11614 region) and that the instance adds no second diagnostic")
nb("forall_parameter", "a quantifier's function with a function pointer parameter", ["cerastes-forall_function"], "fnptr_contract_designator", HDR + """
CERASTES_PURE bool mapped(int i, const int *a, int n, int (*g)(int))
{
  return !(0 <= i && i < n) || (g != NULL && a[i] >= 0);
}

int use(const int *a, int n, int (*g)(int))
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(mapped, a, n, g))  //!
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  return 0;
}
""", unsure="tag and that the quantified function is not also reported at its declaration")
nb("getter_parameter", "a getter with a function pointer parameter", ["cerastes-pure_function"], "fnptr_contract_designator", HDR + """
struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int value(struct cell *c, int (*g)(int))  //!
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

void use(struct cell *c, int (*g)(int))
    CERASTES_REQUIRES(cell(c) && value(c, g) == 0)
    CERASTES_ENSURES(cell(c))
{
}
""", unsure="whether a getter takes a second parameter at all today (then the tag stands for another reason and the pin says nothing about function pointers)")
nb("ghost_local", "a ghost local of a function pointer type", ["cerastes-ghost"], "fnptr_pass_through", HDR + """
int use(int x)
{
  CERASTES_GHOST(int (*g)(int) = nullptr);  //!
  return x;
}
""", unsure="the form of the initializer; tag")
nb("call_in_ensures", "a call through a pointer in a contract", ["cerastes-call_in_annotation"], "fnptr_pass_through", HDR + """
int use(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == f(x) || r != 0)  //!
{
  return 1;
}
""", unsure="tag: `unsupported_expression` (\"does not name a function\") is possible", items="6")
nb("call_in_check", "a call through a pointer in a `check`", ["cerastes-call_in_annotation"], "fnptr_pass_through", HDR + """
void use(int (*f)(int))
    CERASTES_REQUIRES(f != NULL)
{
  CERASTES_CHECK(f(0) == 0 || f != NULL);  //!
}
""", unsure="tag", items="6")
nb("unsequenced_callee", "the callee expression is sequenced as an argument is: an argument writes it", ["cerastes-unsequenced_modification"], "fnptr_local_reassign", HDR + INC + DEC + """
int use(void)
{
  int (*p)(int) = inc;
  return p((p = dec, 1));  //!
}
""", unsure="tag and line (records 0020 item 4 and 0021 item 4)", items="6")
nb("enum_result_designator", "C's compatible types are not one type: a function that returns an enumeration, converted to `int (*)(void)`", [X], "fnptr_signatures", HDR + """
enum sign { MINUS = -1, PLUS = 1 };

enum sign get(void)
{
  return PLUS;
}

int use(void)
{
  int (*p)(void) = get;  //!
  return p();
}
""", mode="c23", unsure="tag (the front end takes the two types as compatible and prints nothing: checked)", items="3, 4")
nb("enum_result_value", "the same pair as a value: it must not reach the other type", [X], "fnptr_signatures", HDR + """
enum sign { MINUS = -1, PLUS = 1 };

int use(enum sign (*f)(void))
{
  int (*p)(void) = f;  //!
  return p != NULL;
}
""", mode="c23", unsure="tag; the case item 3 must catch in `check.cpp` as well", items="2, 3")
T.append(("fnptr_reject_lambda", True, "Not built", "rejected", [X], "fnptr_conv_sites", "c++20",
          "a lambda converted to a function pointer (M7)", "tag", HDR + """
int use()
{
  int (*p)(int) = [](int x) { return x; };  //!
  return p != nullptr;
}
"""))
T.append(("fnptr_reject_reference", True, "Not built", "rejected", [Ty], "fnptr_conv_sites", "c++20",
          "a reference to a function (M7)", "tag and which line when the reference is also called", HDR + INC + """
int use(int x)
{
  int (&r)(int) = inc;  //!
  return r(x);
}
"""))

# ---- a function's address where `address_target` reads it (encode.cpp:17036): forms the row never builds, M8
def ao(name, what, body, unsure):
    nb("object_pointer_" + name, "a function's address as the initial value of " + what + " (an object pointer: never built)", [X],
       "tests/memory/global_pointer_global", body, mode="c23", unsure=unsure, items="4, Not built")
FN = HDR + """
int target(void)
{
  return 1;
}
"""
ao("global", "a global", FN + """
static int *gp = (int *)target;  //!

int use(void)
{
  return gp == NULL;
}
""", "that the address reaches `address_target` and is reported once, at the declaration")
ao("static_local", "a `static` local", FN + """
int use(void)
{
  static int *p = (int *)target;  //!
  return p == NULL;
}
""", "as the global's")
ao("member", "a structure member of a global", FN + """
struct holder {
  int *p;
};

static struct holder h = {(int *)target};  //!

int use(void)
{
  return h.p == NULL;
}
""", "the line of the element against the declaration (one line here)")
ao("element", "an array element of a global", FN + """
static int *table[1] = {(int *)target};  //!

int use(void)
{
  return table[0] == NULL;
}
""", "the line of the element against the declaration (one line here)")
ao("automatic", "an automatic pointer", FN + """
int use(void)
{
  int *p = (int *)target;  //!
  return p == NULL;
}
""", "whether the reader of an automatic initializer meets the folded address or the cast node")

# ---- writing ----------------------------------------------------------------
def emit():
    names = [t[0] for t in T]
    assert len(names) == len(set(names)), "duplicate name"
    byname = {t[0]: t for t in T}
    rows = []
    for name, negative, items, kind, cats, twin, mode, pins, unsure, body in T:
        ext = ".cpp" if name in ("fnptr_reject_lambda", "fnptr_reject_reference") else ".c"
        lines = body.strip("\n").split("\n")
        marks = []  # (index, warn)
        for i, l in enumerate(lines):
            if l.endswith("//!w"):
                marks.append((i, True)); lines[i] = l[:-len("//!w")] + "// <- here"
            elif l.endswith("//!"):
                marks.append((i, False)); lines[i] = l[:-len("//!")] + "// <- here"
        warns = [c for c in cats if c.startswith("frontend-warning ")]
        cats = [c for c in cats if not c.startswith("frontend-warning ")]
        if kind == "verified":
            assert not marks, name
        else:
            assert len(marks) == len(cats), (name, marks, cats)
        head = []
        if kind == "verified":
            head += ["// expect: verified", "// expect: native-ok"]
        nhead_expect = (len(cats) + len(warns)) if kind != "verified" else 2
        conly = mode == "c23"
        cpponly = mode == "c++20"
        tail = ["// mode: " + mode]
        if conly:
            tail.append("// c-only: " + ("C's compatible enumeration types" if "enum_result" in name else
                                          "the cast of a function's address is no constant expression in C++" if "object_pointer" in name else
                                          "C++ forbids it in the front end or has its own rules"))
        if negative:
            if twin.startswith("tests/"):
                tail.append("// twin: %s.c" % twin)
            else:
                assert twin in byname and byname[twin][3] == "verified", (name, twin)
                tail.append("// twin: tests/memory/%s.c" % twin)
        tail.append("// Pins: record 0076 item %s: %s" % (items, pins))
        note = "// %s" % PREG
        if unsure:
            note += "; UNSURE: " + unsure
        tail.append(note)
        total = nhead_expect + len(tail)
        if kind != "verified":
            for (i, warn), c in zip(marks, cats):
                head.append("// expect: %s %s @ L%d" % (kind, c, total + i + 1))
            for (i, warn) in marks:
                if warn:
                    for w in warns:
                        head.append("// expect: %s @ L%d" % (w, total + i + 1))
        assert len(head) == nhead_expect, (name, head, nhead_expect)
        text = "\n".join(head + tail + lines) + "\n"
        rel = "tests/memory/" + ("negative/" if negative else "") + name + ext
        with open(os.path.join(ROOT, rel), "w") as f:
            f.write(text)
        out = "verified" if kind == "verified" else "; ".join(
            h[len("// expect: "):] for h in head if "frontend-warning" not in h)
        if warns:
            out += "; " + "; ".join(h[len("// expect: "):] for h in head if "frontend-warning" in h)
        rows.append((rel, items, out, twin, unsure))
    # every positive must have an `error` twin in both modes
    for t in T:
        if t[3] == "verified":
            tw = [u for u in T if u[5] == t[0] and u[3] == "error" and u[6] == t[6]]
            if not tw:
                print("NO ERROR TWIN:", t[0])
    return rows

rows = emit()
npos = sum(1 for t in T if t[3] == "verified")
nerr = sum(1 for t in T if t[3] == "error")
nrej = len(T) - npos - nerr
print(len(T), "files:", npos, "verified,", nerr, "error,", nrej, "rejected")
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "rows.tsv"), "w") as f:
    for r in rows:
        f.write("\t".join(str(x) for x in r) + "\n")
