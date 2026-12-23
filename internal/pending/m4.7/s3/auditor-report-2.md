# Auditor report 2 (M4.7 session 3): the pin's guard (commit 3), question 736's rule

Started 2026-12-22 16:24 UTC. [R] = read in code or output produced this session; [I] = inferred.

## Point 1: commit 3's object (`refs/tmp/m4.7-s3-c3` = `8d1a8f55`), `src` and `third_party/edg`

**Verdict: clean. A macro guard and the gitlink, nothing else. No blocking, no should-fix.**

- [R] `git show 8d1a8f55 -- src third_party/edg` prints two hunks only: `src/backend/register_attributes.cpp` +6 lines
  (lines 42 to 46: `#if !EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES` / `#error ...` / `#endif`, between clang-format off/on), and the
  gitlink `third_party/edg` `f6ef17b29e` -> `0fb5ec0fc8`.
- [R] No flag is set on any attribute: `git show 8d1a8f55:src/backend/register_attributes.cpp | grep RAF_` shows
  `RAF_TYPEDEF_FUNCTION_TYPE` only inside the `#error` text (line 44); `kContract` is still
  `RAF_ENTITY_ATTACHED | RAF_MUST_MATCH` (line 51) and every table row carries the flags it had. `git grep` of the commit's
  `src include cmake scripts` finds the two names on lines 42 and 44 only.
- [R] The guard can fire and can pass: the macro is `#define EDG_TYPEDEF_FUNCTION_TYPE_ATTRIBUTES 1` at `src/attribute.h:413` of
  the fork's `0fb5ec0fc8` (and `RAF_TYPEDEF_FUNCTION_TYPE 0x8` at :456); `attribute.h` is included at line 21 of
  `register_attributes.cpp`, before the guard; an undefined macro reads as 0 in `#if`, so an EDG without the series stops the build.
- [R] The fork's only attributes with the flag are EDG's test table (`edg::r_tpre`, `r_tpost`, `r_tany`, `attribute.c:13318` to
  13323), under `#if INCLUDE_EDG_TEST_ATTRIBUTES`; cerastes's configuration has it 0 (`cmake/EdgFrontEnd.cmake:75`, required 0 by
  `src/backend/edg_il.h:48` and `scripts/check_edg_config.sh:55`). So no attribute with the flag is registered in cerastes-fe. [I]
- Not done (outside the two minutes): the five fork commits' own content (`f6ef17b29e..0fb5ec0fc8`) was not re-read here; whether
  the unflagged path of the fork behaves as before on cerastes's suite is the check's evidence, not this re-read's.

## Point 2: question 736's diff (`refs/tmp/m4.7-s3-s736` = `65f93d74`, parent `d38b89dc`)

**Verdict: one blocking finding (B1, a residue of Audit F's B1 that still says `verified`), one should-fix for Part C (S1), notes.
The diff itself is refusal only, terminates, and closes every other shape I could build from what VIR accepts today.**

Binary used: `$S/frozen/s736/` did not exist during the 25 minutes (16:24 to 16:40 UTC). I ran `$S/audit-736-wt/build/cerastes`
(linked 16:27 UTC, worktree at `65f93d74`, sha256 `95932e95...`), with `$W/build/env.sh` for the pinned tools and
`CERASTES_INCLUDE_DIR=$S/audit-736-wt/include`. Compare the sha256 with the frozen copy before relying on [R] below. Acceptance of
member kinds was first read with `$S/frozen/head/cerastes` (same answers). Probes: `$S/audit-736/p/`; outputs: `$S/audit-736/out-s736/`,
`out-head/`, `cc/`. "No Silicon" = the hook `--cerastes_verify_selftest=silicon_timeout`: exit 2 with the diagnostic = refused, exit 3
"Silicon did not finish within 0 seconds" = the encoder and `check_program` let it through. Two Silicon runs in all (p03r, p60).

### Blocking

**B1 [R]. Array members of different counts: still `verified`, and the check is false at run time (clang at every level, gcc at -O0).**
`same_for_output` keeps two arrays apart unless `a.count == b.count` (`src/vir/vir.cpp:4011` to 4015 at the ref), and
`same_struct_for_output` compares members with it (`:3990` to 3994). C's compatibility is not transitive there: an array of unknown
bound is compatible with an array of any bound (C 6.7.6.2p6), so one structure of another file whose last member is a flexible array
member is compatible (6.2.7p1, as written) with two structures of this file that differ only in that member's count. [I for the
reading of the standard; R for the rest]
- `p/p03r_array_count_rev.c`: `typedef struct { int v; int a[2]; } A; typedef struct { int v; int a[1]; } B;`, then Audit F's
  program unchanged (`B* get(void)` without a body, `A* where(void)` returns `&s` of a `static A s`, `use` writes 1 through `get()`,
  0 through `where()`, and checks `a->v == 1`). The other file, `p/other_fam.c`:
  `typedef struct { int v; int a[]; } C; C* where(void); C* get(void) { return where(); }` (no cast).
- [R] `timeout 300 nice -n 19 $S/audit-736-wt/build/cerastes verify p03r_array_count_rev.c --std=c23`: **exit 0, "verified (2
  functions; ...)"** (`out-s736/p03r.silicon.out`).
- [R] `gcc-16` and `clang-21`, `-std=c23 -Wall -Wextra -pedantic`, the pair linked with `p/main.c`: **no diagnostic** in any of the
  six builds. Run: clang-21 `-O0`, `-O2`, `-O2 -flto`: **"use() returned 0 (the check claims 1)"**; gcc-16 `-O0`: 0; gcc-16 `-O2`
  and `-O2 -flto`: 1. (With `-std=c17` the only diagnostics are `cerastes.h`'s own under `-pedantic`.)
- So gcc at -O2 reads the two as not aliasing, clang does not at any level. Audit F's base case printed 0 in all six builds; its
  tagged `void *` route printed 1 in both compilers at -O2 and was set aside for that. This one is in between, and has neither a cast
  nor a diagnostic: I rate it blocking for the claim that B1 is closed. The record's text ("member types that the test itself reads
  as one") does not cover it, so the rule needs a line before the code: **a decision for the orchestrator** (record 0076 item 8 (C)).
- Narrowest fail-closed change [I]: in the comparison of members, read two arrays as one whatever their counts (drop the
  `a.count == b.count` conjunct where the test is under a structure; dropping it everywhere in `same_for_output` is simpler and is
  also refusal only). A structure with a flexible array member cannot itself be a member or an element, but it can be a pointee
  (`A0* p` against `B0* p`), so "the last member of the outermost structure only" is too narrow. Needs its must-fail test and a
  self-test case (the present case comment says "at one count").
- The other direction (`p/p03_array_count.c`: the `static` is the smaller one) [R: not refused, no Silicon run]: there `owns(*r)`
  claims an element the object does not have, so the declared contract is false in the other file: the standing assumption, a note.

### Should fix

**S1 [R that it is refused today; I for the rest]. Function types (Part C must carry this).** The last line of `same_for_output`
(`vir.cpp:4021`) reads two function-pointer types as one only by `==`. Today a pointer-to-function member is refused at the member
(`p/p06_fnptr_same.c`, `p06b_fnptr_param.c`, `p06c_fnptr_enum.c`: "a pointer-to-function member ... function pointers come with
M4.7"), so the test never meets one in a structure. The session that accepts function-pointer members (and function-pointer
`static` locals) opens the same hole unless the test is widened first: `void (*f)(A0*)` against `void (*f)(B0*)` with twins `A0`,
`B0`; `void (*f)(enum color)` against `void (*f)(unsigned)`; before C23, `int (*f)()` against any prototype. Each pair is compatible
with one type of another file. Fail-closed there: any two function-pointer types as one in this test, or a comparison of results
and parameters by the test itself; with a must-fail test in that commit.

### Notes

- N1 [R]. **What the test never meets, because the definition is refused** (both builds): pointer to an array (`int (*)[3]`,
  `int (*)[]`, `A0 (*)[2]`: p02, p18, p24), pointer to an incomplete structure (p07), `void*` member (p16), union (p09), `double`
  member (p19), `_Alignas` (p22), flexible array member in this file (p23); and by reading `Encoder::struct_info`
  (`src/backend/encode.cpp` about 44990 to 45090 at the ref): bit-fields, anonymous members, `const`, `volatile` and `_Atomic`
  members, each `refuse(...)` with `ok = false`. So "VIR has no bit-field" in the comment holds [R]. Each of these is a new case for
  this test on the day its member kind is accepted (pointers to arrays of two bounds are the same non-transitivity as B1; unions
  need the rule; bit-fields their widths): the function has no guard that would say so.
- N2 [R]. **Refused as intended** (no Silicon, exit 2, `unsupported_declaration` at the `static` local, "gives `owns` of type `B`
  that may be the local or a part of it"): the base program in C23 (p01) and C++20 with and without `extern "C"` (p30, p30b); a
  `using A = struct {...}` pair (p34); typedefs in two namespaces (p36); two namespaces' `struct P` (p31); a nested tagless
  structure by value (p04); a pointer to a twin (p05) and a pointer to a pointer to one (p11); an enumeration member against
  `unsigned` (p08); a typedef'd member (p13); `long` against `long long` (p14); `bool` members (p20); `const int*` against `int*`
  (p21: wider than C, refusal only); mutual recursion through a tagged structure that points back to both (p10); two namespaces'
  lists that point to themselves and to each other (p37: the `met` list ends the cycle); the twin as a member of the `static`
  (p53); a `static A*` against a `B**` result (p54b).
- N3 [R]. **Correct programs are not refused** (no Silicon, exit 3 at the hook): two unrelated tagless typedefs (p15), another
  member name (p15b), twins with no function without a body that gives the other type (p40b), twins beside a `static` nobody hands
  out (p41), two tags with tagless members that differ only through them (p25), a tag against a typedef (p35), two tags in C++
  (p33). Their Silicon verdicts were not run.
- N4 [R]. **Two namespaces' `struct P` with other members** (`p32`: `n1::P { int v; }`, `n2::P { int w; }`) is kept apart, as the
  record says. A C file that never completes `struct P` (`p/other_incomplete.c`) returns one as the other with no cast and no
  diagnostic; g++-16 and clang++-21 print 0 at `-O0` and **1 at `-O2` and `-O2 -flto`**, and exactly the same for the same-members
  pair p31 that the diff refuses. So both compilers read two namespaces' `P` as not aliasing: for p32 cerastes's conclusion is
  theirs (as Audit F's tagged pair), and p31's refusal is the conservative side. No action.
- N5 [R] (b). `static_handed_out`, `implicit_cover`, `cover_leaf` and `lower.cpp` are not in the diff (`git diff --stat`: `encode.cpp`
  +2, `vir.cpp`, `vir.h`, `selftest_cases75.inc`). Inside this file a pointer to a `static A` cannot become a `B*`: `(B*)&s` (p50),
  through `void*` (p51) and `(unsigned*)&s` of a `static int` (p52) are all refused (`unsupported_expression`, `unsupported_type`).
  [I] So the exact test of "handed out" loses nothing to the trick; and a block hidden under an output of the other type (rule (B)
  with the wide test) cannot be missed, because (C) refuses first: an output atom that the wide test matches and `==` does not is an
  inexact twin (`has_inexact_twin`, `vir.cpp:4063`), whatever (B) says. A local nobody hands out is never in another unit's hands.
- N6 [I, from reading; `lower.cpp`'s cover code not read] (c). The lowering gives each structure type its own Viper fields, so any
  two pointers of two types to one object are a wrong model wherever they meet. The only place where this unit and a function
  without a body both hold one object is the implicit atom of a `static` local; a global, a formal and a result of the other unit
  are each held by one side at a time, and a second `owns` on them is a false contract in the other file (the standing assumption).
  I found no other rule that concludes "two objects" from two types. Not a proof.
- N7 [R] (e). Refusal only: `same_for_output` has three callers, all in `vir.cpp` (`has_sub_object` :4059, `has_inexact_twin` :4069,
  `array_holds` through `has_sub_object`), all inside `static_unclear_output`; a wider relation makes fewer atoms skipped
  (`!has_sub_object` -> `continue`) and `listed` false more often. `untagged` is read at `vir.cpp:3980` only and written at
  `encode.cpp:44979` and in the self-test kit (`git grep`). No Viper text changes: nothing is assumed or accepted through it.
- N8 [R reading, I conclusion] (d). Termination: structures by value cannot nest in themselves; a cycle through a pointer meets its
  pair in `met` and returns. `met` also holds pairs that were compared before and returned false, and answers true for them: sound
  only because every step is a conjunction and one false ends the whole call (it is so: `&&` and `std::equal` only; one fresh `met`
  per top call, `:4024`). Cost: at most one member loop per pair of structure types per top call, plus a linear search of `met`;
  one top call per sub-object of the local, per output atom, per carrier. Small for real programs; quadratic in pairs at worst.
- N9 [R], not this diff's: `p/p60_swap_same_type.c` (one type; a paired `owns(**pp)` beside a handed-out `static`): not verified,
  with the right user error ("the contract of `swap` returns `**pp` without saying it is the object its `requires` took"), but
  exit 3 and two lines "internal check: Silicon's own check ... (cerastes bug: ...)" (`out-s736/p60.silicon.out`). Fail-closed. Not
  compared with `d38b89dc`.

### Not reached, not determined
- The frozen copy `$S/frozen/s736/` (see "Binary used"); `cerastes-vir-selftest` and the new self-test cases were not run by me.
- The tests under `$W/tests/memory/**/static_local_ext_*tagless*` were not run or reviewed (one read: `..._other_count_checked.c` is
  about the number of members, not an array's count: no test pins B1's shape either way).
- `originally_unnamed` was checked by behaviour only (C23: p01; C++20: p30, p34, p36), not against `--il_display`; C17 mode not run.
- C23's same-tag redefinition (N3037) and whether EDG holds two `struct P` of one file scope as two types: not probed (a structure
  in a block or a parameter list is refused by `struct_info`, read).
- (c) is reasoning; `lower.cpp` and `check.cpp` beyond the lines quoted were not read.
- The `-state.md` file of rule 7 was not written: the briefing limits my writes to the probes and this report.

## Round 2 (16:48 to 16:53 UTC): the fix of B1 (`refs/tmp/m4.7-s3-c3b` = `5aead166`)

**Verdict: B1 is closed, and the change is refusal only. No blocking. No other pair that C calls compatible across files is accepted
today. One should-fix, a decision and not code of this commit (S2): the `void*` route, which is older than this commit, is not "the
compilers' own conclusion" for structures without a tag under clang.**

Binary: a copy of `$W/build/cerastes` taken at 16:50 UTC, `$S/audit-736/bin/cerastes-r2`, sha256 `35906ea05ed80372...` (the value the
il-analyst-b reports). It holds the fix beside Part B's uncommitted code; the object `5aead166` itself was not built by me. Outputs:
`$S/audit-736/out-r2/`, `cc/void_*`.

### B1 closed [R]
- `git diff refs/tmp/m4.7-s3-s736 refs/tmp/m4.7-s3-c3b -- src`: `src/vir/vir.cpp` loses the conjunct `a.count == b.count` in
  `same_for_output` (and the comment says why); `src/viper/selftest_cases75.inc` gains the rejection case
  `fnptr_rej_decl_unclear_struct_array_count` and turns the passing case of the old rule into `..._array_count_name` (other counts
  beside another member name); `register_attributes.cpp` is Commit 3's guard. Nothing else under `src`.
- No Silicon: `p03r_array_count_rev.c` and `p03_array_count.c` now exit 2, `unsupported_declaration` at `static A s` with the 736
  message. Also refused: two counts behind a pointer (`r03_pointee_count.c`: `A0* p` against `B0* p`, `A0`/`B0` differing in the
  count), arrays of pointers of two counts (`r05`). `p01` still refused; `p15`, `p15b` still pass the encoder.
- The commit holds its must-fail tests (`tests/memory/negative/static_local_ext_reject_tagless_array_count.c` and `_shorter.c`, in
  `git ls-tree`); I did not run them (`run_tests.py` is not mine).
- [I] The passing self-test case that asserted the old rule was new in the unlanded 736 object, so no landed expectation changed.

### Refusal only [R, reading]
One conjunct removed, so the relation only grows; its callers are the same three (`has_sub_object`, `has_inexact_twin`,
`array_holds` through `has_sub_object`), all inside `static_unclear_output`, where a wider relation skips fewer atoms and makes
`listed` false more often (N7 above). `==`, `implicit_cover`, `cover_leaf`, `static_handed_out`, the lowering: untouched. What is
newly refused that C does not call one: arrays of two counts where no flexible array member can stand (not the last member; a row
against an array of another count). The second is right all the same (`int (*)[3]` and `int (*)[4]` are both compatible with
`int (*)[]`); the first is over-refusal of a handed-out `static` beside twins that differ in a middle array's count: narrow, fail-closed.

### Other pairs that C's compatibility makes one, among what `struct_info` accepts today: none found
- [R] `enum : bool` against `bool` (the one pair that crosses VIR kinds): refused at the enumeration (`r01`: "an enumeration with
  underlying type bool (decision 0018 item 2)"). If that is ever accepted, (C) needs it: `bool` stays apart from integers by kind.
- [R] Read as one, so refused: two different enumerations (`r02`), `enum : unsigned char` against `unsigned char` (`r06`).
- [R] Kept apart, and C agrees (no type of another file is compatible with both): `int a[1]` against `int a` (`r07`), `int a[2]`
  against `long a[1]` (`r08`), `bool` against `unsigned char` (`r10`), a plain enumeration against `bool` (`r11`).
- [R] Never reach the test: a zero-length array (`r09`, refused), a two-dimensional array member under `owns` (`r04`, refused by
  decision 0064 item 15, not by (C)). Round 1's N1 list stands; function types stay S1 (Part C).
- [I] By the list of sources of non-transitive or kind-crossing compatibility in C 6.2.7 and 6.7.6 (arrays of unknown bound,
  functions without a prototype, an enumeration and its integer type, an incomplete structure of one tag): the first is this fix,
  the second is S1, the third goes by width, the fourth needs two namespaces (N4). Not a proof.

### Should fix (a decision; older than this commit)
**S2 [R]. Through `void*` the other file returns any type as any other with no cast and no diagnostic, and for two structures
without a tag clang does not read them as not aliasing.** Soundness first: this is the unsound side of a stated assumption, not a
fail-closed limit.
- `p/p15b_other_name.c` (`A { int v; int x; }`, `B { int v; int y; }`: two types to the rule, rightly, since C calls no type
  compatible with both): **`verified`, exit 0** (`out-r2/p15b.silicon.out`).
- The other file, `p/other_void.c`: `C1* where(void); C2* get(void) { void* p = where(); return p; }` with `C1`, `C2` as `A`, `B`.
  gcc-16 and clang-21, `-std=c23 -Wall -Wextra -pedantic`: **no diagnostic**. Run: clang-21 `-O0`, `-O2`, `-O2 -flto`:
  **"use() returned 0 (the check claims 1)"**; gcc-16: 0 at `-O0`, 1 at `-O2` and `-O2 -flto`.
- Audit F set this route aside because both compilers printed 1 at -O2 for two TAGGED structures. For structures without a tag
  that ground does not hold under clang. What remains is the other ground: the function elsewhere returns an object under a type
  that is not compatible with the object's own, so its declared contract (`owns(*r)` at type `B`) is false. That is the standing
  assumption, and I think it is the right line; but the record's words for (C), "without a cast or a diagnostic", are met by this
  program too.
- Options [I]: (1) keep the rule; say in record 0076 item 8 (C) that the line is C's compatibility of the declared types (a
  conversion through `void*` in the other file is that file breaking its contract), and say on the page "Verifying a program"
  that a function defined elsewhere must return objects of the declared type; (2) fail-closed and wide: refuse a handed-out
  `static` local beside any carrier without a body that has an output atom the cover does not list exactly, whatever its type
  (every type converts through `void*`, an `int*` to a `B*` too). I would take (1). Not this commit's to settle.

### Not reached in round 2
The object `5aead166` built on its own; the self-test; any `run_tests.py` run; the record's amended text (not re-read);
`il-analyst-b-report-1.md` beyond its first 40 lines.
