from lib import *

R = "tests/memory/lit_ptr_local_init.c"

# Forms that stay refused after C1 (part-c-common.md "Stays refused"): each pin names the line of the form.
T("lit_reject_pure", "neg", "item 9 (M8)",
  "a pure function whose body names a string literal (read because a contract applies it): a literal block needs an implicit atom a pure function cannot hold; refused (M8)",
  "rejected cerastes-unsupported_expression at the marked line (the base binary refuses it with this tag and line today; C1 may give a pure_function text, then the tag needs a decision)",
  """
CERASTES_PURE int pure_second(void)
{
  return "abc"[1];  // <- here
}

int user(void)
    CERASTES_REQUIRES(pure_second() == 98)
{
  return 0;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_predicate", "neg", "item 9 (M8)",
  "a predicate whose body names a literal: refused (M8); the predicate reader's own tag",
  "rejected cerastes-predicate at the marked line (UNCERTAIN: tag and line)",
  """
CERASTES_PREDICATE bool is_abc(const char *p)  // <- here
{
  return p == "abc";
}

int user(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && is_abc(p))
{
  (void)p;
  return 0;
}
""", ["rejected cerastes-predicate @ L{0}"], twin=R)

T("lit_reject_lemma", "neg", "item 9 (M8)",
  "a lemma that names a literal in its contract: refused (M8)",
  "rejected at the marked line (UNCERTAIN: tag)",
  """
CERASTES_LEMMA(void lit_lemma(void)
    CERASTES_REQUIRES("abc"[0] == 'a')  // <- here
    CERASTES_ENSURES(true)
{
})
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_return_conditional", "neg", "item 10",
  "a conditional of two literals as the initializer of a pointer local: item 10 names the literal itself, not an expression that selects one; refused. UNCERTAIN: it may instead be a constant Ref nothing is known of (a later read is then permission)",
  "rejected cerastes-unsupported_expression at the marked line",
  """
int pick(int x)
{
  const char *p = x != 0 ? "abc" : "de";  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_struct_member", "neg", "item 10 (M8: a string behind a pointer in memory)",
  "a literal stored in a structure member (a pointer in memory): the literal read back from memory is not readable there; refused (M8). UNCERTAIN: tag and line (the initializer, or the member read)",
  "rejected cerastes-unsupported_expression at the marked line",
  """
struct named {
  const char *name;
};

int first(void)
{
  struct named n = {"abc"};  // <- here
  return n.name[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_pointer_array", "neg", "item 10 (M8: an element of an array of pointers)",
  "an array of pointers initialized from literals: refused (M8). UNCERTAIN: tag and line",
  "rejected cerastes-unsupported_expression at the marked line (the base binary's tag, calibrated)",
  """
int first(void)
{
  const char *names[2] = {"abc", "de"};  // <- here
  return names[0][0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_store_through_pointer", "neg", "item 10 (M8)",
  "a literal stored through a pointer to a pointer local (a pointer in memory): the literal read back from memory is not readable there; refused (M8). UNCERTAIN: tag, or an accepted store whose read-back is permission",
  "rejected cerastes-unsupported_expression at the marked line",
  """
int store(void)
{
  const char *p = NULL;
  const char **pp = &p;
  *pp = "abc";  // <- here
  return 0;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_static_local_pointer", "neg", "item 10",
  "a static local pointer initialized from a literal: item 10 names a pointer local, and a static local's initializer is a constant of the unit (as the file-scope pointer of char_reject_global_string_pointer.c); refused. UNCERTAIN: tag and whether C1 reads it",
  "rejected cerastes-unsupported_expression at the marked line",
  """
int first(void)
{
  static const char *p = "abc";  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_wide_local", "neg", "item 10 (M8: wide and UTF literals)",
  "a wide string literal as a pointer local's initializer: refused (M8), as char_reject_wide_init.c refuses it as an array initializer",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
int first(void)
{
  const wchar_t *p = L"abc";  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_utf16_local", "neg", "item 10 (M8: wide and UTF literals)",
  "a UTF-16 string literal as a pointer local's initializer: refused (M8)",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
#include "../headers/char_wide_types.h"
int first(void)
{
  const wide16_t *p = u"abc";  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_cast_unsigned", "neg", "item 10",
  "a literal converted to a pointer to unsigned char: a pointer conversion to another character type is not item 10's pointer local to the literal's own type; refused. UNCERTAIN: tag",
  "rejected cerastes-unsupported_expression at the marked line",
  """
int first(void)
{
  const unsigned char *p = (const unsigned char *)"abc";  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_cast_away_const", "neg", "items 8 and 10 (0040 item 2)",
  "a literal read through a pointer local, converted to a pointer to non-const and written: a conversion that drops a qualifier is refused (0040 item 2), so the write the program is after never reaches the block's permission. UNCERTAIN: tag",
  "rejected cerastes-unsupported_expression at the marked line",
  """
void clobber(void)
{
  const char *p = "abc";
  char *q = (char *)p;  // <- here
  q[0] = 'x';
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

# a macro-produced or predefined literal is not a written literal at any value site (Audit A's B1 / Audit C)
T("lit_reject_macro_file_arg", "neg", "items 8 and 10 (P93 (a), Audit A's B1)",
  "__FILE__ as a string argument: the bytes are the path the compiler was given, a fact about the compiler run and not about the program; the written-literal test refuses it at the value site (as char_reject_macro_file.c at an array initializer)",
  "rejected cerastes-string at the marked line (the base binary's tag for a literal argument; calibrated)",
  """
@SL@
size_t path_length(void)
{
  return my_strlen(__FILE__);  // <- here
}
""", ["rejected cerastes-string @ L{0}"], twin="tests/memory/lit_strlen_arg.c")

T("lit_reject_macro_date_local", "neg", "items 8 and 10 (Audit A's B1)",
  "__DATE__ as the initializer of a pointer local",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
int first(void)
{
  const char *p = __DATE__;  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin=R)

T("lit_reject_macro_file_subscript", "neg", "items 8 and 10 (Audit A's B1)",
  "__FILE__ subscripted",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
int first(void)
{
  return __FILE__[0];  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_subscript_const.c")

T("lit_reject_func_arg", "neg", "items 8 and 10 (M8: __func__ read as a value)",
  "__func__ as a string argument: an implicit static const char array local with no written initializer (as char_reject_func_value.c); refused (M8)",
  "rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)",
  """
@SL@
size_t name_length(void)
{
  return my_strlen(__func__);  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], twin="tests/memory/lit_strlen_arg.c")
