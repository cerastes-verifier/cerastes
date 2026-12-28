// expect: error postcondition @ L40
// expect: error precondition @ L53
// expect: error precondition @ L58
// expect: error permission @ L62
// expect: error check @ L69
// expect: error check @ L77
// expect: error function-type:precondition @ L107
// expect: error function-type:postcondition @ L115
// mode: c23, c++20
// twin: tests/memory/forall_global_contract_forms.c
// Pins: 0082 item 7 (F3) twin, one fault per function: a lemma that claims more than its requires says; a call of a lemma whose requires is not established; two functions without a body, one whose ensures applies head_of with nothing said of g (the f__wf row of the callee's quantified requires) and one that quantifies over five elements of four (permission), and callers that check what neither says; a function behind a type that does not require what it requires, and one that establishes less than its type promises
// From audit G of Part F3 (its programs l1.c, x1.c and r3.c), before this file was run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int head_of(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

int g[4];

CERASTES_LEMMA(
void strengthen(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4))
    CERASTES_ENSURES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
{
}) // <- lemma

CERASTES_LEMMA(
void positive(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_reads(g))
{
})

void unproved(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  CERASTES_GHOST(positive()); // <- unproved
}

void applies_elsewhere(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && head_of(g, 4) == 5); // <- wfpre

void five_elsewhere(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(pos_at, g, 5)); // <- wfperm

void trusts_application(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  applies_elsewhere();
  CERASTES_CHECK(g[0] == 77); // <- seen
}

void trusts_five(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  five_elsewhere();
  CERASTES_CHECK(g[0] == 77); // <- seen2
}

void need(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_reads(g))
{
}

void give_three(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(pos_at, g, 3))
{
  g[0] = 1;
  g[1] = 1;
  g[2] = 1;
}

typedef void reads_fn(void)
    CERASTES_REQUIRES(cerastes_reads(g))
    CERASTES_ENSURES(cerastes_reads(g));

typedef void last_fn(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g[3] > 0);

void through_reads(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  reads_fn *f = need; // <- needs
  f();
}

void through_last(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  last_fn *f = give_three; // <- less
  f();
}
