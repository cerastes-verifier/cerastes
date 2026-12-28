# Audit P (soundness-auditor, Fable; S15 session 4): Part P of snapshot p1 = 6e76f96a50, its diff to c6b = 1999ff690d

Marks: [R] run or read by me this session (file:line, or the command's output under `audit-p/`), [I] inferred. Paths are under `S = build/s15/s4` of the
worktree `s15` unless they start with `src/`; line numbers of `src/` are those of `p1-wt`. Started 06:06Z, ended 06:50Z (2026-12-28).

## Verdict: FAIL. One hole in two forms, both C++ only; everything else I attacked held.

A wrong program verifies. Part P lets another translation unit reach a `static const` block that holds pointers, and `program_start` still states the initial
value of the mutable global behind such a pointer. Seven programs, each refused by the base binary and verified by p1 (exit 0), each shown wrong by g++ 16 and
clang++ 21 with a second unit. `audit-p/URGENT.md` has them since 06:26Z (form 1) and 06:31Z (form 2).

Outside these two forms no wrong program verified: 212 end-to-end runs (43 verified: 36 right, the 7 above; 163 failed as they had to or for a known false
alarm; 3 exit 3; 1 timed out; 2 I stopped and replaced) and 164 programs refused by the encoder. The base's Viper and refusals are unchanged but for what
"The proofs" lists.

## Blocking

**B1. The escape walk stops at a read-only block (C++).** [R] `src/backend/encode.cpp:26289`, in `spread_unknown_globals`:
`if (!done.insert(t).second || t->read_only) { continue; }`. The block rightly stays known, but the `continue` also skips the push of `addr_init_[t]` below it,
so what the block's pointer cells point to is never made unknown. Part P makes the case reachable: a pointer global may now hold a read-only block's address.
- `t/q01_escape_ro_struct.cpp`: `static int g = 5; static const H ch = {&g, 1}; const H *gh = &ch; int main() { CERASTES_CHECK(g == 5); return g - 5; }`
- `t/q02_escape_ro_table.cpp` (`static int *const tab[1] = {&g}; int *const *gt = tab;`), `t/q06_escape_ro_struct_arr.cpp` (an array of structures)
- `t/q03_escape_ro_chain.cpp`: `static const H *gh = &ch; const H **gpp = &gh;` (`gh` is made unknown, the walk stops at `ch`)
[R] p1: verified, exit 0, 7 to 15 s (`results.log`); the base binary refuses each at the pointer's declaration. `out/q01_escape_ro_struct.cpp.c++20.vpr`,
`program_start`: `loc(GB_g__0(), 0).v_int == 5`. Controls that fail as they must on both binaries (`check`): `q04_escape_direct.cpp` (`int *gd = &g;`) and
`q05_escape_ro_struct_ext.cpp` (`extern const H ch`): there the row is only `g`'s range.
[R] With `t/q01_other.cpp` (`extern const H *gh; static int boom = (*gh->m = 99, 0);`) and its three siblings: g++ 16 and clang++ 21, `-O0` and `-O2`, 16 builds,
`main` returns 94 (`g == 99`); the first unit alone returns 0.

**B2. An external `const` pointer of (a) exposes its block, and nothing records it (C++).** [R] `named_address_constant` (`src/backend/encode.cpp:23591`) makes
no `Global` for `p`: `p` has no `addr_init_` entry, and its `static` block is not in `exposed_read_only_`. B1's fix alone does not close it.
- `t/q11_const_ptr_ext_struct.cpp`: `static const H ch = {&g, 1}; extern const H *const ph = &ch;`; `t/q12_const_ptr_ext_table.cpp`; `t/q13_const_ptr_ext_used.cpp`
[R] p1: verified, exit 0, 5 to 6 s; base: refused. 12 builds with `t/q11_other.cpp` and `t/q12_other.cpp`: `main` returns 94.

**For both.** As I read the code (not made, not tested): in `spread_unknown_globals` skip only `make_unknown(t)` for a read-only `t` and still push its
targets; and a block that an external-linkage `p` stands for is exposed as an external read-only block is (or such a `p` is refused when its block holds a
pointer cell). **The record needs the sentence too** (rule text: the orchestrator's): item 11 says "the escape rule skips a read-only target" and "`K` stays
known", and nothing of what `K`'s pointer cells reach, nor of a `p` with external linkage. C is not affected, by the record's own rule: the base keeps
`g == 5` for C's `int *gd = &g;` and `const struct H ch = {&g, 1};` as well [R `out/q04_escape_direct_c.c.c23.base.vpr`, `out/q05_c.c.c23.base.vpr`]. None of
test-mutator-b's drafts has these shapes (`reject_escaped.cpp` escapes `gp` itself; `external_cpp_direct.cpp` has a `K` of integers).

## Should fix

1. **No test of Part P is in the snapshot** [R: `ls p1-wt/tests/memory | grep -c const_ptr_init` is 0; the drafts in `test-mutator-b/p/` were not run when I
   read them]. Invariant 2 is open until Commit 7 carries them, with must-fail twins of B1 and B2 (q01, q03, q11; the controls q04, q05 stay failing; the
   `static` and unnamed-namespace twins `t/f03ok_unnamed_ns.cpp`, `t/cpp/n05_des_ok.cpp` stay verified).
2. **`edg-backend-report-3.md` states no comparison with the base:** its second sentence reads "Base (frozen sp3): VPR_LINE; rejection texts: REJ_LINE", two
   template words never filled in [R]. There is no claim there to reproduce; what I measured is in "The proofs".
3. **Two refusals change their text and are not in the list I was given** [R `p1proof/cmp-c6b.txt`]: `const_array_reject_struct_member_init.c` ("... as the
   initial value of a global or `static` pointer, or as an element's or a member's" became "... as an element's or a member's initial value") and
   `const_stat_struct_reject_static_init.c` ("at a place record 0078 item 4 does not accept" became "... of a global pointer other than the whole object's
   address as written (`&P`, ...)"). Tag and line are kept and both new texts are truer than the old; they belong in the commit's list of changed refusals.
4. **Record and code disagree on a designation in a header's contract** (record: "`K` is declared and the contract written in the primary file").
   [R] `t/k20_header_des_extern.c` (the header declares `extern const int HK[3]; extern const int *hgp;` and `hf` with `hgp == HK`; the file defines all three):
   accepted, verified. `t/k05_header_gp.c` (a header's `static inline` function over the header's own `static` `HK`, `hgp`): accepted. I see no wrong
   verification in either (another file that includes k20's header has a bodiless `hf`, whose designation is refused; k05's function is each file's own), and
   `hgn == &HN` in an external function's header contract is refused (`k18`, `k19`: record 0076 item 8). Not determined which the owner means: the text or
   the code should move.

## Notes

1. The three limits of `il-analyst-l-b-report-2.md` end in exit 3 as it says [R `v01_struct_arr_lend_holder.c`, `v03_live_holder.c`,
   `v04_local_copy_holder.c`: "internal check: Silicon's own check of the precondition"]. Fail closed.
2. **Calls before `main` are not modelled at all (older than this session, outside the diff):** `static int g = 5; void bump() { g = 99; }` with a contract, and a
   callback in an external `const` structure or pointer, keep `g == 5` in `program_start` on the base binary too [R `out/q07_ext_fn_writes.cpp.c++20.base.vpr`,
   `q09`, `q10`]; another unit's dynamic initializer can call them. Part P adds one more way in (`q08_ro_callback.cpp`). Not determined whether record 0041
   means to accept it: its item 3 speaks of writes only. A question for the owner, not for this commit.
3. Texts: a `const T *const p` that falls back (a computed address, an inside address, a `K` declared after `p`, a null) is refused as "type `const int *` (a
   pointer global variable)" [R g21 to g30, f09b, o14, o15]: the line is right, the reason is not said. `const int *q = &pv->b;` is refused by a text that lists
   "a pointer local's initial value" among the accepted places [R u04].
4. False alarms seen, all of known kinds: `overflow` in a contract that adds `*p` of an array (`e13`, `k04`: no value fact for an element in `__wf`); a call
   through a function pointer to a function that owns `gp` is `function-type` (`a05`, `l05`).
5. `t/j16_p_shadow_param.cpp` (a parameter that shadows `p`, beside six `constexpr` blocks) did not end in 300 s: not determined there; the same shadowing
   fails as it must in `e14_shadow.c`, `e14_shadow.cpp`, `e15`, `e16`, `n08`.
6. My own mistake, corrected: the first native run of q01 to q06 printed "exit status 0" (`$?` read after a command substitution in my script). The rerun
   with the status saved first gives 94; only the rerun is cited.

## What I attacked and what held (the brief's numbers; programs in `audit-p/t/`, Viper and encoder outputs in `audit-p/out/`, one entry a run in `audit-p/results.log`)

1. **Stale `gp`** [R, all exit 1]: moved by an assignment, through `&gp`, by a callee with a body, a bodiless one, a function pointer, a parameter alias, in a
   loop, a branch, a `switch`, behind a `goto`, in recursion (a01 to a11, r02), then read, compared, copied or lent; `gp == K` stale in a `requires`, an
   invariant (the loop's own write and a callee's), an `ensures`, under `!=`, `?:`, `||`, `!`, in both arms (b01 to b07, h13 to h20, r07). Eight again in C++.
2. **Writes into `K`** [R: `permission`, `invalid-free` or refused]: through `(int *)gp`, a local copy, `int *gp = (int *)K;`, `int *const p = (int *)K;`,
   `owns(*gp)`, `owns_range`, `free`, `memset`/`memcpy` (refused: `byte_range`), a structure member, an atom over `p` (c01 to c09, o16 to o20; three in C++).
   `gp`, `gq`, `p` and `K`'s own name in one function: one group a block [R `lvcount.py` over six files: no clause list has two rows for one block], and the
   store still fails (c08, c08b, c08c).
3. **Vacuity** [R]: `check(1 == 2)` fails at the end of `main`, of a holder, behind a loop with `gp == K`, a call and two lends (d01, d02, d03b; d03c without
   it verifies), and with five pointers over six blocks of four shapes while the sum read through them is proved (d04).
4. **The value at the start** [R]: C `static`, external, tentative then defined, `extern` first, with `pp = &gp` and a member `&gp`: known, which is right in C
   (f05ok, f10, f11); C++ external and `inline`: unknown (f02, f04); C++ `static` reached through an external `pp` or member: unknown (f15, f16); unnamed
   namespace: known (f03ok). A dynamic initializer in the file, `main` with a `requires`, a mutable `static` local, a `K` declared after the pointer: refused
   (f01, f13, f14, f09 to f09e). **The hole is here: B1, B2.**
5. **(a)** [R]: a wrong leaf, element, block or type through `*p`, `p[i]`, `p->m`, `(*p).m`, nested members, an array member's element, an array of structures
   (m01 to m03: the wrong twin fails, the right one verifies, both modes; natively the right ones hold with gcc 16 and g++ 16); `bool`, enumerations, `char`,
   `short`, `long long`, the zeros of a `static const` without initializer (s09 to s11). What C++ folds, in an enumerator, a `const`'s initializer, a `case`
   label, a contract, a `?:` (j01 to j15: wrong ones fail, right ones verify): no folded value without its tree. `p` shadowed by a parameter, a local, a
   `static` local over another block (e14 to e16, n08). `sizeof p` is 8 (e26, e27). `p == q`, `p == &N2`, `gp == p2`: refused. A copy of `*pv`, a by-value
   argument, `&p[1]`, arguments, a loop, local initializers (u01 to u12). The C++ family: an `inline` variable and a `static` local of an external `inline`
   function are refused by the new text; a template, a class member, a lambda, a local class are refused before it (i02 to i12). A header's external contract
   over a private `p` is refused (k06 to k17); `pure`, a lemma, a quantifier, a function type over a block are refused (w01 to w08, k02, k03).
6. **The address** [R, g01 to g35, o01 to o12, o14, o15, s01 to s07]: only `K`, `&K`, `&*K`, a macro for them and `const`-only casts pass. `?:` (also with both arms `K`),
   `_Generic`, `__builtin_choose_expr`, an integer or `void *` round trip, another element type, `char` against `unsigned char`, a row, a flattened matrix,
   `&K[0]`, `&K[1]`, `K + 1`, `*&K`, a member, a structure's first member, a scalar as a structure, a literal, a compound literal, `&K` of an array: refused.
   `volatile`, `_Atomic`, `restrict`, `thread_local`, `weak`, an asm label on `gp`, `p` or `K`; a `K` that is itself refused: refused. Members and elements
   that hold `K` are still refused (o23).
7. **The designation** [R]: one pair only: `gp == K2`, `gp == p2`, `gn == &N2`, a `void *` conversion: refused. `K == gp`, `p == gp`, `&N == gn` in code and
   in a contract: verified where true (h03ok, n05). `!=` over a scalar, a structure, an array, through `p` and through locals fails where false, both modes
   (n01 to n08): no second block stands for one object. `old`, `pure`, bodiless, a lemma, a function type, `main`'s contract: refused. `gp == K` with no atom
   on `gp`: `permission` (r06).
8. **The lends** [R, reading and runs]: none of my 243 `.vpr` files and none of the 24 `const_ptr_init_*` self-test files has an `inhale` or an `assume`;
   the lowering's diff adds rows and amounts only, no method; every amount is an argument of a call whose precondition Silicon checks. So no row of Part P can
   hand out permission: a wrong amount ends in `permission` or exit 3, never in a proof [I from that]. Runs: to a holder of `K` while `gp == K`: `permission`
   (r04); a callee that keeps the share: the next holder's call is `permission` (l02); a non-holder through `pp` reads with the lend and not without it (x01,
   x01w, x02); beyond the block (r01, r01b).
9. **Holders** [R `src/vir/vir.cpp:6251` on]: `held_blocks` asks `through_pointers` for the body, `requires`, `ensures` and, through `read_only_in_stmt`, the
   loop clauses. The two callers that keep the default (`src/backend/encode.cpp:12126`, `30112`) are refusals of a block's name in a function that holds
   nothing; with the default a name of `gp` alone is not refused there, and such a function holds nothing either way, so `*gp` in it needs a lent amount. I
   found no reader of `K` that is neither a holder nor lent to.

## The proofs (item 10): reproduced by my own runs, the orchestrator's p1 proof did not exist yet

- [R] **Self-test:** `frozen/p1/cerastes-vir-selftest audit-p/p1proof/st`: "5971 lowering cases written ..., 1915 rejection cases checked, 1 problems", the
  problem `rosg1rej_k12_ptr_global_target` (question 1540). `tools/cmpreg.py base/st audit-p/p1proof/st`: "11876 vs 11942 files; differ 0; only first 0; only
  second 66".
- [R] **Every test's Viper:** `scripts/regen_vpr.py` with the frozen p1 binary from `p1-wt` (`audit-p/regen-p1.sh`: "files expected 18717, written 18717,
  missing 0"). `tools/cmpreg.py base/vpr audit-p/p1proof/vpr`: "37426 vs 37434 files; differ 0; only first 0; only second 8", the eight being the owed
  `forall_const_table_contract{,_wrong}.c`. `frozen/p1/cerastes` and `p1-wt/build/cerastes` have one sha256.
- [R] **Every refusal's raw output** (`tools/rejtexts.py`, 7,054 runs, `audit-p/p1proof/rej-out`; `audit-p/cmprej.py`, paths normalized as `tools/cmprej.sh`
  does). Against c6b (Part P alone, `p1proof/cmp-c6b.txt`): "7054 compared, 8 differ": the two pins of question 1540 in both modes
  (`const_array_reject_ptr_global_init.c`: now exit 1, `permission` at L13; `const_stat_scalar_reject_ptr_global_init.c`: now **verified**, exit 0), and the
  two text-only changes of should-fix 3. Against the base (`p1proof/cmp-base.txt`): 96 differ, 4 in tag or exit (the same two pins), 92 in text only, each of them
  either a text difference of c6b against the base (92 files there, Part S's own proof: `p1proof/cmp-base-c6b.txt`) or one of the four of should-fix 3.
- [R] **The diff:** no `inhale`, `assume` or axiom added (`git diff 1999ff690d 6e76f96a50 -- src | grep`: the one hit, `k.trusted(f)`, is a self-test's bodiless
  function). The changed conditions of existing lend rows in `lower.cpp` (`own_live_perm`, `own_cell_perm` over `callee_held`) are behind `gp_lend`, which
  needs a pointer global with a read-only target: no base program has one (K12 refused it).

## Not reached

Predicates (read only: `spec_scan_expr` refuses `p` as it refuses `K`); a dispatcher or a by-value structure as the lend's place; a `K` declared in a system
header; `cerastes_old` in its C++ spelling (read only: `designated_block` gives up under `old`); the vlibc fixture refusals (`tools/vlrej.py`); contracts that
run (`run_contracts.py`); the lint's rules for the new rows (Audit L's).
