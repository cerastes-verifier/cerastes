// expect: rejected cerastes-unsupported_annotation @ L54
// expect: rejected cerastes-unsupported_annotation @ L61
// expect: rejected cerastes-unsupported_annotation @ L70
// expect: rejected cerastes-unsupported_annotation @ L77
// expect: rejected cerastes-unsupported_annotation @ L84
// expect: rejected cerastes-unsupported_annotation @ L93
// expect: rejected cerastes-unsupported_annotation @ L98
// expect: rejected cerastes-unsupported_annotation @ L105
// expect: rejected cerastes-unsupported_annotation @ L112
// expect: rejected cerastes-unsupported_annotation @ L120
// expect: rejected cerastes-unsupported_annotation @ L167
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_forms.c
// Pins: 0082 item 8 (A1), M8, one refused form per function: a pointer argument that reads memory (v->data), an application, cerastes_old, a quantifier and an atom as the argument, a `pure` function's own contract, a parameter that a quantified callee's clause names, a read of a const object of static storage (an element of an array, a structure's member; question 1971), a function-pointer type's contract and the clause `CERASTES_KEEPS`
// Pre-registered from record 0082 item 8 (A1), before the code: the refusals stay
#include <cerastes.h>
#include <stddef.h>

struct vec {
  int *data;
  int len;
};

struct cfg {
  int len;
};

[[maybe_unused]] static const int K[2] = {1, 2};
static const struct cfg C = {4};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool nonneg_b(int i, const int *a, bool one)
{
  return !(i == 0 && one) || a[i] >= 0;
}

CERASTES_PURE int read_count(const int *n)
    CERASTES_REQUIRES(cerastes_reads(*n))
{
  return *n;
}

CERASTES_PURE int counted(const int *a, int m)
    CERASTES_REQUIRES(0 <= m && m <= 4 && cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, m))
{
  return m;
}

void pointer_argument(const struct vec *v)
    CERASTES_REQUIRES(cerastes_reads(*v) && cerastes_forall(nonneg, v->data, v->len)) // <- pointer
    CERASTES_ENSURES(cerastes_reads(*v))
{
  (void)v;
}

void application(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(nonneg, a, read_count(n))) // <- apply
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  (void)a;
  (void)n;
}

void old_argument(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(nonneg, a, cerastes_old(*n))) // <- old
{
  (void)a;
  (void)n;
}

void quantifier_argument(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg_b, a, cerastes_forall(nonneg, a, 1))) // <- quantifier
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  (void)a;
}

CERASTES_PURE int own_contract(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(nonneg, a, *n)) // <- pure
{
  return 0;
}

int callee_parameter(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 <= *n && *n <= 4 && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  CERASTES_CHECK(counted(a, *n) == *n); // <- callee
  return 0;
}

void const_element(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, K[0])) // <- constelement
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  (void)a;
}

void const_struct(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, C.len)) // <- conststruct
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  (void)a;
}

void atom_argument(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(nonneg_b, a, cerastes_owns(*n))) // <- atom
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  (void)a;
  (void)n;
}

typedef void takes_count(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_forall(nonneg, a, *n)); // <- fnty

void takes(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  (void)a;
  (void)n;
}

void through_pointer(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n))
{
  takes_count *f = takes;
  f(a, n);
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

int walk_keeps(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && 0 <= r)
{
  [[maybe_unused]] int a[3] = {0, 1, 2};
  int count = 3;
  [[maybe_unused]] int *pc = &count;
  struct node *n = head;
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= 2147483647 - nodes_count(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(cerastes_forall(nonneg, a, *pc), true) // <- keeps
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }
  return i;
}
