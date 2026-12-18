from lib import *

I11 = "item 11"
IB = "item 11 (b)"

# ================================================================== S61 (b)'s table
T("const_array_table", "pos", "item 11 (b) (S61 (b) s61_b_table)",
  "static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6}: a read-only block held at write / 2 from program_start with its eight value rows; get(i) reads T[i] at a variable index under requires i < 8 and ensures 1 <= r <= 9; main checks 1 <= get(3) <= 9 (the C test of S61 (b)'s s61_b_table fixture, to enter as a viper-smoke test after the freeze)",
  "verifies in both modes",
  """
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(1 <= v && v <= 9);
  (void)v;
  return 0;
}
""", rule="E-sites: read at a variable index; holder group; program_start rows")

T("const_array_table_claim_wrong", "neg", "item 11 (b) (S61 (b) s61_b_table_claim_fail)",
  "ensures 2 <= r is false for T[1] == 1: the postcondition fails at the return (the table's value rows decide it); main's check follows from the ensures, so this is the only error",
  "postcondition at the marked line",
  """
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 2 <= r && r <= 9)
{
  return T[i];  // <- here
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(2 <= v && v <= 9);
  (void)v;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_table.c", rule="value rows at a variable index")

T("const_array_table_loose_wrong", "neg", "item 11 (b) (S61 (b) s61_b_table_loose_fail)",
  "requires i < 9 reads T[8], a cell the block does not hold: the bound row of the read fails (out-of-bounds) at the read",
  "out-of-bounds at the marked line",
  """
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 9)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];  // <- here
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(1 <= v && v <= 9);
  (void)v;
  return 0;
}
""", ["error out-of-bounds @ L{0}"], twin="tests/memory/const_array_table.c", rule="bound row of a read of K",
  u="the category: the design (part-c2-vir.md 2.6) says out-of-bounds for the bound row of a code read; the S61 fixture says 'the read's permission row' (its Viper line is the bound assert)")

T("const_array_table_vacuity", "neg", "item 11 (b) (S61 (b) s61_b_table_vacuity_fail)",
  "vacuity of program_start's group: CERASTES_CHECK(false) at the end of main must fail (the group is satisfiable: no inconsistent fact)",
  "check at the marked line",
  """
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(1 <= v && v <= 9);
  (void)v;
  CERASTES_CHECK(false);  // <- here
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_table.c", rule="program_start vacuity (RO2)")

# ================================================================== global: int values, loop, sizeof
T("const_array_global_int", "pos", IB,
  "a global const int array (external linkage in C, internal in C++): read at a variable index in a holder, summed in main's loop under an invariant, read at a constant index, measured by sizeof; a folded read (C: rule E) and a memory read (C++) agree",
  "verifies in both modes",
  """
const int K[4] = {3, 1, 4, 1};

int get(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s += get((size_t)i);
    i += 1;
  }
  CERASTES_CHECK(s <= 16);
  CERASTES_CHECK(K[2] == 4);
  CERASTES_CHECK(sizeof K / sizeof K[0] == 4);
  return s - s;
}
""", rule="read at variable and constant index; holder; loop carries the group; sizeof")

T("const_array_global_int_loop_wrong", "neg", IB,
  "the loop invariant s <= 3 * i is not preserved: get(i) may return 4 (the table's largest value): invariant-preserved at the invariant",
  "invariant-preserved at the marked line",
  """
const int K[4] = {3, 1, 4, 1};

int get(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 3 * i)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s += get((size_t)i);
    i += 1;
  }
  CERASTES_CHECK(s <= 16);
  CERASTES_CHECK(K[2] == 4);
  return s - s;
}
""", ["error invariant-preserved @ L{0}"], twin="tests/memory/const_array_global_int.c", rule="loop group invariants / holder's ensures")

T("const_array_global_int_wrong_const", "neg", IB,
  "K[2] is 4: a constant-index read claimed to be 5 fails the check (C: the folded read is the initializer's cell, rule E; C++: the memory read of the cell's value row)",
  "check at the marked line",
  """
const int K[4] = {3, 1, 4, 1};

int get(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int main(void)
{
  int a = get(2);
  int b = K[2];
  CERASTES_CHECK(b == 5);  // <- here
  (void)a;
  (void)b;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_int.c", rule="rule E (C) / value row (C++)")

T("const_array_global_int_wrong_sizeof", "neg", IB,
  "sizeof K / sizeof K[0] is 4: claimed 5 fails the check",
  "check at the marked line",
  """
const int K[4] = {3, 1, 4, 1};

int get(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int main(void)
{
  int a = get(0);
  CERASTES_CHECK(sizeof K / sizeof K[0] == 5);  // <- here
  (void)a;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_int.c", rule="sizeof")

# ================================================================== zero rest
T("const_array_global_zero_rest", "pos", IB,
  "int Z[8] = {1, 2}: cells 2 to 7 are zero (0063 item 4's rest, one quantified row): read at a variable index in a holder and at a constant index (C: the folded zero, rule E)",
  "verifies in both modes",
  """
static const int Z[8] = {1, 2};

int at(size_t i)
    CERASTES_REQUIRES(2 <= i && i < 8)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[i];
}

int main(void)
{
  int a = at(5);
  CERASTES_CHECK(a == 0);
  CERASTES_CHECK(Z[5] == 0);
  CERASTES_CHECK(Z[1] == 2);
  (void)a;
  return 0;
}
""", rule="zero-rest quantifier row of the group; rule E's zero")

T("const_array_global_zero_rest_wrong", "neg", IB,
  "the zero rest is only for the cells after the list: at(i) for i from 1 is not always 0 (Z[1] is 2): the postcondition fails at the return",
  "postcondition at the marked line",
  """
static const int Z[8] = {1, 2};

int at(size_t i)
    CERASTES_REQUIRES(1 <= i && i < 8)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[i];  // <- here
}

int main(void)
{
  int a = at(5);
  CERASTES_CHECK(Z[1] == 2);
  (void)a;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_global_zero_rest.c", rule="the rest quantifier starts at n (off-by-one twin)")

T("const_array_global_zero_rest_wrong_value", "neg", IB,
  "the zero rest claimed to be 1 at a constant index (Z[5] == 1): the check fails",
  "check at the marked line",
  """
static const int Z[8] = {1, 2};

int at(size_t i)
    CERASTES_REQUIRES(2 <= i && i < 8)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[i];
}

int main(void)
{
  int a = at(5);
  CERASTES_CHECK(Z[5] == 1);  // <- here
  (void)a;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_zero_rest.c", rule="rule E's zero rest / the rest row")

# ================================================================== element types and values
T("const_array_global_chars", "pos", IB,
  "unsigned char {200, 255, 0, 7}, signed char {-1, -128, 127} and a plain char string with a byte >= 128 (\"\\xe9z\"): the model reads plain char as signed, so H[0] is -23; the value rows print each cell in its type's range",
  "verifies in both modes",
  """
static const unsigned char U[4] = {200, 255, 0, 7};
static const signed char S[3] = {-1, -128, 127};
static const char H[] = "\\xe9z";

int pick(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == 0 || r >= 7)
{
  return U[i];
}

int main(void)
{
  int a = pick(1);
  int b = S[1];
  int c = H[0];
  CERASTES_CHECK(U[0] == 200 && U[1] == 255);
  CERASTES_CHECK(b == -128 && S[0] == -1 && S[2] == 127);
  CERASTES_CHECK(c == -23 && H[1] == 122 && H[2] == 0);
  (void)a;
  (void)b;
  (void)c;
  return 0;
}
""", rule="value rows at the cell types' ranges", u="H[0] == -23: plain char read as signed (C1's literal test lit_bytes_high.c says so for a literal); the string initializer's decoding to the byte E9 is Part A's rule")

T("const_array_global_chars_wrong_signed", "neg", IB,
  "S[0] is -1: the unsigned reading (255) of a signed char cell fails the check",
  "check at the marked line",
  """
static const unsigned char U[4] = {200, 255, 0, 7};
static const signed char S[3] = {-1, -128, 127};
static const char H[] = "\\xe9z";

int pick(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == 0 || r >= 7)
{
  return U[i];
}

int main(void)
{
  int a = pick(1);
  int b = S[1];
  int c = H[0];
  CERASTES_CHECK(S[0] == 255);  // <- here
  (void)a;
  (void)b;
  (void)c;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_chars.c", rule="negative cell value")

T("const_array_global_chars_wrong_high", "neg", IB,
  "H[0] (byte E9 of a plain char string) is -23: the unsigned reading 233 fails the check",
  "check at the marked line",
  """
static const unsigned char U[4] = {200, 255, 0, 7};
static const signed char S[3] = {-1, -128, 127};
static const char H[] = "\\xe9z";

int pick(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == 0 || r >= 7)
{
  return U[i];
}

int main(void)
{
  int a = pick(1);
  int b = S[1];
  int c = H[0];
  CERASTES_CHECK(c == 233);  // <- here
  (void)a;
  (void)b;
  (void)c;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_chars.c", rule="byte >= 128 of a string initializer")

T("const_array_global_chars_wrong_pick", "neg", IB,
  "pick(i) may return 200 (U[0]): ensures r == 0 || r >= 7 is true, but ensures r >= 201 fails at the return: the value rows of the unsigned cells are the listed ones",
  "postcondition at the marked line",
  """
static const unsigned char U[4] = {200, 255, 0, 7};

int pick(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == 0 || r >= 201)
{
  return U[i];  // <- here
}

int main(void)
{
  int a = pick(1);
  (void)a;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_global_chars.c", rule="value row of a cell (U[0] == 200 and U[3] == 7 each violate)")

T("const_array_global_wide", "pos", IB,
  "element types beyond int: long long {-5000000000, 0, 7}, unsigned short {65535, 1}, short {-32768, 32767}, unsigned long long {18446744073709551615, 5}; each read into a local of its type and checked",
  "verifies in both modes",
  """
static const long long L[3] = {-5000000000LL, 0, 7};
static const unsigned short W[2] = {65535, 1};
static const short H[2] = {-32768, 32767};
static const unsigned long long B[2] = {18446744073709551615ULL, 5ULL};

int main(void)
{
  long long a = L[0];
  unsigned short b = W[0];
  short c = H[0];
  unsigned long long d = B[0];
  CERASTES_CHECK(a == -5000000000LL && L[2] == 7);
  CERASTES_CHECK(b == 65535 && W[1] == 1);
  CERASTES_CHECK(c == -32768 && H[1] == 32767);
  CERASTES_CHECK(d == 18446744073709551615ULL && B[1] == 5);
  (void)a;
  (void)b;
  (void)c;
  (void)d;
  return 0;
}
""", rule="value rows at each integer width; rule E for each", u="unsigned long long at its maximum (the range row's bound); every other row is as the mutable global arrays' (global_array_values.c)")

T("const_array_global_wide_wrong", "neg", IB,
  "the largest unsigned long long cell read back is claimed to be one less: the check fails",
  "check at the marked line",
  """
static const long long L[3] = {-5000000000LL, 0, 7};
static const unsigned short W[2] = {65535, 1};
static const short H[2] = {-32768, 32767};
static const unsigned long long B[2] = {18446744073709551615ULL, 5ULL};

int main(void)
{
  long long a = L[0];
  unsigned short b = W[0];
  short c = H[0];
  unsigned long long d = B[0];
  CERASTES_CHECK(d == 18446744073709551614ULL);  // <- here
  (void)a;
  (void)b;
  (void)c;
  (void)d;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_wide.c", rule="the widest value row")

T("const_array_global_list_forms", "pos", IB,
  "a braced list of constants as 0063 item 9 and Part A read them: enumerators, a constant fold of enumerators, a negated enumerator, sizeof, a character constant; each element read back at a constant index",
  "verifies in both modes",
  """
enum { A = 2, B = 5 };
static const int E[5] = {A, B, A * B, -A, (int)sizeof(int)};
static const char Q[3] = {'a', 'b', 0};

int main(void)
{
  int x = E[2];
  int y = E[3];
  int z = E[4];
  char q = Q[1];
  CERASTES_CHECK(x == 10 && E[0] == 2 && E[1] == 5);
  CERASTES_CHECK(y == -2 && z == 4);
  CERASTES_CHECK(q == 98 && Q[2] == 0);
  (void)x;
  (void)y;
  (void)z;
  (void)q;
  return 0;
}
""", rule="the initializer's cells (one source Global::elems)")

T("const_array_global_list_forms_wrong", "neg", IB,
  "the folded element A * B is 10: claimed 7 fails the check",
  "check at the marked line",
  """
enum { A = 2, B = 5 };
static const int E[5] = {A, B, A * B, -A, (int)sizeof(int)};
static const char Q[3] = {'a', 'b', 0};

int main(void)
{
  int x = E[2];
  int y = E[3];
  int z = E[4];
  char q = Q[1];
  CERASTES_CHECK(x == 7);  // <- here
  (void)x;
  (void)y;
  (void)z;
  (void)q;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_list_forms.c", rule="enumerator fold in a list")

# ================================================================== strings
T("const_array_global_string", "pos", IB,
  "const char arrays from string initializers (Part A's item 2 rule): an exact-size one with its terminator, a longer one with a zero rest, an unsigned char one; the string argument (item 6 (iii)) measures the first two through StrRoot::Array over the held share",
  "verifies in both modes",
  """
@SL@
static const char S[] = "hello";
static const char T[8] = "abc";
static const unsigned char U[4] = "ab";

size_t s_len(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(S);
}

size_t t_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(T);
}

int main(void)
{
  size_t a = s_len();
  size_t b = t_len();
  int u = U[1];
  CERASTES_CHECK(a == 5 && b == 3);
  CERASTES_CHECK(S[5] == 0 && T[7] == 0 && T[3] == 0);
  CERASTES_CHECK(u == 98 && U[2] == 0 && U[3] == 0);
  (void)a;
  (void)b;
  (void)u;
  return 0;
}
""", rule="string argument over K (str_fz, the lend at /2); the string initializer's cells and zero rest", u="")

T("const_array_global_string_wrong_len", "neg", IB,
  "the terminator counted: strlen of \"hello\" claimed to be 6: the postcondition fails at the return",
  "postcondition at the marked line",
  """
@SL@
static const char S[] = "hello";

size_t s_len(void)
    CERASTES_ENSURES(r, r == 6)
{
  return my_strlen(S);  // <- here
}

int main(void)
{
  size_t a = s_len();
  (void)a;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_global_string.c", rule="str_fz over a read-only block")

T("const_array_global_string_wrong_rest", "neg", IB,
  "T[8] = \"abc\" has zero cells 3 to 7: T[5] == 1 fails the check",
  "check at the marked line",
  """
@SL@
static const char S[] = "hello";
static const char T[8] = "abc";

size_t s_len(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(S);
}

int main(void)
{
  size_t a = s_len();
  char t = T[5];
  CERASTES_CHECK(t == 1);  // <- here
  (void)a;
  (void)t;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_string.c", rule="string initializer's zero rest")

T("const_array_global_string_wrong_byte", "neg", IB,
  "S[1] of \"hello\" is 'e' (101): claimed 'a' fails the check",
  "check at the marked line",
  """
@SL@
static const char S[] = "hello";

size_t s_len(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(S);
}

int main(void)
{
  size_t a = s_len();
  char c = S[1];
  CERASTES_CHECK(c == 'a');  // <- here
  (void)a;
  (void)c;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_global_string.c", rule="string initializer's bytes")

T("const_array_global_string_macro", "pos", IB,
  "a string initializer produced by the program's own macro (#define MSG \"hello\"): its whole spelling is quoted text in a verified file, so Part A's item 2 rule and C1's written-literal predicate accept it (question 637)",
  "verifies in both modes",
  """
@SL@
#define MSG "hello"
static const char M[] = MSG;

size_t m_len(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(M);
}

int main(void)
{
  size_t a = m_len();
  CERASTES_CHECK(a == 5);
  (void)a;
  return 0;
}
""", rule="the written-literal predicate at a const array initializer")

T("const_array_global_string_macro_wrong", "neg", IB,
  "the macro's literal has five characters: the length claimed to be 4 fails the postcondition",
  "postcondition at the marked line",
  """
@SL@
#define MSG "hello"
static const char M[] = MSG;

size_t m_len(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(M);  // <- here
}

int main(void)
{
  size_t a = m_len();
  (void)a;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_global_string_macro.c", rule="")

T("const_array_global_exact_fit", "pos", IB,
  "C only: const char X[3] = \"abc\" is an exact fit (no terminator cell): valid C, X is not a string; its three bytes read back (the native build gets the braced list of the same bytes: see the correction line)",
  "verifies in C",
  """
#ifdef __CERASTES__
static const char X[3] = "abc";
#else
static const char X[3] = {'a', 'b', 'c'};
#endif

int last(void)
    CERASTES_ENSURES(r, r == 99)
{
  return X[2];
}

int main(void)
{
  int a = last();
  CERASTES_CHECK(a == 99 && X[0] == 97);
  (void)a;
  return 0;
}
""", mode="c23", native=True, cnote="c-only: an exact-fit string initializer is C only (C++ [dcl.init.string]: too many initializers)",
  corr="the first run's header check wanted `native-ok` of a positive under tests/memory/; GCC 15's -Wunterminated-string-initialization (-Wextra) refuses the string form natively and cerastes refuses `__attribute__((nonstring))` (unrecognized_attribute), so the native build gets the same three bytes as a braced list ('a', 'b', 'c') in the #else of #ifdef __CERASTES__; the verified program is unchanged",
  rule="string initializer exactly filling the array (no terminator)")

T("const_array_global_exact_fit_strlen", "neg", IB,
  "C only: strlen of the exact-fit X[3] = \"abc\": no zero cell is held, so the string parameter's precondition (a terminator within the block) fails at the call",
  "the unterminated buffer's error at the marked line (category from the mutable analog: calibrate)",
  """
@SL@
static const char X[3] = "abc";

size_t x_len(void)
{
  return my_strlen(X);  // <- here
}

int main(void)
{
  size_t a = x_len();
  (void)a;
  return 0;
}
""", ["error out-of-bounds @ L{0}"], twin="tests/memory/const_array_global_exact_fit.c", mode="c23", cnote="c-only: an exact-fit string initializer is C only",
  rule="str_fz precondition over K (application.precondition)", u="the category and line: the design (2.9) says out-of-bounds from application.precondition; calibrated against the mutable analog on the frozen C1 binary (see the report)")

# ================================================================== static local
T("const_array_static_local", "pos", IB,
  "static const int T[3] in two functions with the same name: two distinct read-only blocks (GB_f__T, GB_g__T), each read at a variable index; main checks both",
  "verifies in both modes",
  """
int f(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  static const int T[3] = {1, 2, 3};
  return T[i];
}

int g(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 10 <= r && r <= 30)
{
  static const int T[3] = {10, 20, 30};
  return T[i];
}

int main(void)
{
  int a = f(1);
  int b = g(1);
  CERASTES_CHECK(1 <= a && a <= 3);
  CERASTES_CHECK(10 <= b && b <= 30);
  (void)a;
  (void)b;
  return 0;
}
""", rule="static local read-only block per function (owner), no implicit owns atom")

T("const_array_static_local_wrong", "neg", IB,
  "the two blocks are distinct: g's T is {10, 20, 30}, so g(i) in [1, 3] fails the postcondition at g's return",
  "postcondition at the marked line",
  """
int f(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  static const int T[3] = {1, 2, 3};
  return T[i];
}

int g(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  static const int T[3] = {10, 20, 30};
  return T[i];  // <- here
}

int main(void)
{
  int a = f(1);
  int b = g(1);
  (void)a;
  (void)b;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_static_local.c", rule="distinct blocks per static local")

T("const_array_static_local_recursive", "pos", IB,
  "a static const local in a recursive function: the group is exhaled and returned at each call (S61 (b)'s ro_static_rec): f(n) = T[0] + (T[n] - T[n-1]) summed along the recursion",
  "verifies in both modes",
  """
int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 4)
    CERASTES_ENSURES(r, r == 10 * (n + 1))
    CERASTES_DECREASES(n)
{
  static const int T[4] = {10, 20, 30, 40};
  if (n == 0) {
    return T[0];
  }
  int p = f(n - 1);
  return p + (T[n] - T[n - 1]);
}

int main(void)
{
  int v = f(3);
  CERASTES_CHECK(v == 40);
  (void)v;
  return 0;
}
""", rule="holder in a recursive call cycle; the group re-inhaled after the call")

T("const_array_static_local_recursive_wrong", "neg", IB,
  "the postcondition r == 10 * n is wrong at n == 0 (the first return gives 10): that return fails; the second return is provable (the recursive call gives 10 * (n - 1), the step adds 10), so one designed error (S61's ro_static_rec_wrongens_fail)",
  "postcondition at the marked line",
  """
int f(int n)
    CERASTES_REQUIRES(0 <= n && n < 4)
    CERASTES_ENSURES(r, r == 10 * n)
    CERASTES_DECREASES(n)
{
  static const int T[4] = {10, 20, 30, 40};
  if (n == 0) {
    return T[0];  // <- here
  }
  int p = f(n - 1);
  return p + (T[n] - T[n - 1]);
}

int main(void)
{
  int v = f(3);
  (void)v;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_static_local_recursive.c", corr="the first run (edg-backend-c4, Silicon) reported only the first return's error: the second return is provable from the recursive call's postcondition, so its row is dropped; one designed error", rule="recursive holder's ensures")

T("const_array_static_local_string", "pos", IB,
  "a static const char array from a string initializer inside a function, measured by a string parameter",
  "verifies in both modes",
  """
@SL@
size_t name_len(void)
    CERASTES_ENSURES(r, r == 3)
{
  static const char NAME[] = "abc";
  return my_strlen(NAME);
}

int main(void)
{
  size_t n = name_len();
  CERASTES_CHECK(n == 3);
  (void)n;
  return 0;
}
""", rule="string argument over a static local K")

T("const_array_static_local_string_wrong", "neg", IB,
  "the length of the static local's string claimed to be 4: the postcondition fails at the return",
  "postcondition at the marked line",
  """
@SL@
size_t name_len(void)
    CERASTES_ENSURES(r, r == 4)
{
  static const char NAME[] = "abc";
  return my_strlen(NAME);  // <- here
}

int main(void)
{
  size_t n = name_len();
  (void)n;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_static_local_string.c", rule="")
