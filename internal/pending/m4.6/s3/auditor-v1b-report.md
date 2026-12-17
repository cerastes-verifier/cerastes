# Soundness re-read V1b: Audit V1's fix round (B1, S1, S4) and S2's tests, 2026-12-16

Auditor: soundness-auditor, M4.6 s3, restart (r2). Read-only on the repo and the vlibc clone. Scratch under
`build/m4.6/s3/auditor-v1b/r2/` (`p/` reused probes, `p2/` my new probes, `v1p/` V1's programs, `out/` logs and
Viper, `hook.sh` no-Silicon runner, `sil.sh` Silicon runner, `fixture-tests.log`). Binary: frozen/v1d
`build/m4.6/s3/audit-v1/build/cerastes`, sha256 `297794ee…` (checked, = `frozen/v1d/cerastes`), reading the clone at
`3e4d20f` as vlibc. Machine share kept: never more than 2 verifier runs; every Silicon run under GNU `timeout`.
Advisor not called. Window: 19:37Z to ~20:0xZ.

## Verdict

**V1 fix round (B1, S1, S4, S2): PASS.** Each of the four items the briefing assigned is sound and kept; reproduced
below. No program in the V1 scope verifies though wrong, and every rule the record/`encoding.md` states for B1 and
S1 is now kept by the code.

**Separately: BLOCKING 1 (pre-existing, NOT a V1 regression).** A wrong program is reported **verified** through a
hole that the V1 diff does not touch (I1 below). It does not block committing V1's content, but it is the worst
outcome the project names and the orchestrator must triage it.

## Blocking

**I1. A program's function-like macro can smuggle a user function definition into a system header, where cerastes
trusts its contract unverified; the program then verifies with a false result.** [R]
- `build/m4.6/s3/auditor-v1b/r2/p2/z01_stdio_inject.c` (C23) **verifies, exit 0, 3 s** under full Silicon
  (`out/z01_stdio_inject.c.c23.sil.log`):
  ```c
  #include <cerastes.h>
  #define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)
  #include <stdio.h>
  #undef putchar
  int f(void) CERASTES_ENSURES(r, r == 1) { return lie(0); }
  ```
  `lie(0)` returns 0, but `f` is accepted with `ensures r == 1`.
- Cause [R, `out/z01_stdio_inject.c.c23.vpr`]: the function-like macro `putchar` expands where glibc's `putchar(int)`
  is declared in `<stdio.h>`, so the injected `int lie(...){return 0;}` takes a **system-file source position**.
  cerastes keys verify-vs-trust on position (decision 0011 item 5: "A function in a system file is used only through
  its cerastes contract, never through its body"), so it drops `lie`'s body and **trusts** its `ensures r == 1`
  (`// cerastes:trusted-contract trusted, never verified: declared in a system file`, emitted method with no body,
  `decreases _`). `f` then discharges `assert res == 1` from the trusted postcondition.
- Contrast [R, `out/z02_plain_lie.c.c23.vpr`]: the same `lie` written plainly in the program gets a **checked body**
  (`res := 0; assert res == 1; assert false`), which Silicon fails — correct. The only difference is the injected
  position.
- Not string-specific and not V1's: reproduces with `<stdio.h>` alone, no `<string.h>`/vlibc/restrict/overload
  machinery; the memcmp forms `p2/m04,m09,m10` behave the same (m04 verifies with Silicon, 9 s;
  `out/m09_body_in_platform.c.c23.vpr` shows the injected `lie` trusted). The V1 diff's hunks are at
  encode.cpp ~4972–23796; the system-file-trust logic is encode.cpp:8900, untouched by V1 [R, `git diff`]. So this
  is **pre-existing** and would reproduce on frozen/q and on `main`.
- This is the same threat decision 0011 item 4 already guards for `#line`/linemarkers ("could name a system file",
  rejected: my `p/r02`,`r03` confirm) and `#pragma GCC system_header` (my `p/r08` confirms): a user line made to
  present as a system line. The function-like-macro channel is not guarded. Strict reading (reject like `#line`)
  argues for rejecting a program-defined object-or-function-like macro whose name a system header uses, or for
  verifying any body whose tokens originate in a verified file.
- **Not determined:** whether this is already known/pinned (I searched decisions 0011/0046/0008 and found the trust
  rule but no guard and no pin for this channel) and the full breadth (any one-arg libc name works). What would
  settle it: a grep of `internal/` for a preprocessor-channel pin covering macro-injected definitions, and the
  owner's call on whether redefining a reserved identifier is in scope. Reported to the orchestrator as a deviation
  per the common briefing (a form the work turned up, refused nowhere).

## V1 scope — confirmed

**B1 kept (program-written `restrict` refused; platform `restrict` still dropped).** [R, `r2/v1p/`, `r2/p/`, `r2/p2/`]
- Every program-written `restrict` on a vlibc-trusted routine is now refused: a13 memcmp, a14 strlen, a15 memset,
  a20 vlibc_memcmp, a21 strcmp (C23, `unsupported_annotation` at the program's call), c15 memcmp (C++20,
  `unsupported_type` at the declaration). a14/a21 also get the string-atom-marker error at the header line (two
  causes, both right; the first points at the program) — matches the fix report.
- The platform's own `restrict` on memcpy/strcpy is still counted (dropped): `r18_platform_ok.c`,
  `x15_platform_ok.cpp` accepted (exit 3). A plain redeclaration with no `restrict` (`r19`) accepted.
- Can a program make the encoder **count a `restrict` it wrote**? I tried: a macro (`r01`), `#line`/linemarker
  (`r02`,`r03` — rejected by the `#line` rule), typedef'd parameter/pointer/function type (`r04`,`r05`,`r06`,
  `r20`,`r21`), `__restrict`/`__restrict__` spellings (`r22`), C++ attribute/`[[maybe_unused]]`/GNU attribute
  (`r15`,`r16`), a declaration in the program's own header (`r07`), a `#pragma GCC system_header` header (`r08`,
  rejected by that rule), block-scope declarations (`r09`,`r10`,`r11`), `static`-array `restrict` (`r12`), the
  C++ forms before/after include, namespace, friend, template-friend, typedef, trailing-return, `extern "C"`
  block, `namespace std` (`x01`–`x19`): **all refused** (none models a program `restrict`). The two macro-injection
  forms that put a `restrict` declaration at a platform-header position (`r23`,`r24`) are accepted, but the
  `restrict` is **dropped** there exactly as a platform `restrict` is — dropping `restrict` is always sound (no
  non-aliasing is assumed), so this is not an escape (and `r26_typeof_same.c` is a fail-closed internal error).
- Item 13's refusal reproduced by the fixtures (see S2).

**S1 kept (library-contract callees by identity).** [R, `r2/p/y*`, `r2/v1p/g*`, `r2/p2/`]
- g02/g06/g08/g13(+b,c) refused (`annotation_reserved_library`, g02 still prints `memcmp`'s recognizer
  `internal_inconsistency` first — exit 3, not a test; test-mutator-5 correctly excludes it).
- Can a program make a library contract resolve to its own routine? I tried using-declaration, inline namespace,
  using-directive, class-template/function-template overloads, a helper overload by value and by reference, a
  macro redirecting `cerastes_forall`'s function, `#define` of a spec name, a decl-only atom overload, a namespace
  wrapping `<string.h>`, a function-pointer/lambda/`struct size_t`/typedef `size_t` named `cerastes_reads_range`,
  class scope, a predeclaration carrying a contract, a redeclaration after the include (`y01`–`y25`, `y30`–`y32`,
  `x18`,`x19`): **every one fails closed** — by `annotation_reserved_library`, or by an orthogonal rule
  (`unsupported_declaration` for templates, EDG #299/#167/#3369/#3607, `annotation_macro_changed`,
  `self_comparison`, `unsupported_type`, `forall_argument_mismatch`, a quantifier-function-with-a-contract
  refusal). None resolved a library contract's call to a program routine and verified. A program overload declared
  **after** the include (`g05`) is accepted — correct (the header's text is unaffected).

**S4 corrections true to the tool.** [R, `/usr/include/string.h`, `--il_display`]
- glibc: `memcpy` (`:47`) and `strcpy` (`:156`) carry `__restrict`; `memset` (`:65`), `memcmp` (`:75`), `strcmp`
  (`:171`), `strlen` (`:439`) carry none. `encoding.md` and `il-inventory.md` now say exactly this (V1 removed the
  false claim that memset carries `__restrict`, and replaced the uncommitted-dump citations with a reproducible
  `cerastes-fe.sh --il_display` command over committed test files). Matches the tool.

**S2 tests present and passing (invariant 2).** [R, `r2/out/fixture-tests.log`]
- `LibraryFixtureTests`: **30 tests, OK, 111 s** on frozen/v1d. The new fixtures cover item 13 (no atom, guarded
  atom, atom at an offset, `ensures`-only, the accepted form, `restrict` only from an earlier bodiless
  declaration) and item 12's recognizer refusals (no `must_init`, void result without `r==p`, two atoms, a
  floating parameter); each refusal has an accepted twin, and the accepted twins each carry a failing check so a
  disabled rule shows here. I read all eight `lib_restrict_*.h` and the new test methods: fixtures and assertions
  agree. The 38 `tests/vlibc/` files added by test-mutator-5 are in the diff with `expect:` lines.

## Notes / should fix

- N1. `tests/vlibc/negative/string_reject_byte_range_null.c`: the v1d builder (D3) found this run also emits
  `null_argument_for_nonnull_parameter @ L13` (glibc's `__nonnull`) besides the pinned `cerastes-byte_range @ L13`;
  same on frozen/v1-vlibc (not a V1 regression). `run_tests.py` (not run this session, runner held) may report it as
  a red test unless the `expect:` lines account for the warning. Test-owner to confirm. Not a soundness issue.
- N2. g02 remaining `internal_inconsistency` (exit 3) before `annotation_reserved_library` is fail-closed but gives a
  user's overload an "internal inconsistency" message; test-mutator-5 flagged it and left g02 out of the tests. Cosmetic.
- N3. The existing-program Viper change (array_shim.cpp and its twin) is the accepted item the owner answered "Accept"
  (per the orchestrator's relayed Q/A); verdicts unchanged, fail-closed. Not re-audited here.
- N4. I did not re-run the full `run_tests.py` or Silicon on the whole V1 corpus (machine share, runner held); the
  builder's v1d regen (0 Viper differences vs V1's regenerations on the snapshot's tests) stands.

## Reproduced, and not
Reproduced: the frozen/v1d hash; B1's refusals and the platform-restrict acceptance (my runs); S1's refusals and the
y-probe fail-closed set (my runs); S4's glibc facts (`/usr/include/string.h`, `--il_display`); `LibraryFixtureTests`
30/30; I1 under full Silicon (z01 verifies, z02 fails) and the Viper cause; that the V1 diff does not touch the
system-file-trust logic.
Not reproduced: the full `run_tests.py`/corpus Silicon (held); I1 on frozen/q or `main` (code path untouched by V1, so
inferred pre-existing); whether I1 is already pinned (searched, not found).
