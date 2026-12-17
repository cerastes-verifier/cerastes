# Soundness audit V2: M4.6 Part V, V2 (record 0075 item 15), one full round, restart

auditor-v2 (second instance, after the crash), 2026-12-16, 19:37:55Z to 20:27Z of the 90 minutes (stopped early: every question of the briefing and the added item were reached). Audited: the diff
`refs/tmp/m4.6-s3-v1d..refs/tmp/m4.6-s3-v2 -- src internal`, the frozen binary `build/m4.6/s3/audit-v2/build/cerastes` (sha256
`8e7e4ce1…`), vlibc's clone at `3e4d20f`. Nothing was edited; scratch is `build/m4.6/s3/auditor-v2/r2/`.

## 1. Verdict and issue list

**BLOCKING: 1.** It is not of V2's diff: it is the macro channel of V1/`main` (the re-read V1b's finding), which reaches the
definitions V2 verifies. **V2's own rules: no blocking item.** **vlibc's files (`src/string.c`, `include/vlibc/string.h` at
`3e4d20f`, now public): no finding; no second vlibc commit is needed.** Every item below is in cerastes's files unless it
says vlibc's.

### Blocking

- **B1. A program macro rewrites the helpers' bodies in vlibc's `<string.h>`, and a wrong `vlibc_` definition is then reported
  verified** (cerastes: `src/backend/encode.cpp:28516` `library_contract_text_intact`, V1's rule, which `lib_trust`'s `defined`
  variant at `encode.cpp:29514` reuses unchanged; record 0075 item 15 "the contract text intact"). `#define return return true
  ? true :` before `#include <string.h>`, `#undef return`, then a definition `int vlibc_memcmp(const void*, const void*,
  size_t) { return 0; }` positioned in a file under `<vlibc>/src` (by S2): "verified (2 functions; …)"
  (`r2/p/z/zd2_glue_inject_wrong_memcmp_helpers_true.c`, `r2/sil/zd2_….txt`). In a caller unit the same macro makes
  `vlibc_memcmp(a, b, n) == 0` and, in the `true ? false :` form, `CERASTES_CHECK(1 == 2)` after `vlibc_memcpy` verify
  (`zc2`, `zc1`). The same for a twin under the self-test option, by the code [I, not run]. Section 7. Wanted: no macro the
  program defines (a directive in a verified file that is no library file, `-D`, `#undef`) may be expanded at a library-file
  position, nor at a vlibc-source position (S2); the name test over a contract's identifiers cannot see `return`.

### Should fix

- **S1. `sizeof` of a byte parameter is accepted; the text says it is refused** (`internal/encoding.md:2165`; the design's
  2.5 (iii); `encode.cpp:15019-15029` sees only variable nodes). `sizeof(__dest)`, `sizeof(*__dest)`, `sizeof((int*)__dest)`,
  `alignof(typeof(__dest))` in a definition's body are read. Nothing is unsound (no value depends on the pointee). Either
  refuse them or write that an unevaluated operand is no read, and pin it. Section 5.
- **S2. A program puts a definition of a `vlibc_` function "in" a vlibc source file with a macro** (`encode.cpp:28082-28093`
  `vlibc_source_definition`: the positions of the body and the declarator are the positions of the macro's use). Any
  function-like macro named after an identifier followed by `(` in a file under `<vlibc>/src`, defined before
  `#include <../src/…>`, does it; `alloc_glue.h` gives a site with nothing else in the unit
  (`r2/p/z/zd3_glue_inject_right_strlen.c`: a program's own `vlibc_strlen`, "verified (2 functions)"). Fail-closed alone (a
  wrong body fails: `zd1`); it passes 0048 item 5's "a program cannot define it", it is not among the record's listed cases
  ("a macro that expands to a definition in a user file" is the other direction; the design's 1.3 calls it harmless), and it
  is the vehicle of B1's definition case. Wanted: the definition's tokens come from no macro defined outside vlibc's files,
  or the limit written in the record. Sections 2, 3, 7.2.
- **S3. Text that cerastes verifies is read by the front end with its system-file relaxations** (`src/driver/verify_main.cpp`,
  the `--diag_error` list; decision 0046 item 3). At a definition site of `<../src/string.c>` (by S2), and on `main` in any
  user file included as `<../…>` through a system include directory, #1162, #1422 and #138 are dropped and the construct is
  encoded; #1828 too in the second position. The record's check (`scripts/check_vlibc_headers.sh`) covers vlibc's real text
  only (reproduced: no diagnostic). The second position is not V2's. Section 10.
- **S4. Tests.** None in the audited ref; the gaps against the working tree's are in section 11.
- **S5. `scripts/check_vlibc_headers.sh` can pass without compiling the source** (at the audited ref, lines 60-69 and 79): the
  compilation is under `-f "$CERASTES_VLIBC_DIR/src/string.c"`, skipped in silence when the file is absent, and the last line
  says "… and src/string.c as non-system files: no diagnostics" either way; only `string.c` is named, so a second verified
  source would be compiled by nothing.

### Notes

- N1. "Six bodies and three helpers": the unit's "7 functions" are the six and `__vlibc_bytes_equal`; `__vlibc_byte_same` and
  `__vlibc_byte_is` are rows inlined in the quantifiers, with no Viper member of their own. Section 6.
- N2. A false claim about `memcmp`/`strcmp`, and a wrong `return` in their definitions, is not refuted by Silicon within 300
  to 500 s: exit 3, "did not finish" (`zc2c`, `m_memcmp`, `m_strcmp`, `mut6`). Fail closed; it bears on the twins chosen and
  on the handoff's slow-caller question.
- N3. `return (void*)__dest;` is `byte_range`: stricter than "a `return` of the parameter".
- N4. A function-like macro of the program over the header's declarator (`#define vlibc_strlen(p) vlibc_strlen(p)
  CERASTES_REQUIRES(false)`) ends `internal_inconsistency`, exit 3: fail closed, but a program's mistake reported as an
  internal error (V1's code).
- N5. Not reproduced by a run: the success line under the option, and a twin (section 2).
- N6. Diagnostics and map rows spell the source `<vlibc>/include/../src/string.c`, and an error in macro-injected text is
  reported at the definition's line of vlibc's file with a note at the macro.
- N7. `refs/tmp/m4.6-s3-v2` holds an older text of five `tests/memory/**/forall_not_caller_*` tests than the working tree
  (section 9): the commit should take the working tree's.
- N8. vlibc's files, no action needed for cerastes: `src/string.c:12` and `include/vlibc/string.h:76-77` say the
  functions "call no platform function"; `CMakeLists.txt:33,48` builds them with `-Wall -Wextra -Werror` and no `-fno-builtin` or `-ffreestanding`, so an
  optimizing compiler may turn the copy and fill loops into calls of the platform's `memcpy` and `memset` [I: not compiled by
  me]. The verification is of the C text and is unaffected.
- N9. `vlibc_memset`'s body handles every `int`; the header's contract asks `-128 <= __c && __c <= 255` (V1's; stricter than
  C, fail closed).

Not read or not done in the time box: the tests' owner's twins beyond their names and `expect:` lines; `run_tests.py` and its
self-test; `src/driver/selftest.cpp` beyond running it; a Silicon run of the four accepted constructs of section 10 and of
`za5d`; the documentation examples' regeneration.

## 2. Method, and what was and was not reproduced

All runs use the frozen audit binary `build/m4.6/s3/audit-v2/build/cerastes` (sha256 `8e7e4ce1…`, `--version`: "vlibc 3e4d20f"; its
vlibc is the clone `/home/mborland/Documents/cerastes/vlibc`, whose working file `src/string.c` is byte-identical to the blob
`3e4d20f:src/string.c` [R: `cmp`]). Scratch: `build/m4.6/s3/auditor-v2/r2/` (`p/` probes, `out/<label>/` encoder-only outputs
through the regeneration hook, `sil/` full Silicon runs, `gen2.py`, `batch.sh`, `sil.sh`, `hdrcmp.py`, `speccmp.py`). The dead
instance's `gen.py` and `contracts.py` were read and re-run into `r2/`; nothing of its `out/` is used. Marks: [R] read in code
or in output I produced; [I] inferred.

A probe puts its own text at a definition site of vlibc's source with a function-like macro named like the function, defined
before `#include <../src/string.c>` (`#define vlibc_memcpy(a,b,c) vlibc_memcpy(a,b,c) { BODY } <a sink function that takes the
real body>`): the front end gives the expansion the position of its use, so the definition is "in" `<vlibc>/src/string.c`
for the path rule. This is itself finding S2 below.

Reproduced [R]:
- The include unit `#include <../src/string.c>` verifies on Silicon: "verified (7 functions; …)", 82 s wall (`sil/inc1.c.txt`;
  the builder's 95 s). The hook's Viper equals the full run's (`cmp`).
- `cerastes --selftest`: 231 checks passed (the 13 `is_vlibc_source_file` cases among them: a symbolic link into and out of
  `<vlibc>/src`, `..`, the sibling `src2`, a user `src/string.c`, a missing file).
- `scripts/check_vlibc_headers.sh`'s compilation of `src/string.c` as an ordinary file with the driver's flags: exit 0, no
  output; a copy with an undefined identifier in an invariant gives error #20 and a copy with `char t[2] = "abc"` gives #1828,
  so the compilation does read the annotations and does apply the driver's promoted errors (`out/fe_*.txt`).
- `vprdiff.py q2/vpr edg-backend-v2b/regen-all`: "11149 in both, 11149 identical, 0 differences";
  `vprdiff.py edg-backend-v1c/regen-vlibc edg-backend-v2b/regen-vlibc`: "225 identical, 0 differences", 2 new. These compare
  the builder's two trees; see section 8 for what I regenerated myself.
- Every refusal the build report lists that I re-ran (section 3 to 6) is as reported.

Not reproduced:
- The success line of a run under `--cerastes_verify_selftest=vlibc_source_fixture` ("self-test hook vlibc_source_fixture"):
  no file of the binary's compiled-in directory (`.claude/worktrees/m4.6-vlibc/tests/vlibc/negative`, 99 files, none of them a
  twin, every one a must-fail test) verifies, and I may not write there. Read in code only (`verify_main.cpp`, `po.note`).
- A twin under `tests/vlibc/negative` with a macro of my own (the orchestrator's added item): same reason. The equivalent runs
  through `<vlibc>/src` are in section 7.
- A wrong `return` in `vlibc_memcmp` and in `vlibc_strcmp` (`return 0;`) refuted by Silicon: both runs ended "Silicon did not
  finish within 400 seconds", exit 3 (`sil/m_memcmp.c.txt`, `sil/m_strcmp.c.txt`): UNCLEAR, not a failure and not a pass. The
  six-faults-in-one-unit run (`mut6`) ended the same way at 500 s. What stands in for them is in section 5.

## 3. The path rule (question 1)

Encoder-only runs (`out/path/`), C23 unless said [R]:

| probe | result |
|---|---|
| a copy of `src/string.c` in a user tree (`p/path/copy/src/string.c`) | exit 2, six `annotation_reserved_library` "cannot define it" |
| a user header named `string.c` included by a user file (`own_header.c`) | exit 2, the same six |
| a user file defining `vlibc_strlen` (`user_def.c`); a macro of the user file that expands to the definition there (`macro_def_user.c`) | exit 2, "cannot define it" |
| `#line 30 "<clone>/src/string.c"` before a definition (`hash_line.c`) | exit 2: `line_directive_in_verify` and "cannot define it" |
| a symbolic link to the real file (`link_string.c`), the real file through a linked directory (`linkdir/string.c`), a user file that includes it through the link | accepted (exit 3 = the hook): it is the real file, as the design says |
| a symbolic link out of `<vlibc>/src`, the sibling `src2`, a missing file | the driver's self-test only (231 passed); I cannot write in the clone |
| a C++ unit (`a_cxx.cpp`) | exit 2, six errors with "a vlibc source file is verified only as C: libvlibc is compiled as C; decision 0075 item 15" |
| the standard name (`#define vlibc_strlen strlen` before the include: `strlen` defined at the source's position) | exit 2, "`strlen` is a function of the C library … cannot define it (C23 7.1.3)" |
| `inline`, `extern inline` (macro before the include) | exit 2, "cannot define it" |
| `static` | exit 2, "declared `static` by the program, so vlibc's contract on it would attach to the program's own function" |
| a `vlibc_` name with no contract: the definition renamed to `vlibc_zz_nocontract` and to `vlibc_realloc` | an ordinary function with no contract: exit 2 at its invariants (`cerastes-string`: `cerastes_strlen` of a parameter with no string atom) |
| the header skipped by its guard (`#define VLIBC_STRING_H` before the include) | exit 2, six "the definition of `vlibc_…` in a vlibc source file has no contract from vlibc's header" |
| the same with the program's own `vlibc_strlen` declaration and `requires(false)` | exit 2, "a program cannot give it \"cerastes::requires\"" |
| `vlibc_malloc` / `vlibc_free` defined at the source's position (macro) | see section 7 (`x_*`) |

`CERASTES_VLIBC_SRC`: the driver and the back end read no environment variable (`grep getenv src/driver src/backend/verify_config.cpp
src/backend/il_query.cpp`: none) [R]; the vlibc tree is the CMake cache variable `CERASTES_VLIBC_DIR`, compiled in
(`src/driver/CMakeLists.txt:39-40`). A user who builds cerastes over a tree of their own makes that tree vlibc for that build:
the limit of 0046 item 1, and `--version` names its commit. Nothing at run time can move it.

What a user can make the build read as a vlibc source, then, is (a) vlibc's real files, by any path that resolves to them, and
(b) **any text of their own, at a definition site that a macro borrows inside one of those files** (S2). What follows from
(b) alone is a definition verified against the header's contract (sections 4 to 6: every fault I seeded is found), so (b)
alone gives no wrong verdict; with the macro channel of section 7 it does (B1).

## 4. The definition's contract (question 3)

- **Token for token in the header** [R: `hdrcmp.py` over `3e4d20f:include/vlibc/string.h`]: each of the six standard names'
  declarations (lines 57, 60, 63, 66, 69, 72) is, token for token, its `vlibc_` twin's (lines 80, 83, 86, 89, 92, 95) once the
  name is replaced (and `(memcpy)`'s parentheses dropped): 81, 64, 78, 32, 72 and 90 tokens; the tag lines are equal too.
- **The same in the Viper** [R: `contracts.py` over `out/k/k_callers_nodef.c.vpr` and `out/k/k_callers_def.c.vpr`]: for each
  of the six, the method of the standard name and the method of the `vlibc_` twin in a caller unit have equal signatures and
  equal `requires`/`ensures` lines (26, 44, 44, 49, 47, 26 lines), and the twin's method in a unit that defines it has the
  same lines and a body; the one difference is the last line, `decreases _` (bodiless: termination trusted) against
  `decreases` (defined: termination proved). So what is verified is what every unit trusts, and the trust adds termination,
  which the definition proves: a loop with no measure is `missing_decreases` (`nodec1.c`), a loop that does not advance is
  `termination` on Silicon (`sil/dec2.c.txt`), and a definition that calls itself or another definition that calls it back is
  `missing_decreases` ("is recursive … and has no termination measure", `rec1.c`, `rec2.c`).
- **The definition's own text cannot change the contract** [R, `out/d/`]: a different `requires`, an added `ensures`, an added
  `decreases` on the definition: the front end's #3607; `pure` on the definition: "a program cannot give it \"cerastes::pure\"";
  `must_init` repeated or put on another parameter, `owning`, `ref_to_uninit`: "cannot mark a parameter"; `uninit`,
  `not_invalidating`, `[[noreturn]]`, a lemma or predicate form, `[[cerastes::trusted]]`: front-end or cerastes errors;
  `restrict` on the definition: `unsupported_annotation` (0064 item 19); `weak`, an alias, an asm label: refused. An identical
  repeat of the contract leaves no trace: the unit's Viper is byte-identical to the include unit's (`cmp`). Parameters renamed
  in the definition (`vlibc_memcmp(const void* __s2, const void* __s1, …)`): the contract binds by position (the method's 45
  spec lines are the include unit's after the positional renaming, `speccmp.py`). The same for `vlibc_strlen` with its
  parameter renamed and `vlibc_strcpy` with its two names exchanged (27 and 48 lines). `const char __s[static 1]` in the
  definition: `unsupported_declaration`; `#pragma weak vlibc_strlen` before the include: "a weak function"; a top-level
  `const` on the parameter and a bodiless redeclaration by the program: read, and harmless (`out/y/`).
- **Not vacuous** [R, `sil/vac6.c.txt`, 40 s]: `CERASTES_CHECK(0)` as the first statement of each of the six bodies gives six
  "this `check` may not hold", at lines 29, 44, 63, 101, 130, 147.
- **The header's markers bind the body** [R, `sil/init3.c.txt`, `sil/m_strcpy.c.txt`]: a read of `dest[0]` before the first
  store in `vlibc_memcpy`, `vlibc_strcpy` and `vlibc_memset` is `uninitialized` three times; `vlibc_strcpy` without its final
  store is "returns without initializing every element of `__dest[0..cerastes_strlen(__src) + 1)`, which `cerastes::must_init`
  on `__dest` promises", with the note at `string.h:95`.
- **Seeded faults, one per unit** [R, `sil/m_*.txt`, `sil/frame4.c.txt`]: `vlibc_strlen` returning `i + 1U`: `postcondition`,
  note at `string.h:89` (63 s); `vlibc_memcpy` overwriting `dest[0]` after the loop: `postcondition`, `string.h:80` (63 s);
  `vlibc_memset` the same: `postcondition`, `string.h:83` (70 s); `vlibc_memcpy` returning `dest + 1`: `out-of-bounds` and
  `postcondition`; `vlibc_memset` running to `i <= __n`: `out-of-bounds` and `permission`. The notes point at the header's
  lines 80 to 95, the `vlibc_` declarations: it is the header's contract that is checked.
- **A call of a defined function in its own unit** uses the contract: `vlibc_strcpy` written as `vlibc_strlen` then
  `vlibc_memcpy` verifies (8 functions, 51 s, `sil/call1.c.txt`); the caller-side byte rule holds for a defined callee
  (`out/k/`: `int *`, a structure, `unsigned char *`, the null constant as arguments, an `int *` for the result: `byte_range`;
  a function pointer to `vlibc_memcpy`: `unsupported_type`).

## 5. The bodies' `void *` reads (question 4)

Encoder-only, `vlibc_memcpy`'s body replaced (`out/b/` 40 probes, `out/e/` 17) [R].

Accepted: the cast and the C implicit conversion to `char *` / `const char *` (`b_ok`, `b_implicit`); one conversion inside the
loop body (`b_loopconv`: one node, run many times); the conversion as a call argument (`e_arg_conv`); the converted pointer
passed to another byte-range routine; `return __dest;`, `return (__dest);`, `return dest;`, `return __n ? dest : dest;`,
`return (void*)(dest + 1);` (left to the postcondition `__r == __dest`, which fails it: `sil/frame4.c.txt`); two `return`s.
Refused `byte_range`: a second conversion (also in the two arms of `?:`), `(char*)` of the `const void *` parameter, a
conversion to `int *`, `signed char *`, `unsigned char *`, `(void)__dest`, `__dest` in `if`, `!`, `==`, a call argument, an
assignment from it, in a loop invariant or a `check`, `return 0;`, `return (void*)__src;`, `return (void*)__dest;` (stricter
than the rule's words), `return` of an `int *` or an `unsigned char *` or of a call, a `return` of a comparison of the
parameters in `vlibc_memcmp`. Refused by older rules: `__dest = 0;` and the other assignments to it (`unsupported_type`), its
address (`byte_range` and `unsupported_type`), `volatile char *`, a comma, a `?:` over it, `(char*)(void*)__dest`, arithmetic
on it, a conversion to an integer, `_Generic`, `typeof(__dest) q`, the `const` cast back to `char *`.

**Accepted and not in the rule's list (S1):** `sizeof(__dest)`, `sizeof(*__dest)`, `sizeof((int*)__dest)`,
`alignof(typeof(__dest))` (`b_sizeof`, `e_sizeof_deref`, `e_sizeof_conv`, `e_alignof`: exit 3 = the hook). The front end folds
them to constants and no variable node reaches `variable()`. No value depends on the pointee, so nothing is unsound; but
`internal/encoding.md` ("Every other use (`variable()`: a comparison, an index, an argument, an assignment, a conversion to
another type, `sizeof`) … is `byte_range`") and the design's section 2.5 (iii) say `sizeof` is refused.

## 6. The helpers (question 5)

[R] The include unit's Viper (`out/inc1.c.c23.vpr`) holds `function pf___vlibc_bytes_equal__0` with its body (the recursion
under `(i == n) || (a[i] == b[i] ? pf(…, i + 1, n) : false)`), its two `ensures` (the quantifier and the negated one) and
`decreases p___n__3 - p___i__2`, and the method `pf___vlibc_bytes_equal__0__wf`; Silicon verified it in the include unit (it is
the seventh function of "7 functions"). `__vlibc_byte_same` and `__vlibc_byte_is` have no Viper member of their own: they are
the rows of the quantifiers that name them (so "the three helpers" of the record are one function and two inlined rows: N1).
That the checks are live in this binary: a copy of the helper in a user file under another name verifies (8 s); with
`CERASTES_DECREASES(__n)` it is "termination: the measure of `zz_bytes_equal` may not decrease at this call, or may not be
bounded below by zero"; with `||` for `&&`, or with the recursion replaced, it is "postcondition: `zz_bytes_equal` may return a
value that its postcondition does not allow" (`sil/helper_*.txt`).

## 7. The macro channel against V2 (the orchestrator's added item)

The question: can a program or a twin make a `vlibc_` definition pass against a contract it does not meet, or make what a unit
trusts differ from what vlibc's own verification checked? **Yes to both, through the channel V1b found (a program macro
rewriting text at a library-file position); the opening is in V1's rule, not in V2's diff. V2 adds one thing of its own to
it, a definition site that a macro can borrow (S2), which is fail-closed on its own.** All runs below are on the V2 audit
binary; `p/z/`, `out/z/`, `sil/z*.txt` [R].

### 7.1 The same channel as V1/`main` (B1)

`library_contract_text_intact` (`encode.cpp:28516`) holds the identifiers of a trusted contract's own attribute text against the
program's macros. The helpers' bodies and declarators in the same header are not held, and `return` is in no contract's text.

| unit | what it holds | result |
|---|---|---|
| `zc1_caller_false_memcpy.c` | `#define return return true ? false :`, `#include <string.h>`, `#undef return`; then `vlibc_memcpy(d, s, n); CERASTES_CHECK(1 == 2);` under the two range atoms | **verified (2 functions)**, 10 s |
| `zc2_caller_true_memcmp.c` | the same with `return true ? true :`; `int r = vlibc_memcmp(a, b, n); CERASTES_CHECK(r == 0);` | **verified (2 functions)**, 15 s |
| `zc2c_ctl_memcmp.c` | the second without the macro | "Silicon did not finish within 300 seconds", exit 3 (UNCLEAR: the false claim is not refuted, it times out) |
| `zd2_glue_inject_wrong_memcmp_helpers_true.c` | `return true ? true :` around `<string.h>`; then `int vlibc_memcmp(const void* __s1, const void* __s2, size_t __n) { return 0; }` put at a position inside `<vlibc>/src/alloc_glue.h` by a macro named `vlibc_glue_lock` (S2) | **verified (2 functions)**, 11 s: a `vlibc_memcmp` that always returns 0, checked "against the header's contract" |
| `zd1_glue_inject_wrong_strlen.c` | the same site, no rewrite of the helpers, `vlibc_strlen` returning `0U` | `postcondition`, note at `string.h:89` (the check is live at that site) |
| `za7_helpers_false_wrong_cmp.c` | `return true ? false :` around `<string.h>`; `vlibc_memcmp` and `vlibc_strcmp` replaced by `{ return 1; }` in `<../src/string.c>` | exit 1: five `invariant-entry` errors, at the five loops whose invariant names the rewritten row (lines 52, 70, 106, 135, 171); **none at the two wrong definitions** (lines 63, 101) |
| `za6b_helpers_true_wrong_cmp.c` | `return true ? true :`; the two replaced by `{ return 0; }` | exit 1: `vlibc_strcmp` fails (its contract also needs the two lengths equal), the three `must_init` routines fail (what told the proof that the stored bytes are initialized was the quantifier's row); **none at `vlibc_memcmp`** |
| `za8b_helpers_true_real.c` | `return true ? true :` and vlibc's real file, nothing injected | exit 1, five errors: the real text does not pass against the rewritten helpers |
| `za1_return_all.c` | `#define return return true ? false :` before `#include <../src/string.c>`, never undefined | exit 1, six errors |

So: (a) in any unit that calls a string routine, the trusted contract of the standard name and of its `vlibc_` twin means what
the program's macro makes the helpers mean (the orchestrator's (ii), here also for the twins and in the "always equal" form);
(b) in a unit that defines a `vlibc_` function, the definition is checked against that same rewritten meaning, so a wrong
definition passes (`zd2`), and with (a) a caller in another unit that trusts the header's real contract is then wrong while
both units report "verified". Item 15's rule, "checked with the same integrity rules as a bodiless trusted declaration (…
the contract text intact)", is kept to the letter: the hole is that rule's reach. One fix closes (a) and (b); nothing in
vlibc's files needs to change for it.

The `1 ||` and `0 &&` forms of the macro are refused (`unsupported_expression`, "a variable reference that cannot be read",
at the helper, `string.h:46`); the `true ? x :` forms are read.

### 7.2 What is V2's own

- **A program macro rewriting text inside `#include <../src/string.c>`, the header already read** (`za2` to `za5d`): a `return`
  macro (`return 0 &&`): two `byte_range`; a parameter name (`#define __n (__n - __n)`): front-end #18, and the identity
  `#define __s __s`: `annotation_macro_changed`; a helper name (`#define __vlibc_byte_same zz_true`, a row of the program's
  that is always true): `annotation_macro_changed`; `CERASTES_INVARIANT` or `CERASTES_DECREASES` redefined to nothing,
  `cerastes_forall` redefined to `true`: `annotation_macro_changed`. `#define while(c) while (0)` is read by the encoder
  (exit 3 = the hook); I did not run it on Silicon [not run]. A body's own text is not trusted, so a rewrite of it can only
  make the body fail or be another body that is then checked (sections 4 and 5); the rewrite that matters is of what the body
  is checked against, 7.1.
- **The same inside the shim's `vlibc_` declarations** (`zb1` to `zb10`, `h_*`): `requires(false)` added after the declarator
  of `vlibc_memcmp` or `vlibc_strlen` by a function-like macro of that name: `internal_inconsistency` ("the source text of a
  contract in a library file cannot be read"), exit 3; another declaration with another contract put in front of it: #3607;
  `[[cerastes::requires(false)]]` put in front through a macro named `int`: #1835; `vlibc_strcpy`'s parameter names swapped
  in its declarator: `unsupported_annotation` ("`cerastes_owns_range` of a `const` pointee") and `unsupported_expression`;
  `vlibc_memset`'s `__c` and `__n` swapped: `forall_argument_mismatch`; the last two with the real definition in the unit:
  the same; `size_t` redefined: `annotation_macro_changed`; `const` emptied: #147; an `ensures` added to the standard
  `strlen`: #3607. **Every form I tried is refused, each by a rule about something else** (the shape, a qualifier, the
  attribute's text reader); the identity macro `#define vlibc_strlen(p) vlibc_strlen(p)` over the declarator is not noticed
  (`zb3`, exit 3 = the hook), so nothing refuses a rewrite of a declarator as such [I: a rewrite that keeps every shape
  could pass; I found none].
- **With `--cerastes_verify_selftest=vlibc_source_fixture`, and in a twin:** [not run] I cannot write a file into the
  binary's compiled-in directory. By the code, the option does one thing, `out.vlibc_source_dirs.push_back(fixture)`
  (`verify_main.cpp:516-530`), and a `#define` in a twin is a directive in a verified file like a user file's
  (`library_contract_text_intact` counts every directive positioned `in_verified_file`). So [I] a twin that writes
  `#define return return true ? true :` before `#include <vlibc/string.h>`, `#undef return`, and then defines `vlibc_memcmp` as
  `{ return 0; }` is `zd2` with the definition written where the macro put it, and would end "verified (…; self-test hook
  vlibc_source_fixture)". The record's sentence "It cannot weaken a proof" is then false for the twin's own proof; it stays
  true that no other unit reads the twin. What settles it: that twin, placed by the tests' owner, run on `frozen/v2p`.
- **The definition site by macro (S2)**: `zd3_glue_inject_right_strlen.c` is a program whose own `vlibc_strlen`, with a
  correct body, is accepted and "verified (2 functions)" with no word in the success line: the reserved-name rule's "a
  program cannot define it" (0048 item 5) is passed by any program that names a function-like macro after an identifier
  followed by `(` in any file under `<vlibc>/src` (`alloc_glue.h` has seven) and includes that file through
  `<../src/…>`. Alone it gives a definition that is checked (so no wrong verdict); it is what turns 7.1 from "a caller is
  misled in its own unit" into "the library function itself is replaced by a wrong one that was reported verified".
  `vlibc_malloc` and `vlibc_free` put there: `unsupported_declaration`; a standard `memcpy`: "cannot define it"; an
  ordinary function with a `void *`: `unsupported_type` (`out/x/`).

## 8. The self-test option (question 2)

[R] `--cerastes_verify_selftest=vlibc_source_fixture` on a file of my scratch, on a file that defines `vlibc_strlen`, on a
symbolic link in my scratch to a file of the compiled-in directory, and on a relative name with no directory part: each
"cerastes: error: the vlibc_source_fixture self-test option reads only …/m4.6-vlibc/tests/vlibc/negative: "…" is not in it",
exit 2. A misspelled value: "unknown self-test hook", exit 2. A file that is physically in the directory, named through a
linked directory, with the regeneration hook too: read (exit 3 = the hook), so the option is additive. The directory is a
compiled-in path (`tool_paths.h.in`, `CMakeLists.txt:40`), compared by canonical path with the canonical directory of the
file (`verify_main.cpp:516-527`); nothing on the command line or in the environment names it. A user who passes it to their
own file gains nothing (exit 2). A contract of the twin's own: by the code path the include unit shares, refused (section 4:
#3607, "cannot give it", "has no contract from vlibc's header"). That a run under it says so: read in the code only
(`verify_main.cpp:798-802`); see section 2. The limit of 7.2 applies.

## 9. Existing verdicts, Viper and maps (question 6)

[R] My own regeneration with the audit binary (the hook, `-j 2`, tests of the audit worktree):
- `tests/vlibc`: 227 expected, 227 written; against the builder's `edg-backend-v2b/regen-vlibc`: 227 identical; against
  `edg-backend-v1c/regen-vlibc`: 225 identical, 0 differences, 2 new.
- `tests/scalar` and `tests/annotations`: 2507 written; against `q2/vpr`: 2455 identical; 52 differ in the `.vpr.map` only,
  and all 52 are equal once the vlibc tree's path is replaced (the baseline's build read `…/m4.6/third_party/vlibc`, the audit
  binary reads the clone): no `.vpr` differs.
- `tests/memory`, `tests/il`, `tests/differential`: see the line at the end of this section.
The builder's whole-corpus comparison (11149 identical) is of its own tree against `q2/vpr`; I re-ran the comparison, not
that regeneration. By reading: every hunk of the diff is behind `lib_trust(r).defined`, `cx_.byte_defn != nullptr` or
`vlibc_source_definition(r)`, each false without a definition positioned in a vlibc source file, but for two: the reordering
in `recognize_byte_shape` (it only adds an early `return` after `library_callee_ok` has reported) and the run loop's
`lib_trust(r)` call for a routine with a body (memoized; it reports only what a later call reported before).
- `tests/memory`, `tests/il`, `tests/differential`: 7740 written; against `q2/vpr`: 5006 identical; 2729 differ in the `.vpr.map`
  only and are equal once the vlibc tree's path is replaced; 5 differ in `.vpr` and `.map`
  (`tests/memory/forall_not_caller_converse.c`, `forall_not_caller_differ.c`, `negative/forall_not_caller_converse_wrong.c`,
  `negative/forall_not_caller_no_converse.c`, `negative/forall_not_caller_wrong_conclusion.c`, C23). Cause: the audit worktree
  (`refs/tmp/m4.6-s3-v2`) holds an older text of those five tests (`(void)a;` where the working tree has `(void)a[0];`); the
  audit binary on the working tree's five files gives Viper and maps byte-identical to `q2/vpr` (5 of 5). Not a change of V2
  (N7).
So of the corpus I regenerated 10474 entries myself: no `.vpr` changes that V2's code causes, and no map change but the vlibc
tree's path of the two builds. Not regenerated by me: the documentation examples and `tests/long`.

## 10. The front end's system-file relaxation (S3)

`#include <../src/string.c>` is found through `--sys_include=<vlibc>/include`, so the front end flags the file as a system file;
cerastes verifies it (the path decides). The record covers vlibc's own text with `scripts/check_vlibc_headers.sh` (reproduced,
section 2). It does not cover text a program puts at that position (S2), and the same disagreement exists on `main` without
vlibc's sources: `#include <../../<path>/user.h>` through any system include directory reaches a file of the program's, which
the front end then relaxes and cerastes verifies as the program's own.

One function body in three positions (`p/sys/`, `out/sys-summary.txt`; `user` = in the user's file; `src` = at a definition
site of `<../src/string.c>` by macro; `dotdot` = in a user header included as `<../../cerastes/…/p/sysinc/body_N.h>`) [R]:

| the driver's promoted error (its reason in `verify_main.cpp`) | user | src | dotdot |
|---|---|---|---|
| #1162 `int a[3] = {1, 2, 3, 4};` ("verifying would silently prove another program") | error #1162 | **accepted** | **accepted** |
| #1828 `char t[2] = "abc";` (the same words) | error #1828 | refused by the encoder (`unsupported_declaration`: the initializer is a macro's text) | **accepted** |
| #1422 `int m = 'ab';` (an implementation-defined value) | error #1422 | **accepted** | **accepted** |
| #138 `register int r[3]; r[0] = 0;` | error #138 | **accepted** | **accepted** |
| #144, #513, #42, #167 (incompatible pointers: an initializer, an assignment, a comparison, an argument; #42 in an invariant too) | the error | refused by the encoder (`unsupported_expression`) | the same |
| #161 (an unknown pragma, through `_Pragma`) | error #161 | refused (`preprocessor_state_change`) | the same |

"Accepted" is the hook's exit 3: the encoder emitted Viper with no diagnostic. I did not run these on Silicon and I show no
wrong verdict from them: GCC and Clang compile the first three with a warning and the same truncation, and refuse the
fourth. They are four constructs the driver's own comments say must not reach the encoder, reaching it.

## 11. Tests (invariant 2)

The audited ref holds no test of item 15 (`git diff --stat refs/tmp/m4.6-s3-v1d refs/tmp/m4.6-s3-v2`: `src/` and `internal/`
only) [R]. The working tree at 19:58Z holds the tests' owner's work in progress, which I read by name and `expect:` line only
and did not run: `tests/vlibc/string_src.c` (verified) and 26 `tests/vlibc/negative/string_src_*.c(pp)` (the path rule: a user
file, `#line`, C++, the standard name, `inline`, `static`; the contract: no header, a repeated contract, a repeated marker, a
macro over a contract identifier; the allocator: `malloc`, `free`; the byte parameters: nine refusals; the bodies: seven
seeded faults), and the harness's `VERIFY_OPTIONS_ALLOWED`. Against the rules of item 15, what I do not see there:
- a must-verify test of each accepted form that vlibc's own file does not use: `return __dest;` (the parameter itself), the C
  implicit conversion, `const` added at the conversion, a conversion inside a loop or as a call argument, two `return`s, an
  identical repeat of the contract on the definition, a call of one defined `vlibc_` function from another. The option reads
  only `tests/vlibc/negative`, so such a test is an include unit with a macro (as my probes are), or these forms are narrowed
  to what vlibc's file uses;
- a must-fail test of: the `must_init` promise in a definition (a read before the first store; a return without the last
  store), a definition that calls itself with no measure, a copy of the file in a user tree named `src/string.c`, a user
  header named `string.c`, a macro of a user file that expands to the definition, the option on a file outside the directory
  (if the harness's own test does not hold it), `sizeof` of a byte parameter (once S1 is decided), a definition put in a
  vlibc source by a program macro (once S2 is decided), a helper body rewritten by a program macro (once B1 is fixed).
A twin whose fault can only be found by refuting `__vlibc_bytes_equal` (a wrong `return` in `vlibc_memcmp` or `vlibc_strcmp`)
will time out, not fail (section 2): none of the 26 is of that kind by its name.
