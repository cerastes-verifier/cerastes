# Audit 744, scoped re-read: `m5b-744`, `1c84f4d9fc..990070e2dd` (3 commits) -- 2026-12-23 15:03Z to 15:08Z

## Verdict
**No blocking item. My item 1 is closed, my item 3 is closed.**  A redeclared alias template whose contracts differ is
error 3607 in every form asked about, and nothing without a flagged attribute changes.  All of it run [R] with copies of
the two binaries: the old tip (`744/c4-bin`, the same file as my first audit's copy) and the new one (`744/stock/bin`,
linked after the last source change; the fork worktree is clean at `990070e2dd`).

## The question, form by form [R] (old tip silent, new tip one error at the later declaration, unless said)
- either order; `F *` against `G *`; function types; `--c++20` with clang 21 emulation, plain, `-A`, `--c++17`;
- three declarations (the third against the first; also F, plain, F: error at the second);
- a member alias template of a class, of a class template (not instantiated and instantiated, with the class's and
  its own parameters in the type);
- out of its class (`template<class U> using C::A = ...`): "qualified name is not allowed", before and after; in a
  local class: not allowed, before and after;
- constrained (`template<Any U>`, a requires-clause); a constraint on one only: EDG's error already, now with 3607 too;
- a namespace opened again, an inline namespace opened again, an unnamed namespace opened again;
- other parameter names, a pack, a template template parameter, non-type and `auto` parameters, a default argument on
  one of the two, references, pointers to members (also of a dependent class), `decltype` of a variable, through
  another alias template (`A2 = A<U>` against `int (*)(int)`);
- **an included header**: first half in a user header and in a system header (`--sys_include`), second half in the
  file; and the second half in a system header after the file's: the error is given inside the system header;
- **a precompiled header**: with address randomization off (`setarch -R`; without it the stock build drops the PCH,
  which is why my first audit could not look) EDG reports "using precompiled header file", and both a redeclared alias
  template and a redeclared typedef whose first half is in the PCH give the error, with the note in the header; the
  same spelling is accepted;
- after a using-declaration (`using N::A; template<class U> using A = ...`): EDG takes it as a redeclaration of
  `N::A` (silent before); now the error.  An inline namespace and its parent: "A is ambiguous" at the use, as before.

**Still silent when the contracts differ, one shape:** `template<class U> using A = typename W<U, F *>::type;` against
`typename W<U, int (*)(int)>::type`, and `typename U::template X<F *>` against `X<int (*)(int)>` (`a_member_dep` in
`d1.txt`).  It is the template-argument class that the texts now name and that is left for M5 (my first report's item
4); a member TYPE of a dependent specialization is not literally in the wording (note 1).

## Without a flagged attribute [R]
- Differential, old tip against new tip, the lane's `744/diffrun.py`: 12211 files, 14570 cases; differences only in the
  12 new error cases, in `SemaCXX/ctad.sft.cpp` (the same internal assertion with both, `templates.c` line 46537 against
  46545: the 8 added lines) and in the two coroutine files that crash at random with both.  As report 3 says.
- 153 `GH-*` files naming `r_` attributes: same summaries, old and new (`GH-spec-only-empty-decl-c` fails with both).
- Alias templates declared twice alike without a list, in the shapes where the two sides are two entries (a dependent
  specialization, a member of one, packs, a template template parameter, `decltype`, an array bound, a member alias
  template, one in an instantiated class template): accepted before and after (`b_nolist_shapes`).
- Malformed ones (no `=`, no type, an undeclared type, `auto`, another parameter list, a class template of the same
  name): the same diagnostics, no crash; one case gains 3607 after EDG's own error.
- With a list, alike twice: accepted (`F *`, `void (*)(W<U, int>, F *)`, `A<U>` against `F *`); `W<U, F *>` alike
  twice is the error (known and decided).

## Tests and texts [R]
- The 12 cases of `GH-typedef-ptr-redecl-alias-err` are all accepted by the old tip and pass at the new one; all 26
  `GH-typedef*` files pass at the new tip (the `ptr-redecl` ones with `cpfe-cp` too); on the old tip everything but
  those 12 passes, so `46630466e3` is tests of what holds.  The error tests now have two `match_regex` lines (the
  line with the note's line; `^1 error detected`), and the runner wants both: my first report's item 6 is answered,
  but for the error-type exit, which still has no case (the lane says so).
- `ext_intf.rst`, `attribute.h`, the pending note and `744/upstream-section.md` now name the alias template check and
  the four unchecked classes; they agree with what I measured.
- No `cerastes` string, no trailer, no `il_def.h` or `il_display.c` change in the three commits.

## Notes (none blocking)
1. Wording: the third bullet of `.../m5b-fork-744/doc/source/ext_intf.rst` ("a member template of a dependent type")
   and the section's "dependent template-name types" do not cover `typename W<U, F *>::type` (a member type of a
   dependent specialization), which is silent too, while `W<U, F *>` itself against `W<U, int (*)(int)>` is the error.
2. `744/upstream-section.md` has no row for `990070e2dd` (the documentation commit).
3. Function types as the alias (`using A = int(int);` then `using A = F;`): the error is at `F`'s attribute, not at
   the alias template (the position rule of §5.16; the lane's test case 4 pins it).

## Not reproduced
- Items 2 and 5 of my first report: the orchestrator says each form is refused by cerastes on M4.7's build; I did not
  run cerastes.  EDG's harness, the gcc build, IFC modules, several translation units: not run.

Files: `/tmp/claude-1000/s/398352668150/scratchpad/audit-744/` -- `run2.py`, `d1.txt`, `d2.txt`, `d3.txt` (43 programs, 89 mode
runs each on the old and the new tip; the two PCH programs apart), `diffrun2.mine.txt`, `r2_old.txt`, `r2_new.txt`, `pch/`.  Nothing written in any repository; no process
left running.
