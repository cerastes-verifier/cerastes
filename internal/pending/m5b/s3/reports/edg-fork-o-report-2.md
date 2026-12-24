# edg-fork-o report 2 (step 2: code and tests)

**Outcome.** Part O is committed on `m5b-o` (five commits, not pushed; worktree clean; 160 added lines of `src/*.[ch]`,
limit 240).  A random differential of 3600 programs finds no difference and no crash.  **One existing test now fails
(`GH-spec-only-names` case 23), and one commit goes beyond the rule's text; both need your answer.** [R unless marked]

| Commit | What | Its tests (all new cases that should differ fail on the parent) |
|---|---|---|
| `649fef21d8` | (1) a call of a mixed set selects a function of the program, else the name error (also a selected or deleted spec-only one) | `GH-spec-only-mixed-call` 12 cases, `-ok` 4 |
| `e9d95bf775` | (2) a mixed set only as a callee; template-id exempt; no parenthesized and no rescan exemption | `-mixed-value` 19, `-ok` 5, `-c` 5, `-ok-c` 2, `-gnu` 2 |
| `eca3cf4e09` | the `cleanup` attribute | `GH-spec-only-cleanup-set` 3, `-ok` 1 |
| `060146232f` | (3) a using-declaration of only spec-only names | `GH-spec-only-using-name` 7, `-ok` 2 |
| `98cce6083a` | a template binds a set with ONE program function as that function | `GH-spec-only-mixed-template-ok` 4; four call cases now use two program functions |

Each commit has its `gh-spec-only-2x` note and `ext_intf.rst` text.  No `cerastes` string, no attribution, no IL change.
I amended `060146232f` once, right after making it (its docs paragraph had not been applied); nothing had used it.

**Decisions I need.**
1. **`GH-spec-only-names` case 23** (`using ::lem23; lem23(1);`): your answer (3) makes it two errors, its header says
   one.  I did not edit it.  Proposed (`o/proposed-names-case23.patch`, 28 of 28 pass with it): the call line becomes
   empty, so line numbers stay, and the expected line moves 147 -> 146.  Recommend apply, as its own commit or in the
   assembly.  Without it `edgy` will report this one case.
2. **Keep `98cce6083a`?**  The differential found what no refusal hook can: one real and one ghost function make a set;
   a requires-expression or signature of a template then sees a REAL function declared later and selects it, while the
   erased program (a single function) does not.  Silent, a real function selected: claim (c) was false
   (`o/pr/vis/ghost.cpp`, CM mode).  The commit binds, at a template definition, the function the erased program binds.
   It changes rule (1)'s reach there: a spec-only function that would be better or ambiguous is simply not in the
   template's function (no error, the erased meaning).  It also turned 43 of 248 refusals per 600 into identical
   outcomes.  Alternative: refuse such a call in a template (fail closed, but no template can call a set of one program
   function and one spec-only one).  Recommend keep, and have Audit O attack it.
3. For your information: upstream (no ghost) shows later-declared overloads to a rescanned dependent call, unlike clang
   and g++ (`o/pr/vis/two.cpp`).  A candidate for `internal/edg_bugs/` (not reproduced on unmodified upstream yet).

**Your (a) to (d)** (full text at the end of `o/table-TO.md`): (a) the rescan exemption was unsafe (`deduce_two`:
silently false), removed; (b) every use of a hidden type, template or concept is a hard error, except `struct h x`,
which means the same in both; (c) no `(` after the name that is no call; (d) `malloc(h)`, `enable_if`,
`diagnose_if` and the built-ins go through the name scan (error), `redefine_extname` of a set is its own hard error,
`weak` is the same in both.

**Listed limits** (errors only): no viable function at all in a requires-expression (`static_assert(!C<Z>)`); `(f)(x)`
and `(&f)(x)`; a template that names a set as a value and is instantiated after a later spec-only function.

**Checks.** All `GH-*.sft.c[pp]` with `sft2.py` on the last commit, against `707518db46`: the only change in an existing
file is case 23 above; the same 7 cases fail before and after (`GH-pp-separate-conflict`,
`GH-spec-only-empty-decl-c`; not looked into).  The new `-ok` files also pass with `cpfe-cp` and code generation
(run on the last commit).  The call tests and template tests also pass in CM mode.  Differential (`o/diff.py`,
`o/diff-final.txt`): 1152 same accept, 145 same reject, 2303 refused (1265 where the erased program compiles), 0 DIFF;
in seed 1, of 205 such refusals 114 are probes whose erased answer is "no call" and 91 have a value there.

**Not run.** `edgy` and the recordings (the new tests have none; box); the `DO_IL_LOWERING` / C++-generating lines;
non-`GH` tests; cerastes built against these commits; an audit; expansion statements and `__if_exists`.  The
differential does not generate operators, members, templates of `h` itself (hand probes only) or two instantiations of
one template.

Files: `o/table-TO.md`, `o/upstream-section.md`, `o/diff.py`, `o/proposed-names-case23.patch`, `edg-fork-o-state.md`
(all under the session directory).
