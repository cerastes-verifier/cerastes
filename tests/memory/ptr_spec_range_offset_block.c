// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 8 to 10 beside 0047's block sites and 0052's owned results (audit round C-b, finding F1: EXIT 3 on the audited build, a fix is being built): `owns_block(b)` on one parameter beside a range atom at an offset (`owns_range(p + 1, n)`: `g`, with `forward` and `use_g`) or an element atom at an offset (`owns(p[i])`: `g_elem`, `forward_elem`, `use_elem`) on another, in the `requires` and the `ensures`; a function that frees the block and keeps the range at the offset (`fr`, `use_fr`); a function that holds a range at an offset and returns an owned block, spelled with `owns_block(r)` in the `ensures` (`mk`, `use_mk`) and with `CERASTES_OWNING` on the function (`mk_owning`, `use_mk_owning`). The callers lend [1, 4) or one element of a local array and keep `a[0]`; the block rows read the liveness cell of the block, which names no offset
// Pre-registered from record 0065 items 8 to 10 and the auditor's x19, x21, x22, x25, b07, b10, b11 and b12 of round C-b (the zero-offset twins x21, b10 and b12 verify on the audited build; the offset forms exit 3 at the clauses, "a range permission atom at an offset reached site_root"), before any run: verifies once the fix lands. UNSURE: nothing about the verdicts of the definitions; every caller (`forward`, `use_g`, `forward_elem`, `use_elem`, `use_fr`, `use_mk`, `use_mk_owning`) is a new shape (the audit probed the definitions, and x20's declared-only `g` called as `g(b, p, 2)` exits 3 too); the caller's block is written before the call (`b->v = 0;`, `*b = 0;`: a block that malloc leaves unwritten may draw an `uninitialized` row at the call, as in heap_borrow_then_free.c); `mk_owning`'s caller tests for NULL first (an owning result is `r == NULL || owns_block(r)`: heap_owning_result.c) while `mk`'s does not (its ensures holds the block unconditionally: heap_owns_block_value.c)
#include <cerastes.h>
#include <stdlib.h>

struct N {
  int v;
};

int g(struct N *b, int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns_range(p + 1, n))
{
  (void)n;
  p[1] = 0;
  b->v = 1;
  return 0;
}

int forward(struct N *b, int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n) && 3 <= n)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns_range(p + 1, n))
{
  (void)n;
  return g(b, p, 2);
}

int use_g(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  struct N *b = (struct N *)malloc(sizeof(struct N));
  if (b == NULL) {
    abort();
  }
  b->v = 0;
  (void)g(b, a, 3);
  free(b);
  return a[0];
}

int g_elem(struct N *b, int *p, int i)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns(p[i]))
{
  p[i] = 0;
  b->v = 1;
  return 0;
}

int forward_elem(struct N *b, int *p, int i)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_owns(p[i]))
{
  return g_elem(b, p, i);
}

int use_elem(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  struct N *b = (struct N *)malloc(sizeof(struct N));
  if (b == NULL) {
    abort();
  }
  b->v = 0;
  (void)g_elem(b, a, 2);
  free(b);
  return a[0];
}

void fr(int *b, int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n))
{
  (void)n;
  free(b);
  p[1] = 0;
}

int use_fr(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  int *b = (int *)malloc(sizeof(int));
  if (b == NULL) {
    abort();
  }
  *b = 0;
  fr(b, a, 3);
  return a[0];
}

int *mk(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns_block(r))
{
  int *m = (int *)malloc(sizeof(int));
  (void)p;
  (void)n;
  if (m == NULL) {
    abort();
  }
  *m = 0;
  return m;
}

int use_mk(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  int *m = mk(a, 3);
  free(m);
  return a[0];
}

int *mk_owning(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n))
    CERASTES_OWNING
{
  int *m = (int *)malloc(sizeof(int));
  (void)p;
  (void)n;
  if (m == NULL) {
    abort();
  }
  *m = 0;
  return m;
}

int use_mk_owning(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1, 2, 3, 4};
  int *m = mk_owning(a, 3);
  if (m != NULL) {
    free(m);
  }
  return a[0];
}
