// expect: error precondition @ L25
// expect: error precondition @ L30
// expect: error precondition @ L36
// expect: error precondition @ L40
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0062 item 4, 0082 items 6 and 10: the precondition row in f__wf of an application over a member array (the count may be 0), of a parameter and of a global, in a requires and in an ensures (the mutation lane of session 4 found no killer in the files it ran)
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

struct table gt;

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

void pre_formal(const struct table *t, int n)
    CERASTES_REQUIRES(cerastes_reads(*t) && 0 <= n && n <= 4 && first(t->val, n) > 0) // <- precondition
{
}

void pre_global(int n)
    CERASTES_REQUIRES(cerastes_reads(gt) && 0 <= n && n <= 4 && first(gt.val, n) > 0) // <- precondition
{
}

void post_formal(const struct table *t, int n)
    CERASTES_REQUIRES(cerastes_reads(*t) && 0 <= n && n <= 4)
    CERASTES_ENSURES(cerastes_reads(*t) && first(t->val, n) > 0); // <- precondition

void post_global(int n)
    CERASTES_REQUIRES(cerastes_reads(gt) && 0 <= n && n <= 4)
    CERASTES_ENSURES(cerastes_reads(gt) && first(gt.val, n) > 0); // <- precondition

void takes_formal(struct table *t, int n)
    CERASTES_REQUIRES(cerastes_owns(*t) && 0 <= n && n <= 4)
    CERASTES_ENSURES(cerastes_owns(*t))
{
  post_formal(t, n);
}

void takes_global(int n)
    CERASTES_REQUIRES(cerastes_owns(gt) && 0 <= n && n <= 4)
    CERASTES_ENSURES(cerastes_owns(gt))
{
  post_global(n);
}
