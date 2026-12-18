from lib import *

def R(name, item, pins, prereg, body, expects, twin, mode=BOTH, rule="", u="", cnote=None, ext=".c", includes=None, corr=""):
    T(name, "neg", item, pins, prereg, body, expects, twin=twin, mode=mode, rule=rule, u=u, cnote=cnote, ext=ext,
      includes=includes, native=False, corr=corr)

TW = "tests/memory/const_array_global_int.c"

# ================================================================== the element and declaration gates (S15 pins; the text names its home)
R("const_array_reject_bool", "item 11 (a) (D1)",
  "S15: a const array of bool is refused (the elements of a read-only block are integers or characters; the value rows have no bool cell text)",
  "rejected cerastes-unsupported_type at the declaration",
  """
static const bool B[2] = {true, false};  // <- here
""", ["rejected cerastes-unsupported_type @ L{0}", "frontend-warning declared_but_not_referenced @ L{0}"], TW, rule="const_array_gate row 6 (bool)")

R("const_array_reject_enum", "item 11 (a) (D1)",
  "S15: a const array of an enumeration is refused (elements are integers or characters)",
  "rejected cerastes-unsupported_type at the declaration",
  """
enum E { X, Y };
static const enum E T[2] = {X, Y};  // <- here
""", ["rejected cerastes-unsupported_type @ L{0}", "frontend-warning declared_but_not_referenced @ L{0}"], TW, rule="const_array_gate row 6 (enumeration)")

R("const_array_reject_struct_elem", "item 11 (a)",
  "S15: a const array of structures is refused",
  "rejected cerastes-unsupported_type at the declaration",
  """
struct P {
  int a;
};
static const struct P Q[2] = {{1}, {2}};  // <- here
""", ["rejected cerastes-unsupported_type @ L{0}", "frontend-warning declared_but_not_referenced @ L{0}"], TW, rule="const_array_gate row 4")

R("const_array_reject_pointer_elem", "item 11 (a)",
  "S15: a const array of pointers (const char *const names[2]: its elements would be addresses) is refused",
  "rejected cerastes-unsupported_type at the declaration",
  """
static const char *const names[2] = {"a", "b"};  // <- here
""", ["rejected cerastes-unsupported_type @ L{0}", "frontend-warning declared_but_not_referenced @ L{0}"], TW, rule="const_array_gate row 5")

R("const_array_reject_matrix", "item 11 (a)",
  "S15, ruling 352: a const array of arrays (a matrix) is refused",
  "rejected cerastes-unsupported_type at the declaration",
  """
static const int M[2][2] = {{1, 2}, {3, 4}};  // <- here
""", ["rejected cerastes-unsupported_type @ L{0}", "frontend-warning declared_but_not_referenced @ L{0}"], TW, rule="const_array_gate row 3")

R("const_array_reject_typedef", "item 11 (a)",
  "S15: a const array reached through a typedef (write the array declarator) is refused; the typedef itself is the const array type",
  "rejected at the typedef (unsupported_declaration) and at the variable (unsupported_type), as the frozen C1 refuses them",
  """
typedef const int T3[3];  // <- here
static T3 K = {1, 2, 3};  // <- here
""", ["rejected cerastes-unsupported_declaration @ L{0}", "rejected cerastes-unsupported_type @ L{1}", "frontend-warning declared_but_not_referenced @ L{1}"], TW, rule="const_array_gate row 1; array_type_reason",
  u="calibrated on the frozen C1 (both errors, both modes); C2's design keeps the typedef's refusal (array_type_reason with const_ok false) and row 1 for the variable")

R("const_array_reject_no_initializer", "item 11 (a)",
  "S15: a const array without an initializer is refused (a read-only block is built from its list or string)",
  "rejected cerastes-unsupported_declaration at the declaration",
  """
static const int Z[3];  // <- here
""", ["rejected cerastes-unsupported_declaration @ L{0}", "frontend-warning declared_but_not_referenced @ L{0}"], TW, mode="c23", cnote="c-only: a const object without an initializer is an error in C++ (#257)", rule="const_array_gate row 7",
  u="the tag: the design (row 7) says unsupported_declaration; the frozen C1 prints unsupported_type at this line (its const array refusal)")

R("const_array_reject_volatile", "item 11 (a)",
  "M8: a const volatile element type is refused by the volatile row (row 0 of the gate, first, unchanged)",
  "rejected cerastes-unsupported_type at the declaration",
  """
const volatile int V[2] = {1, 2};  // <- here
""", ["rejected cerastes-unsupported_type @ L{0}"], TW, rule="const_array_gate row 0 (volatile) with const",
  corr="the first run's header check wanted both modes (`mode: c23, c++20`) or a c-only reason; the same refusal at the same line holds in C++ (probed on frozen/c2b: unsupported_type at the declaration, no other diagnostic), so the pin runs in both modes")

# ================================================================== K's address
R("const_array_reject_address_of", "item 11 (c)",
  "S15: &K of a const array (a pointer to an array) is refused: K and &K[i] are accepted (record 0075 item 11 (c))",
  "rejected cerastes-unsupported_expression at the address-of",
  """
static const int K[3] = {1, 2, 3};

int f(void)
{
  (void)&K;  // <- here
  return K[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="5.1: &K (new S15 text)")

R("const_array_reject_owns_atom", "item 11 (c)",
  "S15: an owns atom on a const array is refused (item 9's implicit read group is the only atom a read-only block has)",
  "rejected cerastes-unsupported_annotation at the clause",
  """
static const int K[3] = {1, 2, 3};

int f(void)
    CERASTES_REQUIRES(cerastes_owns(K))  // <- here
{
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="5.1 row A (K4)")

R("const_array_reject_reads_atom", "item 11 (c)",
  "S15: a reads atom on a const array is refused (the group is implicit)",
  "rejected cerastes-unsupported_annotation at the clause",
  """
static const int K[3] = {1, 2, 3};

int f(void)
    CERASTES_REQUIRES(cerastes_reads(K))  // <- here
{
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="5.1 row A (K4)")

R("const_array_reject_owns_range_param", "item 11 (c)",
  "a callee that would own a range of const ints is refused where it is declared (the existing rule, 0040 item 2 and 0060 item 3: a const pointee takes reads_range); so no owning parameter can receive K",
  "rejected cerastes-unsupported_annotation at the clause",
  """
void clear(const int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))  // <- here
{
  (void)p;
  (void)n;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="K5's front line (calibrated on the frozen C1: independent of K)")

R("const_array_reject_ptr_global_init", "item 11 (c)",
  "S15: K as a global pointer's initial value (const int *gp = K;) is refused: the pointer would be read back from memory, where no holder knows what it points to",
  "rejected cerastes-unsupported_expression at the initializer",
  """
static const int K[3] = {1, 2, 3};
static const int *gp = K;  // <- here

int f(void)
{
  return gp == 0 ? K[0] : 1;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="3.4 address_target / K12",
  u="the tag (the design: unsupported_expression; a global pointer's address_target may use unsupported_declaration as the sibling pins do: global_array_reject_decay_forms.c) and the line")

R("const_array_reject_struct_member_init", "item 11 (c)",
  "S15: K stored in a global structure's pointer member by an initializer is refused (the pointer is read back from memory)",
  "rejected at the initializer",
  """
static const int K[3] = {1, 2, 3};
struct S {
  const int *p;
};
static struct S s = {K};  // <- here

int f(void)
{
  return s.p == 0 ? K[0] : 1;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="3.4 / K12 (a member)",
  u="tag and line as the previous pin")

R("const_array_reject_return_decay", "item 11 (c)",
  "M8: return K (a pointer to K returned: no holder reads it back) is refused",
  "rejected cerastes-unsupported_expression at the return",
  """
static const int K[3] = {1, 2, 3};

const int *get(void)
{
  return K;  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="K2: Return",
  u="who refuses it (the encoder or check_program) and with what tag: the design's section 5.1 row for pointer-valued uses does not say; the record says refused")

R("const_array_reject_compare_decay", "item 11 (c)",
  "M8: K == p (K's address compared) is refused",
  "rejected cerastes-unsupported_expression at the comparison",
  """
static const int K[3] = {1, 2, 3};

int same(const int *p)
{
  return p == K;  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="K2: comparison",
  u="as the previous pin")

# ================================================================== annotations that stay M8
R("const_array_reject_pure", "item 11 (c), item 9",
  "M8: a pure function that reads K is refused (its body is a specification: a read-only block needs a holder, item 9)",
  "rejected cerastes-unsupported_expression at the read",
  """
const int K[3] = {1, 2, 3};

CERASTES_PURE int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  return K[i];  // <- here
}

int main(void)
{
  return 0;
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="3.5 spec_scan_expr (K6)",
  u="the tag and line are the mutable global's (calibrated on the frozen C1: 'a pure or predicate function that reads or writes a global variable'); the text is new")

R("const_array_reject_old", "item 11 (b)",
  "M8: old(K[i]) is refused (K is never written, so old(K[i]) == K[i]: M8 until a test needs it)",
  "rejected cerastes-unsupported_annotation at the clause",
  """
static const int K[3] = {1, 2, 3};

int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == cerastes_old(K[i]))  // <- here
{
  return K[i];
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="K7 (old)",
  u="the encoder's design 5.1 says old(K[i]) is accepted ('the value never changes'), the VIR's K7 and record item 11 (b) say refused: the record wins; if the encoder accepts it, the pin is wrong")

R("const_array_reject_main_contract", "item 11 (b), item 9",
  "M8: main's contract that names K is refused (main holds K from program_start, not from its contract)",
  "rejected cerastes-unsupported_annotation at the clause",
  """
static const int K[3] = {1, 2, 3};

int main(void)
    CERASTES_ENSURES(r, r >= 0 && K[r] > 0)  // <- here
{
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="K9",
  u="the tag (an entry's contract naming a global is refused today for the same reason? calibrate), line")

R("const_array_reject_bodyless", "item 11 (b), item 9",
  "M8: a function with no body whose contract names K is refused (a trusted contract would read cells it holds nothing of)",
  "rejected cerastes-unsupported_annotation at the clause",
  """
static const int K[3] = {1, 2, 3};

int peek(int i)
    CERASTES_REQUIRES(0 <= i && i < 3 && K[i] > 0);  // <- here

int main(void)
{
  int v = peek(1);
  return v - v + K[0] - 1;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="K8", u="tag and line",
  corr="the first run (edg-backend-c4) refused nothing: peek was never called, and a bodyless declaration's contract is read only at a call; main now calls peek(1), the clause stays at the same line")

R("const_array_reject_decreases", "item 11 (b)",
  "M8: a read of K in a function's decreases is refused",
  "rejected cerastes-unsupported_annotation at the clause",
  """
static const int K[3] = {1, 2, 3};

int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_DECREASES(K[i])  // <- here
{
  return i;
}

int main(void)
{
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="K7 (decreases)", u="tag and line (a function's decreases on a non-recursive function may itself be refused first)")

R("const_array_reject_quantifier", "item 11 (b)",
  "M8: K as an argument of cerastes_forall (a quantifier over a read-only block) is refused",
  "rejected cerastes-unsupported_annotation at the check",
  """
static const int K[3] = {1, 2, 3};

CERASTES_PURE bool positive(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int main(void)
{
  CERASTES_CHECK(cerastes_forall(positive, K, 3));  // <- here
  return K[0] - 1;
}
""", ["rejected cerastes-unsupported_annotation @ L{0}"], TW, rule="K7 (quantifier / pure application)", u="tag (unsupported_annotation or unsupported_expression) and line")

# ================================================================== byte-range, casts, writes
R("const_array_reject_memcpy_source", "item 11 (g) (D3)",
  "M8: memcpy from a const array is not built (a byte-range routine's source is a pointer to plain char converted to void *; the folded decay is not peeled: the same refusal as for a mutable global array)",
  "rejected cerastes-byte_range at the argument",
  """
#include <string.h>
static const char K[4] = "abc";

int main(void)
{
  char d[4];
  memcpy(d, K, 4);  // <- here
  return d[0];
}
""", ["rejected cerastes-byte_range @ L{0}"], TW, rule="D3: byte_argument",
  u="the line number (the includes are placed before this body's first line by the header block: the marker line is exact); the tag is the mutable analog's on the frozen C1", includes=["<cerastes.h>", "<stddef.h>"])

R("const_array_reject_cast_away_c", "item 11 (c)",
  "a cast of K's address to a non-const pointer is refused (the pointer conversion rule 24459: a conversion to or from a pointer type); C-style cast, both modes",
  "rejected cerastes-unsupported_expression at the cast",
  """
static const int K[3] = {1, 2, 3};

int f(void)
{
  int *p = (int *)K;  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="cast-away family (probe b3)")

R("const_array_reject_cast_to_integer", "item 11 (c)",
  "K's address converted to an integer ((long)K): refused as every pointer-to-integer conversion is",
  "rejected cerastes-unsupported_expression at the cast",
  """
static const int K[3] = {1, 2, 3};

long f(void)
{
  return (long)K;  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="cast-away family (uintptr round trip, c4)",
  u="the tag: (long)\"abc\" is pinned reject_string_constant.c; a pointer-to-integer conversion's tag on the frozen C1 for a mutable array decays differently")

R("const_array_reject_const_cast", "item 11 (c)",
  "C++: const_cast<int *>(K) is refused",
  "rejected cerastes-unsupported_expression at the cast",
  """
static const int K[3] = {1, 2, 3};

int f()
{
  int *p = const_cast<int *>(K);  // <- here
  return p[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, mode="c++20", ext=".cpp", rule="cast-away family (probe c1)")

R("const_array_reject_const_cast_store", "item 11 (c)",
  "C++: a store through const_cast<int &>(K[0]) is refused (an assignment to anything but a local variable): the lvalue cast does not reach a store",
  "rejected cerastes-unsupported_expression at the assignment",
  """
static const int K[3] = {1, 2, 3};

int f()
{
  const_cast<int &>(K[0]) = 5;  // <- here
  return K[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, mode="c++20", ext=".cpp", rule="cast-away family (probe c1.cpp)")

R("const_array_reject_free_cast", "item 11 (c)",
  "free((void *)K): refused (free of a pointer to a const object, decision 0047 item 2)",
  "rejected cerastes-unsupported_expression at the call",
  """
#include <stdlib.h>
static const int K[3] = {1, 2, 3};

int main(void)
{
  free((void *)K);  // <- here
  return K[0];
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, rule="probe c5: free of a const pointee", includes=["<cerastes.h>", "<stddef.h>"],
  u="the cast (void *)K may be refused first as a pointer conversion (same tag, same line: unsupported_expression)")

# ================================================================== writes: the front end's errors (the verified twin reads)
R("const_array_reject_write_global", "item 11 (b)",
  "a store to a const array's element is the front end's error #137 (expression must be a modifiable lvalue): no store reaches the encoder",
  "rejected expr_not_a_modifiable_lvalue at the store",
  """
static const int K[3] = {1, 2, 3};

int main(void)
{
  K[0] = 5;  // <- here
  return K[1];
}
""", ["rejected expr_not_a_modifiable_lvalue @ L{0}"], TW, rule="K3 (never reached): the write family")

R("const_array_reject_write_static_local", "item 11 (b)",
  "the same for a static const local array",
  "rejected expr_not_a_modifiable_lvalue at the store",
  """
int f(void)
{
  static const int T[3] = {1, 2, 3};
  T[1] += 2;  // <- here
  return T[0];
}
""", ["rejected expr_not_a_modifiable_lvalue @ L{0}"], TW, rule="K3 (never reached)")

R("const_array_reject_write_local", "item 11 (a)",
  "a write to a local const array is the front end's error too (a local const array is ordinary storage, but const)",
  "rejected expr_not_a_modifiable_lvalue at the store",
  """
int f(void)
{
  const int a[3] = {1, 2, 3};
  a[0]++;  // <- here
  return a[1];
}
""", ["rejected expr_not_a_modifiable_lvalue @ L{0}"], "tests/memory/const_array_local.c", rule="item 11 (a): a write is the front end's error")

R("const_array_reject_memset_into", "item 11 (c)",
  "memset into a const array: the front end's #167 (argument of type const int * incompatible with void *): no byte-range call reaches the encoder",
  "rejected incompatible_param at the call",
  """
#include <string.h>
static const int K[3] = {1, 2, 3};

int main(void)
{
  memset(K, 0, 12);  // <- here
  return K[0];
}
""", ["rejected incompatible_param @ L{0}"], TW, rule="memset/strcpy into K", includes=["<cerastes.h>", "<stddef.h>"],
  )

R("const_array_reject_strcpy_into", "item 11 (c)",
  "strcpy into a const char array: the front end's error for passing const char * to char * (no cerastes row is reached)",
  "rejected (the front end's diagnostic) at the call",
  """
#include <string.h>
static const char K[4] = "abc";

int main(void)
{
  strcpy(K, "ab");  // <- here
  return K[0];
}
""", ["rejected incompatible_param @ L{0}"], TW, rule="memset/strcpy into K", includes=["<cerastes.h>", "<stddef.h>"])

# ================================================================== initializers and forms
R("const_array_reject_string_file", "item 11 (b), item 2",
  "a const char array initialized from __FILE__ (a fact of cerastes's own run, not of the program): refused with Part A's text, as for a mutable array",
  "rejected cerastes-unsupported_declaration at the declaration",
  """
static const char F[] = __FILE__;  // <- here
""", ["rejected cerastes-unsupported_declaration @ L{0}", "frontend-warning declared_but_not_referenced @ L{0}"], "tests/memory/const_array_global_string_macro.c", rule="string initializer (item 2's rule, C1's predicate)",
  u="the tag: Part A's text for a mutable char array initialized from __FILE__ is unsupported_declaration (a_file analog on the frozen C1); the frozen C1 refuses this const array first with unsupported_type")

R("const_array_reject_extern", "item 11 (b)",
  "M8: extern const int K[3]; with no definition in the unit (a read-only block with unknown values has no rows)",
  "rejected cerastes-unsupported_declaration at the declaration",
  """
extern const int K[3];  // <- here

int f(void)
{
  return K[0];
}
""", ["rejected cerastes-unsupported_declaration @ L{0}"], TW, mode="c23", cnote="c-only: in C++ a const extern declaration is the same refusal; kept to C for one text", rule="make_global's 'defined in another translation unit'",
  u="the tag and line")

R("const_array_reject_fold_pointer", "item 11 (d)",
  "C only: *(K + 1) is the front end's folded read of a const array in a pointer form: refused (rule E covers only K[c]); in C++ the same expression is an ordinary pointer-arithmetic read, so the pin is C only",
  "rejected cerastes-unsupported_expression at the read",
  """
static const int K[3] = {1, 2, 3};

int f(void)
{
  return *(K + 1);  // <- here
}
""", ["rejected cerastes-unsupported_expression @ L{0}"], TW, mode="c23", cnote="c-only: the C front end folds the pointer form; C++ does not fold a non-constexpr const array", rule="rule E / T-FOLD (5.2)",
  u="whether the C front end folds *(K + 1) at all (design: yes, 'a pointer form under a folded constant'): if it does not fold, the read verifies and this pin is wrong")
