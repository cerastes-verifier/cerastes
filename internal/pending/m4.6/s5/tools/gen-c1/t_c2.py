from lib import *

# ====================================================================== session 5, test-mutator-c2: C1's tests aligned to go-c1.md
# ---------------------------------------------------------------- 637: a program's own macro is a written literal
T("lit_macro_user_arg", "pos", "items 8 and 10 (question 637; go-c1.md D2)",
  "a literal that a macro of the program's own file produces, as a string argument (strlen(MSG)): its whole spelling is quoted text in a verified file and decodes to the bytes the front end holds, so it is a written literal (the rule replaces the macro refusal of lit_reject_macro_user_arg.c, which retired with the decision); two uses of one macro are two occurrences",
  "verifies in both modes",
  """
@SL@
#define MSG "hello"
size_t msg_length(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(MSG);
}

size_t twice(void)
    CERASTES_ENSURES(r, r == 10)
{
  return my_strlen(MSG) + my_strlen(MSG);
}
""")

T("lit_macro_user_arg_wrong", "neg", "items 8 and 10 (question 637)",
  "the length of the macro's literal \"hello\" is claimed to be 6 (the terminator counted)",
  "postcondition at the marked line",
  """
@SL@
#define MSG "hello"
size_t msg_length(void)
    CERASTES_ENSURES(r, r == 6)
{
  return my_strlen(MSG);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_macro_user_arg.c")

T("lit_macro_user_forms", "pos", "items 8 and 10 (question 637)",
  "more spellings of a program's own macro: a macro of two adjacent literals, a macro defined through another macro of the file (the final token is quoted text of the file), a function-like macro whose argument is a written literal (the literal is written at the use). UNCERTAIN: the written-literal test reads the original range of each form; each is expected accepted (rule (d): the whole spelling is quoted text in a verified file), one first run may refuse the nested or the function-like one",
  "verifies in both modes",
  """
@SL@
#define PAIR "ab" "cd"
#define INNER "xyz"
#define OUTER INNER
#define IDENT(x) x
size_t pair_length(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(PAIR);
}

size_t outer_length(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(OUTER);
}

size_t ident_length(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(IDENT("qr"));
}
""")

T("lit_macro_user_forms_wrong", "neg", "items 8 and 10 (question 637)",
  "the length of OUTER (through another macro of the file) is claimed to be 4",
  "postcondition at the marked line",
  """
@SL@
#define INNER "xyz"
#define OUTER INNER
size_t outer_length(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(OUTER);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_macro_user_forms.c")

T("lit_macro_user_header", "pos", "items 8 and 10 (question 637)",
  "a macro of a quoted program header (a user header is a file the program verifies): the literal's spelling is quoted text in that header, so it is accepted at a string argument, adjacent literals included",
  "verifies in both modes",
  """
@SL@
size_t header_length(void)
    CERASTES_ENSURES(r, r == 11)
{
  return my_strlen(HEADER_MSG);
}

size_t pair_length(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(HEADER_PAIR);
}
""", includes=["<cerastes.h>", "<stddef.h>", '"headers/lit_msg.h"'])

T("lit_macro_user_header_wrong", "neg", "items 8 and 10 (question 637)",
  "the length of a header macro's literal is claimed to be 12",
  "postcondition at the marked line",
  """
@SL@
size_t header_length(void)
    CERASTES_ENSURES(r, r == 12)
{
  return my_strlen(HEADER_MSG);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_macro_user_header.c",
  includes=["<cerastes.h>", "<stddef.h>", '"../headers/lit_msg.h"'])

T("lit_macro_user_array_init", "pos", "items 2 and 8 (question 637; Part A's array initializers share the written-literal test)",
  "a literal that a macro of the program's own file produces, as an array initializer (`char s[] = S;`, the shape char_reject_macro_user.c refused; that pin retires with this positive): the bytes and the size are those of the literal; the same macro used twice, and an initializer that is shorter than the array",
  "verifies in both modes",
  """
#define S "abc"
int init(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[] = S;
  char b[6] = S;
  CERASTES_CHECK(sizeof(a) == 4 && sizeof(b) == 6);
  CERASTES_CHECK(a[0] == 97 && a[1] == 98 && a[2] == 99 && a[3] == 0);
  CERASTES_CHECK(b[2] == 99 && b[3] == 0 && b[5] == 0);
  return a[3] + b[4];
}
""")

T("lit_macro_user_array_init_wrong", "neg", "items 2 and 8 (question 637)",
  "the second byte of a macro-initialized array is claimed to be 99",
  "check at the marked line",
  """
#define S "abc"
int init(void)
{
  char a[] = S;
  CERASTES_CHECK(a[1] == 99);  // <- here
  return a[0];
}
""", ["error check @ L{0}"], twin="tests/memory/lit_macro_user_array_init.c")

# ---------------------------------------------------------------- 637: what stays refused (each pinned)
def macro_pin(name, what, body, tag, twin, extra_opts=None, includes=None, uncertain=""):
    T(name, "neg", "items 8 and 10 (question 637; Audit A's B1)", what + uncertain,
      "rejected %s at the marked line" % tag,
      body, ["rejected %s @ L{0}" % tag], twin=twin, includes=includes, vopts=extra_opts)

macro_pin("lit_reject_macro_time_arg",
  "__TIME__ as a string argument: a fact of cerastes's own run (no written position), refused at the value site as at Part A's array initializer (char_reject_macro_time.c)",
  """
@SL@
size_t t_length(void)
{
  return my_strlen(__TIME__);  // <- here
}
""", "cerastes-string", "tests/memory/lit_macro_user_arg.c")

macro_pin("lit_reject_macro_version_arg",
  "__VERSION__ as a string argument (the front end's own version text; no written position): refused",
  """
@SL@
size_t v_length(void)
{
  return my_strlen(__VERSION__);  // <- here
}
""", "cerastes-string", "tests/memory/lit_macro_user_arg.c")

macro_pin("lit_reject_macro_timestamp_arg",
  "__TIMESTAMP__ as a string argument (the file's modification time: a fact of the machine): refused. UNCERTAIN only if the front end spells it as a written position, which it does not for a predefined macro",
  """
@SL@
size_t s_length(void)
{
  return my_strlen(__TIMESTAMP__);  // <- here
}
""", "cerastes-string", "tests/memory/lit_macro_user_arg.c")

macro_pin("lit_reject_macro_stringize_arg",
  "stringizing: #define STR(x) #x, my_strlen(STR(abc)): the literal's tokens are the argument `abc` (no quotes in the file at that range) and the text test refuses",
  """
@SL@
#define STR(x) #x
size_t s_length(void)
{
  return my_strlen(STR(abc));  // <- here
}
""", "cerastes-string", "tests/memory/lit_macro_user_arg.c")

macro_pin("lit_reject_macro_concat_arg",
  "concatenation across macros: #define CAT(a, b) a b with CAT(MSG, \"z\"): the literal's range starts in one macro's definition and ends in the use, so it is not one quoted run in one place and is refused",
  """
@SL@
#define MSG "hello"
#define CAT(a, b) a b
size_t c_length(void)
{
  return my_strlen(CAT(MSG, "z"));  // <- here
}
""", "cerastes-string", "tests/memory/lit_macro_user_arg.c")

macro_pin("lit_reject_macro_command_line_arg",
  "a macro defined on the command line (-DGREETING=\"hello\"): it has no written position in any file, so it is not program text; refused at the value site",
  """
@SL@
size_t g_length(void)
{
  return my_strlen(GREETING);  // <- here
}
""", "cerastes-string", "tests/memory/lit_macro_user_arg.c", extra_opts="'-DGREETING=\"hello\"'")

macro_pin("lit_reject_macro_system_header_arg",
  "a macro of a system header (<paths.h>'s _PATH_DEVNULL, a literal \"/dev/null\" on Linux and macOS): the text is quoted, but the file is not one the program verifies; refused at the value site. UNCERTAIN: the include of <paths.h> may meet a front-end diagnostic of its own on some platform",
  """
@SL@
size_t p_length(void)
{
  return my_strlen(_PATH_DEVNULL);  // <- here
}
""", "cerastes-string", "tests/memory/lit_macro_user_arg.c", includes=["<paths.h>", "<cerastes.h>", "<stddef.h>"])

macro_pin("lit_reject_macro_system_header_subscript",
  "the same macro subscripted (a pointer-free value site): the system file's literal is refused at the subscript too",
  """
int p_first(void)
{
  return _PATH_DEVNULL[0];  // <- here
}
""", "cerastes-unsupported_expression", "tests/memory/lit_subscript_const.c", includes=["<paths.h>", "<cerastes.h>", "<stddef.h>"],
  uncertain=" UNCERTAIN: the tag (the site's own)")

T("lit_reject_macro_stringize_init", "neg", "item 2 and question 637 (Part A's array initializer shares the predicate)",
  "stringizing as an array initializer: char s[] = STR(abc): refused at the declaration, as the other macros Part A refuses",
  "rejected cerastes-unsupported_declaration at the marked line",
  """
#define STR(x) #x
int f(void)
{
  [[maybe_unused]] char a[] = STR(abc);  // <- here
  return 0;
}
""", ["rejected cerastes-unsupported_declaration @ L{0}"], twin="tests/memory/lit_macro_user_array_init.c")

T("lit_reject_macro_command_line_init", "neg", "item 2 and question 637",
  "a -D macro as an array initializer: char s[] = GREETING with -DGREETING=\"hello\": no written position, refused (Part A's predicate)",
  "rejected cerastes-unsupported_declaration at the marked line",
  """
int f(void)
{
  [[maybe_unused]] char a[] = GREETING;  // <- here
  return 0;
}
""", ["rejected cerastes-unsupported_declaration @ L{0}"], twin="tests/memory/lit_macro_user_array_init.c", vopts="'-DGREETING=\"hello\"'")

# ---------------------------------------------------------------- 638: the four places that stay refused (M8)
T("lit_reject_cast_char", "neg", "item 10 (question 638: a cast)",
  "an explicit cast of a literal to a pointer to const char: a written conversion around a literal is refused (M8), as the cast to unsigned char (lit_reject_cast_unsigned.c)",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
int first(void)
{
  const char *p = (const char *)"abc";  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_ptr_local_init.c")

T("lit_reject_conditional_argument", "neg", "item 10 (question 638: a conditional's arm)",
  "a conditional of two literals as a string argument: refused (M8), a conditional's arm is not a value site",
  "rejected cerastes-unsupported_expression at the marked line (calibrated: R1, the base binary reports it so; the argument is a conditional, not a literal)",
  """
@SL@
size_t pick(int x)
{
  return my_strlen(x != 0 ? "abc" : "de");  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_strlen_arg.c")

T("lit_reject_global_pointer", "neg", "item 10 (question 638: a file-scope pointer's initializer)",
  "a file-scope pointer initialized from a literal (the form char_reject_global_string_pointer.c pins; question 638 keeps it refused and its text names M8): the pin's tag and line are the existing ones, this twin adds the use that C1 would accept in a local",
  "rejected cerastes-unsupported_expression at the marked line (calibrated against char_reject_global_string_pointer.c and the base binary)",
  """
const char *g = "glob";  // <- here
int first(void)
{
  return 0;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_ptr_local_init.c")

# ---------------------------------------------------------------- 640: a single-cell atom parameter
T("lit_reject_single_cell_atom_param", "neg", "item 10 (question 640: R6, M8)",
  "a literal for a parameter whose atom covers one cell (cerastes_reads(*p)): the parameter holds a single-cell atom, which a literal block's group cannot match as one object; refused (M8), the caller is not guessed to hold it",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
int first(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int caller(void)
{
  return first("abc");  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_ptr_param_noatom.c")

T("lit_reject_annotation_ensures", "neg", "item 9 (go-c1.md D6: a literal in an annotation, M8)",
  "a literal in a postcondition (ensures r == \"abc\"[1]): item 10 lists code places only, so an annotation's literal is refused with its home M8 (it replaces the positive lit_annotation_subscript.c)",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
int second(void)
    CERASTES_ENSURES(r, r == "abc"[1])  // <- here
{
  return 98;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_subscript_const.c")

T("lit_reject_check_literal", "neg", "item 9 (go-c1.md D6)",
  "a literal in a check: refused (M8), as in a contract (the check-clause use that lit_subscript_const.c had moved here when D6 refused literals in annotations)",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
int second(void)
{
  CERASTES_CHECK("abc"[1] == 98);  // <- here
  return 0;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_subscript_const.c")

# ---------------------------------------------------------------- D4: a literal for a pointer parameter that holds no atom
T("lit_ptr_param_noatom", "pos", "item 10 (go-c1.md D4: built)",
  "a literal (and a pointer local that holds one) passed for a pointer parameter that has no atom: the callee learns nothing, the caller's own reads of the same literal are unaffected. CORRECTED (spec, first run on frozen/c1): the parameter is unnamed because ANY use of a pointer parameter without an atom (even `(void)p;`) is a `lifetime` error, a rule older than C1 (probe b.c)",
  "verifies in both modes",
  """
int ignore(const char *)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int caller(void)
    CERASTES_ENSURES(r, r == 105)
{
  int a = ignore("abc");
  const char *q = "hi";
  int b = ignore(q);
  CERASTES_CHECK(a + b == 14);
  (void)a;
  (void)b;
  return q[1];
}
""")

T("lit_ptr_param_noatom_wrong", "neg", "item 10 (go-c1.md D4)",
  "the result of ignore(\"abc\") is claimed to be 8 (the callee's postcondition says 7): the check fails; passing a literal gives the caller nothing more",
  "check at the marked line",
  """
int ignore(const char *)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int caller(void)
{
  int a = ignore("abc");
  CERASTES_CHECK(a == 8);  // <- here
  return a;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_ptr_param_noatom.c")

T("lit_ptr_param_noatom_read_wrong", "neg", "item 10 (go-c1.md D4, record 0075 item 10 amended (e))",
  "a callee that reads through a pointer parameter with no atom: the literal passed gives it nothing to read (the callee holds no atom for the parameter): the read in the callee fails at the read. CORRECTED under question 160 (first run on frozen/c1): the run reports `lifetime` and `null-dereference` at the read, no `permission` (the pre-registered expectation was permission and lifetime); each is a fail-closed row of a pointer no atom covers, and the cause is the same (the parameter's pointee is unknown)",
  "permission at the marked line (UNCERTAIN: lifetime beside it); now: lifetime and null-dereference",
  """
int read_first(const char *p)
{
  return p[0];  // <- here
}

int caller(void)
{
  return read_first("abc");
}
""", ["error lifetime @ L{0}", "error null-dereference @ L{0}"], twin="tests/memory/lit_ptr_param_noatom.c")

# ---------------------------------------------------------------- a recursive holder that passes its own literal as a string argument
T("lit_recursion_own_literal", "pos", "item 9 (go-c1.md section 2: a recursive holder that passes its own literal as a string argument)",
  "depth names \"abc\" and calls my_strlen(\"abc\") at its base inside a recursion. EXPECTATION CORRECTED under question 160 (first run on frozen/c1, test-mutator-c3's report 1; the orchestrator's decision): pre-registered as a false alarm (`permission` at the call: a holder carries only the fixed share write / (L + 1) of the literal's cells, and the call of my_strlen needs a share for the callee's atom), now `verified` in both modes: depth re-lends its own group to its recursive call (the lend of part-c-vir.md 1.3 suffices), and my_strlen is not a holder (it names no literal), so nothing is kept back. go-c1.md section 2's intended false alarm is pinned by lit_recursion_own_literal_keeps_alarm.c",
  "permission at the call (a false alarm by design); CORRECTED under question 160 to verified in both modes, the reason in the Pins line",
  """
@SL@
size_t depth(size_t n)
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return my_strlen("abc");
  }
  return depth(n - 1);
}
""")

T("lit_recursion_own_literal_wrong", "neg", "item 9",
  "the same recursion with a wrong result claimed (4 where the literal's length is 3)",
  "postcondition at the marked line (the base case's return; the recursive return follows from the contract)",
  """
@SL@
size_t depth(size_t n)
    CERASTES_DECREASES(n)
    CERASTES_ENSURES(r, r == 4)
{
  if (n == 0) {
    return my_strlen("abc");  // <- here
  }
  return depth(n - 1);
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_recursion_own_literal.c")

T("lit_recursion_own_literal_keeps_alarm", "neg", "item 9 (go-c1.md section 2: the false alarm it meant)",
  "UNCERTAIN, a documented false alarm: f(const char *s, size_t n) holds a string atom on its parameter in its contract (the callee KEEPS the atom: requires and ensures), names \"abc\" and calls f(\"abc\", n - 1) itself. The call lends the literal's share to f's atom for s, and f (a holder of \"abc\" too) must also be given its own group: the fixed share write / (L + 1) cannot cover both the group f needs back and the atom, so the run is expected to report `permission` at the recursive call; if it verifies the test moves to a positive under question 160 with the reason in the header",
  "permission at the marked line (a false alarm, fail closed; UNCERTAIN until run)",
  """
size_t f(const char *s, size_t n)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
    CERASTES_DECREASES(n)
{
  if (n == 0) {
    return 0;
  }
  return f("abc", n - 1);  // <- here
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_recursion_own_literal.c")

# ---------------------------------------------------------------- &"abc"[n] in positives, the pointer's bound row at the end
T("lit_addr_subscript_forms", "pos", "items 6 (i), 8 and 10 (part-c-vir.md 1.1: ElemAddr over the literal)",
  "&\"abc\"[n] as a string argument and as a pointer local's initializer at several constant offsets, the terminator's own index included (the empty string at offset 3), and `&\"abc\"[i]` for a variable i in a range read afterwards: each a pointer into the literal with the pointer's rows",
  "verifies in both modes",
  """
@SL@
size_t offsets(void)
    CERASTES_ENSURES(r, r == 3 + 2 + 1 + 0)
{
  return my_strlen(&"abc"[0]) + my_strlen(&"abc"[1]) + my_strlen(&"abc"[2]) + my_strlen(&"abc"[3]);
}

int through_local(void)
    CERASTES_ENSURES(r, r == 99)
{
  const char *p = &"abc"[2];
  return p[0];
}

int through_index(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, r >= 97 && r <= 99)
{
  const char *p = &"abc"[i];
  return p[0];
}
""")

T("lit_addr_subscript_forms_wrong", "neg", "items 6 (i), 8 and 10",
  "the length of &\"abc\"[2] is claimed to be 2",
  "check at the marked line",
  """
@SL@
int main(void)
{
  size_t n = my_strlen(&"abc"[2]);
  CERASTES_CHECK(n == 2);  // <- here
  (void)n;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_addr_subscript_forms.c")
