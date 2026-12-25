# Writes the drafts of question 841 (test-mutator/Q841). A line that ends in "// <- here" is an expected diagnostic's line.
import os
S = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
D = S + "/test-mutator/Q841/tests/memory"
NOTE = "// Drafted from record 0076 item 8 (question 841) before its code, and run on it\n"
INC = "#include <cerastes.h>\n#include <stddef.h>\n"
MARK = "// <- here"
TAG = "rejected cerastes-unsupported_annotation"

def header(name, body):
    open(f"{D}/headers/{name}.h", "w").write(body)
    return body

def marks(text):
    return [i for i, l in enumerate(text.split("\n"), 1) if l.rstrip().endswith(MARK)]

def put(path, text):
    open(f"{D}/{path}", "w").write(text)

def rejected(name, twin, pins, body, head_name=None, extra="", modes="c23, c++20", ext="c", diag=TAG):
    # the header's marked lines first, then the file's own
    where = []
    if head_name:
        h = open(f"{D}/headers/{head_name}.h").read()
        where += [f"tests/memory/headers/{head_name}.h:L{n}" for n in marks(h)]
    lines = ["// expect: %s @ {%d}" % (diag, i) for i in range(len(where) + len(marks(body)))]
    mode = f"// mode: {modes}\n" if modes else ""
    pre = "\n".join(lines) + "\n" + mode + extra + f"// twin: tests/memory/{twin}\n// Pins: record 0076 item 8, question 841: {pins}\n" + NOTE
    offset = pre.count("\n")
    where += [f"L{n + offset}" for n in marks(body)]
    assert where, name
    for i, w in enumerate(where):
        pre = pre.replace("{%d}" % i, w)
    put(f"negative/{name}.{ext}", pre + body)

def positive(name, pins, body, exempt=""):
    ex = f"// twin-exempt: {exempt}\n" if exempt else ""
    put(f"{name}.c", "// expect: verified\n// expect: native-ok\n// mode: c23, c++20\n" + ex + f"// Pins: record 0076 item 8, question 841: {pins}\n" + NOTE + body)

def error(name, expect, twin, pins, body):
    pre = f"// expect: {expect} @ {{L}}\n// mode: c23, c++20\n// twin: tests/memory/{twin}\n// Pins: record 0076 item 8, question 841: {pins}\n" + NOTE
    m = marks(body)
    assert len(m) == 1, (name, m)
    put(f"negative/{name}.c", pre.replace("{L}", "L%d" % (m[0] + pre.count("\n"))) + body)

def mutate(body, *pairs):
    for old, new in pairs:
        assert body.count(old) == 1, (old, body.count(old))
        body = body.replace(old, new)
    return body

# ---- verified, and their must-fail twins ----------------------------------------------------------------------
header("static_header_extern", INC + """
typedef int (*cb_t)(int);
extern int counter;
int inc(int x);

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1);

cb_t pick(void)
    CERASTES_ENSURES(r, r == inc);

int *where(void)
    CERASTES_ENSURES(r, r == &counter);
""")
EXTERN = """#include "headers/static_header_extern.h"

int counter;

int inc(int x)
{
  return x > 0 ? 1 : 0;
}

void bump(void)
{
  counter = counter + 1;
}

int main(void)
{
  counter = 0;
  bump();
  CERASTES_CHECK(counter == 1);
  [[maybe_unused]] cb_t c = pick();
  CERASTES_CHECK(c == inc);
  [[maybe_unused]] int *p = where();
  CERASTES_CHECK(p == &counter);
  return 0;
}
"""
positive("static_header_extern", "a header's `extern` variable and function, named in the contracts of functions with and without a body: each file means the same object", EXTERN)
error("static_header_extern_wrong", "error check", "static_header_extern.c", "the caller's `check` of the shared counter is off by one",
      mutate(EXTERN, ('"headers/', '"../headers/'), ("  CERASTES_CHECK(counter == 1);", "  CERASTES_CHECK(counter == 2);  // <- here")))

header("static_header_inline", INC + """
static int counter;

static inline void bump_own(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1)
{
  counter = counter + 1;
}
""")
INLINE = """#include "headers/static_header_inline.h"

int main(void)
{
  counter = 0;
  bump_own();
  CERASTES_CHECK(counter == 1);
  return 0;
}
"""
positive("static_header_inline", "a `static inline` function with a body names the header's `static`: both are this file's own", INLINE)
error("static_header_inline_wrong", "error check", "static_header_inline.c", "the caller's `check` of the file's own counter is off by one",
      mutate(INLINE, ('"headers/', '"../headers/'), ("  CERASTES_CHECK(counter == 1);", "  CERASTES_CHECK(counter == 2);  // <- here")))

header("static_header_constants", INC + """
enum { LIMIT = 10 };
static const int cap = 10;
static const int table[3] = {1, 2, 3};

int measure(void)
    CERASTES_ENSURES(r, 0 <= r && r <= LIMIT && r <= cap);

int first(void)
    CERASTES_ENSURES(r, r == table[0]);
""")
CONSTANTS = """#include "headers/static_header_constants.h"

int first(void)
{
  return 1;
}

int main(void)
{
  [[maybe_unused]] int r = measure();
  CERASTES_CHECK(r <= LIMIT);
  return first() - 1;
}
"""
positive("static_header_constants", "a header's enumerator, `static const` scalar and `static const int` array stand for their values", CONSTANTS)
error("static_header_constants_wrong", "error check", "static_header_constants.c", "the header's constant bounds the result by `<=`, not by `<` (off by one)",
      mutate(CONSTANTS, ('"headers/', '"../headers/'), ("  CERASTES_CHECK(r <= LIMIT);", "  CERASTES_CHECK(r < LIMIT);  // <- here")))

TICK = INC + """
static int ticks;

typedef void tick_fn(void)
    CERASTES_REQUIRES(cerastes_owns(ticks) && 0 <= ticks && ticks < 100)
    CERASTES_ENSURES(cerastes_owns(ticks) && ticks == cerastes_old(ticks) + 1);

static void tick(void)
    CERASTES_REQUIRES(cerastes_owns(ticks) && 0 <= ticks && ticks < 100)
    CERASTES_ENSURES(cerastes_owns(ticks) && ticks == cerastes_old(ticks) + 1)
{
  ticks = ticks + 1;
}

void run(tick_fn *f)
    CERASTES_REQUIRES(cerastes_owns(ticks) && ticks == 0 && f != NULL)
    CERASTES_ENSURES(cerastes_owns(ticks) && ticks == 1)
{
  f();
}

int main(void)
{
  ticks = 0;
  run(tick);
  CERASTES_CHECK(ticks == 1);
  return 0;
}
"""
positive("static_header_own_tick", "a function type and an exported function written in the `.c` file name that file's own `static`", TICK)
error("static_header_own_tick_wrong", "error postcondition", "static_header_own_tick.c", "the function converted to the type counts two calls for one (off by one)",
      mutate(TICK, ("  ticks = ticks + 1;\n}", "  ticks = ticks + 2;\n}  // <- here")))

header("static_header_own_macro_argument", INC + """
#define GIVES(e) CERASTES_ENSURES(r, e)
""")
positive("static_header_own_macro_argument", "an argument of a header's macro is written where the program writes it: the `.c` file's own `static` in it is accepted",
         """#include "headers/static_header_own_macro_argument.h"

static int slot;

int *where(void)
    GIVES(r == &slot);

int *where(void)
{
  return &slot;
}

int main(void)
{
  [[maybe_unused]] int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
""", exempt="the must-fail side is the rejected test static_header_macro.c, where the header's macro body names the `static`")

# ---- rejected --------------------------------------------------------------------------------------------------
def main_of(inc, body):
    return inc + "\nint main(void)\n{\n" + body + "  return 0;\n}\n"

header("static_header_variable", INC + """
static int counter;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter < 100)  // <- here
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1);  // <- here
""")
rejected("static_header_variable", "static_header_extern.c",
         "a header's `static` variable in the `requires` and the `ensures` of a function without a body: each file has its own (once per name and clause)",
         main_of('#include "../headers/static_header_variable.h"\n', "  counter = 0;\n  bump();\n  CERASTES_CHECK(counter == 1);\n"),
         head_name="static_header_variable")

header("static_header_address", INC + """
static int slot;

int *where(void)
    CERASTES_ENSURES(r, r == &slot);  // <- here
""")
rejected("static_header_address", "static_header_extern.c", "the address of a header's `static` variable in the `ensures` of a function without a body",
         main_of('#include "../headers/static_header_address.h"\n', "  int *p = where();\n  CERASTES_CHECK(p == &slot);\n"), head_name="static_header_address")

header("static_header_function", INC + """
typedef int (*cb_t)(int);

static inline int inc(int x)
{
  return x > 0 ? 1 : 0;
}

cb_t pick(void)
    CERASTES_ENSURES(r, r == inc);  // <- here
""")
rejected("static_header_function", "static_header_extern.c", "a header's `static inline` function in the `ensures` of a function without a body",
         main_of('#include "../headers/static_header_function.h"\n', "  cb_t c = pick();\n  CERASTES_CHECK(c == inc);\n"), head_name="static_header_function")

header("static_header_function_type", INC + """
typedef int cb_fn(int);

static inline int inc(int x)
{
  return x < 100 ? x + 1 : x;
}

struct s {
  cb_fn *cb;
};

typedef void setter_fn(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->cb == inc);  // <- here
""")
rejected("static_header_function_type", "static_header_own_tick.c", "a header's `static inline` function in the contract of a function type",
         """#include "../headers/static_header_function_type.h"

void use(setter_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  struct s x = {0};
  f(&x);
  CERASTES_CHECK(x.cb == inc);
}
""", head_name="static_header_function_type")

header("static_header_redeclared", INC + """
typedef int cb_fn(int);
static int inc(int x);

cb_fn *get(void)
    CERASTES_ENSURES(r, r == inc);  // <- here
""")
rejected("static_header_redeclared", "static_header_extern.c",
         "a `static` function that the header declares and this file defines: one declaration stands in the header, so every file that includes it has its own",
         """#include "../headers/static_header_redeclared.h"

static int inc(int x)
{
  return x > 0 ? 1 : 0;
}

int main(void)
{
  cb_fn *c = get();
  CERASTES_CHECK(c == inc);
  return 0;
}
""", head_name="static_header_redeclared")

header("static_header_redeclared_variable", INC + """
static int slot;

int *where(void)
    CERASTES_ENSURES(r, r == &slot);  // <- here
""")
rejected("static_header_redeclared_variable", "static_header_extern.c",
         "a `static` variable that the header declares and this file defines: the definition stands here, an earlier declaration in the header",
         """#include "../headers/static_header_redeclared_variable.h"

[[maybe_unused]] static int slot = 0;

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
""", head_name="static_header_redeclared_variable", modes="c23",
         extra="// c-only: C++ refuses a second declaration of a `static` variable at file scope that defines it\n")

header("static_header_declared_above", INC + """
int *where(void)
    CERASTES_ENSURES(r, r == &slot);  // <- here
""")
rejected("static_header_declared_above", "static_header_own_tick.c",
         "a `static` written above the `#include`, named by the header's contract: every declaration is here, the name is not",
         """[[maybe_unused]] static int slot;

#include "../headers/static_header_declared_above.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
""", head_name="static_header_declared_above")

header("static_header_macro", INC + """
#define DECLARE_WHERE int *where(void) CERASTES_ENSURES(r, r == &slot)  // <- here
""")
rejected("static_header_macro", "static_header_own_macro_argument.c",
         "a macro of the header writes the contract into this file: the name's token is the header's, whatever line it is expanded at",
         """#include "../headers/static_header_macro.h"

[[maybe_unused]] static int slot;

DECLARE_WHERE;

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
""", head_name="static_header_macro")

header("static_header_named_by_macro", INC + """
int *where(void)
    CERASTES_ENSURES(r, r == &WHICH_SLOT);
""")
rejected("static_header_named_by_macro", "static_header_own_macro_argument.c",
         "the converse: the header's contract names what a macro of this file says; it is refused where the name's text stands, this `#define` (line corrected on the build, question 160)",
         """[[maybe_unused]] static int slot;
#define WHICH_SLOT slot  // <- here

#include "../headers/static_header_named_by_macro.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
""", head_name="static_header_named_by_macro")

header("static_header_definition", INC + """
static int slot;

int *where(void)
    CERASTES_ENSURES(r, r == &slot);  // <- here
""")
rejected("static_header_definition", "static_header_inline.c",
         "a function with a body and external linkage: another file reads its contract about its own `static`",
         """#include "../headers/static_header_definition.h"

int *where(void)
{
  return &slot;
}
""", head_name="static_header_definition")

header("static_header_named_here", "static int slot;\n")
rejected("static_header_named_here", "static_header_own_tick.c",
         "the contract is written in this file, the `static` it names is the header's",
         INC + """
#include "../headers/static_header_named_here.h"

int *where(void)
    CERASTES_ENSURES(r, r == &slot)  // <- here
{
  return &slot;
}
""")

header("static_header_const_functions", INC + """
typedef int (*unop)(int);

static inline int inc(int x)
{
  return x > 0 ? 1 : 0;
}

static inline int dec(int x)
{
  return x > 0 ? 0 : 1;
}

static unop const tab[] = {inc, dec};

unop get(void)
    CERASTES_ENSURES(r, r == tab[0]);  // <- here
""")
rejected("static_header_const_functions", "static_header_constants.c",
         "an element of a header's `static` `const` array of functions is one file's own function: only integers and characters stand for their values",
         """#include "../headers/static_header_const_functions.h"

unop get(void)
{
  return tab[0];
}
""", head_name="static_header_const_functions")

header("static_header_spec_function", INC + """
CERASTES_PURE static bool ok(int x);

int get(void)
    CERASTES_ENSURES(r, ok(r));  // <- here
""")
rejected("static_header_spec_function", "static_header_extern.c",
         "a specification function that the header only declares: each file writes a body of its own",
         """#include "../headers/static_header_spec_function.h"

CERASTES_PURE static bool ok(int x)
{
  return x == 2;
}

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
""", head_name="static_header_spec_function")

rejected("static_header_command_line", "static_header_own_tick.c",
         "a name that the command line's macro writes has no position in this file: it counts as outside",
         INC + """
static int slot;

int *where(void)
    CERASTES_ENSURES(r, r == &WHICH_SLOT)  // <- here
{
  return &slot;
}
""", extra="// verify-options: -DWHICH_SLOT=slot\n")

header("static_header_unnamed_namespace", INC + """
namespace {
int slot;
}

int *where()
    CERASTES_ENSURES(r, r == &slot);  // <- here
""")
rejected("static_header_unnamed_namespace", "static_header_extern.c", "a variable of a header's unnamed namespace has internal linkage too",
         main_of('#include "../headers/static_header_unnamed_namespace.h"\n', "  int *p = where();\n  CERASTES_CHECK(p == &slot);\n"),
         head_name="static_header_unnamed_namespace", modes="", ext="cpp")

header("static_header_inline_function", INC + """
static int slot;

inline int *where()
    CERASTES_ENSURES(r, r == &slot)  // <- here
{
  return &slot;
}
""")
rejected("static_header_inline_function", "static_header_inline.c",
         "a C++ `inline` function of a header has external linkage and one definition, and names a different `static` in every file",
         main_of('#include "../headers/static_header_inline_function.h"\n', "  int *p = where();\n  CERASTES_CHECK(p == &slot);\n"),
         head_name="static_header_inline_function", modes="", ext="cpp")

# ---- a named constant that this file declares above the `#include` (the record's amendment) -----------------------
header("static_header_constant_above", INC + """
int measure(void)
    CERASTES_ENSURES(r, r == LIMIT);  // <- here
""")
rejected("static_header_constant_above", "static_header_constants.c",
         "an enumerator that this file declares above the `#include` and the header's contract names: each file writes its own value",
         """enum { LIMIT = 1 };

#include "../headers/static_header_constant_above.h"

int main(void)
{
  int r = measure();
  CERASTES_CHECK(r == 1);
  return 0;
}
""", head_name="static_header_constant_above")

header("static_header_constant_above_const", INC + """
int measure(void)
    CERASTES_ENSURES(r, r == limit);  // <- here
""")
rejected("static_header_constant_above_const", "static_header_constants.c",
         "a `static const int` that this file declares above the `#include` and the header's contract names: each file writes its own value",
         """static const int limit = 1;

#include "../headers/static_header_constant_above_const.h"

int main(void)
{
  int r = measure();
  CERASTES_CHECK(r == 1);
  return 0;
}
""", head_name="static_header_constant_above_const")

header("static_header_sizeof_type", INC + """
int length(void)
    CERASTES_ENSURES(r, r == (int)sizeof(__typeof__(buffer)));  // <- here
""")
rejected("static_header_sizeof_type", "static_header_constants.c",
         "a `static` array named only inside a type's operand in the header's contract (`sizeof(__typeof__(buffer))`): the walk reads it too",
         """[[maybe_unused]] static char buffer[4];

#include "../headers/static_header_sizeof_type.h"

int main(void)
{
  int r = length();
  CERASTES_CHECK(r == (int)sizeof buffer);
  return 0;
}
""", head_name="static_header_sizeof_type")

# ---- Audit 841's additions (record 0076 item 8 as completed) ------------------------------------------------------
# verified: a header's predicate over its own `static inline` function, in the contract of a C function with a body
header("static_header_predicate", INC + """#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

static inline int inc(int x)
{
  return x > 0 ? 1 : 0;
}

CERASTES_PREDICATE static bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;
}

struct holder *holder_new(void)
    CERASTES_ENSURES(r, armed(r));
""")
PRED = """#include "headers/static_header_predicate.h"

struct holder *holder_new(void)
{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(armed(h));
  return h;
}

int main(void)
{
  struct holder *h = holder_new();
  CERASTES_UNFOLD(armed(h));
  CERASTES_CHECK(h->cb == inc);
  free(h);
  return 0;
}
"""
positive("static_header_predicate", "a header's predicate over its own `static inline` function stays usable: a predicate over an instance is not entered outside a C++ `inline` function", PRED)
error("static_header_predicate_wrong", "error check", "static_header_predicate.c", "`unfold` gives the header's function, so the negated comparison fails",
      mutate(PRED, ('"headers/', '"../headers/'), ("  CERASTES_CHECK(h->cb == inc);", "  CERASTES_CHECK(h->cb != inc);  // <- here")))

header("static_header_pure_constants", INC + """
enum { LIMIT = 10 };
static const int lowest = 0;

CERASTES_PURE static bool in_range(int x)
{
  return lowest <= x && x <= LIMIT;
}

int measure(void)
    CERASTES_ENSURES(r, in_range(r));
""")
PURE = """#include "headers/static_header_pure_constants.h"

int main(void)
{
  [[maybe_unused]] int r = measure();
  CERASTES_CHECK(r <= LIMIT);
  return 0;
}
"""
positive("static_header_pure_constants", "a header's `pure` function over the header's own constants means the same in every file", PURE)
error("static_header_pure_constants_wrong", "error check", "static_header_pure_constants.c", "the header's function bounds the result by `<=`, not by `<` (off by one)",
      mutate(PURE, ('"headers/', '"../headers/'), ("  CERASTES_CHECK(r <= LIMIT);", "  CERASTES_CHECK(r < LIMIT);  // <- here")))

# B1: C++ objects that the front end calls external and the compilers keep in each file
for name, decl, pins in (
        ("static_header_unnamed_type", "struct { int x; } slot;", "a header's variable of an unnamed structure type: the compilers give each file its own"),
        ("static_header_namespace_type", "namespace {\nstruct T { int x; };\n}\nT slot;", "a header's variable whose type stands in an unnamed namespace: the compilers give each file its own")):
    header(name, INC + "\n" + decl + """

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot.x < 100)  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == cerastes_old(slot.x) + 1);  // <- here
""")
    rejected(name, "static_header_extern.c", pins,
             main_of('#include "../headers/%s.h"\n' % name, "  slot.x = 0;\n  bump();\n  CERASTES_CHECK(slot.x == 1);\n"), head_name=name, modes="", ext="cpp")

# B2: a C++ `inline` function reaches the header's `static` function through a specification function
HOLDER = INC + """#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

static inline int inc(int x)
{
  return x > 0 ? 1 : 0;
}
"""
CREATE = """{
  struct holder *h = (struct holder *)malloc(sizeof(struct holder));
  if (h == NULL) {
    abort();
  }
  h->cb = inc;
  CERASTES_FOLD(armed(h));
  return h;
}
"""
header("static_header_inline_predicate", HOLDER + """
CERASTES_PREDICATE static bool armed(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == inc;  // <- here
}

inline struct holder *create(void)
    CERASTES_ENSURES(r, armed(r))
""" + CREATE)
rejected("static_header_inline_predicate", "static_header_predicate.c",
         "a C++ `inline` function's contract reaches the header's `static inline` function through a predicate, which is entered there",
         """#include "../headers/static_header_inline_predicate.h"

int main(void)
{
  struct holder *h = create();
  CERASTES_UNFOLD(armed(h));
  CERASTES_CHECK(h->cb == inc);
  free(h);
  return 0;
}
""", head_name="static_header_inline_predicate", modes="", ext="cpp")

header("static_header_inline_getter", HOLDER + """
CERASTES_PREDICATE static bool armed(struct holder *h)
{
  return cerastes_owns_block(h);
}

CERASTES_PURE static bool is_inc(struct holder *h)
    CERASTES_REQUIRES(armed(h))
{
  return cerastes_unfolding(armed(h), h->cb == inc);  // <- here
}

inline struct holder *create(void)
    CERASTES_ENSURES(r, armed(r) && is_inc(r))
""" + CREATE)
rejected("static_header_inline_getter", "static_header_predicate.c",
         "a C++ `inline` function's contract reaches the header's `static inline` function through a getter",
         """#include "../headers/static_header_inline_getter.h"

int main(void)
{
  struct holder *h = create();
  CERASTES_CHECK(is_inc(h));
  CERASTES_UNFOLD(armed(h));
  free(h);
  return 0;
}
""", head_name="static_header_inline_getter", modes="", ext="cpp")

# B3: what a header's specification function names, or takes by default, from the including file
header("static_header_spec_callee", INC + """
CERASTES_PURE static bool ok(int x)
{
  return ok2(x);  // <- here
}

int get(void)
    CERASTES_ENSURES(r, ok(r));
""")
rejected("static_header_spec_callee", "static_header_pure_constants.c",
         "a header's specification function calls one that this file declares above the `#include`: the body is entered",
         """#include <cerastes.h>

CERASTES_PURE static bool ok2(int x)
{
  return x == 2;
}

#include "../headers/static_header_spec_callee.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
""", head_name="static_header_spec_callee")

header("static_header_spec_constant", INC + """
CERASTES_PURE static bool ok(int x)
{
  return x == N;  // <- here
}

int get(void)
    CERASTES_ENSURES(r, ok(r));
""")
rejected("static_header_spec_constant", "static_header_pure_constants.c",
         "a header's specification function names a constant that this file declares above the `#include`",
         """enum { N = 2 };

#include "../headers/static_header_spec_constant.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
""", head_name="static_header_spec_constant")

header("static_header_default_argument_spec", """#pragma once
""" + INC + """
CERASTES_PURE static bool ok(int x, int n)
{
  return x == n;
}
""")
header("static_header_default_argument", """#include "static_header_default_argument_spec.h"

int get(void)
    CERASTES_ENSURES(r, ok(r));  // <- here
""")
rejected("static_header_default_argument", "static_header_pure_constants.c",
         "a default argument that this file adds to a header's specification function: the header's contract means what each file writes",
         """#include "../headers/static_header_default_argument_spec.h"

static bool ok(int x, int n = 2);

#include "../headers/static_header_default_argument.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
""", head_name="static_header_default_argument", modes="", ext="cpp")

# B5: the count of an `owning(N)`
header("static_header_owning_count", INC + """
void put(int *p CERASTES_OWNING_N(N));  // <- here
""")
rejected("static_header_owning_count", "static_header_extern.c",
         "the count of an `owning(N)` is part of what a contract names: each file that includes the header declares its own `N`",
         """enum { N = 1 };

#include "../headers/static_header_owning_count.h"

int main(void)
{
  int t[2] = {5, 5};
  put(t);
  CERASTES_CHECK(t[1] == 5);
  return 0;
}
""", head_name="static_header_owning_count", modes="c23", extra="// c-only: C++ refuses an enumerator as the count of `owning(n)`\n")

# should fix 4: the two branches without a test
header("static_header_element_above", INC + """
int get(void)
    CERASTES_ENSURES(r, r == K[0]);  // <- here
""")
rejected("static_header_element_above", "static_header_constants.c",
         "an element read of a `const` array that this file declares above the `#include`",
         """static const int K[1] = {1};

#include "../headers/static_header_element_above.h"

int get(void)
{
  return K[0];
}
""", head_name="static_header_element_above")

header("static_header_array_bound", INC + """
int get(void)
    CERASTES_ENSURES(r, r == (int)sizeof(char[N]));  // <- here
""")
rejected("static_header_array_bound", "static_header_constants.c",
         "an enumerator that this file declares, named only in an array bound of the header's contract",
         """enum { N = 2 };

#include "../headers/static_header_array_bound.h"

int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
  return 0;
}
""", head_name="static_header_array_bound")

# ---- the gaps of report 4: a type without linkage at depth, in a function's signature; a default argument that names a `static` ----
for name, decl, clause, setup, check, pins in (
        ("static_header_array_of_unnamed", "struct { int x; } slot[2];", "cerastes_owns(slot) && slot[1].x", None, None,
         "an array whose element type is unnamed: the type has no linkage at depth, so each file has its own array"),):
    header(name, INC + "\n" + decl + """

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot[1].x < 100)  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot[1].x == cerastes_old(slot[1].x) + 1);  // <- here
""")
    rejected(name, "static_header_extern.c", pins,
             main_of('#include "../headers/%s.h"\n' % name, "  slot[1].x = 0;\n  bump();\n  CERASTES_CHECK(slot[1].x == 1);\n"), head_name=name, modes="", ext="cpp")

header("static_header_pointer_to_namespace_type", INC + """
namespace {
struct T { int x; };
}
T *slot;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot == nullptr);  // <- here
""")
rejected("static_header_pointer_to_namespace_type", "static_header_extern.c",
         "a pointer whose pointee type stands in an unnamed namespace: the type has no linkage at depth",
         """#include "../headers/static_header_pointer_to_namespace_type.h"

int main(void)
{
  T t = {1};
  slot = &t;
  bump();
  CERASTES_CHECK(slot == nullptr);
  return 0;
}
""", head_name="static_header_pointer_to_namespace_type", modes="", ext="cpp")

header("static_header_function_of_unnamed_type", INC + """
namespace {
struct T { int x; };
}
typedef int tag_fn(T *p);

int tag(T *p)
{
  return 0;
}

struct holder {
  tag_fn *cb;
};

void set(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(h->cb))
    CERASTES_ENSURES(cerastes_owns(h->cb) && h->cb == tag);  // <- here
""")
rejected("static_header_function_of_unnamed_type", "static_header_extern.c",
         "a function whose parameter's type stands in an unnamed namespace: each file has its own function",
         """#include "../headers/static_header_function_of_unnamed_type.h"

int main(void)
{
  struct holder h = {nullptr};
  set(&h);
  CERASTES_CHECK(h.cb == tag);
  return 0;
}
""", head_name="static_header_function_of_unnamed_type", modes="", ext="cpp")

header("static_header_default_names_static", INC + """
static int slot;

CERASTES_PURE static bool ok(int *p, int *q = &slot)  // <- here
{
  return p == q;
}

int *where()
    CERASTES_ENSURES(r, ok(r));
""")
rejected("static_header_default_names_static", "static_header_pure_constants.c",
         "a default argument of a header's specification function names the header's `static`: the default arguments are walked",
         """#include "../headers/static_header_default_names_static.h"

int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
  return 0;
}
""", head_name="static_header_default_names_static", modes="", ext="cpp")

# ---- re-read 841R, R1: a name that the front end gives an unnamed type and the compilers do not (C++) -------------
def positive_cpp(name, pins, body):
    put(f"{name}.cpp", "// expect: verified\n// expect: native-ok\n" + f"// Pins: record 0076 item 8, question 841: {pins}\n" + NOTE + body)

def error_cpp(name, twin, pins, body):
    pre = f"// expect: error check @ {{L}}\n// twin: tests/memory/{twin}\n// Pins: record 0076 item 8, question 841: {pins}\n" + NOTE
    m = marks(body)
    assert len(m) == 1, (name, m)
    put(f"negative/{name}.cpp", pre.replace("{L}", "L%d" % (m[0] + pre.count("\n"))) + body)

header("static_header_typedef_name", INC + """
typedef struct {
  int x;
} slot_t;

inline slot_t slot;

struct holder {
  int (*cb)(slot_t *);
};

inline int tag(slot_t *)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot.x < 100)
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == cerastes_old(slot.x) + 1);

void arm(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(*h))
    CERASTES_ENSURES(cerastes_owns(*h) && h->cb == tag);
""")
TYPEDEF = """#include "headers/static_header_typedef_name.h"

void bump(void)
{
  slot.x = slot.x + 1;
}

void arm(struct holder *h)
{
  h->cb = tag;
}

int main()
{
  slot.x = 0;
  bump();
  CERASTES_CHECK(slot.x == 1);
  struct holder h = {nullptr};
  arm(&h);
  CERASTES_CHECK(h.cb == tag);
  return 0;
}
"""
positive_cpp("static_header_typedef_name", "a structure that a `typedef` names for linkage is shared: an `inline` variable and a function of that type may be named", TYPEDEF)
error_cpp("static_header_typedef_name_wrong", "static_header_typedef_name.cpp", "the caller's `check` of the shared object is off by one",
          mutate(TYPEDEF, ('"headers/', '"../headers/'), ("  CERASTES_CHECK(slot.x == 1);", "  CERASTES_CHECK(slot.x == 2);  // <- here")))

for name, decl, pins in (
        ("static_header_typeof_name", "struct { int x; } slot;\ntypedef __typeof__(slot) slot_t;",
         "a `typedef` of `__typeof__` gives an unnamed structure a name in the front end only: each file has its own object"),
        ("static_header_alias_name", "using S = struct { int x; };\ninline S slot;",
         "an alias declaration gives an unnamed structure a name in the front end only (g++): each file has its own object")):
    header(name, INC + "\n" + decl + """

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == 1);  // <- here
""")
    rejected(name, "static_header_typedef_name.cpp", pins,
             main_of('#include "../headers/%s.h"\n' % name, "  slot.x = 0;\n  bump();\n  CERASTES_CHECK(slot.x == 1);\n"), head_name=name, modes="", ext="cpp")

header("static_header_function_of_alias_type", INC + """
using S = struct { int x; };

struct holder {
  int (*cb)(S *);
};

inline int tag(S *)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

void arm(struct holder *h)
    CERASTES_REQUIRES(cerastes_owns(*h))
    CERASTES_ENSURES(cerastes_owns(*h) && h->cb == tag);  // <- here
""")
rejected("static_header_function_of_alias_type", "static_header_typedef_name.cpp",
         "a function whose parameter's type only an alias declaration names: each file has its own function (g++)",
         main_of('#include "../headers/static_header_function_of_alias_type.h"\n', "  struct holder h = {nullptr};\n  arm(&h);\n  CERASTES_CHECK(h.cb == tag);\n"),
         head_name="static_header_function_of_alias_type", modes="", ext="cpp")

# ---- the final read of 841R2: the rule's own branch for an enumeration ------------------------------------------
header("static_header_enum_typeof_name", INC + """
typedef enum : int { } *P;
typedef __typeof__(*P()) S;
inline S slot;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot == S(1));  // <- here
""")
rejected("static_header_enum_typeof_name", "static_header_typedef_name.cpp",
         "a `typedef` of `__typeof__` gives an unnamed enumeration a name in the front end only: each file has its own object",
         main_of('#include "../headers/static_header_enum_typeof_name.h"\n', "  slot = S(0);\n  bump();\n  CERASTES_CHECK(slot == S(1));\n"),
         head_name="static_header_enum_typeof_name", modes="", ext="cpp")
