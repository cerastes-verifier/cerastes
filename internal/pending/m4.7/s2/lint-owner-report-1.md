# lint-owner report 1 (M4.7 session 2, Part A), written 2026-12-22 about 02:26Z

## Outcome
The lint's rules for Part A are in and stand against the real emitted text. All proofs below pass; no expect line, golden or file outside my list was edited. Freeze is safe: I edit nothing after this report.

Files [R]: `scripts/lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, new `scripts/testdata/q76_fnptr/` (5 `.vpr` + `.map`: one hand-made, four emitted). `scripts/viper_tokens/` unchanged.

## Proofs [R]
| Run | Result | Log (under `$S/lint-owner/`) |
|---|---|---|
| `test_lint_viper.py`, final files, 6 shards (`shard.py`, every 6th test) | 2586 tests, all shards OK | `shard-0..5.log` |
| `test_lint_viper.py` unsharded, an earlier version of my files (01:26Z) | 2581 OK | `test_lint_viper.log` |
| `test_lint_mutate.py` | 106 OK | `test_lint_mutate.log` |
| `test_viper_tokens.py`, corpus = base `vpr` + self-test + Part A regeneration + fixtures | 121 OK, corpus test run, not skipped | `test_viper_tokens.log` |
| lint (token check on) over the current build's self-test (`st2`, binary of 02:01Z) | 4826 files clean, 24 of them `fnptr_*` | `st2-lint.log` |
| lint over the regeneration of the 187 `fnptr_*` tests (binary of 01:50Z) | 239 files clean | run 20261222T015920Z-da078f27 |
| the five fixtures, token check on | clean | - |

Not run by me: the lint over a whole-corpus regeneration of the CURRENT tree (the edg-backend's proof). What I did run: `lint_fnptr` alone over the base's 17498 files (an earlier version of it): 0 findings, 0 maps changed.

## What the rules are (`lint_fnptr`; the module docstring has the text)
- Names: `fnptr_call_<k>`, `fnptr_ext_<k>`, `fnptr_ext_<k>__wf` (as emitted: no `f_` prefix, so no C name collides); any other name starting `fnptr_` is refused.
- `ext` bodiless with the pinned reason, `call` with a body and no tag; `ext`'s formals, results, `requires`, `ensures` = the dispatcher's without `fp != 0`, clause for clause (the literal/read-only group rows apart); no other clause mentions `fp`. No exception for the static-local atoms: I never added one.
- The dispatcher's body is exactly the chain: prologue, `if (fp == N) {one call of a C function on the own arguments; ...; goto l_end}`, the call of `ext` of the same K, `label l_end` last. `ext` is called nowhere else. One number per function across the unit.
- Leak rows stand on every path, right before its jump (the two end-of-method leak rules skip dispatchers and this replaces them).
- A variable holding a function pointer (followed from the dispatchers through assignments and arguments) stands only beside `==`, `!=`, `:=`, `,`, `?:`; a literal given to it or compared with it is 0 or a branch number of its K.
- `function-type` only in a branch, grammar checked (`f` = the branch's callee, `K` = the trusted reason's, one position per branch), then read as the row's own category and message, so every existing pin judges it. Outside branches `internal` only (a tail leak row or holder row is read as `leak`/`permission` for the pins).
- Fields `v_fn_`, `d_fn_`, `ptr_..fn_` refused. Duplicate implicit atom: record 0073 item 4's existing rule already refuses it in both methods (test pins it); no new rule.
- Also: type-witness heads and the held-lend call shape admit the two names.

## `lint_mutate.py`
New classes `fnptr-ext-ensures-changed`, `fnptr-ext-tag-dropped`, `function-type-moved`, `fnptr-branch-dropped`, `fn-range-added` (the survey's fifth). Over 141 emitted files with dispatchers (`--max-per-class 4`, 01:5xZ text): 0 clean mutants in four classes; **`fnptr-branch-dropped` 35 of 156 clean** [R].

## For the orchestrator and Audit A
1. **Limit (no decision needed unless you want more):** the lint refuses a dropped branch only where that function's number reaches a dispatcher in the emitted text. A K that is converted to and never called through gives no such flow [R: `fnptr_impl_returns_pointer.c`]; that all 35 survivors are of this kind is [I] (I read two). `check_program` is the backstop (record 0076 item 5); a must-fail twin at the conversion kills it at Silicon.
2. **Where to attack** (the loosest readings, each forced by the emitted text):
   - a dispatcher statement `x := <any expression>` is accepted when `x` is no argument's variable and the line has no second statement word (amount temporaries, `ga_<global>`);
   - the by-value structure copy: `alloc_struct_*`, the leaf writes from the formals, and an `exhale` of the copies' cells only;
   - the values rule follows assignments and call arguments/results, not `==`: a variable only ever compared with a pointer, never flowing, is not identified (no trusted position can hold such a one in Part A [I]).
3. **What later parts must open in the lint:** Part C the `fn_` fields (with no-range handling at report 1 (session 1) section 2a/2b's sites); Part B contract types (`ext`'s `__wf` is admitted already; contract clauses over pure functions in a dispatcher tail are unread); Part R pointer results.
4. Processes: none of mine left. I stopped two of my own stale runs (both cwd checked) and one token run of mine hit a `timeout` with no JVM left. Other sessions' processes (s11, `s2/a1` regeneration) untouched.
