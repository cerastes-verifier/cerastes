import sys
sys.path.insert(0, "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s5/test-mutator-c5")
from mkpast import mk
R = ["error out-of-bounds @ L{0}", "frontend-warning pointer_outside_base_object @ L{0}"]
mk("lit_offset_past_end_local_read", "tests/memory/lit_ptr_local_offset.c",
   "`const char *p = \"abc\" + 5;` then a read `*p`: the constant offset 5 is past the end of the four-cell literal (cells 0 to 3, the end at 4): the bound row of the offset forms the pointer out of bounds at the initializer, and the read has no permission (the pointer is not one past the end either); EDG warns #170 on the offset",
   "out-of-bounds and the front-end warning at the initializer, permission at the read",
   """
int main(void)
{
  const char *p = "abc" + 5;  // <- here 0
  char c = *p;  // <- here 1
  return c - c;
}
""", R + ["error permission @ L{1}"])
mk("lit_offset_past_end_local_noread", "tests/memory/lit_ptr_local_offset.c",
   "`const char *p = \"abc\" + 5;` with no read: forming the pointer is already out of bounds (a one-past-the-end offset would be 4; 5 is two past), so the bound row fails at the initializer even though nothing reads the pointer. The pointer is compared with null so that no front-end warning about an unused variable joins the expectation",
   "out-of-bounds and the front-end warning at the initializer only",
   """
int main(void)
{
  const char *p = "abc" + 5;  // <- here 0
  return p == 0;
}
""", R)
mk("lit_offset_past_end_deref", "tests/memory/lit_subscript_const.c",
   "`char c = *(\"abc\" + 5);`: the read of a literal at a constant offset past its end, as one expression: the bound row fails (one report for the offset and the read) and the read has no permission",
   "out-of-bounds, permission and the front-end warning, all at the line (probed: one out-of-bounds report for the offset and the read together)",
   """
int main(void)
{
  char c = *("abc" + 5);  // <- here 0
  return c - c;
}
""", R[:1] + ["error permission @ L{0}"] + R[1:])
mk("lit_offset_past_end_return_read", "tests/memory/lit_returned_unread.c",
   "`return \"abc\" + 5;` from a function, read by its caller (`*f()`): the offset forms the pointer out of bounds at the return, and the caller's read of the result has neither permission nor a non-null result",
   "out-of-bounds and the front-end warning at the return, null-dereference and permission at the caller's read",
   """
const char *f(void)
{
  return "abc" + 5;  // <- here 0
}

int main(void)
{
  char c = *f();  // <- here 1
  return c - c;
}
""", R + ["error null-dereference @ L{1}", "error permission @ L{1}"])
mk("lit_offset_past_end_return_unread", "tests/memory/lit_returned_unread.c",
   "`return \"abc\" + 5;` whose caller does not read it: the out-of-bounds offset is reported at the return, and the caller's use of the result is a lifetime error (the pointer is not valid)",
   "out-of-bounds and the front-end warning at the return, lifetime at the caller's use",
   """
const char *f(void)
{
  return "abc" + 5;  // <- here 0
}

int main(void)
{
  const char *p = f();  // <- here 1
  return p == 0;
}
""", R + ["error lifetime @ L{1}"])
mk("lit_offset_past_end_assign_read", "tests/memory/lit_ptr_local_assign.c",
   "`const char *p = \"abc\"; p = p + 5;` then `*p`: the same bound row on a pointer arithmetic assignment (no warning from EDG here: the offset is not a constant expression of a literal), and the read has no permission",
   "out-of-bounds at the assignment, permission at the read",
   """
int main(void)
{
  const char *p = "abc";
  p = p + 5;  // <- here 0
  char c = *p;  // <- here 1
  return c - c;
}
""", ["error out-of-bounds @ L{0}", "error permission @ L{1}"])
mk("lit_offset_past_end_assign_noread", "tests/memory/lit_ptr_local_assign.c",
   "`p = p + 5` with no read: the bound row alone fails at the assignment",
   "out-of-bounds at the assignment only",
   """
int main(void)
{
  const char *p = "abc";
  p = p + 5;  // <- here 0
  return p == 0;
}
""", ["error out-of-bounds @ L{0}"])
