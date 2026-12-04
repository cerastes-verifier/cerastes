// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (session 2's ptr_spec_forall_offset_check.c and ptr_spec_apply_offset_check.c merged; the replacement of the lifted pins forall_reject_base_address.c/_arithmetic (those two are in ptr_spec_forall_offset_args.c) and reject_pure_argument_address_in_check.c and reject_pure_argument_address_in_contract.c): `&a[c]`, `a + c` over a named local array and `q + c` over a pointer variable that is not address-taken, as the pointer argument of a quantifier in a `check` (the quantified rows: the bound row, the marked row, the flag row, then the fact); a `pure` function that reads through its pointer argument, applied at `a + 1` and `&a[2]` in a check (the read class's interval moves with the offset: `sum_to(a + 1, 1)` is a[1], not a[0]); `use_pick` (the replacement of ptr_arith_reject_pure_arg.c: `p + 1` over a pointer PARAMETER as the argument of a pure application that does not read through it, in a check); and the application in a CONTRACT: `tail_sum` (bodiless) ensures `r == sum_to(&a[1], n - 1)` and its caller learns the substituted fact
// Pre-registered from record 0065 items 8 to 10 (Part C), before any run: verifies. UNSURE: the pointer-variable base `q + 1` (probe a08: built by the encoder, refused by the checker's old text until C2 lifts it); the contract application's partner shape (the ensures reads through `a + 1`, a base offset, with the atom `reads_range(a, n)` at offset 0 beside it)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

CERASTES_PURE int pick(const int *, int i)
{
  return i;
}

int use_pick(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  CERASTES_CHECK(pick(p + 1, 0) == 0);
  (void)p;
  return 0;
}

int use_forall(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {-1, 2, 3, 4};
  int *q = a;
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 3));
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));
  CERASTES_CHECK(cerastes_forall(nonneg, q + 1, 3));
  *q = -1;
  return a[0] + 1;
}

int use_apply(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(sum_to(a + 1, 1) == 2);
  CERASTES_CHECK(sum_to(&a[2], 1) == 3);
  CERASTES_CHECK(sum_to(a + 1, 2) == sum_to(a + 1, 2));
  return a[0];
}

long long tail_sum(const int *a, int n)
    CERASTES_REQUIRES(1 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == sum_to(&a[1], n - 1));

int use_tail(void)
{
  int a[3] = {1, 2, 3};
  long long t = tail_sum(a, 2);
  CERASTES_CHECK(t == sum_to(a + 1, 1));
  (void)t;
  return a[0];
}
