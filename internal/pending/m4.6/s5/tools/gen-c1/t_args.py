from lib import *

# ---------------------------------------------------------------- string argument (items 6 (i), 10)
T("lit_strlen_arg", "pos", "items 6 (i), 8 and 10",
  "a string literal as the argument of a string parameter (the interim pin str_reject_arg_literal.c, retired with C1, owner answer 635): the constant length from the bytes (13 for \"Hello, world!\"), checked exactly, the same literal written twice in one expression (two occurrences: two blocks, one per occurrence, record 0075 item 10 (a); each is held at write / (L + 1) and the lend of each is capped by its own group share, item 10 (i)), the empty literal, a caller in main",
  "verifies in both modes",
  """
@SL@
size_t hello(void)
    CERASTES_ENSURES(r, r == 13)
{
  return my_strlen("Hello, world!");
}

size_t twice(void)
    CERASTES_ENSURES(r, r == 26)
{
  return my_strlen("Hello, world!") + my_strlen("Hello, world!");
}

size_t nothing(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen("");
}

int main(void)
{
  size_t n = hello();
  CERASTES_CHECK(n == 13);
  (void)n;
  return 0;
}
""")

T("lit_strlen_arg_wrong_len", "neg", "items 6 (i), 8 and 10",
  "the length of \"Hello, world!\" is claimed to be 14 (the terminator counted): the check fails",
  "check at the marked line",
  """
@SL@
int main(void)
{
  size_t n = my_strlen("Hello, world!");
  CERASTES_CHECK(n == 14);  // <- here
  (void)n;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_strlen_arg.c")

T("lit_strlen_arg_wrong_post", "neg", "items 6 (i), 8 and 10",
  "a contract that claims 12 for \"Hello, world!\" (one short): the postcondition fails at the return",
  "postcondition at the marked line",
  """
@SL@
size_t hello(void)
    CERASTES_ENSURES(r, r == 12)
{
  return my_strlen("Hello, world!");  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_strlen_arg.c")

T("lit_strlen_arg_vacuity", "neg", "items 8 and 9 (program_start)",
  "vacuity of program_start's literal rows: a main that holds a literal block has CERASTES_CHECK(false) after the call; the rows are satisfiable, so the check fails (S61 (b) s61_b_chain_vacuity_fail)",
  "check at the marked line",
  """
@SL@
int main(void)
{
  size_t n = my_strlen("abc");
  (void)n;
  CERASTES_CHECK(false);  // <- here
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_strlen_arg.c")

T("lit_strlen_arg_offset", "pos", "items 6 (i), 8 and 10",
  "a pointer into a literal at a constant offset as a string argument (the interim pin str_reject_arg_literal_offset.c, retired with C1, owner answer 635), spelled &\"abc\"[n]: length 2 at 1, 1 at 2, 0 at 3 (the terminator alone). The spelling \"abc\" + n (the record's) cannot be a positive: clang's -Wstring-plus-int refuses it under the native -Werror and a native-ok test may not switch it off, so that spelling is pinned by the twins lit_strlen_arg_offset_wrong_len.c and _wrong_tail.c (they must fail at their check, not be rejected); UNCERTAIN whether the design identifies &\"abc\"[n] (a ck_address over a subscript) as well as \"abc\" + n",
  "verifies in both modes",
  """
@SL@
size_t tail1(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(&"abc"[1]);
}

size_t tail2(void)
    CERASTES_ENSURES(r, r == 1)
{
  return my_strlen(&"abc"[2]);
}

size_t tail3(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen(&"abc"[3]);
}

size_t whole(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(&"abc"[0]);
}

size_t long_tail(void)
    CERASTES_ENSURES(r, r == 8)
{
  return my_strlen(&"Hello, world!"[5]);
}
""")

T("lit_strlen_arg_offset_wrong_len", "neg", "items 6 (i), 8 and 10",
  "the length of \"abc\" + 1 is claimed to be 3 (the length of the whole literal): the postcondition fails",
  "postcondition at the marked line",
  """
@SL@
size_t tail1(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen("abc" + 1);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_strlen_arg_offset.c")

T("lit_strlen_arg_offset_past", "neg", "items 6 (i) and 10",
  "\"abc\" + 4 points one past the terminator: no string starts there, so a pointer past the terminator as a string argument is refused. CORRECTED under question 160 (orchestrator's decision, C1's first run on frozen/c1): this line was `error out-of-bounds @ L23` (pre-registered); the build refuses it with `rejected cerastes-string` at the call",
  "out-of-bounds at the marked line (the row 0 <= offset <= length, as item 6 (ii)'s s + i); now: rejected cerastes-string at the marked line",
  """
@SL@
size_t beyond(void)
{
  return my_strlen("abc" + 4);  // <- here
}
""", ["rejected cerastes-string @ L{0}"], twin="tests/memory/lit_strlen_arg_offset.c")

T("lit_strlen_arg_offset_wrong_tail", "neg", "items 6 (i), 8 and 10",
  "the length of \"abc\" + 3 is claimed to be 1: the check fails",
  "check at the marked line",
  """
@SL@
int main(void)
{
  size_t n = my_strlen("abc" + 3);
  CERASTES_CHECK(n == 1);  // <- here
  (void)n;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_strlen_arg_offset.c")

# ---------------------------------------------------------------- string parameter chain
T("lit_string_param_chain", "pos", "items 6 (i) and (ii), 8 and 9",
  "a literal handed down through two string parameters: main passes \"hello\" to outer, which passes its own parameter to inner (item 6 (ii): the caller's ghost formal); neither names the literal, only main does",
  "verifies in both modes",
  """
@SL@
size_t inner(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return my_strlen(s);
}

size_t outer(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return inner(s);
}

int main(void)
{
  size_t n = outer("hello");
  CERASTES_CHECK(n == 5);
  size_t m = outer(&"hello"[2]);
  CERASTES_CHECK(m == 3);
  (void)n;
  (void)m;
  return 0;
}
""")

T("lit_string_param_chain_wrong", "neg", "items 6 (i) and (ii), 8 and 9",
  "the length of \"hello\" + 2 after two calls is claimed to be 5",
  "check at the marked line",
  """
@SL@
size_t inner(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return my_strlen(s);
}

size_t outer(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return inner(s);
}

int main(void)
{
  size_t m = outer(&"hello"[2]);
  CERASTES_CHECK(m == 5);  // <- here
  (void)m;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/lit_string_param_chain.c")

# ---------------------------------------------------------------- read range argument
T("lit_reads_range_arg", "pos", "items 8 and 10",
  "a literal as the argument of a read range (cerastes_reads_range(p, n)): the literal's extent is its bytes and the terminator, so n up to 4 for \"abc\"; the bytes are known to the caller",
  "verifies in both modes",
  """
int first_last(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int bytes(void)
    CERASTES_ENSURES(r, r == 97 + 99)
{
  return first_last("abc", 3);
}

int with_terminator(void)
    CERASTES_ENSURES(r, r == 97)
{
  return first_last("abc", 4);
}
""")

T("lit_reads_range_arg_past", "neg", "items 8 and 10",
  "a read range of 5 over \"abc\" (4 cells with the terminator): the caller holds no share of the fifth cell, so the call needs a permission it does not hold",
  "permission at the marked line (the call), as range_call_reads_too_long.c",
  """
int first_last(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int too_long(void)
{
  return first_last("abc", 5);  // <- here
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_reads_range_arg.c")

T("lit_reads_range_arg_wrong", "neg", "items 8 and 10",
  "the result of first_last(\"abc\", 3) is claimed to be 97 + 98",
  "postcondition at the marked line",
  """
int first_last(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int bytes(void)
    CERASTES_ENSURES(r, r == 97 + 98)
{
  return first_last("abc", 3);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_reads_range_arg.c")

T("lit_owns_range_arg", "neg", "items 8 and 9",
  "a literal as the argument of an owned range (cerastes_owns_range): the program holds only write / (L + 1) of each literal cell, so the callee's write permission is not there (C only: a literal converts to char * in C, not in C++)",
  "permission at the marked line (the call)",
  """
void put(char *p, size_t n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0] = 'x';
}

void use(void)
{
  put("abc", 4);  // <- here
}
""", ["error permission @ L{0}"], twin="tests/memory/lit_reads_range_arg.c", mode="c23",
  cnote="c-only: a string literal has type char[4] in C and const char[4] in C++")

# ---------------------------------------------------------------- libc
T("lit_libc_strlen", "pos", "items 6 (i), 10 and 14",
  "vlibc's strlen with a literal argument: the trusted contract's atom is supplied from the literal (13)",
  "verifies in both modes",
  """
size_t hello(void)
    CERASTES_ENSURES(r, r == 13)
{
  return strlen("Hello, world!");
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  return strlen(&"Hello, world!"[10]);
}
""", includes=["<string.h>", "<cerastes.h>", "<stddef.h>"], mode="c23",
  cnote="c-only: (question 160, orchestrator's decision) C++ folds strlen(\"literal\") to a constant before the verifier sees a call, and that fold is refused (go-c1.md D5, M8); the test was `mode: c23, c++20` (pre-registered)")

T("lit_libc_strlen_wrong", "neg", "items 6 (i), 10 and 14",
  "strlen(\"Hello, world!\") is claimed to be 12",
  "postcondition at the marked line",
  """
size_t hello(void)
    CERASTES_ENSURES(r, r == 12)
{
  return strlen("Hello, world!");  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_libc_strlen.c",
  includes=["<string.h>", "<cerastes.h>", "<stddef.h>"], mode="c23",
  cnote="c-only: (question 160, orchestrator's decision) C++ folds strlen(\"literal\") (refused, go-c1.md D5, M8); the test was `mode: c23, c++20` (pre-registered)")

T("lit_libc_strcmp", "pos", "items 6 (i), 10 and 14",
  "strcmp called from a function that takes two string parameters (the shape that keeps the run short: question 617), with two literals of different lengths: a result of 0 would imply equal lengths, so the result is not 0",
  "verifies in both modes [expected 40 to 70 s: strcmp over two string parameters]",
  """
int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int different(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings("abc", "de");
}
""", includes=["<string.h>", "<cerastes.h>", "<stddef.h>"])

T("lit_libc_strcmp_equal_lengths", "neg", "items 6 (i), 10 and 14",
  "two literals of the same length: the contract only says r != 0 || lengths equal, which holds for equal lengths with r == 0, so r != 0 is not provable",
  "postcondition at the marked line",
  """
int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int same_length(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings("abc", "abd");  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_libc_strcmp.c",
  includes=["<string.h>", "<cerastes.h>", "<stddef.h>"])

T("lit_libc_memcpy_from_literal", "pos", "items 8, 10 and 12",
  "a literal as the source of memcpy (a read range of its extent, 4 cells with the terminator) into a local array: the copied bytes are the literal's",
  "verifies in both modes [UNCERTAIN: a literal where shape (B) expects a void * read range; the design decides whether the byte-range argument identifies it]",
  """
int copy(void)
    CERASTES_ENSURES(r, r == 98)
{
  char buf[4];
  memcpy(buf, "abc", 4);
  return buf[1];
}
""", includes=["<string.h>", "<cerastes.h>", "<stddef.h>"])

T("lit_libc_memcpy_from_literal_wrong", "neg", "items 8, 10 and 12",
  "the second byte copied from \"abc\" is claimed to be 99",
  "postcondition at the marked line",
  """
int copy(void)
    CERASTES_ENSURES(r, r == 99)
{
  char buf[4];
  memcpy(buf, "abc", 4);
  return buf[1];  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_libc_memcpy_from_literal.c",
  includes=["<string.h>", "<cerastes.h>", "<stddef.h>"])

T("lit_strlen_arg_offset_wrong_addr", "neg", "items 6 (i), 8 and 10",
  "the length of &\"abc\"[1] (the spelling the positive uses) is claimed to be 3: the postcondition fails",
  "postcondition at the marked line",
  """
@SL@
size_t tail1(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(&"abc"[1]);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/lit_strlen_arg_offset.c")
