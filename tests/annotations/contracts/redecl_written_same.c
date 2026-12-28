// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0006 item 6 with question 2039: a contract written again on a later declaration is judged there, and one that holds only what cerastes judges is accepted: the same words with constants that the front end folds, a type under `sizeof`, a type
// that stands in a type, a compound literal, `cerastes_old` and `cerastes_unfolding` in both texts, a macro of the program in both, renamed parameters (compared by position), a name for a function type declared twice, and `r <= 100` written a second time as `r <= 0x64` (`r <= 2 * 50` is a mismatch, as before).
// The must-fail side: negative/redecl_contract_later_judged.c and negative/redecl_contract_later_judged.cpp
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#define HUNDRED 100

struct pair { int x; int y; };

int bounded(int x) CERASTES_REQUIRES(x > 0 && x < HUNDRED) CERASTES_ENSURES(r, r <= 100);
int bounded(int z) CERASTES_REQUIRES(z > 0 && z < HUNDRED) CERASTES_ENSURES(r, r <= 0x64) { return z; }

int size_of_int(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int size_of_int(int m) CERASTES_ENSURES(r, r == (int)sizeof(int)) { return (int)sizeof(m); }

int size_of_the_parameter(int n) CERASTES_ENSURES(r, r == (int)sizeof(n));
int size_of_the_parameter(int m) CERASTES_ENSURES(r, r == (int)sizeof(m)) { return (int)sizeof(m); }

int size_of_a_type_of(int n) CERASTES_ENSURES(r, r == (int)sizeof(__typeof__(n)));
int size_of_a_type_of(int m) CERASTES_ENSURES(r, r == (int)sizeof(__typeof__(m))) { return (int)sizeof(m); }

int size_of_an_array(void) CERASTES_ENSURES(r, r == (int)sizeof(char[sizeof(int)]));
int size_of_an_array(void) CERASTES_ENSURES(r, r == (int)sizeof(char[sizeof(int)])) { return (int)sizeof(int); }

int size_of_a_literal(void) CERASTES_ENSURES(r, r == (int)sizeof(struct pair){1, 2});
int size_of_a_literal(void) CERASTES_ENSURES(r, r == (int)sizeof(struct pair){1, 2}) { return (int)sizeof(struct pair); }

void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_REQUIRES(*p >= 0 && *p < HUNDRED) CERASTES_ENSURES(cerastes_owns(*p)) CERASTES_ENSURES(*p == cerastes_old(*p) + 1);
void bump(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_REQUIRES(*q >= 0 && *q < HUNDRED) CERASTES_ENSURES(cerastes_owns(*q)) CERASTES_ENSURES(*q == cerastes_old(*q) + 1) { *q += 1; }

struct cell { int value; };
CERASTES_PREDICATE bool box(struct cell *c)
{
  return cerastes_owns_block(c);
}

void keep(struct cell *c) CERASTES_REQUIRES(box(c)) CERASTES_ENSURES(box(c)) CERASTES_ENSURES(cerastes_unfolding(box(c), c->value) == cerastes_old_value(cerastes_unfolding(box(c), c->value)));
void keep(struct cell *d) CERASTES_REQUIRES(box(d)) CERASTES_ENSURES(box(d)) CERASTES_ENSURES(cerastes_unfolding(box(d), d->value) == cerastes_old_value(cerastes_unfolding(box(d), d->value))) { (void)d; }

typedef int Sized(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
typedef int Sized(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int sized(int n) CERASTES_ENSURES(r, r == (int)sizeof(int)) { return (int)sizeof(n); }
