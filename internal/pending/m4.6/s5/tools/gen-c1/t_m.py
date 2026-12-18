"""Part A's macro reader for file-scope array initializers (edg-backend-c2's probes pa/m1.c to m6.c, orchestrator's addition)."""
from lib import T

ITEM = "item 2 and question 637 (Part A's array initializers share the written-literal predicate; edg-backend-c2's probe pa/%s)"


def pos(name, probe, pins, body, includes=None, native=True):
    T(name, "pos", ITEM % probe, pins, "verifies in both modes", body, includes=includes, native=native)


def wrong(name, probe, pins, body, twin, includes=None, native=False):
    T(name, "neg", ITEM % probe, pins, "check at the marked line", body, ["error check @ L{0}"], twin=twin,
      includes=includes, native=native)


def pin(name, probe, pins, body, twin):
    T(name, "neg", ITEM % probe, pins, "rejected cerastes-unsupported_declaration at the marked line (tag and line to be confirmed by the first run)",
      body, ["rejected cerastes-unsupported_declaration @ L{0}"], twin=twin, native=False)


# ---- m1: redefined after #undef
pos("lit_macro_init_undef", "m1.c",
    "a macro defined, #undef'd and defined again: the definition in force at the use is the one read, for a file-scope array and a local one (the bytes are those of \"second\", size 7)",
    """
#define MSG "first"
#undef MSG
#define MSG "second"
static char g[] = MSG;
int main(void)
    CERASTES_ENSURES(r, r == 230)
{
  char l[] = MSG;
  CERASTES_CHECK(sizeof(g) == 7 && sizeof(l) == 7);
  CERASTES_CHECK(g[0] == 's' && g[5] == 'd' && g[6] == 0);
  CERASTES_CHECK(l[0] == 's' && l[5] == 'd' && l[6] == 0);
  return g[0] + l[0] - 0;
}
""")
wrong("lit_macro_init_undef_wrong", "m1.c",
      "the first definition's byte is claimed ('f' of \"first\"): the array holds the definition in force, \"second\"",
      """
#define MSG "first"
#undef MSG
#define MSG "second"
static char g[] = MSG;
int main(void)
{
  CERASTES_CHECK(g[0] == 'f');  // <- here
  return g[0];
}
""", "tests/memory/lit_macro_init_undef.c", native=True)

# ---- m2 (a macro defined twice with different bodies): NOT a test. The front end warns #47-D (incompatible redefinition), tests are warning-free,
# `#pragma diag_suppress` is refused in a verified file (cerastes-diagnostic_pragma_in_verify, decision 0017 item 2), and clang's -Wmacro-redefined
# fails a native-ok positive. Reported to the orchestrator.

# ---- m4: a definition in a skipped #if group
pos("lit_macro_init_skipped_group", "m4.c",
    "a #undef and a #define inside a skipped #if 0 group do not count: the definition that was in force before it (\"live\") is the one read",
    """
#define MSG "live"
#if 0
#undef MSG
#define MSG "skipped"
#endif
static char g[] = MSG;
int main(void)
    CERASTES_ENSURES(r, r == 'l')
{
  CERASTES_CHECK(sizeof(g) == 5 && g[1] == 'i' && g[3] == 'e' && g[4] == 0);
  return g[0];
}
""")
wrong("lit_macro_init_skipped_group_wrong", "m4.c",
      "the byte of the skipped definition is claimed ('s' of \"skipped\"): it never took effect",
      """
#define MSG "live"
#if 0
#undef MSG
#define MSG "skipped"
#endif
static char g[] = MSG;
int main(void)
{
  CERASTES_CHECK(g[0] == 's');  // <- here
  return g[0];
}
""", "tests/memory/lit_macro_init_skipped_group.c", native=True)

# ---- m6: a program header, two initializers on one line
pos("lit_macro_init_program_header", "m6.c (with m6.h)",
    "a macro of a quoted program header, used in two initializers on one line (`char a[] = HDR, b[] = HDR;`): both arrays hold \"hdr\"",
    """
static char a[] = HDR, b[] = HDR;
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
  CERASTES_CHECK(sizeof(a) == 4 && sizeof(b) == 4);
  CERASTES_CHECK(a[0] == 'h' && a[1] == 'd' && a[2] == 'r' && a[3] == 0);
  CERASTES_CHECK(b[0] == 'h' && b[1] == 'd' && b[2] == 'r' && b[3] == 0);
  return a[3] + b[3];
}
""", includes=["<cerastes.h>", "<stddef.h>", '"headers/lit_macro_init_hdr.h"'])
wrong("lit_macro_init_program_header_wrong", "m6.c (with m6.h)",
      "the second array of the line is claimed to start with 'g': both hold \"hdr\"",
      """
static char a[] = HDR, b[] = HDR;
int main(void)
{
  CERASTES_CHECK(b[0] == 'g');  // <- here
  return a[0] + b[0];
}
""", "tests/memory/lit_macro_init_program_header.c",
      includes=["<cerastes.h>", "<stddef.h>", '"../headers/lit_macro_init_hdr.h"'], native=True)

# ---- m3, m5: refused
pin("lit_reject_macro_init_function_like", "m3.c",
    "a function-like macro used as a file-scope array initializer, `char g[] = MSG(1);`: the literal is in the macro's body, not a written object-like macro of the program: refused at the declaration",
    """
#define MSG(x) "fn"
char g[] = MSG(1);  // <- here
int main(void)
{
  return g[0];
}
""", "tests/memory/lit_macro_user_array_init.c")
pin("lit_reject_macro_init_nested", "m5.c (a)",
    "a macro that expands to another macro (`#define OUTER INNER`) as a file-scope array initializer: refused at the declaration",
    """
#define INNER "in"
#define OUTER INNER
char a[] = OUTER;  // <- here
int main(void)
{
  return a[0];
}
""", "tests/memory/lit_macro_user_array_init.c")
pin("lit_reject_macro_init_parenthesized", "m5.c (b)",
    "a macro whose body is a parenthesized literal (`#define EXPR (\"p\")`) as a file-scope array initializer: refused at the declaration",
    """
#define EXPR ("p")
char b[] = EXPR;  // <- here
int main(void)
{
  return b[0];
}
""", "tests/memory/lit_macro_user_array_init.c")
pin("lit_reject_macro_init_comment_in_body", "m5.c (c)",
    "a macro whose body has a comment between two literals (`#define CMT \"c\" /* x */ \"d\"`) as a file-scope array initializer: refused at the declaration (the text is not exactly quoted literals)",
    """
#define CMT "c" /* x */ "d"
char c[] = CMT;  // <- here
int main(void)
{
  return c[0];
}
""", "tests/memory/lit_macro_user_array_init.c")
