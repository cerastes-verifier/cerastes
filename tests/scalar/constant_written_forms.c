// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C1 (a) to (f) and C3 (i) to (v): the ordinary programs that must keep verifying: each constant with a positive sign
// Pre-registered from record 0084 (C1, C3) before half B's encoder exists
#include <assert.h>
#include <stdint.h>
#include <cerastes.h>

#define SIXTEEN (16)

enum { W = 2 * 8 };
enum Color { RED, GREEN, BLUE };
enum Fixed : unsigned char { FIRST = 1 };
enum Wide : long long { BIG = 2147483647u };
enum Low : signed char { MINUS = '\x7f' };
struct S { int x; int y; };

// (a) an expression behind the constant: an enumerator written as a product, read again in an initializer
int from_a_written_enumerator(void) CERASTES_ENSURES(r, r == 17) { int x = W + 1; return x; }

// (b) a literal behind a macro's parentheses, as a bound and as a `case` label; `long x = 3;` (the carry of a literal to another integer type)
int sixteen_as_a_bound(void) CERASTES_ENSURES(r, r == 16) { [[maybe_unused]] int a[SIXTEEN] = {0}; return (int)(sizeof a / sizeof a[0]); }
int sixteen_as_a_label(int n)
    CERASTES_REQUIRES(n == 16)
    CERASTES_ENSURES(r, r == 1)
{ switch (n) { case SIXTEEN: return 1; default: return 0; } }
long a_long(void) CERASTES_ENSURES(r, r == 3) { long x = 3; return x; }
int the_largest_byte(void) CERASTES_ENSURES(r, r == 127) { int x = INT8_MAX; return x; }

// (c) a zero of the front end's own
int empty_braces(void) CERASTES_ENSURES(r, r == 0) { int s = {}; int a[2] = {}; return s + a[1]; }

// (d), (f) enumerators without and with `=` as a whole initializer, as an element and as a `case` label; a fixed underlying type
int whole_initializer(void) CERASTES_ENSURES(r, r == 1) { enum Color c = GREEN; return (int)c; }
int an_element(void) CERASTES_ENSURES(r, r == 2) { int a[3] = {RED, GREEN, BLUE}; return a[2]; }
int a_label(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{ switch (n) { case GREEN: return 1; default: return 0; } }
int a_fixed_type(void) CERASTES_ENSURES(r, r == 1) { enum Fixed f = FIRST; return (int)f; }
int a_carried_wide(void) CERASTES_ENSURES(r, r == 1) { long long v = BIG; return v == 2147483647u; }
int a_carried_unsigned(void) CERASTES_ENSURES(r, r == 1) { long long v = 4294967295u; return v == 4294967295u; }
int a_carried_char(void) CERASTES_ENSURES(r, r == 127) { int v = MINUS; return v; }

// (e) a written braced list, a compound literal read, passed, assigned and returned
int get(struct S s) CERASTES_REQUIRES(0 <= s.x && s.x <= 100 && 0 <= s.y && s.y <= 100) CERASTES_ENSURES(r, r == s.x + s.y) { return s.x + s.y; }
struct S make(void) CERASTES_ENSURES(r, r.x == 5 && r.y == 6) { return (struct S){5, 6}; }
int temporaries(void) CERASTES_ENSURES(r, r == 24) { int a = (struct S){3, 4}.y; int b = get((struct S){8, 9}); struct S t = {0, 0}; t = (struct S){1, 2}; return a + b + t.x + t.y; }

// a global's address
static const int K = 5;
int the_address_of_a_global(void) CERASTES_ENSURES(r, r == 5) { const int *p = &K; return *p; }

// C3 (i) to (iii): arrays that take their count from a list or a string, `sizeof` over them and over a written string
int arrays_without_a_count(void) CERASTES_ENSURES(r, r == 7) { [[maybe_unused]] int a[] = {1, 2, 3}; [[maybe_unused]] char s[] = "abc"; return (int)(sizeof a / sizeof a[0]) + (int)sizeof s; }
int over_the_variable(void) CERASTES_ENSURES(r, r == 3) { [[maybe_unused]] int a[] = {1, 2, 3}; [[maybe_unused]] char t[sizeof a / sizeof a[0]] = {0}; return (int)sizeof t; }
int over_a_written_string(void) CERASTES_ENSURES(r, r == 3) { [[maybe_unused]] char a[sizeof "ab"] = {0}; return (int)sizeof a; }
int over_a_written_type(void) CERASTES_ENSURES(r, r == 3) { return (int)sizeof(char[3]); }

// C3 (iv), (v) and (g): `assert` names the function and passes `__FILE__` and the condition
int asserted(int n)
    CERASTES_REQUIRES(n > 0)
    CERASTES_ENSURES(r, r == n)
{ assert(n > 0); return n; }
