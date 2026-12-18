from lib import *

IB = "item 11 (b)"
IC = "item 11 (c)"

# ================================================================== holders
T("const_array_chain", "pos", "items 9 and 11 (b) (the shape of S61 (b)'s s61_b_chain, over a const array)",
  "a read-only const char array three calls deep: main calls f, f calls g, only g names it (a string argument; the folded read of K[1] in C is the initializer's cell, a memory read in C++); f and main hold its group through the call edges",
  "verifies in both modes",
  """
@SL@
static const char K[] = "Hello, world!";

int g(void)
    CERASTES_ENSURES(r, r == 101)
{
  size_t n = my_strlen(K);
  CERASTES_CHECK(n == 13);
  (void)n;
  return K[1];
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
""", rule="holders by call edges; group in requires/ensures byte for byte")

T("const_array_chain_wrong_len", "neg", "items 9 and 11 (b)",
  "g checks that the string's length is 12 (it is 13)",
  "check at the marked line",
  """
@SL@
static const char K[] = "Hello, world!";

int g(void)
{
  size_t n = my_strlen(K);
  CERASTES_CHECK(n == 12);  // <- here
  (void)n;
  return K[1];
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
""", ["error check @ L{0}"], twin="tests/memory/const_array_chain.c", rule="str_fz over K in a holder")

T("const_array_chain_wrong_byte", "neg", "items 9 and 11 (b)",
  "g's postcondition claims the byte read is 102 ('f') where K[1] is 101 ('e'): the claim fails at g's return, so f and main see the weaker (true) postcondition",
  "postcondition at the marked line",
  """
@SL@
static const char K[] = "Hello, world!";

int g(void)
    CERASTES_ENSURES(r, r == 102)
{
  size_t n = my_strlen(K);
  (void)n;
  return K[1];  // <- here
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
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_chain.c", rule="value row read through a callee")

T("const_array_chain_vacuity", "neg", "items 9 and 11 (b)",
  "vacuity of the chain's rows: CERASTES_CHECK(false) at the end of main fails with the groups of K held by every function in the chain",
  "check at the marked line",
  """
@SL@
static const char K[] = "Hello, world!";

int g(void)
    CERASTES_ENSURES(r, r == 101)
{
  size_t n = my_strlen(K);
  CERASTES_CHECK(n == 13);
  (void)n;
  return K[1];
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
  CERASTES_CHECK(false);  // <- here
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_chain.c", rule="vacuity of holders' group rows")

T("const_array_never_called", "pos", "items 9 and 11 (b)",
  "a function that names K and that nobody calls still holds K: its body verifies against the group in its own requires (dead code included)",
  "verifies in both modes",
  """
static const int K[3] = {5, 6, 7};

int unused_reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 7)
{
  return K[i];
}

int main(void)
{
  return 0;
}
""", rule="a holder with no caller")

T("const_array_never_called_wrong", "neg", "items 9 and 11 (b)",
  "the never-called holder's wrong postcondition (r <= 6 while K[2] is 7) fails at its return: a function nobody calls is verified",
  "postcondition at the marked line",
  """
static const int K[3] = {5, 6, 7};

int unused_reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 6)
{
  return K[i];  // <- here
}

int main(void)
{
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_never_called.c", rule="")

T("const_array_no_main", "pos", "items 9 and 11 (b)",
  "a unit with no main (a library file): program_start is emitted for K, and a function that reads K holds the group from its own requires",
  "verifies in both modes",
  """
const int K[3] = {5, 6, 7};

int reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 7)
{
  return K[i];
}

int second(void)
    CERASTES_ENSURES(r, r == 6)
{
  return K[1];
}
""", rule="no entry: holders only", u="the second function (a constant-index read): in C it is folded (rule E), no holder; in C++ it is a memory read")

T("const_array_no_main_wrong", "neg", "items 9 and 11 (b)",
  "the library unit's reader with a wrong upper bound fails at its return",
  "postcondition at the marked line",
  """
const int K[3] = {5, 6, 7};

int reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 6)
{
  return K[i];  // <- here
}

int second(void)
    CERASTES_ENSURES(r, r == 6)
{
  return K[1];
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_no_main.c", rule="")

T("const_array_shared_callers", "pos", "items 9 and 11 (b)",
  "two functions that read the same K, called one after the other and in one expression: each call gives its group back, so main's group is intact",
  "verifies in both modes",
  """
static const int K[4] = {1, 2, 3, 4};

int low(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int high(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[3 - i];
}

int main(void)
{
  int a = low(0);
  int b = high(0);
  int c = low(1) + high(1);
  CERASTES_CHECK(1 <= a && a <= 4 && 1 <= b && b <= 4);
  CERASTES_CHECK(2 <= c && c <= 8);
  CERASTES_CHECK(K[0] + K[3] == 5);
  (void)a;
  (void)b;
  (void)c;
  return 0;
}
""", rule="the group exhaled and re-inhaled by each call")

T("const_array_shared_callers_wrong", "neg", "items 9 and 11 (b)",
  "two holders called in one expression: the sum claimed to be at least 3 fails (each may return 1)",
  "check at the marked line",
  """
static const int K[4] = {1, 2, 3, 4};

int low(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int high(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[3 - i];
}

int main(void)
{
  int c = low(1) + high(1);
  CERASTES_CHECK(3 <= c);  // <- here
  (void)c;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_shared_callers.c", rule="")

T("const_array_loop_calls_holder", "pos", "items 9 and 11 (b)",
  "a loop whose only memory is a call of a holder: it carries K's group (S61's ro_loop_call: a loop that only calls a holder must carry what the callee holds)",
  "verifies in both modes",
  """
static const int K[3] = {1, 5, 9};

int get(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return K[i];
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 9 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += get((size_t)i);
    i += 1;
  }
  CERASTES_CHECK(s <= 27);
  return s - s;
}
""", rule="loop carry through an expr_touches call of a holder (the loop must carry the group)")

T("const_array_loop_calls_holder_wrong", "neg", "items 9 and 11 (b)",
  "the loop invariant s <= 4 * i is not preserved (get may return 9)",
  "invariant-preserved at the marked line",
  """
static const int K[3] = {1, 5, 9};

int get(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return K[i];
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 4 * i)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += get((size_t)i);
    i += 1;
  }
  return s - s;
}
""", ["error invariant-preserved @ L{0}"], twin="tests/memory/const_array_loop_calls_holder.c", rule="")

T("const_array_two_blocks", "pos", "item 11 (b)",
  "two const arrays read in one function and checked in main: two read-only blocks are distinct unique constants (their cells never alias)",
  "verifies in both modes",
  """
static const int A[3] = {1, 2, 3};
static const int B[3] = {7, 8, 9};

int both(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 8 <= r && r <= 12)
{
  return A[i] + B[i];
}

int main(void)
{
  int v = both(1);
  CERASTES_CHECK(A[0] == 1 && B[0] == 7);
  CERASTES_CHECK(A[0] != B[0]);
  CERASTES_CHECK(8 <= v && v <= 12);
  (void)v;
  return 0;
}
""", rule="two unique GB_ blocks; both groups in one holder")

T("const_array_two_blocks_wrong", "neg", "item 11 (b)",
  "the two blocks hold their own values: A[0] == B[0] fails the check",
  "check at the marked line",
  """
static const int A[3] = {1, 2, 3};
static const int B[3] = {7, 8, 9};

int both(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 8 <= r && r <= 12)
{
  return A[i] + B[i];
}

int main(void)
{
  int v = both(1);
  CERASTES_CHECK(A[0] == B[0]);  // <- here
  (void)v;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_two_blocks.c", rule="")

T("const_array_beside_literal", "pos", "items 9 and 11 (b) (S61 (b)'s ro_alias_lit: K at write / 2 and a literal group)",
  "a const array and a string literal in one function and in main: a literal's block is unconstrained and may overlap K's in a model, so the two groups sum to at most write at a cell (no store verifies); reads of both and a string argument for each",
  "verifies in both modes",
  """
@SL@
static const char K[] = "abc";

size_t both(void)
    CERASTES_ENSURES(r, r == 5)
{
  size_t a = my_strlen(K);
  size_t b = my_strlen("xy");
  return a + b;
}

int main(void)
{
  size_t n = both();
  int c = "xy"[1];
  int k = K[1];
  CERASTES_CHECK(n == 5);
  CERASTES_CHECK(c == 121 && k == 98);
  (void)n;
  return c - c + k - k;
}
""", rule="program_start: write/2 of K beside a literal group (aliasing)")

T("const_array_beside_literal_wrong", "neg", "items 9 and 11 (b)",
  "the sum claimed to be 6 (it is 5): the postcondition fails at the return",
  "postcondition at the marked line",
  """
@SL@
static const char K[] = "abc";

size_t both(void)
    CERASTES_ENSURES(r, r == 6)
{
  size_t a = my_strlen(K);
  size_t b = my_strlen("xy");
  return a + b;  // <- here
}

int main(void)
{
  size_t n = both();
  (void)n;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_beside_literal.c", rule="")

T("const_array_beside_literal_vacuity", "neg", "items 9 and 11 (b)",
  "vacuity beside a literal (S61's ro_alias_lit_vacuity_fail): CERASTES_CHECK(false) in main after reading both fails: the two groups are satisfiable together",
  "check at the marked line",
  """
@SL@
static const char K[] = "abc";

size_t both(void)
    CERASTES_ENSURES(r, r == 5)
{
  size_t a = my_strlen(K);
  size_t b = my_strlen("xy");
  return a + b;
}

int main(void)
{
  size_t n = both();
  CERASTES_CHECK(n == 5);
  CERASTES_CHECK(false);  // <- here
  (void)n;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_beside_literal.c", rule="aliasing: the write/2 + write/(L+1) sum must stay satisfiable")

T("const_array_beside_mutable", "pos", "items 9 and 11 (b) (S61 (b)'s ro_mix_mutable)",
  "main's loop writes a mutable global array (an array place: its snapshot rows) and reads a const array (the group at write / 2, no snapshot): both are carried and K's values stay known after the loop",
  "verifies in both modes",
  """
static int g[3] = {0, 0, 0};
static const int K[3] = {1, 2, 3};

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i] = K[i] + 1;
    i += 1;
  }
  int x = g[1];
  CERASTES_CHECK(K[2] == 3);
  return x - x;
}
""", rule="main's loop: array place + read-only group side by side", u="K[2] after the loop (C: folded, no read): the C++ read is the real test of the carried group")

T("const_array_beside_mutable_wrong", "neg", "items 9 and 11 (b)",
  "K's value after the loop that writes the other array is still the initializer's: claimed 4 fails the check",
  "check at the marked line",
  """
static int g[3] = {0, 0, 0};
static const int K[3] = {1, 2, 3};

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i] = K[i] + 1;
    i += 1;
  }
  int x = g[1];
  CERASTES_CHECK(K[2] == 4);  // <- here
  return x - x;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_beside_mutable.c", rule="")

# ================================================================== contracts and invariants
T("const_array_contract", "pos", "item 11 (b) (a read of K[i] in a contract is the same read as code's)",
  "K[i] read in requires and ensures (the contract read's framing takes the held group; no __wf group) and K[0] in main's loop invariant; the holder's ensures restates the value",
  "verifies in both modes",
  """
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 4 && T[i] > 0)
    CERASTES_ENSURES(r, r == T[i] && 1 <= r && r <= 4)
{
  return T[i];
}

int main(void)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && T[0] == 3 && 0 <= s && s <= 4 * j)
  CERASTES_DECREASES(4 - j)
  while (j < 4) {
    s += get(j);
    j += 1;
  }
  CERASTES_CHECK(s <= 16);
  return s - s;
}
""", rule="contract read framing (__wf framing disjunct + pre/post tie); invariant read of K", u="the loop's invariant after the call: needs get's ensures r <= 4 (case split on T); the contract reads are the design's D1 (built by default)")

T("const_array_contract_wrong_ensures", "neg", "item 11 (b)",
  "the twin's ensures with the bound 1 <= r <= 3 (off by one: T[2] is 4) fails at the return (the body returns T[i])",
  "postcondition at the marked line",
  """
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 4 && T[i] > 0)
    CERASTES_ENSURES(r, r == T[i] && 1 <= r && r <= 3)
{
  return T[i];  // <- here
}

int main(void)
{
  int v = get(0);
  (void)v;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_contract.c", rule="contract read: the ensures value", corr="the first run (edg-backend-c4, Silicon) also reported an overflow of `T[i] + 1` in the ensures (inside the contract T[i] is any int above 0), a second error; the ensures is now the twin's with a bound one too small, which has no arithmetic: one designed error at the return")

T("const_array_contract_unbounded", "neg", "item 11 (b)",
  "requires T[i] > 0 with no bound on i: the contract's read of T[i] may be outside T: the well-formedness row of the contract fails (out-of-bounds, the contract's own text), reported at the requires clause",
  "out-of-bounds at the marked line",
  """
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(T[i] > 0)  // <- here
    CERASTES_ENSURES(r, r > 0)
{
  return T[i];
}

int main(void)
{
  int v = get(0);
  (void)v;
  return 0;
}
""", ["error out-of-bounds @ L{0}"], twin="tests/memory/const_array_contract.c", rule="the __wf framing disjunct's bound (the new out-of-bounds row of part-c2-vir 2.8)",
  u="the line (the clause) and the category (the design's new out-of-bounds row 'the contract of f reads K[i], whose index may be outside K'); the body's own read of T[i] has the same hole but the contract's __wf fails first")

T("const_array_contract_invariant_wrong", "neg", "item 11 (b)",
  "the loop invariant T[0] == 4 does not hold on entry (T[0] is 3): invariant-entry at the invariant",
  "invariant-entry at the marked line",
  """
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return T[i];
}

int main(void)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && T[0] == 4 && 0 <= s && s <= 4 * j)  // <- here
  CERASTES_DECREASES(4 - j)
  while (j < 4) {
    s += get(j);
    j += 1;
  }
  return s - s;
}
""", ["error invariant-entry @ L{0}"], twin="tests/memory/const_array_contract.c", rule="loop invariant reads K (inv_elem carried)",
  u="invariant-preserved may fire as well: T[0] == 4 is false throughout, so preservation is vacuously provable from the (false) invariant only if the invariant is assumed; the entry error alone is expected")

T("const_array_holder_loop", "pos", "item 11 (b)",
  "a holder (not main) with a loop that reads K at a variable index under an invariant that also reads K[0]: the loop carries the held group; the function's ensures restates the bound",
  "verifies in both modes",
  """
static const int K[4] = {3, 1, 4, 1};

int sum(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 16)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && K[0] == 3 && 0 <= s && s <= 4 * j)
  CERASTES_DECREASES(4 - j)
  while (j < 4) {
    s += K[j];
    j += 1;
  }
  return s;
}

int main(void)
{
  int t = sum();
  CERASTES_CHECK(0 <= t && t <= 16);
  (void)t;
  return 0;
}
""", rule="a holder's loop carries the group (RO3)")

T("const_array_holder_loop_wrong", "neg", "item 11 (b)",
  "the loop invariant s <= 3 * j fails to be preserved (K[2] is 4)",
  "invariant-preserved at the marked line",
  """
static const int K[4] = {3, 1, 4, 1};

int sum(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 16)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && K[0] == 3 && 0 <= s && s <= 3 * j)  // <- here
  CERASTES_DECREASES(4 - j)
  while (j < 4) {
    s += K[j];
    j += 1;
  }
  return s;
}

int main(void)
{
  int t = sum();
  (void)t;
  return 0;
}
""", ["error invariant-preserved @ L{0}"], twin="tests/memory/const_array_holder_loop.c", rule="")

# ================================================================== range, string and pointer-local arguments
T("const_array_range_arg", "pos", "item 11 (c)",
  "a const char array as a read range argument (chars: the sum of two cells cannot overflow): ends(K, 4) and a sub-range ends(&K[1], 3); the callee's reads_range is exhaled from half the holder's write / 2 share and given back (the callee's ensures)",
  "verifies in both modes",
  """
static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int whole(void)
    CERASTES_ENSURES(r, r == 5)
{
  return ends(K, 4);
}

int tail(void)
    CERASTES_ENSURES(r, r == 6)
{
  return ends(&K[1], 3);
}

int main(void)
{
  int a = whole();
  int b = tail();
  CERASTES_CHECK(a == 5 && b == 6);
  (void)a;
  (void)b;
  return 0;
}
""", rule="decay of K as a range argument; the lend; the callee's ensures reads the values")

T("const_array_range_arg_wrong", "neg", "item 11 (c)",
  "the sub-range ends(&K[1], 3) is 2 + 4 = 6: claimed 7 fails at the return",
  "postcondition at the marked line",
  """
static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int tail(void)
    CERASTES_ENSURES(r, r == 7)
{
  return ends(&K[1], 3);  // <- here
}

int main(void)
{
  int b = tail();
  (void)b;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_range_arg.c", rule="offset range: values from the cells")

T("const_array_range_arg_past", "neg", "item 11 (c)",
  "a count of 5 for the four-element array: the shape row fails at the call (as global_array_range_call_past.c does for a mutable global: permission at the call)",
  "permission at the marked line",
  """
static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int whole(void)
{
  return ends(K, 5);  // <- here
}

int main(void)
{
  int a = whole();
  (void)a;
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/const_array_range_arg.c", rule="range rows: offset + count <= len (off-by-one twin)")

T("const_array_range_arg_offset_past", "neg", "item 11 (c)",
  "the sub-range from &K[2] of count 3 runs one cell past the end: the range row fails at the call",
  "permission at the marked line",
  """
static const char K[4] = {1, 2, 3, 4};

int ends(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0] + p[n - 1])
{
  return p[0] + p[n - 1];
}

int tail(void)
{
  return ends(&K[2], 3);  // <- here
}

int main(void)
{
  int b = tail();
  (void)b;
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/const_array_range_arg.c", rule="range rows with an offset", u="the category of the offset-plus-count row: permission like the whole-array case (range_shape), or out-of-bounds")

T("const_array_two_sites", "pos", "item 11 (c) (S61 (b)'s ro_two_sites and ro_three_sites)",
  "one const char array K handed twice and three times in one call as read ranges (chars: the sums cannot overflow): the lend divides by the number of overlapping sites plus one (/ 3 and / 4 of write / 2), the callee gives each share back",
  "verifies in both modes",
  """
static const char K[4] = {1, 2, 3, 4};

int pair(const char *p, const char *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == p[0] + q[n - 1])
{
  return p[0] + q[n - 1];
}

int triple(const char *p, const char *q, const char *s, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && r == p[0] + q[0] + s[n - 1])
{
  return p[0] + q[0] + s[n - 1];
}

int two(void)
    CERASTES_ENSURES(r, r == 5)
{
  return pair(K, K, 4);
}

int three(void)
    CERASTES_ENSURES(r, r == 6)
{
  return triple(K, K, K, 4);
}

int main(void)
{
  int a = two();
  int b = three();
  CERASTES_CHECK(a == 5 && b == 6);
  (void)a;
  (void)b;
  return 0;
}
""", rule="lend divisors N+1 for overlapping sites of one root (the /3 and /4 rows)")

T("const_array_two_sites_wrong", "neg", "item 11 (c)",
  "three sites of one K: the sum claimed to be 7 (it is 1 + 1 + 4 = 6): the postcondition fails at the return",
  "postcondition at the marked line",
  """
static const char K[4] = {1, 2, 3, 4};

int triple(const char *p, const char *q, const char *s, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_reads_range(s, n) && r == p[0] + q[0] + s[n - 1])
{
  return p[0] + q[0] + s[n - 1];
}

int three(void)
    CERASTES_ENSURES(r, r == 7)
{
  return triple(K, K, K, 4);  // <- here
}

int main(void)
{
  int b = three();
  (void)b;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_two_sites.c", rule="")

T("const_array_string_arg", "pos", "items 6 (iii) and 11 (c)",
  "a const char array as a string argument (the whole array, and a pointer into it at a constant offset: &S[2]); the lent share is a quarter of the group's write / 2",
  "verifies in both modes",
  """
@SL@
static const char S[] = "hello";

size_t whole(void)
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen(S);
}

size_t tail(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen(&S[2]);
}

int main(void)
{
  size_t a = whole();
  size_t b = tail();
  CERASTES_CHECK(a == 5 && b == 3);
  (void)a;
  (void)b;
  return 0;
}
""", rule="string argument at offset 0 and at an offset (str_fz over K)")

T("const_array_string_arg_wrong", "neg", "items 6 (iii) and 11 (c)",
  "the tail from offset 2 of \"hello\" has 3 characters: claimed 2 fails the postcondition",
  "postcondition at the marked line",
  """
@SL@
static const char S[] = "hello";

size_t tail(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(&S[2]);  // <- here
}

int main(void)
{
  size_t b = tail();
  (void)b;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_string_arg.c", rule="offset of the string root")

T("const_array_string_arg_lend_conflict", "neg", "item 11 (c) (record 0075's mapped failing row; part-c2-vir.md 2.10)",
  "M8: a callee that holds K (it calls first(), which reads S at a variable index) receives a pointer rooted at S as a string: the caller cannot both lend a share and hold the group the callee's requires takes, so the call fails with a mapped permission row at the call (the same program with a callee that does not name K is const_array_string_arg.c)",
  "permission at the marked line",
  """
@SL@
static const char S[] = "abc";

char first(size_t k)
    CERASTES_REQUIRES(k < 4)
{
  return S[k];
}

size_t holder_len(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  char c = first(0);
  (void)c;
  return my_strlen(s);
}

int main(void)
{
  size_t n = holder_len(S);  // <- here
  (void)n;
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/const_array_string_arg.c", rule="RO6: the lend/hold row (assert false with its own map entry)",
  u="exactly one error (the assert false ends the path); the text is 'passes K to c as a range or a string, but c reads K itself'")

T("const_array_range_arg_lend_conflict", "neg", "item 11 (c) (part-c2-vir.md 2.10)",
  "M8: the same conflict for a read range: the callee holds K (it calls first()) and gets &K[0] as its range (it returns first(0) alone: a sum with the unconstrained result of first would overflow, a second error)",
  "permission at the marked line",
  """
static const char K[4] = {1, 2, 3, 4};

int first(size_t k)
    CERASTES_REQUIRES(k < 4)
{
  return K[k];
}

int holder_sum(const char *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  return first(0);
}

int main(void)
{
  int v = holder_sum(K, 4);  // <- here
  (void)v;
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/const_array_range_arg.c", rule="RO6 for a range site", u="the assert false is the only error")

T("const_array_pointer_local_string", "pos", "items 6 (iv) and 11 (c) (S61's ro_strlen_local_ok)",
  "a pointer local tied to K by its initializer (const char *p = S) passed as a string: item 6 (iv)'s tie, StrRoot::Array over GlobalAddr(S)",
  "verifies in both modes",
  """
@SL@
static const char S[] = "hello";

size_t via_local(void)
    CERASTES_ENSURES(r, r == 5)
{
  const char *p = S;
  return my_strlen(p);
}

int main(void)
{
  size_t n = via_local();
  CERASTES_CHECK(n == 5);
  (void)n;
  return 0;
}
""", rule="K2 (c): a pointer local's initializer; the tie")

T("const_array_pointer_local_string_wrong", "neg", "items 6 (iv) and 11 (c)",
  "the length through the pointer local claimed to be 4 fails the postcondition",
  "postcondition at the marked line",
  """
@SL@
static const char S[] = "hello";

size_t via_local(void)
    CERASTES_ENSURES(r, r == 4)
{
  const char *p = S;
  return my_strlen(p);  // <- here
}

int main(void)
{
  size_t n = via_local();
  (void)n;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_pointer_local_string.c", rule="")

T("const_array_pointer_local_read", "pos", "items 6 (iv) and 11 (c)",
  "a pointer local tied to K read at a constant and a variable index (p[1], p[i]): the group is held, the pointer is K's own cell address",
  "verifies in both modes",
  """
static const int K[4] = {3, 1, 4, 1};

int via_local(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == K[i])
{
  const int *p = K;
  return p[i];
}

int main(void)
{
  int v = via_local(2);
  CERASTES_CHECK(v == 4);
  (void)v;
  return 0;
}
""", rule="a read through a pointer local tied to K (K2 (c))", u="whether a read through the local (not only a string argument) is built: the VIR design's D5 accepts a pointer local; the encoder's tie is item 6 (iv)'s for string/range roots; a refusal here would be a deviation to report")

T("const_array_pointer_local_read_wrong", "neg", "items 6 (iv) and 11 (c)",
  "the read through the pointer local is K[i]: the postcondition with the bound r <= 3 (off by one: K[2] is 4) fails",
  "postcondition at the marked line",
  """
static const int K[4] = {3, 1, 4, 1};

int via_local(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, r == K[i] && r <= 3)
{
  const int *p = K;
  return p[i];  // <- here
}

int main(void)
{
  int v = via_local(2);
  (void)v;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_pointer_local_read.c", rule="", corr="the first run (edg-backend-c4, Silicon) also reported an overflow of `K[i] + 1` in the ensures, a second error; the ensures now has no arithmetic: one designed error at the return")

# ================================================================== rule E (folded reads) and local const arrays
T("const_array_fold", "pos", "item 11 (d), (f)",
  "a read at a literal constant index: the C front end folds K[c] of a const array to the initializer's cell (dik_constant: rule E: no memory read, no holder); a global, a static local, a local and a zero-rest cell; in C++ the same program reads the memory (a non-constexpr const array does not fold) and verifies as well",
  "verifies in both modes",
  """
static const int K[3] = {10, 20, 30};
static const int Z[4] = {1};

int from_global(void)
    CERASTES_ENSURES(r, r == 20)
{
  return K[1];
}

int from_static(void)
    CERASTES_ENSURES(r, r == 6)
{
  static const int T[2] = {5, 6};
  return T[1];
}

int from_local(void)
    CERASTES_ENSURES(r, r == 3)
{
  const int a[3] = {1, 2, 3};
  return a[2];
}

int from_rest(void)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[3];
}

int main(void)
{
  int x = K[0] + K[2];
  int a = from_global();
  int b = from_static();
  int c = from_local();
  int d = from_rest();
  CERASTES_CHECK(x == 40);
  CERASTES_CHECK(a + b + c + d == 29);
  (void)x;
  (void)a;
  (void)b;
  (void)c;
  (void)d;
  return 0;
}
""", rule="rule E for each array kind; the zero rest literal")

T("const_array_fold_wrong_global", "neg", "item 11 (d)",
  "the folded read of the global is 20: claimed 21 fails the postcondition at the return",
  "postcondition at the marked line",
  """
static const int K[3] = {10, 20, 30};

int from_global(void)
    CERASTES_ENSURES(r, r == 21)
{
  return K[1];  // <- here
}

int main(void)
{
  int x = from_global();
  (void)x;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_fold.c", rule="rule E: the literal is the cell's value (global)")

T("const_array_fold_wrong_static", "neg", "item 11 (d)",
  "the folded read of a static const local is 6: claimed 5 fails the postcondition",
  "postcondition at the marked line",
  """
int from_static(void)
    CERASTES_ENSURES(r, r == 5)
{
  static const int T[2] = {5, 6};
  return T[1];  // <- here
}

int main(void)
{
  int x = from_static();
  (void)x;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_fold.c", rule="rule E: static local")

T("const_array_fold_wrong_local", "neg", "items 11 (a) and (f)",
  "the folded read of a local const array is 3: claimed 2 fails the postcondition (the local registers its cells only from a static initializer)",
  "postcondition at the marked line",
  """
int from_local(void)
    CERASTES_ENSURES(r, r == 2)
{
  const int a[3] = {1, 2, 3};
  return a[2];  // <- here
}

int main(void)
{
  int x = from_local();
  (void)x;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_fold.c", rule="rule E: local const_cells")

T("const_array_fold_wrong_rest", "neg", "item 11 (d)",
  "the folded read of a zero-rest cell is 0: claimed 1 fails the postcondition",
  "postcondition at the marked line",
  """
static const int Z[4] = {1};

int from_rest(void)
    CERASTES_ENSURES(r, r == 1)
{
  return Z[3];  // <- here
}

int main(void)
{
  int x = from_rest();
  (void)x;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_fold.c", rule="rule E: zero rest")

T("const_array_local", "pos", "item 11 (a)",
  "a local const array of integers and characters with an initializer is an ordinary local array: a variable-index read in a loop, sizeof, a const char string, a const unsigned char with a zero rest; its folded reads (C) and memory reads (C++)",
  "verifies in both modes",
  """
int main(void)
{
  const int a[3] = {1, 2, 3};
  const char s[] = "abc";
  const unsigned char t[4] = {1, 2};
  int sum = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= sum && sum <= 3 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    sum += a[i];
    i += 1;
  }
  int c = s[1];
  int u = t[3];
  CERASTES_CHECK(sum <= 9 && a[1] == 2);
  CERASTES_CHECK(c == 98 && s[3] == 0 && u == 0 && t[1] == 2);
  CERASTES_CHECK(sizeof a == 3 * sizeof(int) && sizeof t == 4);
  return sum - sum + c - c + u;
}
""", rule="a local const array is an ordinary local array (no read-only block)")

T("const_array_local_wrong", "neg", "item 11 (a)",
  "the local array's zero-rest element t[3] claimed to be 1 fails the check",
  "check at the marked line",
  """
int main(void)
{
  const int a[3] = {1, 2, 3};
  const unsigned char t[4] = {1, 2};
  int u = t[3];
  CERASTES_CHECK(u == 1);  // <- here
  return a[0] - 1 + u;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_local.c", rule="")

T("const_array_local_index", "pos", "item 11 (a)",
  "a local const array read at a variable index under a bound: the bound row is the array's length, the cells the initializer's",
  "verifies in both modes",
  """
int pick(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  const int a[3] = {1, 2, 3};
  return a[i];
}

int main(void)
{
  int v = pick(2);
  CERASTES_CHECK(1 <= v && v <= 3);
  (void)v;
  return 0;
}
""", rule="local const array at a variable index")

T("const_array_local_index_wrong", "neg", "item 11 (a)",
  "the bound i <= 3 reads a[3] of the three-element local: out-of-bounds at the read",
  "out-of-bounds at the marked line",
  """
int pick(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  const int a[3] = {1, 2, 3};
  return a[i];  // <- here
}

int main(void)
{
  int v = pick(2);
  (void)v;
  return 0;
}
""", ["error out-of-bounds @ L{0}"], twin="tests/memory/const_array_local_index.c", rule="off-by-one bound of a local const array")

T("const_array_local_dynamic", "pos", "item 11 (a)",
  "a local const array whose list is not constant (a parameter's value): an ordinary local list, the cells are stores; a read of it is a memory read, never a folded one",
  "verifies in both modes",
  """
int pair(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == n + 3)
{
  const int a[2] = {n, 3};
  return a[0] + a[1];
}

int main(void)
{
  int v = pair(4);
  CERASTES_CHECK(v == 7);
  (void)v;
  return 0;
}
""", rule="local const array with a dynamic list (no const_cells: T-FOLD never applies)")

T("const_array_local_dynamic_wrong", "neg", "item 11 (a)",
  "the dynamic cell is n, not 3: r == 6 fails the postcondition",
  "postcondition at the marked line",
  """
int pair(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == 6)
{
  const int a[2] = {n, 3};
  return a[0] + a[1];  // <- here
}

int main(void)
{
  int v = pair(4);
  (void)v;
  return 0;
}
""", ["error postcondition @ L{0}"], twin="tests/memory/const_array_local_dynamic.c", rule="")

T("const_array_local_range", "pos", "item 11 (a)",
  "a local const int array handed to a reads_range parameter (last: one read, no sum of unconstrained ints) and a const char local to a string parameter: ordinary local arrays, the existing lend",
  "verifies in both modes",
  """
@SL@
int last(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[n - 1])
{
  return p[n - 1];
}

int main(void)
{
  const int a[4] = {1, 2, 3, 4};
  const char s[] = "abc";
  int e = last(a, 4);
  size_t n = my_strlen(s);
  CERASTES_CHECK(e == 4 && n == 3);
  (void)e;
  (void)n;
  return 0;
}
""", rule="local const array decays like any local array")

T("const_array_local_range_wrong", "neg", "item 11 (a)",
  "the string local \"abc\" has length 3: claimed 4 fails the check",
  "check at the marked line",
  """
@SL@
int main(void)
{
  const char s[] = "abc";
  size_t n = my_strlen(s);
  CERASTES_CHECK(n == 4);  // <- here
  (void)n;
  return 0;
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_local_range.c", rule="")

# ================================================================== a 64-element table (S61's scale)
vals64 = ", ".join(str((i * 7) % 61 + 1) for i in range(64))
T("const_array_long_64", "pos", "items 11 (b) and 18",
  "a 64-element table (the scale of S61 (b)'s ro_table_64: about 6 s with three holders), looked up at a variable index and checked at its last cell; no size limit",
  "verifies in both modes",
  """
static const int T[64] = {VALS};

int get(size_t i)
    CERASTES_REQUIRES(i < 64)
    CERASTES_ENSURES(r, 1 <= r && r <= 61)
{
  return T[i];
}

int main(void)
{
  int v = get(63);
  CERASTES_CHECK(1 <= v && v <= 61);
  CERASTES_CHECK(T[63] == LAST);
  (void)v;
  return 0;
}
""".replace("VALS", vals64).replace("LAST", str((63 * 7) % 61 + 1)), rule="one value row per element at scale")

T("const_array_long_64_wrong", "neg", "items 11 (b) and 18",
  "the last cell of the 64-element table claimed to be one more: the check fails",
  "check at the marked line",
  """
static const int T[64] = {VALS};

int get(size_t i)
    CERASTES_REQUIRES(i < 64)
    CERASTES_ENSURES(r, 1 <= r && r <= 61)
{
  return T[i];
}

int main(void)
{
  int v = get(63);
  CERASTES_CHECK(T[63] == LAST);  // <- here
  (void)v;
  return 0;
}
""".replace("VALS", vals64).replace("LAST", str((63 * 7) % 61 + 2)), ["error check @ L{0}"], twin="tests/memory/const_array_long_64.c", rule="the last value row")
