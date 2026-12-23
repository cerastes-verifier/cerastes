# Audit 745: fork commits a12b846742 + b75a94617a (`RAF_INCOMPLETE_PLACE_OPERANDS`)

Auditor run 2026-12-23 14:35Z to 14:58Z (one round). [R] = I ran it or read it in this run; [I] = inferred.
Paths: F = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-745 (clean, b75a94617a),
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b, S = W/build/m5b/s1b,
A = /tmp/claude-1000/s/398352668150/scratchpad/audit-745 (probes A/p, A/w, A/il; runner A/run.sh; binaries A/bin =
copy of S/745/stock/bin, cpfe sha256 eb03dd46...).  Modes: C `--c23 --clang_version=210108`; C++ `CM=1 --c++20`.

## Verdict

**No blocking finding.** For C, which is the ask, I found no accepted program whose contract differs from the same
contract written after the completion, and none whose operand type is never complete. For C++ the answer to the
briefing's question is **yes, such programs exist** (item 1): they are accepted silently where the parent refused,
and the commit's texts say the opposite. I could not show that cerastes verifies a wrong program through them
(cerastes reads one IL tree, refuses a struct with a base class and refuses variadic user functions: read, not run),
so I rate item 1 "should fix", with the cerastes side **not determined** (no cerastes build has the flag).

## Blocking items

None.

## Findings

1. **should fix (C++ only): the same contract text can mean something else before and after the completion; accepted
   silently.** `F/src/exprutil.c:11695-11731` (`is_accepted_incomplete_place`) accepts the operand whatever chose the
   callee or built the operand. All [R], each accepted with one declaration and "does not match" when the same text is
   repeated after the completion:
   - callee: `bool pred(const Base &); bool pred(...); struct D; void f(D *d) [[edg::r_place(pred(*d))]]; struct D : Base {};`
     calls `pred(...)`; after the completion it calls `pred(const Base &)` (A/p/c2.cpp, c2r.cpp; with the first overload
     deleted the after form is an error and the before form is accepted: c2d.cpp). Same with a conversion function of
     the completed class (c2.cpp `E`, c2x.cpp), with a hidden friend found by argument-dependent lookup (d6.cpp), and
     in a class before a later conversion function (c3.cpp, c3r.cpp). The parent refuses all of these (c2p.cpp on HEAD
     with `r_pre` and on the parent binary: "incomplete type").
     `F/tests/tests/changes/GH-incomplete-place-ok.sft.cpp:26` pins one such form as accepted (`X(*p)`, `X(...)`).
   - operand: `owns(*(D *)bp)` with `D` incomplete is a reinterpreting cast; after `struct D : A, Base` it is an
     adjusting cast, another place (k1s.cpp accepted, k1.cpp mismatch). `owns(*&r)` is the built-in `&` before and
     `w::operator&` after (c4.cpp, c4r.cpp). These two are C++'s own "unspecified" cases and **older than the commit**
     wherever no conversion to a prvalue is needed: `[[edg::r_pre(towns(*(D *)bp))]]` with `towns(const T &)` and
     `owns(*(Base *)d)` with `D` incomplete are accepted on the parent binary too (k2s.cpp, k3.cpp). The commit adds
     the places of the incomplete type itself.
   - Wrong texts: `F/src/pending_changes/gh-incomplete-place-operands.txt:16-17` and the commit message ("converted
     as it is when the type is complete"); `F/doc/source/ext_intf.rst:5346-5347,5355-5358` and `F/src/attribute.h:518-532`
     name the empty class as the only difference.
   - C is not affected [R]: clang's `overloadable` gives C an overload set, but the choice does not depend on the
     completion (d7c.c refused; d7b.c differs only through a later declaration, as for a complete type).
   - cerastes reach, **not determined**: `cerastes_owns`, `cerastes_reads`, `cerastes_live` are recognised by name
     only (`W/src/backend/encode.cpp:20686-20696`; the entity check at :20676-20684 leaves them out), a struct with a
     base class is refused (`encode.cpp:43419-43421`), variadic routines are refused (`encode.cpp:7112`, `:11572`).
     What settles it: once the pin has the flag, must-fail (or pinned) cerastes tests in C++ for a contract written
     before the completion with (a) a hidden friend or free overload named `cerastes_owns`, (b) a class with a
     conversion function, (c) `cerastes_owns(*(D *)bp)`; and the same three with today's `cerastes::owns` (k2s/k3 are
     reachable without the flag).
   - Fail-closed options: keep today's error in C++ (the ask is C; C++ has `cerastes::owns(const T &)`, accepted
     already), or state the limit in the three texts and leave the refusal to cerastes.

2. **should fix (tests cannot tell the two refusals apart).** `F/tests/tests/changes/GH-incomplete-place-c.sft.c`
   cases 6, 7, 8, 11, 12 (lines 39-60) and `GH-incomplete-place.sft.cpp` cases 4, 5, 6, 8 to 14 (lines 28-56) never
   complete `w`, so "refused at the place" and "accepted, then refused at the end of the unit" give the same message
   on the same line: a regression that let the flag into `sizeof`, a lambda, a template or `?:` would pass them.
   The behaviour itself is right [R]: with `struct w { int n; };` appended every one is still refused at the place
   (A/p/v6 v7 v8 v11 v12 .c, vg.c for `_Generic`/`_Alignof`/`__builtin_constant_p`; x4 to x14 .cpp, x15.cpp for
   `typeid`/`alignof`/a template argument). Add the completion to those cases.

3. **should fix (untested combinations).** No flagged test attribute has a signature other than `(Xb)`/`(R,Xb)`
   (`F/src/attribute.c:13623-13629`), and cerastes will set the flag on `decreases`, `(X+)` on `r|s:+i!`; none
   combines the flag with `RAF_FIRST_DECLARATION`. No test file for several units or a precompiled header (the
   author says so); the `fn` files run only `--c++20`/`--c23`, not the clang modes (they pass there [R], below).

4. **note (C): a tag of the prototype of a function definition, completed in its body, is accepted.**
   `void f(struct w *p) [[edg::r_place(owns(*p))]] { struct w { int n; }; }` (A/p/e5.c `f`, `g`; a nested block is
   refused, `h`) [R]. Correct C (one scope), but new: the contract owns a structure that only the function's own body
   declares. The comment at `GH-incomplete-place-c.sft.c:24` ("cannot be completed") holds for a declaration only.
   cerastes should pin what it does with it (not run).

5. **note (older than the commit, not changed by it): `--microsoft_bugs`.** `F/src/exprutil.c:11758-11765,11797-11801`.
   On HEAD a flagged attribute's direct operand is now an error when never completed (stricter than the parent), but
   an unflagged attribute, and `sizeof(owns(*p))` in a flagged one, accept a never-completed class (A/w/ms2.cpp,
   ms.c: rc 0 with `--c++20 --microsoft_bugs` and `--c23 --microsoft --microsoft_bugs`) [R]. The mode cannot be
   combined with `--clang_version` ("language modes specified are incompatible") [R]. cerastes's driver and
   `refuse_unsupported_mode` (`W/src/backend/run_state.cpp:31-45`) do not refuse it [R, read]; whether a cerastes run
   can be in that mode: **not determined** (settles it: `cerastes verify --microsoft_bugs` on `CERASTES_CHECK(cerastes_owns(*p))`
   with `p` of a never-completed type). My answer to the author's question: refuse it in flagged attributes, or have
   cerastes refuse the mode.

6. **note.** "Only an indirection" is syntactic: `owns(*&v)` is accepted where `owns(v)` is refused (c4.cpp against
   v11.c) [R]. Harmless (the type is recorded and checked), but the texts present it as a restriction.

7. **note.** The list holds pointers to types in function memory regions (`F/src/attribute.c:1423-1485`); regions can
   be freed before the end of a unit (`F/src/il.c:31239-31253`). Not reproduced: never-completed block tags in unused
   inline, static and member functions are reported with and without code generation and
   `--remove_unneeded_entities` (A/p/r1.c, r1.cpp) [R]. cerastes keeps every body (`DEFAULT_REMOVE_UNNEEDED_ENTITIES=0`).

8. **note.** `S/744/parent-bin` served as the parent binary; nothing records what it was built from. It has no
   `edg::r_place` and gives the same results as HEAD on the 138 other attribute tests.

## Reproduced

- The four test files: 39 of 39 pass on HEAD, also `GH-incomplete-place-c` with `--clang_version=210108`, both C++
  files with `--clang_version=210108 --no_defer_parse_function_templates --instantiate=used`, and with `cpfe-cp`.
- **Fails on its parent, two proofs:** (a) the four files on the parent binary: 37 of 39 fail (C cases 5 and 13
  pass, as reported); (b) `r_pre`/`r_tpre` in place of the flagged attributes (A/p/par2.c): "incomplete type" on the
  parent and on HEAD, while `r_place` is accepted on HEAD (par1.c).
- Regression: the 138 other `GH-*` files that use the test attributes give the same summary and failing output on
  HEAD and on the parent binary (A/reg-head.txt, A/reg-parent.txt; one file, `GH-spec-only-empty-decl-c`, fails 3
  cases on both under the local tool; not examined).
- Refused, because never completed or because the form is not an accepted one: forward declaration, another scope of the same name (A/p/e1.c, c1.cpp),
  a block redeclaration with another `struct w` (e2, e3, e3b), a tag completed as another kind (e4), an enumeration
  (e6), an included file and a system header (e8.c; A/w/s1.c with `#pragma GCC system_header` and `--sys_include`,
  s2.c with a line marker), a tag completed inside the contract itself (g1.c, refused by the spec-only tag rule),
  template instance members (d2, d2b), explicit specializations (d3, an over-refusal), a lambda body statement and a
  variadic template (g5.cpp); two C units and two C++ units in both orders, also when the other unit completes a
  type of that name (A/w/t*.c, u*.cpp); a precompiled header created and used, completed or not (A/w/m*.c);
  `-w`, `--diag_suppress=70`, `--diag_warning=70`, `--diag_remark=70` leave it an error.
- Same argument tree before and after: my own comparison of raw `--il_display` blocks for a C function plus typedef
  with `const`, and for a C++ class with a copy constructor, destructor and virtual function, pointer and reference
  operands (A/il): identical apart from addresses. The author's other 13 pairs: read (S/745/ilcmp.py), not re-run.
- Nothing lost at `...` in C++: `explicit`/private/deleted copy constructor, deleted destructor, `final`, virtual
  base, reference and const members, `volatile`: accepted before and after alike (c5.cpp, c5a.cpp, d1.cpp).
- A later-defined constant folding the operand (d4.cpp) also mismatches with a complete type (d4b.cpp): not the flag's.
- Outside a flagged argument: one call site passes the flag (`F/src/attribute.c:3879-3883`), new stack entries clear
  it (`F/src/exprutil.c:1861`), the type exemption is set only around one conversion (`:11755-11757`) [R, read].
- No IL file in the diff, no `cerastes` string, no attribution trailer, worktree clean.
- cerastes side [R, read only]: the back end runs after `fe_wrapup` and not after an error (`F/src/cfe.c:142-153`,
  `W/src/backend/run_state.cpp:52`); the registration has no callback, so no reader sees the type before the end.

## Not looked at

Modules; a build with cerastes's macro set or `USE_CCTOR_TO_PASS_CLASS_TO_ELLIPSIS`; any cerastes run with the flag
(none exists), so every statement about cerastes's encoder is from reading; EDG's docker harness and the `.rto`
recordings beyond three samples; spec-only code `(D)` holding a flagged declaration; `S/745/upstream-section.md`;
the generated C of the accepted tests; `_Atomic` operands beyond the author's comparison.
