# Re-read H2 (M4.6 session 6): the Audit H fixes (calloc size_params; zero_line 8-bit checker rule) -- soundness-auditor report

Window: 2026-12-18, one round, inside the 15-minute box. Advisor not called. Nothing written into the repository.

## Verdict: PASS. Blocking list: empty.

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6
Legend: [R] = I ran it and read the tool's output; [I] = read in the code only.
Evidence: /tmp/claude-1000/s/148884288000/scratchpad/h2re (p/ the programs, out_h/ and out_h2/ the outputs and
Viper per freeze, st_h/ and st_h2/ the two self-test output directories, st_h.out and st_h2.out their summaries).

## What was audited

- [R] `git diff refs/tmp/m4.6-s6-h refs/tmp/m4.6-s6-h2 -- src` is byte-identical to W/build/m4.6/s6/h-to-h2.patch
  (100 lines, 3 files, +31/-10).
- [R] `refs/tmp/m4.6-s6-h2:src` is tree 6ab1cb41, the tree frozen/h2/README names; the worktree's src/ equals it
  (`git diff --stat refs/tmp/m4.6-s6-h2 -- src`: empty, at the start and at the end of the round).
- [R] `sha256sum -c SHA256SUMS` in frozen/h2: all three OK. The h2 `cerastes` binary holds both new texts
  ("size parameters are not (0, 1)", "carries the zero-fill mark on an element that is not a character type"),
  the h binary neither (`strings | grep -c`: 1/1 against 0/0). I did not rebuild from the tree.

## Point 1: the calloc branch of counted_size (src/backend/encode.cpp:31644-31719 at h2)

PASS.

- [I] The branch is entered only under `sh.zeroed && sh.size_params.size() == 2U` (31644), so `size_params[0U]` and
  `[1U]` exist. The guard at 31664 (`size_params[0U] != 0 || size_params[1U] != 1` -> `internal_error`) stands before
  every operand read of the character path: before `ops.size()`, before `constant_integer`, before `sp->count` is set.
  `internal_error` here is EDG's (third_party/edg/src/error.h:353, `NORETURN`); the encoder has no member of that name.
  So no count is built for any other position pair.
- [I] After the guard `count_at` is 1 and `esize_at` is 2 in every execution that continues, so each replaced
  expression has the value it had: `ops.size() <= esize_at` is `ops.size() < 3U`, `constant_integer(esize_at)` is
  `constant_integer(2U)`, `ops[count_at]` is `ops[1U]`, `ops[esize_at]` is `ops[2U]`. No behaviour change is possible
  for a (0, 1) routine. No positional `ops[1U]`/`ops[2U]` is left in the branch.
- [I] `heap_size` (encode.cpp:30234) pushes the product's factors in the order written; vlibc declares both routines
  with `__nmemb * __size` (third_party/vlibc/include/vlibc/stdlib.h:48, 78), so both are (0, 1). A declaration
  written `size * nmemb` over the same parameters would be (1, 0) and hit the guard (fail-closed).
- [I] The non-character path (31646-31659) was already read through `size_params` and is untouched.
- [R] Viper and position map byte-identical between frozen/h and frozen/h2, same verdict, for
  p/a.c (`calloc(n, 1)`, `calloc(16, 1)`, `(signed char *)calloc(n, sizeof *p)`, `calloc(1, 1)`: verified, 4
  functions, exit 0) and p/b.c (the same three spellings with `p[n]`, `p[16]`, `check(p[0] == 1)`: out-of-bounds at
  12 and 23, check at 35, exit 1; so the positive is not vacuous).
- [R] Ten refusals, output and exit status (2) identical between the two freezes: `calloc(1, n)`, `calloc(n, 2)`,
  `calloc(n, m)`, `calloc(sizeof(char), n)`, `calloc(n++, 1)`, `calloc(0, 1)`, `calloc(2, 2)`,
  `(int *)calloc(n, sizeof(int))`, `vlibc_calloc(n, 1)`, `vlibc_calloc(16, 1)` (p/r1.c to r10.c).

## Point 2: the checker rule (src/vir/check.cpp:3724-3729 at h2)

PASS.

- [I] The new `else if (a.zero_line && pointee->int_type->bits != 8)` is the last arm of counted_block_rule's chain.
  The arm before it leaves only `pointee != nullptr`, `is_int()`, `int_type != nullptr`, not an enumeration, bits in
  {8, 16, 32, 64}; so no null dereference, and the new arm fires exactly for a zero-line atom of 16, 32 or 64 bits
  that every earlier rule accepted. With `zero_line` false, or with 8 bits, the chain ends as before: nothing that
  was accepted for an 8-bit element is refused, and no earlier refusal changes its text (the arm is after them all).
- [R] `frozen/h2/cerastes-vir-selftest <dir>`: 4626 lowering cases, 1282 rejection cases, 0 problems;
  `frozen/h/...`: 4626, 1281, 0 problems. The one new rejection case is `hcrej_zero_line_wide_element`
  (selftest_cases70.inc:564): calloc's counted view of `int`, which `rc` requires check_program to refuse with a
  reason containing "a counted `owns_block` atom carries the zero-fill mark on an element that is not a character
  type". Because the arm is last in the chain, the case passes only if every earlier rule accepts the view, so it
  pins this rule and no other. This is the rule's must-fail test; its must-verify side is the existing `hc_*` cases.
- [R] `diff -rq` of the two self-test output directories (9252 files each): no difference. Every lowering case
  that uses an 8-bit zero-line view (signed and unsigned, `int` and `u64` counts) is still accepted and lowers to
  the same Viper.

## Point 3: nothing else in the diff

PASS for src/. The three hunks are the two fixes and the one self-test case; no inhale/assume/axiom, no emitted
Viper changed (self-test output identical; a.vpr and b.vpr identical).

## Issues

1. **Note: the two snapshot refs differ outside src/, so "the fix's whole diff between the refs" holds for src/ only.**
   `git diff --stat refs/tmp/m4.6-s6-h refs/tmp/m4.6-s6-h2` is 35 files, +89/-5003: besides the three source files,
   the h2 snapshot lacks the scripts/ work the h snapshot holds (scripts/check.sh, check_parts.py, ci_profile.py,
   ci_toolchains.toml, lint_mutate.py, lint_viper.py, test_lint_mutate.py, test_lint_viper.py,
   scripts/testdata/part_c2/*). The worktree still has those files (`git status`: modified or untracked), so this
   reads as a narrower snapshot, not a deletion; I did not compare the worktree's scripts/ with either ref. Both
   refs also carry a tests/ tree the worktree has since changed (8 files under tests/memory/negative). Anything
   that later diffs or restores from refs/tmp/m4.6-s6-h2 outside src/ would be wrong.
2. **Note: the new internal-error guard has no test and I could not exercise it.** No routine with another
   position pair exists, and vlibc's include directory is compiled into the binary, so a probe needs an edit under
   third_party/vlibc, which I may not make. It rests on [I] above.
3. **Note: the guard checks the position pair, not "exactly two parameters"** (Audit H issue 2 named both). A later
   zeroed routine `f(n, size, flags)` with `size_params == (0, 1)` passes the guard and its third operand is not
   looked at by this branch. The byte count is still the product of the two size parameters, so the block is not
   mis-sized; whether the third argument's own rows are encoded is not determined (it would need the call builder
   read against such a routine). No such routine exists today.
4. **Note: "8 bits" in the checker is not "character type".** The arm before the new one decides which 8-bit
   integer types reach it; I did not check whether `bool` is among them (unchanged by this diff, and a zero-filled
   8-bit integer is 0 either way).

## Not run / not determined

- The internal-error branch (issue 2); exit status 3 for it is the comment's claim, not observed.
- A rebuild of frozen/h2 from tree 6ab1cb41 (binary provenance rests on the README, the checksums and the two
  texts found only in the h2 binary).
- C++ mode, `--strict-init`, `--strict-owner` for the comparison programs; only C23, default options.
- The tree's own tests, both lints, the mutation lane, check.sh.
- Silicon over the self-test's lowering cases (their Viper is unchanged from frozen/h).

Processes: every run of mine was synchronous and has exited. A Silicon run (`program.vpr`, 16 parallel verifiers)
and a ViperTokens run from audit-cl3-wt were live on the machine during my runs; they are not mine and I left them.
