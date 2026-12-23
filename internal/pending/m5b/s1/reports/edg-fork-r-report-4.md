# edg-fork-r-2, report 4: the re-read's three points (2026-12-23 04:47Z)

**Outcome:** done in one commit, `fe7558c42c`, the new head of `m5b-r`. It cherry-picks with `m5b-r`'s others onto `m5b-q`'s
`2a4dedefe5` with no conflict (`ext_intf.rst`, `attribute.c`, `changes.log` merged by git), builds, and its tests pass. [R]

- Item 1: the opaque enumeration path (`decl_spec.c`) calls `refuse_in_attribute_lambda_rescan`; th07, th08, th09 are now the
  substitution error and are cases of `GH-postfunc-subst-error-lambda-local`. Other declarations without a definition, template
  against non-template: local function declarations (also naming T), class forward declarations, elaborated names and typedefs
  give the non-template's tree. Block-scope `extern` variables, and a local function declaration with `noexcept(...)`, are loud
  errors in the template only, one of them an internal error (`extern int a[]; extern int a[sizeof(T)];`, `types.c` 15079
  `composite_array_type`); all unchanged from before this commit, not fixed.
- Item 3: `GH-postfunc-requires-lambda` cases 12 to 19 (friend, out-of-class member, abbreviated template with the attribute
  before and after the declarator-id, macro, nested requires-expression, template argument, default argument): 19/19.
  `-subst-error-lambda-local` cases 9 to 17 (three opaque enumerations, unnamed class, `enum class`, capture, `noexcept`,
  return type, template argument): 17/17. Recordings and `_cp` lines done. The item 3 cases other than th07 to th09 hold what
  `a33326287d` and `15bc3c9493` already did; I did not re-run them on a parent build.
- Item 4: `ext_intf.rst` and the note say: class or union definition, enumeration definition or declaration without one,
  default argument; a class declaration without a definition is accepted. (The subject of `a33326287d` is unchanged.)
- The re-read's item 2: reproducer in `r/bug-concept-lambda/` (gcc 16 and clang 21 accept, the fork rejects).
- Trial on `2a4dedefe5`: 143 attribute test files of both lanes, all pass but `GH-spec-only-empty-decl-c` (the tool cannot run
  it); `--compare` on the postfunc-requires-lambda and subst-error tests: no difference. Worktree and build removed.
- Not run: the 884-run before/after and the probe directories again (the change adds one refusal on the opaque path); EDG's
  harness, 32-bit, cerastes.
