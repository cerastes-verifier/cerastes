from lib import *

# ---------------------------------------------------------------- holders and propagation (item 9)
T("lit_chain_three", "pos", "items 8, 9 and 10",
  "a literal three calls deep (S61 (b) s61_b_chain): main calls f, f calls g, only g names the literal; f and main hold its implicit read atom through the call edges. g reads byte 1 and measures the literal",
  "verifies in both modes",
  """
@SL@
int g(void)
    CERASTES_ENSURES(r, r == 101)
{
  size_t n = my_strlen("Hello, world!");
  CERASTES_CHECK(n == 13);
  (void)n;
  return "Hello, world!"[1];
}

int f(void)
    CERASTES_ENSURES(r, r == 101)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == 101);
  (void)c;
  return 0;
}
""")

T("lit_chain_three_wrong_len", "neg", "items 8, 9 and 10",
  "g checks that the literal's length is 12 (s61_b_chain_wronglen_fail)",
  "check at the marked line",
  """
@SL@
int g(void)
{
  size_t n = my_strlen("Hello, world!");
  CERASTES_CHECK(n == 12);  // <- here
  (void)n;
  return "Hello, world!"[1];
}

int f(void)
{
  return g();
}

int main(void)
{
  int c = f();
  (void)c;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_chain_three.c")

T("lit_chain_three_wrong_byte", "neg", "items 8, 9 and 10",
  "f's postcondition claims the byte g reads is 102 ('f') where the literal holds 101 ('e'): the claim fails at f's return",
  "postcondition at the marked line",
  """
int g(void)
    CERASTES_ENSURES(r, r == 101)
{
  return "Hello, world!"[1];
}

int f(void)
    CERASTES_ENSURES(r, r == 102)
{
  return g();  // <- here
}

int main(void)
{
  int c = f();
  (void)c;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_chain_three.c")

T("lit_chain_three_vacuity", "neg", "items 8 and 9",
  "vacuity of the chain's rows (s61_b_chain_vacuity_fail): CERASTES_CHECK(false) at the end of main must fail with the literal's atom held through f and g",
  "check at the marked line",
  """
int g(void)
{
  return "Hello, world!"[1];
}

int f(void)
{
  return g();
}

int main(void)
{
  int c = f();
  (void)c;
  CERASTES_CHECK(false);  // <- here
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_chain_three.c")

T("lit_shared_callers", "pos", "item 9",
  "two functions that name the same literal, called one after the other and in one expression: each call gives its share back, so the caller keeps its own (the shares sum to at most write / (L + 1) at every point)",
  "verifies in both modes",
  """
int a(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int b(void)
    CERASTES_ENSURES(r, r == 98)
{
  return "abc"[1];
}

int sum(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 97)
{
  int x = a();
  int y = b() + a();
  return x + y;
}

int main(void)
{
  int s = sum();
  CERASTES_CHECK(s == 292);
  (void)s;
  return 0;
}
""")

T("lit_shared_callers_wrong", "neg", "item 9",
  "the same sum claimed to be one short",
  "postcondition at the marked line",
  """
int a(void)
    CERASTES_ENSURES(r, r == 97)
{
  return "abc"[0];
}

int b(void)
    CERASTES_ENSURES(r, r == 98)
{
  return "abc"[1];
}

int sum(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 96)
{
  int x = a();
  int y = b() + a();
  return x + y;  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_shared_callers.c")

T("lit_recursion", "pos", "item 9",
  "a recursive function that reads a literal at each depth: the call edge is a cycle; the atom is carried through the recursive call and the measure decreases",
  "verifies in both modes",
  """
int count_a(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    CERASTES_ENSURES(r, r == (i == 0 ? 2 : (i == 3 ? 0 : 1)))
{
  if (i == 3) {
    return 0;
  }
  int here = "aba"[i] == 'a' ? 1 : 0;
  return here + count_a(i + 1);
}
""")

T("lit_recursion_wrong", "neg", "item 9",
  "the recursion over \"aba\" claims r == 0 for every i (the count of 'a' from index 0 is 2)",
  "postcondition at the marked line",
  """
int count_a(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    CERASTES_ENSURES(r, r == 0)
{
  if (i == 3) {
    return 0;
  }
  int here = "aba"[i] == 'a' ? 1 : 0;
  return here + count_a(i + 1);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_recursion.c")

T("lit_no_main", "pos", "items 8 and 9",
  "a unit without main (a library file): functions that name literals hold their atoms from their own requires, a function nobody calls included",
  "verifies in both modes",
  """
@SL@
size_t greeting_length(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen("hello");
}

int first_letter(void)
    CERASTES_ENSURES(r, r == 104)
{
  const char *p = "hello";
  return p[0];
}

int never_called(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r > 0)
{
  return "xyz"[i];
}
""")

T("lit_no_main_wrong", "neg", "items 8 and 9",
  "the same unit without main with a wrong length",
  "postcondition at the marked line",
  """
@SL@
size_t greeting_length(void)
    CERASTES_ENSURES(r, r == 6)
{
  return my_strlen("hello");  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_no_main.c")

T("lit_returned_unread", "pos", "item 10",
  "a function that returns a literal: the result is a constant Ref whose holder knows nothing more (item 10); returning it verifies in the callee (CORRECTED in the spec after the first run on frozen/c1: nothing calls `name`, because ANY call of a function that returns a pointer, even one whose value is discarded (`name();`, `(void)name();`), is a `lifetime` error at the call, a rule older than C1 (probes c.c, r1.c, r2.c); go-c1.md D3: `return \"abc\"` is built; the callee names the block and holds its group, the caller learns nothing)",
  "verifies in both modes",
  """
const char *name(void)
{
  return "abc";
}

const char *tail(void)
{
  return &"abc"[1];
}

int unrelated(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
""")

T("lit_returned_read", "neg", "item 10",
  "a literal returned by a callee and read in its caller: not readable there (go-c1.md D3, record 0075 item 10 amended (e): the liveness row every pointer no atom covers fails, `lifetime`, not `permission`; the read permission row fails at the same read too, as for any pointer no atom covers: UNCERTAIN whether the run reports one error or both). CORRECTED under question 160 (first run on frozen/c1): the lifetime row fails at the first use, the assignment `p = name()` (line of the first marker), and the read reports `permission`, `null-dereference` and `out-of-bounds` (each a fail-closed row of a pointer no atom covers, one cause: the pointee is unknown); the pre-registered lines were lifetime and permission at the read",
  "lifetime (and permission) at the marked line (the read); now lifetime at the call's assignment and three rows at the read",
  """
const char *name(void)
{
  return "abc";
}

int caller(void)
{
  const char *p = name();  // <- here
  return p[0];  // <- here
}
""", ["error lifetime @ L{0}", "error permission @ L{1}", "error null-dereference @ L{1}", "error out-of-bounds @ L{1}"], twin="tests/memory/lit_returned_unread.c")

# ---------------------------------------------------------------- distinct literals
T("lit_equal_literals", "pos", "item 8",
  "two literals of equal bytes: the contents are known and equal through either pointer; nothing is claimed about their addresses",
  "verifies in both modes",
  """
@SL@
int same_bytes(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = "abc";
  const char *q = "abc";
  CERASTES_CHECK(p[1] == q[1]);
  return p[0] == q[0] && my_strlen(p) == my_strlen(q);
}
""")

T("lit_equal_addr_eq", "neg", "item 8",
  "two literals of equal bytes may or may not share storage (C23 6.4.5p7): CERASTES_CHECK(p == q) fails. Settled by record 0075 item 10 (a) (one block per occurrence, not per byte content): two occurrences are two unconstrained blocks, so neither p == q nor p != q is provable (lit_equal_addr_ne.c is the other half); the first run on frozen/c1 confirmed it: both fail",
  "check at the marked line",
  """
int main(void)
{
  const char *p = "abc";
  const char *q = "abc";
  CERASTES_CHECK(p == q);  // <- here
  return p[0] - q[0];
}
""", ["error check @ L{0}"], twin="tests/memory/lit_equal_literals.c")

T("lit_equal_addr_ne", "neg", "item 8",
  "two literals of equal bytes may share storage: CERASTES_CHECK(p != q) fails",
  "check at the marked line",
  """
int main(void)
{
  const char *p = "abc";
  const char *q = "abc";
  CERASTES_CHECK(p != q);  // <- here
  return p[0] - q[0];
}
""", ["error check @ L{0}"], twin="tests/memory/lit_equal_literals.c")

T("lit_overlap", "pos", "items 8 and 9",
  "\"abc\" beside \"bc\" (S61 (b) s61_b_overlap): the two blocks may overlap in a real program, program_start hands write / 3 of each cell of each, both are read, their contents are known, and nothing is proved about p + 1 == q",
  "verifies in both modes",
  """
int pq(void)
    CERASTES_ENSURES(r, r == 98 + 98)
{
  const char *p = "abc";
  const char *q = "bc";
  return p[1] + q[0];
}

int main(void)
{
  int s = pq();
  CERASTES_CHECK(s == 196);
  (void)s;
  return 0;
}
""")

T("lit_overlap_eq", "neg", "item 8",
  "p = \"abc\", q = \"bc\": CERASTES_CHECK(p + 1 == q) fails (s61_b_overlap_eq_fail)",
  "check at the marked line",
  """
int pq(void)
{
  const char *p = "abc";
  const char *q = "bc";
  CERASTES_CHECK(p + 1 == q);  // <- here
  return p[1] + q[0];
}
""", ["error check @ L{0}"], twin="tests/memory/lit_overlap.c")

T("lit_overlap_ne", "neg", "item 8",
  "p = \"abc\", q = \"bc\": CERASTES_CHECK(p + 1 != q) fails (s61_b_overlap_ne_fail)",
  "check at the marked line",
  """
int pq(void)
{
  const char *p = "abc";
  const char *q = "bc";
  CERASTES_CHECK(p + 1 != q);  // <- here
  return p[1] + q[0];
}
""", ["error check @ L{0}"], twin="tests/memory/lit_overlap.c")

T("lit_overlap_vacuity", "neg", "items 8 and 9",
  "vacuity of the shares under an overlap (s61_b_overlap_vacuity_fail): CERASTES_CHECK(false) after the two reads fails",
  "check at the marked line",
  """
int pq(void)
{
  const char *p = "abc";
  const char *q = "bc";
  int s = p[1] + q[0];
  (void)s;
  CERASTES_CHECK(false);  // <- here
  return s;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_overlap.c")

# ---------------------------------------------------------------- writes (item 8)
T("lit_write_first_c", "neg", "item 8",
  "a write through char *s = \"abc\" (C only: in C++ a literal is const char[4]): permission, 'writes to a string literal' (S61 (b) s61_b_write_fail; the holder has write / 2 or less of the cell)",
  "permission at the marked line",
  """
void clobber(void)
{
  char *s = "abc";
  s[0] = 'x';  // <- here
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_ptr_local_init.c", mode="c23",
  cnote="c-only: a string literal has type char[4] in C and const char[4] in C++")

T("lit_write_terminator_c", "neg", "item 8",
  "a write of the terminator's cell through a pointer to \"abc\" (the cell is part of the literal)",
  "permission at the marked line",
  """
void clobber(void)
{
  char *s = "abc";
  s[3] = 'x';  // <- here
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_ptr_local_init.c", mode="c23",
  cnote="c-only: a string literal has type char[4] in C and const char[4] in C++")

T("lit_write_deref_offset_c", "neg", "item 8",
  "a write through *(s + 1) of a pointer to a literal",
  "permission at the marked line",
  """
void clobber(void)
{
  char *s = "abc";
  *(s + 1) = 'y';  // <- here
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_ptr_local_init.c", mode="c23",
  cnote="c-only: a string literal has type char[4] in C and const char[4] in C++")

T("lit_write_after_read_c", "neg", "item 8",
  "the literal is read first (a share is held) and then written: the write still needs full permission",
  "permission at the marked line",
  """
int clobber(void)
{
  char *s = "abc";
  int c = s[0];
  s[0] = 'x';  // <- here
  return c;
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_ptr_local_init.c", mode="c23",
  cnote="c-only: a string literal has type char[4] in C and const char[4] in C++")

T("lit_write_in_main_c", "neg", "items 8 and 9",
  "main holds the literal's atoms from program_start (a share each) and still cannot write through a literal",
  "permission at the marked line",
  """
int main(void)
{
  char *s = "abc";
  *s = 'x';  // <- here
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_ptr_local_init.c", mode="c23",
  cnote="c-only: a string literal has type char[4] in C and const char[4] in C++")
