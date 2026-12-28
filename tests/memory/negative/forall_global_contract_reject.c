// expect: rejected cerastes-unsupported_annotation @ L43
// expect: rejected cerastes-unsupported_annotation @ L48
// expect: rejected cerastes-unsupported_annotation @ L54
// expect: rejected cerastes-unsupported_expression @ L60
// expect: rejected cerastes-unsupported_expression @ L65
// expect: rejected cerastes-unsupported_annotation @ L70
// expect: rejected cerastes-unsupported_annotation @ L76
// expect: rejected cerastes-unsupported_annotation @ L97
// expect: rejected cerastes-unsupported_annotation @ L113
// expect: rejected cerastes-unsupported_annotation @ L145
// expect: rejected cerastes-unsupported_expression @ L156
// mode: c23, c++20
// twin: tests/memory/forall_global_contract.c
// Pins: 0082 items 1, 6 and 7 (F3), M8, one refused form per function: a `const` array as the argument of a quantifier in a contract, a global array in a `pure` function's own contract (a quantifier and an application), &g[1] as the argument (quantifier and application), and `*a` of a global array argument, a read the binder does not index, and a function-pointer type whose contract quantifies over one; a pointer argument that the callee uses as a value only, and a getter; and the clause in `CERASTES_KEEPS`, which takes no quantifier (record 0077 item 11); a predicate whose body quantifies over one is refused as a predicate that reads a global (record 0041 item 12)
// Pre-registered from record 0082 item 7 (F3), before the code: the tags and lines of today's refusals
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};
int g[4];

int read_k(void)
{
  return K[0];
}

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool star(int i, const int *a)
{
  return !(i == 0) || *a > 0;
}

CERASTES_PURE int first(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

void const_array(void)
    CERASTES_REQUIRES(cerastes_forall(nonneg, K, 3)) // <- const
{
}

CERASTES_PURE int pure_quantified(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4)) // <- pureq
{
  return 0;
}

CERASTES_PURE int pure_applied(void)
    CERASTES_REQUIRES(cerastes_reads(g) && first(g, 4) >= 0) // <- purea
{
  return 0;
}

void element_quantified(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, &g[1], 3)) // <- elemq
{
}

void element_applied(void)
    CERASTES_REQUIRES(cerastes_reads(g) && first(&g[1], 3) >= 0) // <- elema
{
}

void deref(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(star, g)) // <- deref
{
}


typedef void takes_fn(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4)); // <- fnty

void takes(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4))
{
}

void through_pointer(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4))
{
  takes_fn *f = takes;
  f();
}


CERASTES_PURE int by_value_only(const int *a, int n)
{
  return a == nullptr ? 0 : n;
}

void value_used(void)
    CERASTES_REQUIRES(cerastes_reads(g) && by_value_only(g, 3) == 3) // <- value
{
}

CERASTES_PREDICATE bool cell(int *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE int get(int *h)
    CERASTES_REQUIRES(cell(h))
{
  return cerastes_unfolding(cell(h), *h);
}

void use_get(void)
    CERASTES_REQUIRES(cerastes_reads(g) && get(g) == 1) // <- getter
{
}

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 2147483647)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < 2147483647);
}

int walk(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && 0 <= r)
{
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= 2147483647 - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(cerastes_forall(nonneg, g, 4), true) // <- keeps
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}

CERASTES_PREDICATE bool over_global(int x)
{
  return cerastes_reads(g) && cerastes_forall(nonneg, g, 4) && x > 0; // <- pred
}
