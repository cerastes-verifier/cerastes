"""test-mutator-c4: the fix round's tests (go-c1b.md; record 0075 item 10 (g) to (k), Audit C1's report)."""
from lib import *

R = "tests/memory/lit_ptr_local_init.c"
CXX = "c++20"
CONLY = "c-only: a string literal has type char[4] in C and const char[4] in C++"

# ================================================================ (g) a literal in a default argument (C++)
DEFARG_POS = "tests/memory/lit_defarg_explicit.cpp"

T("lit_defarg_explicit", "pos", "item 10 (g), the default beside a written literal",
  "a function with a string literal as a default argument whose calls all write their own literal (the default's literal is never evaluated) and an int default that a call does use: only a call that EVALUATES a literal default is refused (record 0075 item 10 (g)); a written literal stays accepted beside a declaration with a literal default, and a non-literal default is no literal",
  "verifies in C++ (UNCERTAIN until run on frozen/c1b: the refusal keys on the front end's generated_default_arg flag of a call's operand; the declaration alone must not be refused)",
  """
@SL@
size_t dlen(const char *s = "dflt", int k = 3)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  (void)k;
  return my_strlen(s);
}

size_t both(void)
    CERASTES_ENSURES(r, r == 3 + 5)
{
  return dlen("abc") + dlen("hello", 7);
}
""", mode=CXX, ext=".cpp")

T("lit_defarg_explicit_wrong", "neg", "item 10 (g)",
  "the same unit with the sum claimed to be 9 (it is 8): a written literal beside a literal default is read as itself",
  "postcondition at the marked line",
  """
@SL@
size_t dlen(const char *s = "dflt", int k = 3)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  (void)k;
  return my_strlen(s);
}

size_t both(void)
    CERASTES_ENSURES(r, r == 9)
{
  return dlen("abc") + dlen("hello", 7);  // <- here
}
""", ["error postcondition @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

DEFARG_WHY = ("the front end gives every call that uses the default the same node (a default `= id(\"abc\")` the same tree), so it would be one block "
              "for every call while C++ evaluates the default at each call and leaves it unspecified whether successive evaluations give one object "
              "([dcl.fct.default]/9, [lex.string]/9): `g() == g()` verified on frozen/c1 (Audit C1's B1). Refused (M8) at the call that evaluates the default; "
              "the text is \"a string literal in a default argument (each call may evaluate it to another object: M8, record 0075 item 10 (g))\" "
              "(not checked by the harness: rejtexts.py)")
DEFARG_PRE = "rejected cerastes-unsupported_expression at the call that uses the default (UNCERTAIN: tag and line). CORRECTED under question 160 (first run on frozen/c1b, report 2 of test-mutator-c4): the refusal is reported at the declaration's default argument, the line of the literal (marked), not at the call; the tag is cerastes-unsupported_expression for a bodiless function with no contract on the parameter and cerastes-string for the others (a string parameter's contract); the harness checks tag and line only"

T("lit_reject_defarg_decl", "neg", "item 10 (g) (Audit C1's p/a4b_defarg_decl.cpp)",
  "a bodiless function with a literal default and a result tied to its argument, called once without an argument: " + DEFARG_WHY,
  DEFARG_PRE,
  """
const char *g(const char *p = "abc")  // <- here
    CERASTES_ENSURES(r, r == p);

int main()
{
  const char *a = g();
  return a == nullptr ? 1 : 0;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

T("lit_reject_defarg_range", "neg", "item 10 (g) (Audit C1's p/a4c_defarg_range.cpp)",
  "a function with a body whose literal default is a read range of the literal's four bytes (the form that verified `g() == g()` on frozen/c1): " + DEFARG_WHY,
  DEFARG_PRE,
  """
const char *g(const char *p = "abc")  // <- here
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p)
{
  return p;
}

int main()
{
  const char *a = g();
  return a == nullptr ? 1 : 0;
}
""", ["rejected cerastes-string @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

T("lit_reject_defarg_string", "neg", "item 10 (g)",
  "a string parameter (cerastes_string) with a literal default, called without an argument: " + DEFARG_WHY,
  DEFARG_PRE,
  """
@SL@
size_t dlen(const char *s = "abc")  // <- here
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return my_strlen(s);
}

size_t use(void)
{
  return dlen();
}
""", ["rejected cerastes-string @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

T("lit_reject_defarg_offset", "neg", "item 10 (g) (Audit C1's p/a4g_defarg_offset.cpp)",
  "a literal default at a constant offset (\"abc\" + 1): " + DEFARG_WHY,
  DEFARG_PRE,
  """
const char *g(const char *p = "abc" + 1)  // <- here
    CERASTES_REQUIRES(cerastes_reads_range(p, 3))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 3) && r == p)
{
  return p;
}

int f()
{
  const char *a = g();
  return a == nullptr ? 1 : 0;
}
""", ["rejected cerastes-string @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

T("lit_reject_defarg_call", "neg", "item 10 (g) (Audit C1's p/a4f_defarg_call.cpp)",
  "a default that is a CALL on a literal (= id(\"abc\")): the tree is shared by the calls that use the default, so keying a block by the call node would not tell them apart; the refusal keys on the front end's flag of the call's operand. " + DEFARG_WHY,
  DEFARG_PRE,
  """
const char *id(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p)
{
  return p;
}

const char *g(const char *p = id("abc"))  // <- here
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 4) && r == p)
{
  return p;
}

int main()
{
  const char *a = g();
  return a == nullptr ? 1 : 0;
}
""", ["rejected cerastes-string @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

T("lit_reject_defarg_beside_written", "neg", "item 10 (g) (Audit C1's k/q12.cpp)",
  "a call that uses the literal default beside a call that writes the same literal: only the default's call is refused (one error, at it); the written call is accepted. " + DEFARG_WHY,
  DEFARG_PRE,
  """
const char *g(const char *p = "abc")  // <- here
    CERASTES_REQUIRES(cerastes_string(p))
    CERASTES_ENSURES(r, cerastes_string(p) && r == p)
{
  return p;
}

int f()
{
  const char *c = g("abc");
  const char *a = g();
  return a == c ? 1 : 0;
}
""", ["rejected cerastes-string @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

# ================================================================ (h) #embed (C23 only)
EMBED_NOTE = "c-only: the front end reads #embed in C23 mode only"
EMBED_WHY = ("the bytes of an #embed are a file's of the machine that verifies (here tests/memory/headers/lit_embed_data.bin, named \"../headers/lit_embed_data.bin\" from tests/memory/negative/), which a proof must not state "
             "(Audit A's B1); a braced initializer around it reached Viper on frozen/c1 (Audit C1's B2: `s[0] == <first byte of /etc/hostname>` verified). "
             "Refused (M8, record 0075 item 10 (h)) at the directive's line, tag unsupported_expression (src/backend/annotation_checks.cpp, "
             "check_preprocessor_operators). The data file is `tests/memory/headers/lit_embed_data.bin` (the three bytes `abc`, no newline)")
EMBED_PRE = "rejected cerastes-unsupported_expression at the marked line, the directive's (UNCERTAIN: whether the encoder adds a second diagnostic at the initializer; on frozen/c1 the file verifies or is refused with another text, so the first run is on frozen/c1b)"

T("lit_reject_embed_braced", "neg", "item 10 (h) (Audit C1's k/em5.c, em8.c)",
  "`#embed` alone in the braces of a global array initializer: " + EMBED_WHY,
  EMBED_PRE,
  """
char s[] = {
#embed "../headers/lit_embed_data.bin"  // <- here
};

int main(void)
{
  CERASTES_CHECK(s[0] == 97);
  return 0;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R, mode="c23", cnote=EMBED_NOTE)

T("lit_reject_embed_after_element", "neg", "item 10 (h) (Audit C1's k/em8.c)",
  "`#embed` with limit(1) after another element and before a zero, in a local array (the em8 shape that verified a machine fact on frozen/c1): " + EMBED_WHY,
  EMBED_PRE,
  """
int f(void)
{
  char s[] = {
    'x',
#embed "../headers/lit_embed_data.bin" limit(1)  // <- here
    , 0 };
  CERASTES_CHECK(s[1] == 97);
  return s[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R, mode="c23", cnote=EMBED_NOTE)

T("lit_reject_embed_parameters", "neg", "item 10 (h) (the digraph form of the patch's probe e3)",
  "`%:embed` (the digraph spelling of #) with prefix, suffix and if_empty parameters, in a local array with a trailing element (the form without a second diagnostic on frozen/c1): the directive is found by its name, every form: " + EMBED_WHY,
  EMBED_PRE,
  """
int f(void)
{
  char s[] = {
%:embed "../headers/lit_embed_data.bin" prefix(1,) suffix(,2) if_empty(0)  // <- here
    , 0 };
  CERASTES_CHECK(s[0] == 1);
  return s[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R, mode="c23", cnote=EMBED_NOTE)

T("lit_reject_embed_skipped_group", "neg", "item 10 (h) (the patch's probe e1)",
  "`#embed` inside a skipped `#if 0` group: the directive is refused wherever the text writes it, a skipped group included (the scan reads the text, not the translation): " + EMBED_WHY,
  EMBED_PRE,
  """
#if 0
#embed "../headers/lit_embed_data.bin"  // <- here
#endif

int f(void)
{
  return 1;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R, mode="c23", cnote=EMBED_NOTE)

T("lit_reject_has_embed", "neg", "item 10 (h) (the patch's probe e2)",
  "`__has_embed` in an #if: whether a file can be embedded is a fact of the machine that verifies, which could choose between two programs: " + EMBED_WHY,
  EMBED_PRE,
  """
#if __has_embed("../headers/lit_embed_data.bin")  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R, mode="c23", cnote=EMBED_NOTE)

# ================================================================ (i) equal-content literals beside a lend
EQ3_PRE = ("verifies in both modes (UNCERTAIN until run on frozen/c1b: on frozen/c1 `internal check: Silicon's own check of the precondition of ... "
           "insufficient permission to access lvloc(block_of(t))` exit 3, Audit C1 should-fix 1; record 0075 item 10 (i) caps the lend by the holder's own group share, "
           "so each of these must verify or fail with a mapped error, never exit 3)")
EQ3_WHY = "the holder holds three equal-content occurrences and lends one of them: the lent amount is capped by that occurrence's own group share (item 10 (i))"

T("lit_equal3_strlen", "pos", "item 10 (i) (Audit C1's k/s3.c shape, with a verified strlen)",
  "three strlen-like calls on three occurrences of \"ab\" in one function: " + EQ3_WHY,
  EQ3_PRE,
  """
@SL@
size_t three(void)
    CERASTES_ENSURES(r, r == 2 + 2 + 2)
{
  size_t a = my_strlen("ab");
  size_t b = my_strlen("ab");
  size_t c = my_strlen("ab");
  return a + b + c;
}
""")

T("lit_equal3_strlen_wrong", "neg", "item 10 (i)",
  "the same function with the sum claimed to be 7 (it is 6)",
  "postcondition at the marked line",
  """
@SL@
size_t three(void)
    CERASTES_ENSURES(r, r == 7)
{
  size_t a = my_strlen("ab");
  size_t b = my_strlen("ab");
  size_t c = my_strlen("ab");
  return a + b + c;  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_equal3_strlen.c")

T("lit_equal3_strlen_vacuity", "neg", "item 10 (i)",
  "vacuity of the capped lends: CERASTES_CHECK(false) after the three calls fails (the shares give nothing false)",
  "check at the marked line",
  """
@SL@
size_t three(void)
{
  size_t a = my_strlen("ab");
  size_t b = my_strlen("ab");
  size_t c = my_strlen("ab");
  CERASTES_CHECK(false);  // <- here
  return a + b + c;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_equal3_strlen.c")

T("lit_equal3_libc_strlen", "pos", "item 10 (i) (Audit C1's k/s3.c, verbatim shape)",
  "vlibc's strlen three times on \"ab\" in one function (C only: C++ folds strlen of a literal): " + EQ3_WHY,
  EQ3_PRE,
  """
size_t f(void)
    CERASTES_ENSURES(r, r == 6)
{
  size_t a = strlen("ab");
  size_t b = strlen("ab");
  size_t c = strlen("ab");
  return a + b + c;
}
""", includes=["<string.h>", "<cerastes.h>", "<stddef.h>"], mode="c23",
  cnote="c-only: C++ folds strlen(\"literal\") (refused, go-c1.md D5, M8)")

T("lit_equal3_libc_strlen_wrong", "neg", "item 10 (i)",
  "the same function with the sum claimed to be 5 (it is 6)",
  "postcondition at the marked line",
  """
size_t f(void)
    CERASTES_ENSURES(r, r == 5)
{
  size_t a = strlen("ab");
  size_t b = strlen("ab");
  size_t c = strlen("ab");
  return a + b + c;  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_equal3_libc_strlen.c",
  includes=["<string.h>", "<cerastes.h>", "<stddef.h>"], mode="c23",
  cnote="c-only: C++ folds strlen(\"literal\") (refused, go-c1.md D5, M8)")

T("lit_equal3_macro", "pos", "item 10 (i) (Audit C1's g/v6.c, in both modes)",
  "a user macro MSG used in three functions (three occurrences of one content), main lends one to my_strlen: main holds every literal, so a program with three equal literals whose main passes one to a string function met the exit 3 on frozen/c1",
  EQ3_PRE,
  """
#define MSG "hello"
@SL@
size_t a(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

size_t b(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

int main(void)
{
  size_t n = my_strlen(MSG);
  CERASTES_CHECK(n == 5);
  return (int)(a() + b() - n) - 5;
}
""")

T("lit_equal3_macro_wrong", "neg", "item 10 (i)",
  "the same program with main's length claimed to be 6 (it is 5)",
  "check at the marked line",
  """
#define MSG "hello"
@SL@
size_t a(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

size_t b(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

int main(void)
{
  size_t n = my_strlen(MSG);
  CERASTES_CHECK(n == 6);  // <- here
  return (int)(a() + b() - n) - 5;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_equal3_macro.c")

T("lit_equal3_read_range", "pos", "item 10 (i) (Audit C1's g/v7.c)",
  "a read range lent from \"ab\" beside two more occurrences of \"ab\" held in locals (the result of the bodiless rd is fixed to 0 so no overflow is possible): " + EQ3_WHY,
  EQ3_PRE,
  """
int rd(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 97 + 97)
{
  const char *x = "ab";
  const char *y = "ab";
  return rd("ab") + x[0] + y[0];
}
""")

T("lit_equal3_read_range_wrong", "neg", "item 10 (i)",
  "the same function with the sum claimed to be 195 (it is 194)",
  "postcondition at the marked line",
  """
int rd(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 195)
{
  const char *x = "ab";
  const char *y = "ab";
  return rd("ab") + x[0] + y[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_equal3_read_range.c")

T("lit_equal3_two_ranges", "pos", "item 10 (i) (Audit C1's k/u6.c)",
  "two ranges of one literal lent in ONE call (p and p + 1 of the first \"abc\") beside a second equal occurrence q (result of the bodiless two fixed to 0): the two lends together are capped by that occurrence's own group share",
  EQ3_PRE,
  """
int two(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p = "abc";
  const char *q = "abc";
  return two(p, p + 1) + q[0];
}
""")

T("lit_equal3_two_ranges_wrong", "neg", "item 10 (i)",
  "the same function with the result claimed to be 98 (it is 97)",
  "postcondition at the marked line",
  """
int two(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2) && cerastes_reads_range(b, 2) && r == 0);

int f(void)
    CERASTES_ENSURES(r, r == 98)
{
  const char *p = "abc";
  const char *q = "abc";
  return two(p, p + 1) + q[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_equal3_two_ranges.c")

T("lit_equal3_empty", "pos", "item 10 (i) (Audit C1's k/t4.c)",
  "three occurrences of the empty literal, one lent to my_strlen and two read at their terminator",
  EQ3_PRE,
  """
@SL@
size_t f(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *a = "";
  const char *b = "";
  return my_strlen("") + (size_t)a[0] + (size_t)b[0];
}
""")

T("lit_equal3_empty_wrong", "neg", "item 10 (i)",
  "the same function with the result claimed to be 1 (it is 0)",
  "postcondition at the marked line",
  """
@SL@
size_t f(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *a = "";
  const char *b = "";
  return my_strlen("") + (size_t)a[0] + (size_t)b[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_equal3_empty.c")

T("lit_equal3_offsets", "pos", "item 10 (i) (Audit C1's g/v3.c)",
  "four occurrences of \"ab\\0cd\" lent at offsets 0, 2, 3 and 5 (the second is the embedded zero, the last the terminator): lengths 2, 0, 2, 0. Spelled &\"ab\\0cd\"[n] (the `\"ab\\0cd\" + n` spelling cannot be native-ok: clang -Wstring-plus-int; the wrong twin lit_equal3_offsets_wrong.c has it)",
  EQ3_PRE,
  """
@SL@
size_t f(void)
    CERASTES_ENSURES(r, r == 4)
{
  size_t a = my_strlen("ab\\0cd");
  size_t b = my_strlen(&"ab\\0cd"[2]);
  size_t c = my_strlen(&"ab\\0cd"[3]);
  size_t d = my_strlen(&"ab\\0cd"[5]);
  return a + b + c + d;
}
""")

T("lit_equal3_offsets_wrong", "neg", "item 10 (i)",
  "the same function with the sum claimed to be 5 (it is 4)",
  "postcondition at the marked line",
  """
@SL@
size_t f(void)
    CERASTES_ENSURES(r, r == 5)
{
  size_t a = my_strlen("ab\\0cd");
  size_t b = my_strlen("ab\\0cd" + 2);
  size_t c = my_strlen("ab\\0cd" + 3);
  size_t d = my_strlen(&"ab\\0cd"[5]);
  return a + b + c + d;  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_equal3_offsets.c")

T("lit_equal3_offsets_expr", "pos", "item 10 (i) (Audit C1's g/y4.c)",
  "the same four lends as ONE expression: all four at once while the function holds four occurrences (spelled &\"ab\\0cd\"[n], native-ok; the wrong twin has the `+ n` spelling)",
  EQ3_PRE,
  """
@SL@
size_t f(void)
    CERASTES_ENSURES(r, r == 2 + 0 + 2 + 0)
{
  return my_strlen("ab\\0cd") + my_strlen(&"ab\\0cd"[2]) + my_strlen(&"ab\\0cd"[3]) + my_strlen(&"ab\\0cd"[5]);
}
""")

T("lit_equal3_offsets_expr_wrong", "neg", "item 10 (i)",
  "the same expression with the result claimed to be 3 (it is 4)",
  "postcondition at the marked line",
  """
@SL@
size_t f(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen("ab\\0cd") + my_strlen("ab\\0cd" + 2) + my_strlen("ab\\0cd" + 3) + my_strlen(&"ab\\0cd"[5]);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_equal3_offsets_expr.c")

T("lit_equal3_consume_repeat", "neg", "item 10 (i) (Audit C1's k/t3.c)",
  "a pointer local tied to \"abc\" passed four times to a callee that consumes the string atom (requires without an ensures), beside g, a second holder of an equal occurrence. CORRECTED under question 160 (first run on frozen/c1b, test-mutator-c4's report 2): pre-registered as a positive (UNCERTAIN: a consumed lend may leave the caller too little); the run reports a mapped `permission` at the THIRD call (\"searches `p` for the terminator of the string passed to `eat` without holding every element up to the end of its buffer: a callee may have kept them\"): two consuming calls verify (lit_keeping_callee_main.c), the third does not. Fail closed and mapped (never exit 3), which is what record 0075 item 10 (i) asks of this shape; the keeping twin (lit_equal3_keep_repeat.c) verifies the same four calls",
  "verifies (pre-registered); now permission at the marked line, the third call",
  """
void eat(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

int g(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int main(void)
{
  const char *p = "abc";
  eat(p);
  eat(p);
  eat(p);  // <- here
  eat(p);
  int v = g() + p[0];
  CERASTES_CHECK(v == 194);
  return v - 194;
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_equal3_keep_repeat.c")

T("lit_equal3_keep_repeat", "pos", "item 10 (i)",
  "the same repeated lends to a callee that KEEPS the atom (requires and ensures cerastes_string): each call gives its share back, so the holder keeps its group",
  EQ3_PRE,
  """
void look(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s));

int g(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int main(void)
{
  const char *p = "abc";
  look(p);
  look(p);
  look(p);
  look(p);
  int v = g() + p[0];
  CERASTES_CHECK(v == 194);
  return v - 194;
}
""")

T("lit_equal3_keep_repeat_wrong", "neg", "item 10 (i)",
  "the same program with the final check claimed to be 195 (it is 194)",
  "check at the marked line",
  """
void look(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s));

int g(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int main(void)
{
  const char *p = "abc";
  look(p);
  look(p);
  look(p);
  look(p);
  int v = g() + p[0];
  CERASTES_CHECK(v == 195);  // <- here
  return v - 194;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_equal3_keep_repeat.c")

T("lit_equal3_owns_range_cap", "neg", "item 10 (i) (the cap cannot hand out more than the holder has)",
  "three equal occurrences of \"ab\" held and one passed to a callee that needs WRITE permission on its range (owns_range): the lend is at most half of the holder's own group share of that occurrence, which is below write, so the call fails at the call (the cap is an upper bound; no number of equal occurrences adds up to a write; C only: a literal converts to char * in C, not in C++)",
  "permission at the marked line (the call)",
  """
void put(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0] = 'x';
}

int use(void)
{
  const char *a = "ab";
  const char *b = "ab";
  int s = a[0] + b[0];
  put("ab", 3);  // <- here
  return s;
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_equal3_read_range.c", mode="c23", cnote=CONLY)

# ================================================================ (i') a holder's ensures rows (record 0075 item 10 (i), should-fix 2)
KEEP_WHY = ("a holder that lends its literal to a callee that CONSUMES the string atom (requires cerastes_string, no ensures) cannot give its group "
            "back: the holder's `ensures` group row has a mapped text (\"the function does not give back the share of the string literal \\\"abc\\\" it holds\", "
            "record 0075 item 10 (i)); on frozen/c1 it was `internal check ... postcondition of f` exit 3 (Audit C1 should-fix 2, k/t1.c). From main (an entry "
            "with no ensures) the same call verifies (k/t2.c, lit_keeping_callee_main.c)")

T("lit_keeping_callee_main", "pos", "item 10 (i) (Audit C1's k/t2.c)",
  "main lends \"abc\" to a callee that consumes the string atom, twice: main has no ensures to give anything back to, so it verifies",
  "verifies in both modes",
  """
void eat(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

int main(void)
{
  eat("abc");
  eat("abc");
  return 0;
}
""")

T("lit_keeping_callee_holder", "neg", "item 10 (i) (Audit C1's k/t1.c)",
  "a non-entry holder (f, no main in the unit) passes \"abc\" to a consuming callee: " + KEEP_WHY,
  "permission at the marked line, f's return (UNCERTAIN: the line of the mapped row: the return statement or the function's end)",
  """
void eat(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

void f(void)
{
  eat("abc");
  return;  // <- here
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_keeping_callee_main.c")

T("lit_keeping_callee_holder_main", "neg", "item 10 (i) (Audit C1's k/t1.c with a main that calls f)",
  "the same non-entry holder with a main that calls it: the error stays at f's return, main's call of f is fine (main holds every literal): " + KEEP_WHY,
  "permission at the marked line, f's return (UNCERTAIN: as lit_keeping_callee_holder.c)",
  """
void eat(const char *s)
    CERASTES_REQUIRES(cerastes_string(s));

void f(void)
{
  eat("abc");
  return;  // <- here
}

int main(void)
{
  f();
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_keeping_callee_main.c")

# ================================================================ (j) a store through a literal's indirection (C only)
STORE_WHY = ("record 0075 item 10 (j): a store whose address is a literal's indirection is refused with the text \"writes to a string literal\" (not the generic \"as a value at this place\" "
             "text of frozen/c1, which listed an indirection's base as accepted: Audit C1 should-fix 4, d/w10.c, d/w2.c). The harness checks the tag and line only; "
             "the text is checked by rejtexts.py")

T("lit_write_star_literal_c", "neg", "item 10 (j) (Audit C1's d/w10.c)",
  "`*\"abc\" = c`: " + STORE_WHY + ". CORRECTED under question 160 (first run on frozen/c1b, test-mutator-c4's report 2; the file was lit_reject_store_deref_literal_c.c): pre-registered `rejected cerastes-unsupported_expression` (UNCERTAIN: frozen/c1's tag and line), the run reports `permission` at the store with the text \"writes to a string literal: no program may write one (record 0075 item 8)\": the same text as the subscript form, a verification error not a refusal",
  "rejected cerastes-unsupported_expression at the marked line; now error permission at the marked line",
  """
void put(char c)
{
  *"abc" = c;  // <- here
}
""", ["error permission @ L{0}"], twin=R, mode="c23", cnote=CONLY)

T("lit_write_star_literal_offset_c", "neg", "item 10 (j) (Audit C1's d/w2.c)",
  "`*(\"abc\" + 1) = c`: as lit_write_star_literal_c.c (corrected the same way; the file was lit_reject_store_deref_offset_c.c)",
  "rejected cerastes-unsupported_expression at the marked line; now error permission at the marked line",
  """
void put(char c)
{
  *("abc" + 1) = c;  // <- here
}
""", ["error permission @ L{0}"], twin=R, mode="c23", cnote=CONLY)

T("lit_write_subscript_literal_c", "neg", "item 10 (j)",
  "`\"abc\"[1] = c`: the subscript form of the same store (a subscript is a read-only element address of the literal): permission, \"writes to a string literal\" (UNCERTAIN: it may instead be refused like the two indirection forms, then the expectation becomes `rejected` under question 160 with that reason)",
  "permission at the marked line",
  """
void put(char c)
{
  "abc"[1] = c;  // <- here
}
""", ["error permission @ L{0}"], twin=R, mode="c23", cnote=CONLY)

T("lit_reject_builtin_strlen", "neg", "item 10 (D5; Audit C1 should-fix 4)",
  "__builtin_strlen on a literal (the compiler folds it in C++ and in C): refused, M8, in both modes. The C text no longer speaks of C++ folding (record 0075 item 10 (j)); tag and line are unchanged, so the harness checks nothing new: the text is checked by rejtexts.py",
  "rejected cerastes-unsupported_expression at the marked line (the tag and line are those of frozen/c1's refusal)",
  """
int f(void)
{
  return __builtin_strlen("abc") == 3;  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

# ================================================================ the orchestrator's 256-byte literal (one occurrence, one block)
from t_bytes import LONG
L256 = LONG[:256]
LAST256 = ord(L256[255])


def _long256(last, marker):
    return """
@SL@
int g(void)
    CERASTES_ENSURES(r, r == %d)
{
  const char *p = "%s";
  size_t n = my_strlen(p);
  CERASTES_CHECK(n == 256);
  (void)n;
  return p[255];%s
}

int f(void)
    CERASTES_ENSURES(r, r == %d)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == %d);
  (void)c;
  return 0;
}
""" % (last, L256, marker, last, last)


T("lit_long_256", "pos", "items 8 and 18 (S61 (b) s61_b_scale256)",
  "a 256-byte literal, ONE occurrence (one LIT block, read through a pointer local p: my_strlen(p) and p[255]) held by g, called by f, called by main: the S61 (b) scale256 shape. The earlier lit_long_256.c (cut after the first C1 run) wrote the literal twice in g (two blocks) and did not finish in 900 s on frozen/c1; this one measured 30 s (c23) and 41 s (c++20) alone on frozen/c1b (orchestrator's addition, test-mutator-c4's report 2)",
  "verifies in both modes (the orchestrator: a test if under 120 s)", _long256(LAST256, ""))

T("lit_long_256_wrong", "neg", "items 8 and 18",
  "the last byte of the 256-byte literal claimed to be %d where it is %d" % (LAST256 + 1, LAST256),
  "postcondition at the marked line", _long256(LAST256 + 1, "  // <- here"), ["error postcondition @ L{0}"],
  twin="tests/memory/lit_long_256.c")

# ================================================================ frozen/c1c pins (edg-backend-c3's report 2; question 642)
T("lit_reject_defarg_byte_range", "neg", "item 10 (g), a byte-range routine's void * (edg-backend-c3 report 2; the c1b hole)",
  "a trusted-style byte-range routine (memcmp, redeclared with a literal default for its second `void *`) called without that argument: on frozen/c1b this verified (one block for every call; the byte-range route replaced the operand before the default's flag was read), on frozen/c1c it is refused like every other default literal, at the default's line, tag cerastes-string (the byte-range route registers with it). The refusal holds on every route that encodes an argument (record 0075 (g), amended). The harness checks tag and line only",
  "rejected cerastes-string at the default's line (UNCERTAIN until run on frozen/c1c; edg-backend-c3's probe b1_memcmp1.cpp reports exactly this)",
  """
extern "C" int memcmp(const void *a, const void *b = "a", size_t n = 1);  // <- here

int main()
{
  char a[1] = {'a'};
  int x = memcmp(a);
  int y = memcmp(a);
  CERASTES_CHECK(x == 0 && y == 0);
  return 0;
}
""", ["rejected cerastes-string @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp",
  includes=["<cerastes.h>", "<stddef.h>", "<string.h>"])

HAS_WHY = ("a condition on which files exist on the machine that verifies, which a proof must not state (record 0075 item 10 (h), question 642): the operator in a program's own "
           "file is refused at its line, tag cerastes-unsupported_expression, in both modes (a pasted form such as `#define H(x) __has_##x` is NOT covered: listed open, an EDG hook later). "
           "System and library files are not scanned: the system headers that use it stay accepted (lit_has_include_system.cpp)")
HAS_PRE = "rejected cerastes-unsupported_expression at the marked line (edg-backend-c3's report 2: probes h1.c, h3.cpp; run first on frozen/c1c)"

T("lit_reject_has_include", "neg", "item 10 (h), question 642 (probe h1.c)",
  "`#if __has_include(\"...\")` in the program's own file: " + HAS_WHY,
  HAS_PRE,
  """
#if __has_include("../headers/lit_embed_data.bin")  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_has_include_next", "neg", "item 10 (h), question 642 (probe h1.c)",
  "`#if __has_include_next(\"...\")` in the program's own file: " + HAS_WHY,
  HAS_PRE + ". The front end also warns (#2525-D has_include_next_in_primary_source_file, same line: __has_include_next in a primary source file); the warning is listed as a frontend-warning expectation, which a rejected test may carry (found on the first run on frozen/c1c, question 160: the pin's own header line, no verdict changed)",
  """
#if __has_include_next("../headers/lit_embed_data.bin")  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif
""", ["rejected cerastes-unsupported_expression @ L{0}", "frontend-warning has_include_next_in_primary_source_file @ L{0}"], twin=R)

T("lit_reject_has_include_elif", "neg", "item 10 (h), question 642 (probe h1.c's #elif)",
  "`#elif __has_include(\"...\")` after a condition that is false: the operator is found wherever the text writes it, an #elif included: " + HAS_WHY,
  HAS_PRE,
  """
#if 0
int f(void) { return 1; }
#elif __has_include("../headers/lit_embed_data.bin")  // <- here
int f(void) { return 2; }
#else
int f(void) { return 3; }
#endif
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_has_include_cxx", "neg", "item 10 (h), question 642 (probe h3.cpp)",
  "`#if __has_include(<...>)` in a C++ program file: " + HAS_WHY,
  HAS_PRE,
  """
#if __has_include(<cstddef>)  // <- here
int f() { return 1; }
#else
int f() { return 2; }
#endif
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=DEFARG_POS, mode=CXX, ext=".cpp")

T("lit_has_include_system", "pos", "item 10 (h), question 642 (probe h2.cpp)",
  "system headers that use __has_include internally (<stdlib.h>, <string>) stay accepted: only the operator written in a program's own file is refused",
  "verifies in C++ (edg-backend-c3's probe h2.cpp: verified on frozen/c1c)",
  """
int one()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
""", mode=CXX, ext=".cpp", includes=["<cerastes.h>", "<stdlib.h>", "<string>"])

T("lit_has_include_system_wrong", "neg", "item 10 (h), question 642",
  "the same unit with the result claimed to be 2 (the system headers are accepted, so the error is the claim's)",
  "postcondition at the marked line",
  """
int one()
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_has_include_system.cpp", mode=CXX, ext=".cpp", includes=["<cerastes.h>", "<stdlib.h>", "<string>"])
