from lib import *

# ---------------------------------------------------------------- pointer local
T("lit_ptr_local_init", "pos", "items 8 and 10",
  "a pointer local to a character type initialized from a literal, then read at constant indices (the bytes are known to the holder: 97 98 99 and the terminator)",
  "verifies in both modes",
  """
int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  const char *p = "abc";
  return p[1];
}

int terminator(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *p = "abc";
  return p[3];
}

int whole(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 99)
{
  const char *p = "abc";
  return p[0] + p[1] + p[2];
}
""")

T("lit_ptr_local_init_wrong", "neg", "items 8 and 10",
  "the second byte of \"abc\" read through a pointer local is claimed to be 99",
  "postcondition at the marked line",
  """
int second(void)
    CERASTES_ENSURES(r, r == 99)
{
  const char *p = "abc";
  return p[1];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_ptr_local_init.c")

T("lit_ptr_local_init_past", "neg", "items 8, 9 and 10",
  "p[4] of a pointer to \"abc\" reads past the terminator: the bound row and the read permission each fail at the read (two real cases at one line, as char_index_pointer_negative.c). Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN",
  "out-of-bounds and permission at the marked line",
  """
int past(void)
{
  const char *p = "abc";
  return p[4];  // <- here
}
""", ["error out-of-bounds @ L{0}", "error permission @ L{0}"], twin="tests/memory/lit_ptr_local_init.c")

T("lit_ptr_local_assign", "pos", "items 8 and 10",
  "a pointer local assigned a literal (declared first, assigned later; reassigned; assigned on one branch): each read sees the bytes of the literal the pointer holds at that point",
  "verifies in both modes",
  """
int late(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p;
  p = "abc";
  return p[0];
}

int reassign(void)
    CERASTES_ENSURES(r, r == 120)
{
  const char *p = "abc";
  p = "xyz";
  return p[0];
}

int branch(int flag)
    CERASTES_ENSURES(r, (flag != 0 && r == 99) || (flag == 0 && r == 97))
{
  const char *p = "ab";
  if (flag != 0) {
    p = "cd";
  }
  return p[0];
}
""")

T("lit_ptr_local_assign_stale", "neg", "items 8 and 10",
  "a pointer local reassigned from \"abc\" to \"xyz\": the first byte read afterwards is claimed to be the old literal's (97)",
  "postcondition at the marked line",
  """
int reassign(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p = "abc";
  p = "xyz";
  return p[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_ptr_local_assign.c")

T("lit_ptr_local_assign_branch_wrong", "neg", "items 8 and 10",
  "a pointer assigned on one branch only: the first byte is claimed to be 99 whatever the flag says",
  "postcondition at the marked line",
  """
int branch(int flag)
    CERASTES_ENSURES(r, r == 99)
{
  const char *p = "ab";
  if (flag != 0) {
    p = "cd";
  }
  return p[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_ptr_local_assign.c")

T("lit_ptr_local_offset", "pos", "items 8 and 10",
  "a pointer local initialized from a pointer into a literal at a constant offset (&\"abc\"[1]): reads are relative to the offset. UNCERTAIN: item 10 names the literal as the initializer; the offset form is item 6 (i)'s argument shape",
  "verifies in both modes",
  """
int from_offset(void)
    CERASTES_ENSURES(r, r == 98 + 99 + 0)
{
  const char *p = &"abc"[1];
  return p[0] + p[1] + p[2];
}
""")

T("lit_ptr_local_offset_wrong", "neg", "items 8 and 10",
  "p = &\"abc\"[1]: p[0] is claimed to be 97 (the first byte of the whole literal)",
  "postcondition at the marked line",
  """
int from_offset(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p = &"abc"[1];
  return p[0];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_ptr_local_offset.c")

T("lit_ptr_local_strlen", "pos", "items 6 (iv) and 10",
  "a pointer local initialized from a literal and never assigned (item 6 (iv): its root's rule at the local's offset) as a string argument",
  "verifies in both modes",
  """
@SL@
size_t whole(void)
    CERASTES_ENSURES(r, r == 5)
{
  const char *p = "hello";
  return my_strlen(p);
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  const char *p = &"hello"[2];
  return my_strlen(p);
}
""")

T("lit_ptr_local_strlen_wrong", "neg", "items 6 (iv) and 10",
  "the length of a pointer local holding \"hello\" is claimed to be 6",
  "check at the marked line",
  """
@SL@
int main(void)
{
  const char *p = "hello";
  size_t n = my_strlen(p);
  CERASTES_CHECK(n == 6);  // <- here
  (void)n;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_ptr_local_strlen.c")

T("lit_reject_strlen_assigned_ptr", "neg", "items 6 (iv) and 10",
  "a pointer local assigned after its initialization is not 'never assigned' (item 6 (iv)): as a string argument it is refused (the shape of str_reject_arg_untied_local.c). UNCERTAIN: 0065 item 13's tie may admit a literal assignment; then this pin is retired for a positive",
  "rejected cerastes-string at the marked line",
  """
@SL@
size_t moved(void)
{
  const char *p = "abc";
  p = "bc";
  return my_strlen(p);  // <- here
}
""", ["rejected cerastes-string @ L{0}"], twin="tests/memory/lit_ptr_local_strlen.c")

# ---------------------------------------------------------------- subscript
T("lit_subscript_const", "pos", "items 8 and 10",
  "a literal subscripted at constant indices (\"abc\"[1]; the front end folds no subscript of a literal, P93 (a)): the bytes and the terminator (the locals are used in the return: the C++ front end warns #550-D for a variable only cast to void)",
  "verifies in both modes",
  """
int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  return "abc"[1];
}

int terminator(void)
    CERASTES_ENSURES(r, r == 0)
{
  return "abc"[3];
}

int checks(void)
    CERASTES_ENSURES(r, r == 3)
{
  char first = "abc"[0];
  char third = "abc"[2];
  CERASTES_CHECK(first == 'a' && third == 'c');
  return first == 'a' && third == 'c' ? 3 : 0;
}
""")

T("lit_subscript_const_wrong", "neg", "items 8 and 10",
  "\"abc\"[1] is claimed to be 'c' (the variable is used in the return: the C++ front end warns #550-D for a variable only cast to void)",
  "check at the marked line",
  """
int main(void)
{
  char second = "abc"[1];
  CERASTES_CHECK(second == 'c');  // <- here
  return second == 'b';
}
""", ["error check @ L{0}"], twin="tests/memory/lit_subscript_const.c")

T("lit_subscript_var", "pos", "items 8 and 10",
  "a literal subscripted at a variable index under the bound row 0 <= i < 14 (S61 (b) s61_b_index): \"Hello, world!\"[i] for i < 13 is not the terminator (r > 0), and a signed index 0 <= i < 4 over \"abc\"",
  "verifies in both modes",
  """
int h(size_t i)
    CERASTES_REQUIRES(i < 13)
    CERASTES_ENSURES(r, r > 0)
{
  return "Hello, world!"[i];
}

int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, r == 97 || r == 98 || r == 99 || r == 0)
{
  return "abc"[i];
}

int main(void)
{
  int c = h(3);
  CERASTES_CHECK(c > 0);
  (void)c;
  return 0;
}
""")

T("lit_subscript_var_loose", "neg", "items 8 and 10",
  "requires i < 14 lets i name the terminator (value 0): ensures r > 0 fails (S61 (b) s61_b_index_loose_fail)",
  "postcondition at the marked line",
  """
int h(size_t i)
    CERASTES_REQUIRES(i < 14)
    CERASTES_ENSURES(r, r > 0)
{
  return "Hello, world!"[i];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_subscript_var.c")

T("lit_subscript_var_past", "neg", "items 8 and 10",
  "requires i <= 14 lets i be 14, one past the terminator: the bound row fails at the subscript (and, as for a pointer past a block, the read permission may fail at the same line). Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN",
  "out-of-bounds and permission at the marked line",
  """
int h(size_t i)
    CERASTES_REQUIRES(i <= 14)
{
  return "Hello, world!"[i];  // <- here
}
""", ["error out-of-bounds @ L{0}", "error permission @ L{0}"], twin="tests/memory/lit_subscript_var.c")

T("lit_subscript_var_negative", "neg", "items 8 and 10",
  "a signed index with no lower bound (requires i < 4 only): a negative index is outside the literal (the bound row's lower half) Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN",
  "out-of-bounds and permission at the marked line [UNCERTAIN: one or both]",
  """
int at(int i)
    CERASTES_REQUIRES(i < 4)
{
  return "abc"[i];  // <- here
}
""", ["error out-of-bounds @ L{0}", "error permission @ L{0}"], twin="tests/memory/lit_subscript_var.c")

T("lit_subscript_loop", "pos", "items 8 and 10",
  "a loop that measures a literal: while (\"Hello, world!\"[n] != 0) n++; the invariant n <= 13 gives the bound row at the loop condition",
  "verifies in both modes",
  """
size_t hello_length(void)
    CERASTES_ENSURES(r, r == 13)
{
  size_t n = 0;
  CERASTES_INVARIANT(n <= 13)
  CERASTES_DECREASES(13 - n)
  while ("Hello, world!"[n] != 0) {
    n++;
  }
  return n;
}
""")

T("lit_subscript_loop_past", "neg", "items 8 and 10",
  "the invariant n <= 14 lets the loop condition read \"Hello, world!\"[14]: the bound row fails at the condition (permission may fail with it). Calibrated against part-c-vir.md 1.1: the bound row is provable only for 0 <= i < size and the permission is held only on the block's cells, so both rows fail at the read; whether the run reports both or only the first is UNCERTAIN",
  "out-of-bounds and permission at the marked line",
  """
size_t hello_length(void)
{
  size_t n = 0;
  CERASTES_INVARIANT(n <= 14)
  CERASTES_DECREASES(14 - n)
  while ("Hello, world!"[n] != 0) {  // <- here
    n++;
  }
  return n;
}
""", ["error out-of-bounds @ L{0}", "error permission @ L{0}"], twin="tests/memory/lit_subscript_loop.c")

# ---------------------------------------------------------------- null
T("lit_null_compare", "pos", "items 8 and 10",
  "a pointer local holding a literal compared with a null constant: a literal is an object, so it is not null (the block's facts). UNCERTAIN: S61 (b)'s fixtures state no non-null fact for LIT_k; the design must add one or this test needs a decision",
  "verifies in both modes",
  """
int is_null(void)
    CERASTES_ENSURES(r, r == 0)
{
  const char *p = "abc";
  return p == NULL;
}

int not_null(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = "abc";
  return p != NULL;
}
""")

T("lit_null_compare_wrong", "neg", "items 8 and 10",
  "the pointer to a literal is claimed to be null",
  "postcondition at the marked line",
  """
int is_null(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = "abc";
  return p == NULL;  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_null_compare.c")

# ---------------------------------------------------------------- C++ spelling
T("lit_cpp_auto", "pos", "items 8 and 10",
  "C++: auto deduces const char * from a literal (a pointer local to a character type); the read and the length as in C",
  "verifies in C++20",
  """
@SL@
int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  auto p = "abc";
  return p[1];
}

size_t length(void)
    CERASTES_ENSURES(r, r == 3)
{
  auto p = "abc";
  return my_strlen(p);
}
""", ext=".cpp", mode="c++20")

T("lit_cpp_auto_wrong", "neg", "items 8 and 10",
  "C++: the length of an auto pointer to \"abc\" is claimed to be 4",
  "postcondition at the marked line",
  """
@SL@
size_t length(void)
    CERASTES_ENSURES(r, r == 4)
{
  auto p = "abc";
  return my_strlen(p);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_cpp_auto.cpp", ext=".cpp", mode="c++20")
