# Audit I report (soundness-auditor, M5b session 2)

Branch `m5b-i`, `088182e8b1..21b8c63751` (7 commits), binaries of `build/m5b/s2/i/{stock/bin,base-bin,pI-bin,p1-bin,p2-bin,p3-bin}`
copied at 18:57Z (copies removed at the end: a shared machine; the probes name which build they ran). [R] = run or read
in this session; [I] = inferred.

## PART I VERDICT (reached 2026-12-23 19:08Z; unchanged at 19:19Z, the end of the audit): NO BLOCKING FINDING. `b4a40ed591` can go into the pin.

With `--diag_error=pp_value_wraps`, clang 21 mode and cerastes's `--diag_suppress=61,62,63,39,179,68,69`, I found no
`#if`/`#elif` condition that the front end accepts without error #3656 or another hard error and whose truth or
evaluated value differs from the exact integer value, from gcc 15 or from clang 21. One should-fix on cerastes's side
(item 1, older than the lane) belongs in the pin's record.

What the verdict rests on:
- [R] **Brute force against an independent Python evaluator** (`bf.py`: EDG's typing, `int` for character constants,
  `true`/`false` and C++ comparison and logical results, `intmax_t`/`uintmax_t` otherwise; 45 operands at the edges,
  incl. `'\xff'`, `'\x80'`, `L'a'`, `0x8000000000000000`, `0xFFFFFFFF`, `9223372036854775808u`; all 4 unary and 18
  binary operators and `?:`; depth <= 4; one file per run, cerastes's option list): **152 000 expressions** (75 000
  `--c23`, 77 000 `--c++20`), 11 to 19 % with an event, by depth. MISS 0 (a result outside its type, a shift count outside
  the width, `<<` of a negative value, a value-changing conversion, division by zero, with no error on the line),
  OVER 0 (an error where the model has no evaluated event: unselected `?:` operands and short-circuited operands
  included), TRUTH 0 (a line without error whose truth is not the exact one). Outputs `bf-*.txt`.
- [I, from the above] An `int` operation without an event has the same exact value at 64 bits, and every 32-bit event
  is reported, so EDG's `int` typing cannot differ silently from the compilers' `intmax_t`.
- [R] 214 targeted expressions in both languages against `gcc`/`g++` 15 and `clang-21` (`pp.py`): no silent difference
  in a program the compilers accept. (One form EDG accepts and both compilers refuse: item 5.)
- [R] il-analyst report 2 (read after my own runs, not repeated): 600 000 expressions against clang-21 and gcc-16, 0
  differences apart from `u`/`U`/`u8` constants. Its runs do not carry cerastes's `--diag_suppress` list; mine do.
- [R] **Paths round the check**, code read and probed:
  - the two hooks stand after every fold of `unary_operation` and `binary_operation` (folding.c 3668, 6687); implicit
    conversions pass `type_change_constant_full` (2841); literals `expr.c` 45929;
  - an operand left unfolded (an unevaluated `'b'/'\0'`, `1 << -1`, an overflow) never hides a later evaluated wrap:
    36 probes (`(1 ? 'a' : ('b'/'\0')) << 25 < 0`, nested `&&` `||` `?:` on either side): #3656 wherever an event is
    evaluated, none silent;
  - `in_pp_if_expression` is saved and restored by `__has_embed`, `__has_include` and `_Pragma` (macro.c 5574,
    preproc.c 2306, 2836); a wrap after each of 20 `__has_*`/`defined` forms is reported wherever it is evaluated;
  - still error #3656: `#elif` after an untaken `#if`, after `#ifdef`, a second `#elif`; a system header's macro used
    in the program; a `--sys_include` header's own `#if`; after a linemarker with flag 3; under `#pragma GCC
    system_header`; `--no_warnings`; 12 `#pragma GCC/clang diagnostic` forms (`-Wall`, `-Weverything`, `-Woverflow`, push);
    not evaluated and silent, as it must be: `#elif` after a taken group, a nested `#if` in a skipped group;
  - #61 (C++), #62, #39 stay hard errors under cerastes's `--diag_suppress`; in C the suppressed W61 and W63-D come with #3656.
- [R] `change_binary_operand_types` allows a NULL first operand by its own comment (exprutil.c 13834) and has no logic
  across its two operands on the `?:` path: the split call changes nothing outside `#if`.
- [R] **Fails on its parent**: `GH-pp-wrap*` 27/27 pass on the tip; on `base-bin` 25 fail and 2 of the 4 `-off` cases pass,
  as meant. 8 of the 25 fail only because the parent does not know the tag (rc 4); the other 17 on the missing diagnostic.

## Findings

1. **should fix, in cerastes at the pin move; older than the lane (not a defect of `b4a40ed591`)** --
   `src/backend/encode.cpp:45084` (`if (!in_verified_file(p) ...) continue;`). EDG's own diagnostic pragmas lower the
   raised error (by design, `GH-pp-wrap-pragma`), and they are positional: one in a header stays in force in the file
   that includes it. cerastes rejects them in verified files only. [R] `p/t_sp.c`: a `--sys_include` header holding
   `#pragma diag_suppress pp_value_wraps`, then `#if 'a' << 25 < 0` in the program: true, rc 0, no diagnostic (gcc,
   clang: false). [I] cerastes's side from the code (no `verify` run allowed here). The same holds today for #161,
   #1665, #1422, #1654, #26, #3255, #1901; the pin adds one more refusal that rests on it. [R] No header under
   `/usr/include`, clang 21's or gcc's resource directories has such a pragma. Patch: reject a `diag_*` pragma in every
   file of the translation unit (drop the `in_verified_file` filter), or at least when it is in force at a verified
   position. A wrong program needs a user-written EDG pragma in a system directory: say so in the record.
2. **note** -- `b4a40ed591`: no paragraph in `doc/source/ext_intf.rst` and no feature macro for the diagnostic (rule 6
   of `common.md` asks for both for an interface; the note `src/pending_changes/gh-pp-value-wraps.txt` is there).
   cerastes will depend on the tag. Fail-closed without them: a front end without the tag gives a command-line error
   (rc 4, [R] `base-bin`). Use the tag, never 3656: the number moves when Parts P and A add messages.
3. **note** -- over-refusals by design (T-I), from il-analyst report 2, not re-measured: `<<` of a negative value in
   C++20 (defined there), and a count >= 32 on an `int`-typed operand where the values agree (`'a' >> 63`).
4. **note, not determined** -- plain character constants on a target whose `char` is unsigned (aarch64 Linux): gcc and
   clang then give them an unsigned type in `#if` (libcpp `cpp_interpret_charconst`, clang `PPExpressions.cpp`, from
   memory), EDG promotes to `int`: `'a' > -1` would be true here and false there, with no conversion to report. Not
   reachable on x86-64 Linux or Apple silicon (signed `char`). Settled by one probe with `--unsigned_chars` against
   `gcc -funsigned-char`, when such a target is supported.
5. **note, older than the lane** -- `#if 1 ?: 2` (the GNU form without a middle operand) is accepted by EDG and refused
   by gcc and clang in `#if`: no program both sides accept; its conversions are reported (`(-1 ?: 0u) > 0`: #3656).
   Also `__has_warning("-Wall")` is 0 for EDG without a diagnostic and 1 for clang 21 [R]: emulation, not arithmetic;
   the name is in cerastes's capability-probe list (`src/backend/config_macros.cpp:165`, group E of record 0011) [R:
   listed; what the rule then does was not run].

## The small commits: no blocking finding

**(1) `3243a81f78` destructor dispatch.** No destructor with the flag is still evaluated in 15 probes (`d/*.cpp`, both
modes; 13 conclusive: `e` is item 6, `g` fails for its virtual base) [R]: delete through a base (direct, intermediate class, second base, a template's instance, inside another
class's destructor), an explicit call and `destroy_at` through the base, `delete[]`, a member, a member array and a
base whose destructor has the flag under an override that has none, the constant destruction of a `constexpr`
variable, a closure's copy, a virtual call through a pointer to member (control). `= default` with the flag is the
error. Every destructor goes through `process_dtor_work` (interpret.c 26612): the named one is checked at 26639, the
dispatched one at 26704 [R]. Fails on its parent: 6/6 on `pI-bin` [R].
6. **should fix, older than the lane (crashes on `base-bin` too, with and without the attribute)** -- `d/e4.cpp`: SIGSEGV
   in constant evaluation of an explicit virtual destructor call through a base reference to a union member; g++ and
   clang++ accept the file. Fail-closed. Five lines:
   `struct B { constexpr virtual ~B() {} }; struct D : B { constexpr ~D() {} };`
   `union U { constexpr U() : d() {} constexpr ~U() {} D d; };`
   `constexpr int f() { U u; B &b = u.d; b.~B(); return 0; }  int a[f() + 1];`

**(2) `a7de8f7204` spec-only statements.** No path found on which constant evaluation runs one (`s/*.cpp`, both
modes) [R]: nested blocks, a nested statement expression, `for`/`if`/`switch`/`do`/label around the statement, a
lemma called from one, a class-type spec-only variable, an enumerator, `if constexpr`, `alignas`, a `const` used as a
bound, a `static` initializer (the generated code keeps the statement expression on the tip and on the parent: nothing
is folded). A lambda or a constexpr function holding one is the existing error; at namespace scope, in a default
member initializer, a template argument and a bit-field width a statement expression is itself an error. A statement
expression that ends in a spec-only statement has type `void`, as for the compilers. A branch that is not reached
stays a constant (`s/k.cpp`). C23 `constexpr` does not exist in this front end ("identifier constexpr is undefined").
The check stands in `process_stmt_work` before the switch over the kinds (interpret.c 11206) [R].
7. **note** -- `GH-spec-only-interp-c.sft.c` passes on its parent too (3/3 on `p1-bin` [R]); its comment says so. It is
   a guard, not a fails-on-parent proof; the C++ file is (9/9 fail on `p1-bin`).
8. **note** -- a spec-only declaration with no initializer (`[[edg::r_ghost(int g)]];`) does not fail the evaluation
   (`s/e.cpp` line 3 [R]): nothing is run for it, so no value changes; `ext_intf.rst` says "an evaluation that reaches
   it fails" without that exception.

**(3) `8dbbb42dd0` predicate converted in the instance.** No accepted contract changes meaning (`b/*.cpp`) [R]: the
conversion is the contextual one, as at an argument that was never dependent (explicit `operator bool` chosen over a
deleted `operator int`; a deleted `operator bool` beside a usable `operator int` is the error in both forms; two
conversion functions are ambiguous in both forms); `operator int` alone, `operator void *`, `nullptr`, a class
returned by an overloaded `==`, the result-name form `(R,Xb)`, the `using` prefix, a member, a static member and a
friend of a class template, a nested member template: 8 of 8 instances carry the cast. A predicate that is `bool`
already is returned untouched (expr.c 36043). Statement attributes in a template body were converted before and still
are (same casts as the non-template text, tip and parent). Must-match: a real mismatch is still reported (`b/p8b.cpp`);
a specialization against its instance matches now.
9. **should fix (test)** -- `b/p8.cpp` fails on the parent (two false "does not match" errors on `p2-bin`) and passes
   on the tip: an explicit specialization against the instance, in and out of a class template. The commit has no test
   of that; add it to `GH-predicate-instance-ok`.
10. **note** -- `registered_expr_arg_is_predicate` (attribute.c 1741) maps an argument to its code by counting the
    `aak_expression` arguments. Right for every signature registered today (cerastes: `(Xb)`, `(R,Xb)`, `(X+)`, `(X)`,
    `?(X)`; the test attributes) [R]; a later signature that mixes a predicate with another expression code would rest
    on each `X` argument staying `aak_expression`: not determined, no such signature exists to probe.

**(4) `c748192499` C++ generator.** Text only. [R] `GH-registered-attr-group` through `cpfe-cp`: the parent writes
`[[maybe_unusedvoid a();` (g++: 15 errors), the tip `[[maybe_unused]] void a();` (g++ accepts). `sft2.py` passes on
both (it does not compile the output): the proof is the generated code.

**`21b8c63751`, `2efb6202e3`.** 11. **note** -- the new `check_assertion` (attribute.c 4362) writes `nsp` through
`find_registered_attribute`. It only does so when `adp != NULL`, where `nsp` is not read afterwards, so a checking
and a non-checking build behave alike [R, read]. `DI_LAST` now names the last flag; nothing but lint uses it.
`2efb6202e3` changes one test's condition only.

## Allowed nothing, found nothing
[R] `git diff 088182e8b1..m5b-i -- src/il_def.h src/il.h`: empty (the new bit is in `an_expr_stack_entry`, exprutil.h,
not IL). No added line holds `cerastes`. No trailer, no session line on the 7 commits.

## Not looked at
The EDG suites (edg-fork-m, on the box); `#embed`/`__has_embed` parameters beyond 4 probes (cerastes refuses
`#embed`); `--c17`, `--c++23`, GNU (not clang) and Microsoft modes for Part I; other targets' system headers; the
lane's 338-header run (not repeated); cerastes's own configuration of the front end (no build at the new pin:
`DEFAULT_DIAG_OVERRIDE_DOES_NOT_AFFECT_SFINAE` must stay FALSE there, as it is by default, lang_feat.h 1651 -- with it
TRUE the raise to a hard error in `diagnose_pp_value_wraps` is skipped [I]); `build/cerastes verify` (no Silicon here).

## Files
Probe tools `pp.py`, `bf.py`; outputs `bf-*.txt`; probes `p/` (diagnostic loss), `d/` (destructors), `s/` (spec-only),
`b/` (predicates), `g-bin/`, `g-p3-bin/` (generated code), all under
`/tmp/claude-1000/s/459125290560/scratchpad/audit-i/`.
