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

## Follow-up (your recommendation 1): the constant clause, final state [R]
**Built.** A named constant, or an element of a `const` integer array, named outside the primary file while a declaration of it is in the primary file is refused (either position; an unknown one counts as in it). Constants of the contract's header, or of one it includes, are untouched. This replaces what steps 2 to 4 above say about "not counted"; the final build is `S/frozen/q841b` and the patch `S/part-841.patch` is current.
**Message:** "`N`, a constant that each file which includes this contract declares for itself (declare it in the header of the contract, or in one that this header includes; record 0076 item 8)".
**How the name is found:** an enumerator stays a constant that carries its name and declaration (C, C++, scoped), also inside a folded expression; a `const` or `constexpr` scalar is folded to a nameless constant whose recorded expression holds the variable; a bound that is a single enumerator is the array type's `bound_constant`, now read itself (C `sizeof(char[N])` showed no name before). A literal has neither a name nor an expression; no probed form lost a constant's name. The traversal's own constant callback gives no position, so it uses the node's (the first build would have given the attribute macro's, a system position).
**Your six probes** (`gen6.py`, `p6`, `r6`, `r7`, `nat7`; C and C++):
| probe | result |
|---|---|
| enumerator in each `.c` | both files refused |
| `static const int` in each `.c` | both refused |
| `#define N` in each `.c` (no constant) | **both verify; false natively** |
| constant of the header itself | both verify; true natively |
| constant of a second header | both verify; true natively |
| enumerator used only in an array bound | both refused |
Also refused: `N+1`, `-N`, casts, `?:`, `0*N`, `N-N`, `constexpr`, scoped enumerator, array element, a typedef's bound, a header's `DEF(N, 1)` macro used by each `.c`. A `.c`'s own contract over its own constants verifies.
**Proof on q841b:** Viper and maps identical to the `cq3` regeneration of the same checkout (32424 common files; the 19 fixtures identical to `q3`) and to `q3` (32166); self-test output identical; rejection record and 6157 texts identical to the unchanged build; 16230 of 16230 regenerated. test-mutator-c's drafts as they stand now: 53 runs, every expectation met. Not run: `run_tests.py`, lints, `check.sh`.

**Still verify in both files and are false natively (for M8 and the page):**
1. A type each `.c` declares above the `#include`: `sizeof(struct t)`, a typedef, a typedef of `__typeof__`.
2. A specification function whose body is in an include that differs per file.
3. **Not in the record's amended sentence: a macro each `.c` defines above the `#include` and the header reads** (`r == N` with `#define N 1` / `2`, or a header's `enum { N = V }` with `#define V`). The front end leaves no name, and record 0011 item 4's configuration-macro rule does not refuse it. The page sentence should name it beside types (the record's "Still trusted" too).
For the page: the advisor's sentence ("Declare it `extern` and define it in one file") names a way out that is refused in the including files; the page should name the parameter and the function declaration instead.

