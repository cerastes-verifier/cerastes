from lib import *
from t_r import R, TW

AUD = "Audit C2's should-fix"

T("const_array_lend_nonmain_noreturn_wrong", "neg", "item 11 (c) and item 9 (" + AUD + " 3, probe e04_lend_nonmain_noreturn.c)",
  "a holder other than main (f holds K because it lends it) calls a callee that takes reads_range in its requires and does not give it back: f cannot give back its share of K, and the mapped row says so at f's return (Silicon's group row on the postcondition, not an internal error)",
  "permission at f's return, the row's own text: `f` does not give back the share of the read-only array `K` it holds",
  """
static const int K[4] = {1, 2, 3, 4};

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
{
  return p[0];
}

int f(void)
{
  return peek(K);  // <- here
}

int main(void)
{
  int v = f();
  (void)v;
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/const_array_range_arg.c", rule="the mapped row of a holder's group on its ensures (lower.cpp's group rows)")

T("const_array_lend_noreturn_share_wrong", "neg", "item 11 (c) and item 9 (" + AUD + " 3, probe c15_lend_noreturn_share.c)",
  "main lends K to a callee that takes reads_range in its requires and does not give it back, then calls a holder: the holder's call needs the share the first callee may have kept, and the mapped row says so at that call",
  "permission at the call of first, the row's own text: the call of `first` needs the share of the read-only array `K` that `main` holds, but a callee may have kept part of it",
  """
static const int K[4] = {1, 2, 3, 4};

int peek(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4))
{
  return p[0];
}

int first(size_t k)
    CERASTES_REQUIRES(k < 4)
{
  return K[k];
}

int main(void)
{
  int a = peek(K);
  int b = first(1);  // <- here
  CERASTES_CHECK(a == 1 && b == 2);
  return 0;
}
""", ["error permission @ L{0}"], twin="tests/memory/const_array_range_arg.c", rule="the mapped row of a call's need of the group's share")

T("const_array_alias_dead_branch", "pos", "item 11 (e) (" + AUD + " 4, probe g02_alias_vacuous.c)",
  "a named object is never a literal's array (record 0075 item 11 (e): the distinctness of K's block and a literal's holds in C and C++): a branch that needs a pointer to the literal equal to a pointer to K runs in no conforming execution, so a check(0) in it verifies (the branch is dead, not the program false). The branch here also needs s, a reads_range parameter, equal to the literal's pointer. The twin has the same check(0) outside the branch",
  "verifies in both modes (the audit's probe g02 verified it)",
  """
static const char K[4] = "abc";

int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(s, 4) && r == 0)
{
  const char *p = "abc";
  const char *q = K;
  if (p == q && s == p) {
    CERASTES_CHECK(0);
  }
  return 0;
}

int main(void)
{
  char buf[4] = "abc";
  return f(buf);
}
""", rule="distinctness of K's block and a literal's: a dead branch is vacuous")

T("const_array_alias_dead_branch_outside", "neg", "item 11 (e) (" + AUD + " 4)",
  "the same check(0) outside the branch fails: the dead-branch twin's verdict rests on the branch, not on the check",
  "check at the marked line",
  """
static const char K[4] = "abc";

int f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(s, 4) && r == 0)
{
  const char *p = "abc";
  const char *q = K;
  if (p == q && s == p) {
    return 1;
  }
  CERASTES_CHECK(0);  // <- here
  return 0;
}

int main(void)
{
  char buf[4] = "abc";
  return f(buf);
}
""", ["error check @ L{0}"], twin="tests/memory/const_array_alias_dead_branch.c", rule="")

R("const_array_reject_fold_index_expr", "item 11 (d) (" + AUD + " 5, probe j01_idx.c)",
  "C only: K[1 + 1], an index that is a constant expression but not one literal, is folded by the C front end and refused by rule E (it names only a single literal constant); fail closed, no read of the cell by rule E. In C++ the same read is an ordinary memory read and verifies",
  "rejected cerastes-unsupported_expression at the read",
  """
static const int T[4] = {3, 1, 4, 1};

int main(void)
{
  int a = T[1 + 1];  // <- here
  return a - a;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], "tests/memory/const_array_fold.c", mode="c23",
  cnote="c-only: the C front end folds a constant-expression index of a const array; in C++ a non-constexpr const array does not fold and the read is ordinary", rule="rule E: a constant index that is not a single literal (encode.cpp)")

R("const_array_reject_fold_index_macro", "item 11 (d) (" + AUD + " 5, probe j0*_idx.c)",
  "C only: T[N - 1] with a macro N (the common spelling of a last-element read): a constant expression, not one literal, refused by rule E like T[1 + 1]",
  "rejected cerastes-unsupported_expression at the read",
  """
#define N 4
static const int T[4] = {3, 1, 4, 1};

int main(void)
{
  int a = T[N - 1];  // <- here
  return a - a;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], "tests/memory/const_array_fold.c", mode="c23",
  cnote="c-only: the C front end folds a constant-expression index of a const array; in C++ a non-constexpr const array does not fold and the read is ordinary", rule="rule E: a constant index that is not a single literal (encode.cpp)")

R("const_array_reject_ptr_local_address", "item 11 (c) (K2) (" + AUD + " 6, probes m01_addr_taken_init.c, m02)",
  "M8: a pointer local tied to K by its initializer whose address is taken (const int **pp = &p): the local could then be changed through pp, so the tie is not kept; refused at the local's initializer, unsupported_expression, by the encoder's own text (a pointer local whose address is taken, tied to the `const` array `K`: M8, record 0075 item 11)",
  "rejected cerastes-unsupported_expression at the pointer local's initializer (where the encoder registers the tie and sees the address taken)",
  """
static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  const int *p = K;  // <- here
  const int **pp = &p;
  const int *q = *pp;
  int v = q[1];
  CERASTES_CHECK(v == 3);
  return v - v;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="K2 backstop (a pointer local's init whose address is taken)")

# ---------------------------------------------------------------- owed twins of the C2 mutation lane (report 6): the contract read's bound row (V115)
def _cr(name, req, pins, prereg, why):
    T(name, "neg", "item 11 (b) (the mutation lane of C2: the contract read's out-of-bounds row)", pins, prereg,
      """
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(%s)  // <- here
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
""" % req, ["error out-of-bounds @ L{0}"], twin="tests/memory/const_array_contract.c", rule=why)

_cr("const_array_contract_no_upper_wrong", "0 <= i && T[i] > 0",
    "requires 0 <= i && T[i] > 0: the contract's read has a lower bound and no upper bound: the well-formedness row's upper conjunct (offset < 4) alone fails; kills the mutant that drops that conjunct (const_array_contract_unbounded.c fails by both bounds and cannot)",
    "out-of-bounds at the marked line", "the contract read's upper bound conjunct")
_cr("const_array_contract_upper_off_by_one_wrong", "0 <= i && i <= 4 && T[i] > 0",
    "requires 0 <= i && i <= 4 && T[i] > 0: i == 4 names the cell after the array: the row's upper bound (offset < 4) fails at exactly the one-past index; kills the mutant that raises that bound by one",
    "out-of-bounds at the marked line", "the contract read's upper bound off by one")
_cr("const_array_contract_lower_off_by_one_wrong", "-1 <= i && i < 4 && T[i] > 0",
    "requires -1 <= i && i < 4 && T[i] > 0: i == -1 names the cell before the array: the row's lower bound (0 <= offset) fails at exactly -1; kills the mutant that raises that bound by one",
    "out-of-bounds at the marked line", "the contract read's lower bound off by one")
