# edg-backend-c report 1: question 841 (M4.7 session 8)

Outcome: the rule of record 0076 item 8 is built, the reported programs are refused, and nothing existing changes (Viper, maps, rejection record and texts, self-test output identical).
**Three kinds of wrong pairs still verify, all outside the rule as filed** (step 4): they need your or the owner's decision.
`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8`. Patch: `S/part-841.patch` against `refs/tmp/m4.7-s8-fq3` (`git apply`; `src/backend/encode.cpp`, `internal/encoding.md`, `internal/il-inventory.md`).

## Step 1: today (frozen cq3), both files of each pair [R: `S/edg-backend-c/{gen1.py,p1,r1,nat1.txt}`]
| shape | C23 a / b | C++20 a / b | native (gcc-16, clang-21; -O0, -O2; both link orders): the caller's check |
|---|---|---|---|
| reported: `static int counter` (`g`), `&slot` (`h`) | verified / verified | verified / verified | false |
| finding 1: variable declared again in each `.c` | verified / verified | (not legal C++) | false |
| finding 1: function declared again in each `.c` | verified / verified | verified / verified | false |
| finding 1: `static` above the `#include` | verified / verified | verified / verified | false |
| finding 1: header macro writes the contract (macro and attribute spelling) | verified / verified | verified / verified | false |
| finding 2: `.c` includes a `.c` | verified / verified | verified / verified | false |
| finding 3: specification function only declared in the header | verified / verified | verified / verified | false |
| finding 4: element of a header's `const` array of functions | verified / **refused** (const array read in a bodiless contract) | same | false |
| function name (`static inline`), function type | verified / verified | verified / verified | false |
| unnamed namespace | - | verified / verified | false |
| C++ `inline` function | - | verified / verified | false or true by link order and optimization |

After the change every pair has at least one refused file (finding 2: `a.c` verified, `b.c` refused, as the rule says) [R: `r3`].

## Step 2: the code
- `encode_contract` records each contract of: a function type, a function without a body, a function with a body and external or no linkage (`main` apart). `reject_private_names_in_contracts` reads them **at the end of the run, only when nothing else was refused** (as `reject_mentions_in_spec_bodies`, question 834). The first build read them at once and added a line to 5 existing rejected tests (vlibc's `string.h` contracts under three C++ overload tests, `fnptr_const_tab_reject_folded_contract.c`, `forall_reject_form_plus_lambda.cpp`); deferred, the record is unchanged.
- The walk: every declaration's contract attributes, folded constants' recorded expressions, and **the expressions a type keeps** (`typeof`, `decltype`, an array bound): my first build accepted `sizeof(__typeof__(buf))` and `sizeof(decltype(buf))` over a per-file `buf` (front end only; not run through Silicon).
- The test: `seq` and `orig_seq` each by file record; 0 is outside. Measured: with `CERASTES_ENSURES` or the attribute spelling `seq` is the invocation's, `orig_seq` the token's own text, the same in C and C++; a `-D` macro's token has `orig_seq` 0 (refused); a token from `cerastes.h` (the `&` of `cerastes_old`) has a system `orig_seq`, so a folded constant's own position is read only when no name in its expression shows the entity.
- Not counted: external linkage; a registered named constant; `K[i]`, `*K`, `*(K+i)` of a `const` array of integers; a specification function unless named outside the primary file with its body in it.
- **The message now** (tag `unsupported_annotation`, at the name): "`counter`, which every file that includes this contract has for itself (a `static` variable of a header, or one that each file declares for itself: have the function take its address as a parameter, `void f(int *p)`; record 0076 item 8) is not supported by "cerastes verify" (decision 0037)"; for a function "... (a `static` function of a header, or one that each file declares for itself: declare it without `static` and define it in one file; ...)"; for a specification function "`ok`, a specification function that each file which includes this contract defines for itself (define it in the header that declares it; record 0076 item 8)".
- Ways out checked [R: `S/edg-backend-c/wayout/`]: the parameter way verifies both files; a declared function without `static` named in a header contract verifies both files; `extern` plus one definition is refused in the including file ("a global variable defined in another translation unit (M8)"), as you said.
- **Contracts never read**, so never refused: a declared function that nothing calls or converts (and with no structure pointer parameter, block atom, marker or function marker), and a function type nothing uses. Nothing is proved or assumed about them; a file that does use one reads it and is checked.
- Once per clause and entity; and, as every refusal, once per line (two names on one line give one report).

## Step 3: proof [R]
- `S/q841/vpr` (final binary, frozen in `S/frozen/q841`) against the same checkout regenerated with `frozen/cq3`: 32424 files in both, only `.regen.lock` and `MANIFEST` differ; the 38 files of the 19 `string_src_*` fixtures (cq3 cannot read another checkout's) are identical to `S/q3/vpr`. Also identical to `S/q3/vpr` on all 32166 common files. Self-test output identical to `S/q3/st`.
- Rejections: record and 6157 texts identical (`diff`, and a text compare without the command line) to a run of the same checkout built without the change (`S/edg-backend-c/{rej-base,rej-new}`).
- No existing test or example changes. Not run: `run_tests.py`, the lints, `check.sh`.

## test-mutator-c's 25 drafts (my copies; `r2`, 47 runs)
All verified, error twins and rejections as predicted **except one line**: `named_by_macro` is refused at `.c:7` (the `.c`'s `#define WHICH_SLOT slot`, where the name's text stands), not at the header's L5; its `expect:` line needs `@ L7` (a new draft, the test-mutator's). Your three: `macro` is refused at the header's `#define` (L4); `named_by_macro` as above; `command_line` is refused at `.c:13` (a `-D` token has no origin position).

## Step 4: past the rule (49 program sets; `gen4.py`, `p4`, `r4`, `r5`, `nat5`)
Refused as they should be: a header macro naming the `.c`'s static; `static` then `extern` (both orders); a structure member; an array element; a pointer global and pointee; nested `sizeof`; a header that includes the `.c`; a file that includes itself; a named namespace's and an unnamed namespace's variable, one brought in by `using`; `cerastes_old` of a header static; `decreases`; `__typeof__` of a function; a contract read only by converting the function; a function-type contract of an internal function. Refused already for other reasons: constexpr pointer globals, class static members and member functions, templates, `_Generic`, `_Alignas`, builtins, `owning(n)` over a global, block-scope contracts.
Accepted as intended: `main`; a `static inline` body; a contract the `.c` writes first and the header repeats (EDG keeps the first copy and refuses a differing one: the trusted case); a declared function nothing calls.

**Still verify in both files and are false natively (gcc and clang):**
1. **A named constant each `.c` declares above the `#include`**, named by the header's contract: `enum { N = 1 };` / `enum { N = 2 };`, and `static const int N`. The record's "not counted" assumes a constant means the same in every file.
2. **A specification function whose body is in an include that differs per file** (`ok_a.inc` / `ok_b.inc`): neither body is "in the primary file".
3. **A type each `.c` declares above the `#include`**: `sizeof(struct t)`, `sizeof(T)` for a typedef, also a typedef of `__typeof__` of its own buffer. No variable or function is named.
My recommendation (not built, needs a record change): close 1 in the same shape as the specification-function rule (a named constant or enumerator named outside the primary file while its declaration is written in it is refused; small, and no existing test is expected to change, not measured); leave 2 and 3 to M8's comparison of contracts between files and name them on the page beside the `.c`-file case (the advisor's sentence for `verifying.adoc` covers only that one).
For the page: the advisor's sentence ("Declare it `extern` and define it in one file") names a way out that is refused in the including files; the page should name the parameter and the function declaration instead.
