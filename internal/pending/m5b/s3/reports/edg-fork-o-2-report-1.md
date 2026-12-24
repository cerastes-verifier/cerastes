# edg-fork-o-2 report 1 (the fixes after Audit O and C)

**Outcome.** All five fixes are built and committed on `m5b-o2` (from `26e955d4da`, tip `3b2cd0a010`, worktree clean,
not pushed). The using-declaration rule is in its first, conditional form; `GH-spec-only-names` is unchanged (28 of 28)
[R]. No existing test's output changes except `GH-spec-only-inst` case 7, which now gives its recording [R]. Two
things are listed instead of refused, because an existing test holds them (questions 2 and 3 below).

## Commits, in order
| commit | what | tests (all on `m/tip1-bin` and on the tip with `sft2.py`) [R] |
|---|---|---|
| `1556faab91` | items 1 and 3: a member that normal lookup does not see is no function of the program | `GH-spec-only-mixed-friend` 6: 6 fail on tip1, pass; `-ok` 3 (pass on both) |
| `655449b6f5` | question 1031: a selected, not deleted ghost is refused early only where errors are suppressed | no new file: `GH-spec-only-inst` case 7's recording is the test (tip1 lacks its warning) |
| `a4f298f319` | item 4: no function or `extern` variable declared in a block of spec-only code | `GH-spec-only-block-extern` 8 and `-c` 3: all fail on tip1, pass; `-ok` 1 |
| `1a8e3a011b` | item 5 text: the two unseen differences, the library customization points, the template body | text only |
| `2cd4f55b7a` | item 2: `060146232f` cherry-picked and amended (variant 1) | `GH-spec-only-using-name` 10 (rewritten): 10 fail on tip1, pass; `-ok` 2 |
| `3b2cd0a010` | re-wrap of lines of 80 columns; all GH outputs identical before and after | none |

- Items 1 and 3 share `candidate_function_is_visible` through a new `function_is_visible_to_normal_lookup`
  (`overload.c`, about 10 lines of code). a01, a02, a11, m02, m03, a09, a12, m01 and g07 are name errors; c04 is the
  same in both programs [R]. g07 was silent on tip1 with `--clang_version=210108` or `--g++` without
  `--no_defer_parse_function_templates`, so the test runs that way [R].
- 1031: case 7's output equals `.GH-spec-only-inst.rto/default.7.1.txt` after the command line [R]. d01 and d02 give
  the same error lines in CM, `--g++` and default; d02 default has one more message on line 65 ("expression must have a
  constant value"), which the erased program gives too [R]. A selected ghost can now draw a follow-on error where errors
  are issued (a `void` ghost: "return value type does not match the function type") [R].
- Using rule: the error is given where the named namespace or global scope, or an inline namespace of it, has a
  using-directive (an unnamed namespace's implicit one included). b01, b02, b03, n01 are errors [R]. Commit body and
  note give the true reason; "does not compile" remains only for the case with no using-directive, where it is true.
  It is not the last commit: the re-wrap is on top.

## Checks
- All `GH-*` tests (253 files, 1612 cases), outputs compared tip1 against the final binaries, `cpfe` and `cpfe-cp`
  [R]: only the new tests and `GH-spec-only-inst` case 7 differ. The header expectations not met under `ghdiff.py`
  are otherwise the same as on tip1 (`o2/ghdiff-*.txt`). New files also pass with `cpfe-cp` and code generation [R].
- Differential (`o2/diff.py`: hidden friends, using-declarations, using-directives, use from inside namespaces added):
  2,000 in CM and 500 in `--g++`, then 14,000 more (10 seeds CM, 4 `--g++`): **0 differences, 0 crashes** [R]. Its two
  accepted classes that are not "same": a using-declaration of only a ghost with no using-directive (the erased program
  does not compile), and a ghost that redeclares a friend of its scope (refused). Sensitivity: on tip1 it finds 1 to 3
  differences per 1,000 [R]. Counts: `o2/diff-final.txt`, `o2/diff-extra.txt`.
- The auditor's `gen.py` on the final binaries: 3,264 programs, 2,658 the same, 606 the name error, 0 differences,
  0 crashes: his numbers exactly [R].
- The auditor's `q/` probes (`o2/rp-final.txt`): silent differences remain only in b07, k01, k02 (friend definitions)
  and g06 (the `<` lookup), both now listed limits; g04's erased program is itself an error [R].

## Questions
1. **The unconditional using rule** (the owner's, asked). To switch: drop the `namespace_set_has_using_directive`
   condition in `check_using_not_spec_only` and the helper, the two sentences in `ext_intf.rst` and the note, and apply
   `o/proposed-names-case23.patch`. About 10 minutes with a build and the GH comparison.
2. **Implicit declarations in C are not refused.** `GH-spec-only-implicit-decl-ok-c` expects them accepted: line 17
   (`other3(x)` in a lemma body) and line 16 (`other2()` in `r_pre`). The briefing says to stop on item 4 for such a
   test; I stopped on the implicit part only, since the explicit declarations conflict with no `-ok` test. Recommend
   leaving it listed: the declaration is `int f()`, what the next real call declares anyway, and a later declaration of
   another type is an error [I]. Refusing it needs a word that the test may change.
3. **A function declared in a lambda in an attribute argument of a template is not refused** (a variable is, there
   too). `GH-postfunc-subst-error-lambda-local` case 7 declares `int h(long, T = 3.7);` there; refusing it adds a second
   error to that case's recorded output (its regex still passes) [R]. Recommend leaving it listed. The alternative is to
   refuse and re-record the case.

Beyond the briefing's words: item 4 also covers lambdas in attribute arguments (not only ghost bodies), and the text
commit also lists the friend-definition difference (audit item 6), which the briefing did not name. The messages used
are the two existing ones (`spec_only_static_local` for a variable, `spec_only_bad_form` for a function).

## Found, not fixed
- `void g(void) [[edg::r_pre(({ extern int v; 1; }))]] { }` asserts at `decls.c:3730` (`find_linked_symbol`), the same
  on tip1 [R]. Not minimised; whether `extern` is needed I did not check.

## Not run
`edgy` and recordings (the new tests have none; box), the `DO_IL_LOWERING` / C++-generating lines, non-`GH` tests, a
documentation build, a cerastes build, a second audit.

Files (all under `build/m5b/s3`): `edg-fork-o-2-state.md`, `o2/upstream-section.md`, `o2/diff.py`, `o2/gen.py`,
`o2/bin-final`. I am probably past 300k tokens (not measured). Processes: none running.

Addendum (after the report): one commit on top moves the declaration of function_is_visible_to_normal_lookup out of
`#if MICROSOFT_EXTENSIONS_ALLOWED` in overload.h (a07ced0d7c); built, the eight new or changed test files pass. A build with
the macro off was not run. Orchestrator: conditional using rule stays; questions 2 and 3 are listed, no test changes.
