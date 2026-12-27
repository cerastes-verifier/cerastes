// expect: error postcondition @ L21
// expect: error postcondition @ L24
// expect: error postcondition @ L27
// expect: error postcondition @ L28
// expect: error postcondition @ L33
// expect: error postcondition @ L38
// expect: error postcondition @ L42
// expect: error postcondition @ L43
// expect: error postcondition @ L44
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 C1 (a) to (f) and C3 (i) to (iii) (counsel 2, answer 2): the value that each clause accepts is the compilers' value, so a claim of another one is false. The clause stands behind each mark
#include <cerastes.h>

enum { W = 2 * 8 };
enum class Fixed : unsigned char { R = 1 };
enum class E { a, b };
struct S { int x; int y; };
struct P { int* p; };

// (a) the enumerator form of the plan
int from_a_written_enumerator() CERASTES_ENSURES(r, r == 16) { constexpr int x = W + 1; return x; }  // <- (a)

// (b)
int a_fixed_type() CERASTES_ENSURES(r, r == 0) { Fixed f = Fixed::R; return static_cast<int>(f); }  // <- (f)

// (b) a literal carried to another integer type, and (d) an enumerator without `=`, whose value cerastes computes
long a_long() CERASTES_ENSURES(r, r == 4) { long x = 3; return x; }  // <- (b)
int a_next_enumerator() CERASTES_ENSURES(r, r == 0) { E e = E::b; return static_cast<int>(e); }  // <- (d)

// (c) `int{}`, `E{}`, `{}` of a class, a `nullptr`, `int{}` as a `case` label and `P{}` returned (`int()` as a value is refused by the encoder before and after)
int zero_label(int n) CERASTES_REQUIRES(n == 0) CERASTES_ENSURES(r, r == 1) { switch (n) { case int{}: return 1; default: return 0; } }
P no_pointer() CERASTES_ENSURES(r, r.p == nullptr) { return P{}; }
int zeros() CERASTES_ENSURES(r, r == 1) { int a = int{}; E e = E{}; P p {}; int* q = nullptr; return a + static_cast<int>(e) + (p.p == q ? 0 : 1); }  // <- (c)

// (e) a temporary `S{1, 2}` in each place: a member read, an argument, an initialization, an assignment, a returned value
int get(S s) CERASTES_REQUIRES(0 <= s.x && s.x <= 100 && 0 <= s.y && s.y <= 100) CERASTES_ENSURES(r, r == s.x + s.y) { return s.x + s.y; }
S make() CERASTES_ENSURES(r, r.x == 5 && r.y == 6) { return S{5, 6}; }
int temporaries() CERASTES_ENSURES(r, r == 25) { int a = S{3, 4}.y; int b = get(S{8, 9}); S t = S{0, 0}; t = S{1, 2}; return a + b + t.x + t.y; }  // <- (e)
int a_constexpr_member() CERASTES_ENSURES(r, r == 3) { constexpr S s {1, 2}; return get(s); }

// C3 (i) to (iii)
int arrays_without_a_count() CERASTES_ENSURES(r, r == 6) { [[maybe_unused]] int a[] = {1, 2, 3}; [[maybe_unused]] char s[] = "abc"; return static_cast<int>(sizeof a / sizeof a[0]) + static_cast<int>(sizeof s); }  // <- C3 (i)
int over_the_variable() CERASTES_ENSURES(r, r == 2) { [[maybe_unused]] int a[] = {1, 2, 3}; [[maybe_unused]] char t[sizeof a / sizeof a[0]] = {}; return static_cast<int>(sizeof t); }  // <- C3 (iii)
int over_a_written_string() CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] char a[sizeof "ab"] = {}; return static_cast<int>(sizeof a); }  // <- C3 (ii)
