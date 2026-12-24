# Audit S (questions 738 and 821, record 0076 item 19): FAIL

Audited `git diff d3909407c1 34aafc47aa` with the frozen `frozen/s2` binaries (sha c732ac0f…, built 02:02:17Z). Finished 02:23Z.

**Verdict: FAIL.** Part S does not close 738/821. Two programs still verify while their binaries contradict the `check`. Neither is a regression: for both, the Viper of `frozen/base` and `frozen/s2` is byte-identical [R: `cmp`]. Everything the diff changes is fail-closed, and the differential claims hold.

**Where things are.** I wrote no `report.md` and no state file: my role's instructions bar writing in the repository tree and writing report files, so this hand-back is the whole report. Probes are in `/tmp/claude-1000/s/623121422651/scratchpad/audit-s/` (`h1/ h1b/ b1/ in1/ h1k/ n/ out/ s0/ flip/`). It may be cleared, so copy it if you want it; the two blocking programs are inline below.

[R] = read or run by me this session; [I] = inferred.

## Blocking

### B1. The whole-object case lists one address, but the local has several
`output_listed` in `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/s2-wt/src/vir/vir.cpp:4100-4103`: `case Cover::Same: case Cover::Live: return s.type == t;`

The cover is `res == &s` only (`lower.cpp:12817`). A structure with two leaves or more has other addresses, and the other file can return one under the local's own type through a `void *`. This is 821's defect in the other case: an address the cover does not list comes back under a type it lists.

`h1b/this.c`:
```c
#include <cerastes.h>
#include <stddef.h>
struct point { int x; int y; };
struct point *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct point *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct point s;
    return &s;
}
int use(void)
{
    struct point *p = get();
    struct point *q = where();
    int *a = &q->y;
    int *b = &p->x;
    *a = 3;
    *b = 5;
    CERASTES_CHECK(*a == 3);
    return *a;
}
```
`h1b/other.c`:
```c
#include <stdio.h>
struct point { int x; int y; };
struct point *where(void);
int use(void);
struct point *get(void) { struct point *o = where(); void *v = &o->y; return v; }
int main(void) { int v = use(); printf("use() = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
```
- [R] cerastes (C23, through memrun): `verified (2 functions…)`, rc 0.
- [R] clang-21 and gcc-16 at -O0, -O2 and -O3, with `-Wall -Wextra`: no diagnostic, `use() = 5`, exit 1.
- [R] The plain form `h1/` (`q->y = 3; p->x = 5; CHECK(q->y == 3)`) also verifies. Its binary gives 5 at -O0 and 3 at -O2 with both compilers.
- [R] The encoder accepts the same shape, without Silicon, in four more forms:
  - C++20;
  - through a function type (`h1k`, `fnptr_ext`);
  - as a member place `owns(r->in)` of the local's type (`n08`);
  - with an array member under the whole type (`n25`).
  Not verified [I].

**Fix direction:** list the whole object only where the local has one address (a scalar, or a structure with exactly one scalar leaf that is no array), for `Same` and `Live` alike.

**What it flips:**
- This change's own must-verify pin `tests/memory/static_local_ext_same_type_struct.c` and its twin `negative/static_local_ext_same_type_struct_value.c`.
- Item 19's "exactly the local's type" and the sentence in `memory.adoc`, "Two types are accepted: the local's own".
- A heuristic source scan of `tests/` and `doc/` found no other verified file [R]. The VIR self-test cases were not surveyed.

Expectations change, so this goes to the owner, as 821 did.

### B2. A block output is a permission that (C) never sees (the owner's ruling)
`output_sites` (`vir.cpp:3948`) reads `contract_atoms`, which leaves block atoms out. But `cerastes_owns_block(r)` and an `owning` result give the caller the cells of `*r`, not only the block. [R: emitted `ensures` of `n01` and `n02`: `acc(loc(member(res, 0), 0).v_long)`.]

Table S0 calls the row "(block atoms only)" and trusts it ("a `static` local is no heap block"). The first is inaccurate. The second holds only if the caller frees.

`b1/this.c`:
```c
#include <cerastes.h>
#include <stddef.h>
struct A { int v; int x; };
struct B { int v; int y; };
struct B *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r));
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
struct B *use(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
    struct A *q = where();
    struct B *p = get();
    q->v = 3;
    p->v = 5;
    CERASTES_CHECK(q->v == 3);
    return p;
}
```
`b1/other.c` is item 19's own text: `struct B *get(void) { void *p = where(); return p; }`, with a `main` that calls `use()` and prints `where()->v`.
- [R] cerastes: `verified`, rc 0.
- [R] clang-21 and gcc-16 at -O0 and -O2: no diagnostic, `s.v = 5`, exit 1.
- [R] The same holds with the local's own type and no `void *` at all: the edg-backend's `r12a` verified, and my `n31` is accepted by the encoder.

This is not a defect of the code against the record: the record chose it. But the new page sentence ("…is not left to that trust: where the other function could return it as a pointer to another type, cerastes rejects the local", `verifying.adoc`) is false for such a function.

**Options for the owner:**
- **(a)** Count a block atom on the result, and an `owning` result, as an output for (C). No cover exists for a block, so every handed-out local beside a declared-only constructor is refused. That is wide; survey first.
- **(b)** Keep the trust, correct the row, and state the gap on the page.

I count it blocking for "738 closed" until he rules.

## Should fix
1. **A false refusal that item 19 widens.** `n/n40_counter_wrapper.c` has a `static int n` whose address is never taken, a wrapper with a body `int *pick(void) { return slot(); }`, and a declared-only `struct obj *obj_get(void)`. Base accepts it. s2 refuses it with "the `static` local `n`, whose address `pick` hands out", which is untrue [R]. A safe narrowing [I]: a `static` local whose address its own function never takes cannot be handed out.
2. **`scripts/check.sh:164-171` pins the lowering count only.** The `sed` pattern's `.*` swallows "1583 rejection cases checked". This change moves nine cases into the unpinned kind while lowering `VIR_CASES_MIN` (5182/1571 to 5174/1583 [R: `base-logs/st.log`, `s2-logs/st.log`]). A dropped rejection case would pass. Pin both counts.
3. **Table S0, row "predicate instance": the cited probes do not show it.** `p15`, `p19` and `t06` are refused because the probe's predicate cannot be read (`cerastes-predicate: "P" cannot be read as a predicate`). The claim itself holds: my `n30` (function without a body, 0069 item 4) and `n32` (function type) are refused for the instance [R]. Cite those instead.
4. **Four old pins name another atom.** `negative/static_local_ext_reject_{loaded,enum_loaded,member_load,tagless_loaded}.c` now name `owns(*r)` of the pointer type in item 19's words. Category and line are unchanged [R: 8 of 5806 common texts differ after path normalisation]. Their `Pins:` lines still describe the loaded atom. Take the il-analyst's offer or reword the pins.
5. **The new tests' verdicts are unrun.** Your log (01:37Z) says so. I had no share for them.
6. **The 821 refusal cites item 8.** Its message says "may be the local or a part of it … item 8" (for example `leaf_kinds`), though item 19's leaf condition is what refuses.

## Looked at and found sound
- **Differential, base against s2** [R: `diff -rq`].
  - Viper: 0 common files differ (only `MANIFEST` and `.regen.lock`). Gone are exactly the 28 files of 804 and 821 (15 flipped, 13 twins). The 19 new files are all new tests.
  - Self-test: 0 common files differ. Gone are exactly the nine cases of 822; one is new.
  - Rejections: 24 new lines, none lost or changed.
- **The 15 flipped tests.** They changed only header and comment lines [R: `git diff`]. I re-ran each on s2 (14 in C23, 4 in C++20): rc 2, the expected category and lines.
- **No new inhale.** The diff touches neither the emitter nor `lower.cpp`.
- **Table S0 on s2, without Silicon** [R].
  - Refused by item 19: result `owns`, `reads` and `live` of another type; a member of a structure returned by value (also with the local's own type, `n07`); a place behind the result; `B **`; a function-pointer cell; the function type's forms.
  - Refused by older rules: unpartnered atoms on a formal, an out-parameter or a global; ranges; strings.
- **Skipped atoms.** An atom without a pointee is returned, not skipped. The one skip left is `imps.empty()`, which is `noreturn` [I].
- **The leaf case after 821** [I, by argument]. With every leaf of one type and none in an array, every address in the local is a listed leaf. Removing `has_inexact_twin` and `array_holds` is right.
- **Leaf and type kinds** [R, accepted by the encoder; soundness by the argument above].
  - Accepted: `bool` leaves, pointer leaves, and `const int **` (VIR has no `const`).
  - Refused: a mix of an enumeration with `int`, or of `unsigned char` with `int`, including at nesting depth 10 and 62.
  - Refused as unsupported: depth 70, a flexible array, an empty structure, a `static const` structure.
- **"Handed out" and "carries its atom"** [I]. I found no route by which another file holds a permission on the local without the tests saying so. Each route I tried fails on permission accounting.
- **The input side** (`api(where())`, `in1/`). The encoder accepts it and the binary gives 5 against a check of 3 [R]. But `verifying.adoc` already states this as a known gap (`one-static-two-files`, "the same gap in the other direction") [R], so I did not count it. The cerastes run was not made.

## Runs
- **Verifier runs: 3 of 3**, through `memrun`, all `verified` in about 5 s each: `h1`, `h1b`, `b1`. No process left behind.
- **Everything else** used the no-Silicon hook, plus native builds with clang-21 and gcc-16.
- **Not reproduced:** the mutant claim (7 cases fail), which needs a build.
- **Not compared:** s1 against base on its own.
