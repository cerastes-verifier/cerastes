# edg-fork-r: lane R (table T-R, fix R1, fork commit R2)

Read first: `$S/briefings/common.md` (S, W, C, F and the rules are defined there:
`S=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s1`). Role `edg-fork-r`; worktree
`R=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-r` (branch `m5b-r`, at `c7c4769bca`); build
`$S/r/stock`; scratch `$S/r/`; table `$S/r/table-TR.md`.

**Read:** the plan §2 "R1" and "R2", §3 "Lane R"; `$W/internal/notes/m5b.md` F3 and F4 ("R."); `$W/internal/upstream/
attribute-registration.md` §5.12 (commit J: substitution fails closed) and §5.8; `$W/internal/notes/side-sessions.md` lines 59 to
122 (the three mismatches, item 4); `tests/tests/changes/GH-postfunc-subst-error.sft.cpp` (cases 10, 11, 14),
`GH-generic-lambda-substitution.sft.cpp`, `GH-postfunc-lambda-t.sft.cpp`; `$W/src/backend/annotation_checks.cpp` 859 to 893 (what cerastes
does today) and its three tests `$W/tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp` with the
page example `$W/doc/modules/ROOT/examples/annotations/errors/forall_decltype_parameter.cpp`.

**Why.** An argument of a registered attribute (a contract) is substituted for each instance of a template; a lambda in it is
scanned again with its diagnostics suppressed. (1) Since upstream's `e88c89dc43` (expansion statements) three cases of
`GH-postfunc-subst-error` print one error more than recorded (10 repeats "bad attribute argument substitution", 11 and 14 put `identifier "r"
is undefined` before it). (2) A lambda that is passed and not called, whose parameter is `decltype(<function parameter>)`, leaves an
error type in its signature and no diagnostic at all: a contract with an error in it reaches the embedding verifier silently.

**Step 1, table T-R (due about 2.5 hours from now, before any code).** Build the stock binary at the lane's base; if you need it, a
second one just before `e88c89dc43` (the parent; a detached worktree under `$S/r/`, `git -C $C worktree add --detach`; remove it afterwards). Then:
- for cases 10, 11 and 14: which call prints the extra error, and what kept it quiet before `e88c89dc43` (file:line both sides);
- what upstream prints for the same lambda when it is rescanned *outside* an attribute (a default argument, a
  requires-expression, an ordinary template body: whichever rescans it), and whether the extra line is true of the program;
- where a rescanned lambda's failure can be seen (the rescan's own error state);
- which of these shapes are silent today (no diagnostic, an error type or node in the instance's IL; look with `--il_display`): a lambda
  passed and not called, with a parameter `decltype(p)` of a dependent and of a plain parameter, used and unused in the body; a return type
  `decltype(p)`; the same in a capture (init-capture), a default argument of a lambda parameter, an exception specification
  (`noexcept(...)`), a requires-clause/constraint, a template parameter list of a generic lambda; in the attribute of a member of a class template and of a
  member template; with the result name.
Write the table with one row per shape: the probe file, what is printed today, what R2 must print. Hand back **report 1** with the table
and your proposed fixes for R1 and R2 (sites, about how many lines), then go on at once with step 2 unless the table raises a question:
do not wait for an answer.

**Step 2, R1** (one failed substitution of a registered attribute's argument gives one error): restore the suppression the rescan
of a lambda in an attribute argument had before `e88c89dc43`. The recordings of cases 10, 11 and 14 (`edg_x86_64`) are the
expectation: they do not change. If by about 5 hours after the start there is no small fix, stop and report with T-R's evidence: the
orchestrator takes the re-recording question to the advisor.

**Step 3, R2.** A lambda in a registered attribute's argument whose rescan for an instance leaves an error anywhere in it (its body, its
return type, a parameter's type or default argument, a capture, its exception specification, its constraints or template parameters)
makes the substitution fail: the one error `bad attribute argument substitution` at the attribute, also when the lambda is not called and
no node of the argument is an error. No error node and no error type from a registered attribute reaches an instance's IL silently.
**The failure is detected where it happens (the rescan's own error state); a walk of what the lambda holds is an addition to that, never a
replacement** (a signature shows no error of the body); in doubt, the error. A supported form must stay supported:
`GH-postfunc-lambda-t`, `GH-postfunc-inst`, `GH-postfunc*` and `GH-result-name*` do not change.
Tests: `GH-postfunc-subst-error` gains T-R's silent shapes as new cases with their one error (or a new file beside it if its case count
or options do not suit); at least one accepted companion per family of shapes (`-ok`).

R1 and R2 are separate commits, each with its test proved on its parent and on itself (a parent build: check the parent out in a detached
worktree under `$S/r/`, build it once with the wrapper). Run all `GH-*` tests of `tests/tests/changes` that name `r_` attributes with
`sft2.py` before and after, and list any change.
Also write `$S/r/upstream-section.md`: one or two paragraphs for the upstream draft (what the commit does, why, files, tests), in the
style of `attribute-registration.md` §5.12. Hand back **report 2** when both are committed: the commits, the proofs, what is still silent (if
anything), and the shapes you did not try.
Not yours: function parameters and the result name *inside* a rescanned lambda staying unsupported (commit J's listed limit): do not lift it.
