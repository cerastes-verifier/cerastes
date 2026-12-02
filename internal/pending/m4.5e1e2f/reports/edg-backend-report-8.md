# edg-backend report 8: Task 8, four shapes emitted for audit round LW's blocking finding (emission only; no Silicon, no run_tests.py)

Emitted with j2's build in lane work (HEAD 149530341, `git status --short` empty): `../cerastes verify <src> --std=<mode> --keep-vpr=out/<name>.<mode>.vpr --cerastes_verify_selftest=silicon_timeout` from ~/cerastes-e1e2/work/build/e1e2f-lw-shapes/ (one run, 2 s); all eight runs exited 3 with the hook's message (the Viper was written).
The sources are in build/m4.5e1e2f/lw-shapes/ (shape_a..., shape_b...) on the Mac; x3_global.c and x4_global_zero.c are the audit lane's files, copied unchanged. Both new sources are valid C23 and C++20 (they emit in both modes; a first draft without <stddef.h> was refused for NULL and was fixed: that is the only edit made after the first emission). Neither was run through Silicon.
The only compiler diagnostic: x4's own warning #550-D (`t` set but never used), unchanged from the audit's file; the two new sources use `t` in the return value and emit without a warning.

## Files (lane lint: ~/cerastes-e1e2/lint/build/e1e2f-lw-shapes/; each .vpr with its .vpr.map; the four .c sources are beside them)
shape_a_global_array.c23.vpr(.map), shape_a_global_array.c++20.vpr(.map), shape_b_formal_compare.c23.vpr(.map), shape_b_formal_compare.c++20.vpr(.map), x3_global.c23.vpr(.map), x3_global.c++20.vpr(.map), x4_global_zero.c23.vpr(.map), x4_global_zero.c++20.vpr(.map): eight pairs.
Witness heads emitted: A `method program_start() // cerastes:struct-types GB_gp__0=struct_1_P GB_gpa__1=struct_1_P` (both modes); B `f_peek__0` and `f_peek__0__wf` both `p_p__0=struct_1_P` (both modes).

## Shape A (shape_a_global_array.c): x4's unit plus a global array of P read in main
```c
// LW shape A: x4's unit (a zero-filled struct P global gp, struct Q local) plus a global ARRAY of P, gpa, read in main (an array cell and the q of an element); struct Q and struct P collide at member 1 (an array of 2 against an array of 3)
#include <stddef.h>
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

static struct P gp;
static struct P gpa[2];

int main(void)
{
  struct Q t = {1, {2, 5}};
  CERASTES_CHECK(gp.a[2] == 0 && t.a[1] == 5);
  CERASTES_CHECK(gpa[1].a[2] == 0);
  CERASTES_CHECK(gpa[1].q == NULL);
  return gp.a[2] + gpa[1].a[2] + (t.a[1] - 5);
}
```

## Shape B (shape_b_formal_compare.c): a struct P *p formal under owns(*p), a contract that compares p->q without dereferencing it
```c
// LW shape B: x4's types; a struct P *p formal under owns(*p) in a function whose contract COMPARES p->q without dereferencing it (requires p->q == NULL, ensures p->q == old(p->q)); the body reads p->a[1]; main calls it on a local P whose q is NULL; a struct Q local makes the two types collide at member 1
#include <stddef.h>
#include <cerastes.h>

struct Q {
  int n;
  int a[2];
};

struct P {
  struct Q *q;
  int a[3];
};

int peek(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL && p->a[1] == 7)
    CERASTES_ENSURES(r, cerastes_owns(*p) && p->q == cerastes_old(p->q) && p->a[1] == 7 && r == 7)
{
  return p->a[1];
}

int main(void)
{
  struct Q t = {1, {2, 5}};
  struct P v = {NULL, {0, 7, 4}};
  int r = peek(&v);
  CERASTES_CHECK(r == 7 && t.a[1] == 5);
  return (r - 7) + (t.a[1] - 5);
}
```
