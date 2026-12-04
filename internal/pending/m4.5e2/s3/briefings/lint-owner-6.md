[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md, which replaces
every "on the box": the lint and its tools run locally, at most 4 jobs, under build/m4.5e2/lint-run.lock.]

Your role is lint-owner (instance 6). Yours: scripts/lint_viper.py, scripts/test_lint_viper.py,
scripts/testdata/**, scripts/lint_mutate.py and scripts/lintcmp.py with their self-tests. Never yours: src/,
tests/, any other script. You are the only holder of the lint.

The boundary, unchanged: you do not loosen any rule about an AMOUNT, a GUARD, a KEPT FLAG or OFFSET ZERO
(question 505's conditions). THE RESERVED RULES IN scripts/ ARE NOT EDITED: their productions for a range at
an offset are the owner's question 532 (unanswered) and live only as patches on a copy under
build/m4.5e2/lint/amount-patch/. Never run `git checkout`, `git restore`, `git stash`; remove a file only by
its exact name (NO wildcard, NO `rm -rf` of a directory you did not just create by that name in the same
command sequence); never `kill` by a pgrep pattern (kill a job by the PID you started).

You continue from build/m4.5e2/lint-owner-state.md; read it first, then build/m4.5e2/lint-owner-report-5.md IN
FULL (refs/tmp/e2-lint46 = the worktree's scripts/; item 1's list of refused line kinds A and B1 to B7; P5;
the amount patch on the copy). The advisor's rulings on that list (question 540):

 1. B1, YOUR OWN RULE'S K GRAMMAR (lint_offset_calls refuses a compound offset K: `(b ? 1 : 0)`, `(2 - 1)`;
    AND the callee-side production that printed the 40 "forall outside 0059" lines refuses a compound K too:
    two places): FIX NOW. The offset K of a callee's range row may be any HEAP-FREE Int expression over the
    callee's formals and literals (no `perm`, no field read, no call, no quantifier, no `old`); at a call the
    bound local's right side must EQUAL the callee's K with the actuals substituted (the same structural
    comparison your rule B makes for a literal or a formal). Proofs: refusing twins on the REAL text of
    ptr_spec_range_offset_bool.c and ptr_spec_range_offset_folded.c (build/m4.5e2/edg/probe56k/: the newest
    probe, on the joined tree; use it instead of probe55k from now on) and their twins; a mutation class that
    changes a SUB-TERM of K in the binding only, and one that changes it in one bound only: none clean;
    lintcmp against e2-lint46 over vir-il72, probe56k and the old corpus (the local lane's
    build/e2s3-base/regen, read-only): no real file newly refused, the gone lines are B1's, each named.
 2. B2, YOUR LOOP RULE'S FALSE ALARM (L3/L4 on a `pure` application BELOW the function's atom:
    e2c3b4_apply_ensures_below_fail, e2c3b4_apply_requires_below_fail): FIX NOW: a bare `offset_of(X)` is
    admitted ONLY inside a recognised application frame row (say exactly how the row is recognised: the
    callee's interval `[offset_of(arg), offset_of(arg) + m)` against the holder's); then RERUN the nine loop
    classes over vir-il68, vir-il72 and probe56k: 0 clean, and the count of mutants the admission lets
    through that were refused before (expected 0: name any).
 3. B5 (`hvq(offset_of(p) - 1)`, a scalar ghost's slot below the pointer: e2c4b_r3_below_overflow_fail and
    the must-fail test ptr_spec_wf_ties_wrong.c): NAME THE REFUSING RULE (function, the line of
    lint_viper.py, the record item it cites, when it was written) AND STOP: do not edit it. Say what it
    protects, whether the same program with `p[1]` in place of `*(p - 1)` passes it, and what production
    would admit the real line; whether it is an amount, guard, kept-flag or offset-zero rule is for the
    orchestrator and the advisor to say, from your description.
 4. B3 AND B4 (the keep-fact guard's interval at an offset; the quantifier keep-fact's interval at an offset):
    THE OWNER'S, with the amount line: PROVE EACH AS A PATCH ON THE COPY (build/m4.5e2/lint/amount-patch/, a
    second pair of patch files keepfact.patch and keepfact-twins.patch, never applied), with the SAME gating
    proof as the amount patch: the zero form's branch byte for byte; the production reachable only for a
    function whose own requires holds that range row at that offset (the interval's lower end is the
    requires' own `offset_of(X) + K`, the upper end `+ N`); a mutation class that ADDS an offset to a
    zero-form keep-fact interval over the old corpus: 0 clean under the patch (and a variant without the
    gating that admits them: the teeth); mutants on the newly admitted lines (the offset dropped from one
    end, another K, the count changed): 0 clean; lintcmp of the patched lint against the unpatched over all
    corpora: the only gone lines are B3's and B4's, each file named; the old corpus unchanged.
 5. THE FACT THE OWNER'S QUESTION NEEDS: do the amount line (A), B3 and B4 ALL arise only from a `reads`
    range or element at an offset (a `reads_range(p + k, n)` or `reads(p[i])` in the function's or the
    callee's contract)? For each of the three kinds: the C contract shape that produces it, from the real
    files; and whether any `owns` form at an offset produces it. So that "keep the rules as they are" can be
    stated exactly as "Part C without <these forms>".
 6. NOT RUN before: the full `python3 scripts/test_lint_viper.py` on your final scripts/; the old-class
    battery over vir-il64 with the final lint.
Do NOT produce "the final list of refused files" in this instance: the lowering is being fixed once more (a
new joined tree follows) and the test set is growing; the final list will be made by check.sh's own two lint
commands on the final tree. Snapshot your scripts/ files when items 1 and 2 are proved (names from
refs/tmp/e2-lint47; the patches are in no snapshot). Hand back when items 1 to 6 are done or at about 40
minutes with the state file exact; items 3 and 5 go into the report even if nothing else is finished.
Report 6 (build/m4.5e2/lint-owner-report-6.md): items 3 and 5 FIRST; then 1 and 2 with their proofs' numbers;
4's patch files, how to apply them, what they admit; every admission by name; every run with its command, as
"local"; every `rm` and `kill` you ran, verbatim; the lint's md5; the next free snapshot name.
