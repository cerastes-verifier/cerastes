from lib import *
from t_r import R, TW

# ---------------------------------------------------------------- vlibc's string.h over const arrays
T("const_array_libc_strlen", "pos", "items 6 (iii), 11 (c) and 14",
  "vlibc's strlen over a const char array (global and static local) and over a pointer into it: the trusted contract's string atom is supplied from the held share (half of it lent)",
  "verifies in both modes",
  """
#include <string.h>
static const char G[] = "Hello, world!";

size_t whole(void)
    CERASTES_ENSURES(r, r == 13)
{
  return strlen(G);
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  return strlen(&G[10]);
}

size_t local(void)
    CERASTES_ENSURES(r, r == 2)
{
  static const char L[] = "ab";
  return strlen(L);
}

int main(void)
{
  size_t a = whole();
  size_t b = tail();
  size_t c = local();
  CERASTES_CHECK(a == 13 && b == 3 && c == 2);
  (void)a;
  (void)b;
  (void)c;
  return 0;
}
""", rule="libc strlen over K (string atom of a trusted contract)", includes=["<cerastes.h>", "<stddef.h>"],
  u="C++: a non-constexpr const array does not fold strlen (the C1 note on strlen of a literal does not apply: the argument is a variable)")

T("const_array_libc_strlen_wrong", "neg", "items 6 (iii), 11 (c) and 14",
  "strlen of the tail from offset 10 of \"Hello, world!\" is 3: claimed 4 fails the postcondition",
  "postcondition at the marked line",
  """
#include <string.h>
static const char G[] = "Hello, world!";

size_t tail(void)
    CERASTES_ENSURES(r, r == 4)
{
  return strlen(&G[10]);  // <- here
}

int main(void)
{
  size_t b = tail();
  (void)b;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_libc_strlen.c", rule="", includes=["<cerastes.h>", "<stddef.h>"])

T("const_array_libc_strcmp", "pos", "items 6 (iii), 11 (c) and 14",
  "strcmp called from a function that takes two string parameters (question 617's shape), with two different const arrays at the call site: a result of 0 would imply equal lengths, so the result is not 0 (a const array and a literal beside it in the same unit; expected 40 to 70 s)",
  "verifies in both modes",
  """
#include <string.h>
static const char A[] = "abc";
static const char B[] = "de";

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int different(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings(A, B);
}
""", rule="libc strcmp over two read-only blocks (two lent sites of different roots)", includes=["<cerastes.h>", "<stddef.h>"])

T("const_array_libc_strcmp_equal_lengths", "neg", "items 6 (iii), 11 (c) and 14",
  "two const arrays of equal length: the contract only says r != 0 or equal lengths, which holds with r == 0, so r != 0 is not provable: the postcondition fails at the return",
  "postcondition at the marked line",
  """
#include <string.h>
static const char A[] = "abc";
static const char B[] = "xyz";

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int same_length(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings(A, B);  // <- here
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_libc_strcmp.c", rule="", includes=["<cerastes.h>", "<stddef.h>"])

# ---------------------------------------------------------------- scale: S61 (b)'s 256 table
vals256 = ", ".join(str((i * 11) % 251 + 1) for i in range(256))
T("const_array_long_256", "pos", "items 11 (b) and 18",
  "a 256-element table (S61 (b)'s ro_table_256: about 25 s on a quiet workstation, three holders), looked up at a variable index and checked at its last cell: no size limit",
  "verifies in both modes",
  """
static const int T[256] = {VALS};

int get(size_t i)
    CERASTES_REQUIRES(i < 256)
    CERASTES_ENSURES(r, 1 <= r && r <= 251)
{
  return T[i];
}

int main(void)
{
  int v = get(255);
  CERASTES_CHECK(1 <= v && v <= 251);
  CERASTES_CHECK(T[255] == LAST);
  (void)v;
  return 0;
}
""".replace("VALS", vals256).replace("LAST", str((255 * 11) % 251 + 1)), rule="one value row per element at scale (256)")

T("const_array_long_256_wrong", "neg", "items 11 (b) and 18",
  "the last cell of the 256-element table claimed to be one more: the check fails",
  "check at the marked line",
  """
static const int T[256] = {VALS};

int get(size_t i)
    CERASTES_REQUIRES(i < 256)
    CERASTES_ENSURES(r, 1 <= r && r <= 251)
{
  return T[i];
}

int main(void)
{
  int v = get(255);
  CERASTES_CHECK(T[255] == LAST);  // <- here
  (void)v;
  return 0;
}
""".replace("VALS", vals256).replace("LAST", str((255 * 11) % 251 + 2)), ["error check @ L{0}"], twin="tests/memory/const_array_long_256.c", rule="the last value row at scale")

# ---------------------------------------------------------------- more pins of the record's paragraph
R("const_array_reject_atomic", "item 11 (a)",
  "M8: a const _Atomic element type is refused by the _Atomic row (row 0, before the const rows)",
  "rejected cerastes-unsupported_type at the declaration",
  """
const _Atomic int A[2] = {1, 2};  // <- here
""", ["rejected cerastes-unsupported_type @ L{0}"], TW, mode="c23", cnote="c-only: _Atomic is a keyword in C only", rule="const_array_gate row 0 (_Atomic)")

R("const_array_reject_pure_arg", "item 11 (b)",
  "M8: K as an argument of a pure function applied in a contract is refused (a read-only block under an Apply)",
  "rejected cerastes-unsupported_annotation at the clause",
  """
static const int K[3] = {1, 2, 3};

CERASTES_PURE int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 < n)
{
  return a[0];
}

int f(void)
    CERASTES_REQUIRES(first(K, 3) == 1)  // <- here
{
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="K7 (an Apply argument)", u="tag and line (global_array_reject_expressions.c's L57 `applied` pin has unsupported_annotation for the mutable array)")

R("const_array_reject_store_pointer", "item 11 (c)",
  "M8: a pointer to K stored through a pointer (*pp = K) is refused: it would be read back from memory, where no holder knows what it points to",
  "rejected cerastes-unsupported_expression at the store",
  """
static const int K[3] = {1, 2, 3};

int f(void)
{
  const int *p = 0;
  const int **pp = &p;
  *pp = K;  // <- here
  return K[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="K2: a store's value", u="the tag and the line (the sibling pin lit_reject_store_through_pointer.c has unsupported_expression at the store)")

R("const_array_reject_predicate", "item 11 (b), item 9",
  "M8: a predicate whose body names K is refused (a read-only block needs a holder, which a predicate cannot be)",
  "rejected cerastes-predicate at the declaration (as lit_reject_predicate.c; corrected below)",
  """
const int K[3] = {1, 2, 3};

CERASTES_PREDICATE bool first_one(int i)
{
  return K[i] == 1;  // <- here
}

int user(int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && first_one(i))
{
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="K6 (predicate)", u="tag and line",
  corr="the first run (edg-backend-c4) gave `unsupported_expression` at the predicate body's read of K (the annotation scan's refusal), not `cerastes-predicate` at the declaration; the encoder refuses first, with the same refusal of a read of K outside a function holding it; the row is moved to the read, which is the cause")

R("const_array_reject_lemma", "item 11 (b), item 9",
  "M8: a lemma that names K in its contract is refused",
  "rejected cerastes-unsupported_expression at the clause (as lit_reject_lemma.c)",
  """
const int K[3] = {1, 2, 3};

CERASTES_LEMMA(void k_lemma(int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && K[i] > 0)  // <- here
    CERASTES_ENSURES(true)
{
})

int main(void)
{
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="K6 (lemma)", u="tag and line (copied from lit_reject_lemma.c, itself UNCERTAIN in C1)")
