# edg-fork-m-2, report 2 (2026-12-23 04:55Z): the trial assembly (parts A to C)

## Outcome
- **`m5b-asm` = `81af5f444b` + 14 commits, tip `e5e358c3a9`.** Builds, 0 `warning:` lines after every commit [R].
  `cerastes-m5b` stays at `81af5f444b` [R]. Nothing run on the box. Nothing of mine is running.
- **One conflict, which I resolved myself** (the briefing's item 2 gives that to the lane's agent; this is the trial
  branch): Q's last commit `2a4dedefe5`, `tests/expectations/edg_x86_64_cp/changes.log`, the merge's `EDGcpfe27177`
  line against Q's 40 appended lines. Union, upstream's line first; the file equals ours + Q's 40 added lines, no
  duplicate key [R]. Redo it the same way (or send it to lane Q) when the commits go onto `cerastes-m5b`.
- **No finding against a fork rule.** Every change of a GH test's output against the merge belongs to a named commit;
  no `fn` case is accepted; six `fp` cases are refused with clang mode forced, none by a defect of the new commits.

## A and B: the commits (lane commit -> on m5b-asm)
Q: 19d5ffbaba->dec7d447a6, fe010cf33c->3c275f1747, 3c2c9532db->e6cd4ebb63, aaf0debff5->e23578b8cc,
f663999699->f348840674, 190caa2499->97e44fa38a, aac8da5bc5->0e88768d37, 2a4dedefe5->e00957e2e3.
R: 5a68cb29c4+37a500b974->294ac59c69, e1d13e0be3->ecc39582bd, 15bc3c9493->1596299dd7, a33326287d->acffe48fb3,
37694e3910->c893f76fb6, fe7558c42c->e5e358c3a9.
The folded message: the first's subject and body, plus one sentence of the second's (which keeps its note that the
declaration of a lambda still counts errors issued before). No trailer, no `cerastes` string in added lines, `il_def.h`
untouched [R]. `il.h` gains an internal scan struct and prototypes (lane R's, not an IL structure).

**Each commit's tests, parent build against own build** (`sft2.py`, cpfe and cpfe-cp; `$S/m/asm/logs/`):
- Fail on the parent, pass on the commit: dec7d447a6, 3c275f1747, e6cd4ebb63, e23578b8cc, ecc39582bd, 1596299dd7,
  acffe48fb3, e5e358c3a9.
- Tests or note only, pass on the parent: 97e44fa38a (note), 0e88768d37, e00957e2e3, c893f76fb6.
- 294ac59c69 has no new test: `GH-postfunc-subst-error` 10, 11, 14 give one error more than recorded on the merge; at
  the tip their unwrapped output equals the recording (header line and file name aside) [R].
- **f348840674 changes `attribute.c` and has no test** (rule 6). Lane Q's report 3: checked with a temporary
  registration (the internal error for a non-routine target); the told-by-name part has none.

**Automatic merges.** `git range-diff`: Q's eight and R's last five are identical patches with identical context; the
folded commit has the same +/- lines as 5a68cb29c4..37a500b974. Of the four files both lanes change: no function in
`attribute.c` or `class_decl.c` is changed by both; `changes.log` at the tip = merge + Q's 40 + R's 80 lines, no
duplicate; `ext_intf.rst`'s paragraphs read coherently together [R]. Cosmetic (lane Q): two new lines of
`ext_intf.rst` are 119 and 108 columns (three more are 80 or 81, and one line of `attribute.h` is 81).
One interaction I did not probe: a declarator list copies a registered attribute per declarator, so R's lambda checks
run once per declarator [I]; no test of either lane combines them.

**GH tests, tip against merge** (`$S/m/asm/cmp-gh2.py`, output `cmp-tip.txt`): 166 files, 2310 runs, 407 differ: all in
the lanes' 27 new test files, plus `GH-postfunc-subst-error` cases 10, 11, 14 (294ac59c69) [R].
**At the tip, `cpfe`:** every GH case passes; the three `FAIL` of `GH-spec-only-empty-decl-c` are the runner not parsing
`;fp`/`;fn` (run by hand: same results at merge and tip, as the test expects by status). `cpfe-cp`: every other failing
case has a `REQUIREMENTS NOT MET` line in the log.
**Recordings:** every new test with a `match_regex` has one recording per case; the three lambda `-ok` tests of lane R
have none. `_cp` lines exist for R's six files and Q's two clang ones; whether the harness asks for more is run T's.

**Phase 1's comparison** (report 1) paired `//options:` entries wrongly for tests without `//cases:`. Rerun with the
corrected pairing, c7c4769bca against the merge: 139 files, 1750 runs, one differs, by a compilation timestamp in an
`--il_display` listing [R: cmp-base-merge.txt]. Report 1's conclusion stands.

## C: the embedding verifier's mode (`--clang_version=210108`, C++ also no deferral and `--instantiate=used`)
Audit M2's `fnclang2.py` and `fpclang.py` with the paths changed, plus `fnpaired.py` (fpclang's pairing for `fn`
cases, since `fnclang2.py`'s cross product misses entries beyond `//cases:`). MS-option cases are skipped by all three;
status only, no regexes.
- `fn`: 876 runs paired, **0 accepted** as written or forced. `fnclang2.py`: 2608 runs, 2 "accepted", both `fp` cases of
  `GH-spec-only-empty-decl-c` run as `fn` by the script.
- `fp`: 272 runs, 0 refused as written, **6 refused forced**:
  - known: `GH-postfunc-gnu` (3607); `GH-spec-in-class` (`--strict` option conflict, 1027);
    `GH-first-decl-clang-variadic-ok` 1 and 2 (1846: deferral off).
  - new: `GH-first-decl-c-ok` 2 (error 3561: the case uses a K&R definition in C23 under GNU mode; clang mode rejects
    the language form, not the attribute).
  - new: `GH-first-decl-gnu-ok` 1 (1885 twice: clang mode allows no standard attribute on a friend declaration that
    is not a definition, also `[[maybe_unused]]` on the merge build; then 1846 on the next declaration, which follows
    from the dropped friend attribute). Fail-closed; a GNU-only form.
  - `GH-first-decl-clang-body-ok`, listed as known, now passes: e00957e2e3 changed its option to `--no_parse_templates`.

## Not run
Run M, run T, EDG's harness, code generation, the cerastes configuration build. A commit added on top after the second
read of fe7558c42c is not here.

Files: `$S/edg-fork-m-state.md`, `$S/m/asm/`, worktree `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-asm`.
