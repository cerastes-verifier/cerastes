from lib import *

IB = "item 11 (b)"

T("const_array_sizeof", "pos", "item 11 (b) (measured by sizeof)",
  "sizeof K / sizeof K[0] of a global const array as a function result and a loop bound: a constant, no node, no holder",
  "verifies in both modes",
  """
static const int K[5] = {1, 2, 3, 4, 5};

int count(void)
    CERASTES_ENSURES(r, r == 5)
{
  return (int)(sizeof K / sizeof K[0]);
}

int first(void)
    CERASTES_ENSURES(r, r == 1)
{
  return K[0];
}

int main(void)
{
  int n = count();
  int one = first();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5)
  CERASTES_DECREASES(5 - i)
  while (i < (int)(sizeof K / sizeof K[0])) {
    i += 1;
  }
  CERASTES_CHECK(n == 5 && i == 5 && one == 1);
  (void)n;
  (void)one;
  return i - i;
}
""", rule="sizeof of a read-only block")

T("const_array_sizeof_wrong", "neg", "item 11 (b)",
  "the element count claimed to be 4 fails the postcondition at the return",
  "postcondition at the marked line",
  """
static const int K[5] = {1, 2, 3, 4, 5};

int count(void)
    CERASTES_ENSURES(r, r == 4)
{
  return (int)(sizeof K / sizeof K[0]);  // <- here
}

int main(void)
{
  int n = count();
  (void)n;
  return K[0] - 1;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_sizeof.c", rule="")

T("const_array_static_local_main", "pos", "item 11 (b)",
  "main's own static const local: held from program_start like every group; main's loop reads it at a variable index under an invariant",
  "verifies in both modes",
  """
int main(void)
{
  static const int T[3] = {2, 4, 6};
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 6 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += T[i];
    i += 1;
  }
  CERASTES_CHECK(s <= 18);
  return s - s;
}
""", rule="the entry holds its own static const local")

T("const_array_static_local_main_wrong", "neg", "item 11 (b)",
  "the invariant s <= 5 * i fails to be preserved (T[2] is 6)",
  "invariant-preserved at the marked line",
  """
int main(void)
{
  static const int T[3] = {2, 4, 6};
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 5 * i)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += T[i];
    i += 1;
  }
  return s - s;
}
""", ["error invariant-preserved @ L{0}"], twin="tests/memory/const_array_static_local_main.c", rule="")

# ---------------------------------------------------------------- C++ constexpr arrays
T("const_array_constexpr", "pos", "item 11 (a) (a C++ constexpr array is a const one; D2)",
  "C++ constexpr int arrays: reads fold in constant contexts (rule E: a static_assert, a constant, an array bound) and read memory elsewhere (a variable index in a holder)",
  "verifies (C++20)",
  """
constexpr int K[3] = {1, 2, 3};
constexpr int N = K[2];
static_assert(K[2] == 3, "folded");

int get(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  return K[i];
}

int main()
{
  int a[K[1]] = {5, 6};
  int b[N] = {1, 2, 3};
  int v = get(1);
  CERASTES_CHECK(a[1] == 6 && b[2] == 3);
  CERASTES_CHECK(K[0] == 1 && N == 3);
  CERASTES_CHECK(1 <= v && v <= 3);
  (void)v;
  return a[0] - 5 + b[0] - 1;
}
""", mode="c++20", ext=".cpp", rule="D2: constexpr arrays; rule E in constant contexts",
  u="the whole file (D2 default accept; the encoder's fallback is a refusal 'a constexpr array (M8)' if a constexpr form does not go through the gate and rule E)")

T("const_array_constexpr_wrong", "neg", "item 11 (a) (D2)",
  "K[1] of the constexpr array is 2: claimed 3 fails the check",
  "check at the marked line",
  """
constexpr int K[3] = {1, 2, 3};
constexpr int N = K[2];
static_assert(K[2] == 3, "folded");

int get(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  return K[i];
}

int main()
{
  int a[K[1]] = {5, 6};
  int b[N] = {1, 2, 3};
  int v = get(1);
  CERASTES_CHECK(K[1] == 3);  // <- here
  (void)v;
  return a[0] - 5 + b[0] - 1;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_constexpr.cpp", mode="c++20", ext=".cpp", rule="rule E in C++", u="as the positive")

T("const_array_constexpr_string", "pos", "item 11 (a) (D2)",
  "a C++ constexpr char array from a string literal passed as a string argument",
  "verifies (C++20)",
  """
@SL@
constexpr char S[] = "abc";

size_t len()
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(S);
}

int main()
{
  size_t n = len();
  CERASTES_CHECK(n == 3);
  (void)n;
  return 0;
}
""", mode="c++20", ext=".cpp", rule="D2: constexpr string array as a string argument", u="as the positive above")

T("const_array_constexpr_string_wrong", "neg", "item 11 (a) (D2)",
  "the constexpr string's length claimed to be 4 fails the postcondition",
  "postcondition at the marked line",
  """
@SL@
constexpr char S[] = "abc";

size_t len()
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen(S);  // <- here
}

int main()
{
  size_t n = len();
  (void)n;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_constexpr_string.cpp", mode="c++20", ext=".cpp", rule="")

# ---------------------------------------------------------------- the lifted row of global_array_reject_qualifiers.c (L11)
T("const_array_global_declared", "pos", "item 11 (b) (the lifted L11 row of global_array_reject_qualifiers.c)",
  "a const int table[3] = {1, 2, 3}; as a global (the declaration that global_array_reject_qualifiers.c pinned as refused at L11 until C2; its volatile and _Atomic rows L12 and L13 stay): accepted, read once so that no compiler warns of an unused const",
  "verifies in both modes",
  """
const int table[3] = {1, 2, 3};

int first(void)
    CERASTES_ENSURES(r, r == 1)
{
  return table[0];
}

int ident(int a)
{
  return a;
}
""", rule="the lifted L11 row: a const global array declaration")

T("const_array_global_declared_wrong", "neg", "item 11 (b)",
  "the declared table's first element claimed to be 2 fails the postcondition at the return",
  "postcondition at the marked line",
  """
const int table[3] = {1, 2, 3};

int first(void)
    CERASTES_ENSURES(r, r == 2)
{
  return table[0];  // <- here
}

int ident(int a)
{
  return a;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_global_declared.c", rule="")

T("const_array_global_no_terminator", "neg", IB,
  "a const char array listed without a zero ({'a', 'b', 'c'}) passed as a string: no terminator cell is held, so the string parameter's precondition fails at the call (out-of-bounds), as for the mutable global of str_call_global_no_terminator.c (calibrated: the same category and line rule)",
  "out-of-bounds at the marked line",
  """
@SL@
static const char K[3] = {'a', 'b', 'c'};

int main(void)
{
  size_t n = my_strlen(K);  // <- here
  (void)n;
  return 0;
}
""", ["error out-of-bounds @ L{0}"], twin="tests/memory/const_array_global_string.c", rule="str_fz precondition over K (application.precondition)")
