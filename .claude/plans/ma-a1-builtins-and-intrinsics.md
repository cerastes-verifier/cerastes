# MA A1 Compiler builtins and x86 intrinsics on general registers: a call of one is read, not refused (five sessions, likely six): plan

Planned 2026-12-26 on `main` = `7992343d2d`, against the pin move's Commit 1 (`9e83b3fe0d`, on `m5b` and `s15`, not yet in
`main`), beside two live sessions (the pin move, S15's session 2); approved by the owner the same day. **It executes after
M4.8's close** (question 1805). The approved text also held the planning's own steps, which the planning commit carried out.

## Context

**Why.** MA is the lane for C that uses intrinsics or assembly, with OpenSSL as the example (`plan.md`, "MA";
`internal/notes/ma.md`). A1 is its first row. Today every call of a compiler builtin and of a header intrinsic is refused
(`call_without_contract`); only the exact expansion of `assert` may hold `__builtin_expect` (record 0015 item 6). **A user
gets:** `ossl_likely(x)`, `__builtin_add_overflow(a, b, &r)` and C23's `ckd_add`, `__builtin_ctz`, `ffs`, `clz`, `popcount`,
`parity`, `bswap`, and nine intrinsics of `<immintrin.h>` (`_addcarry_u64`, `_mulx_u64`, `_pdep_u64` ...) verified like
ordinary calls, each with a meaning that cerastes states, shows to be satisfiable, and runs against the CPU in `check.sh`.

**The owner's answers at this planning (2026-12-26, two dialogs):**
- **1804** Spikes during planning: yes, one verifier run at a time, scratch files in the scratchpad only.
- **1805** A1 executes **after M4.8's close**; 1802 stands.
- **1806** The builtins: **OpenSSL's set and `clz`, `popcount`, `parity`, `bswap`** (the recommended middle option; rotates and
  `__builtin_addc*` are not built).
- **1807** The header intrinsics: **all nine now, in A1** (against the recommendation to leave them to A5): `_addcarry_u64`,
  `_subborrow_u64`, `_mulx_u64`, `_lzcnt_u64`, `_tzcnt_u64`, `_pdep_u64`, `_pext_u64`, `__rdtsc`, `_rdrand64_step`, with
  target-feature flags in the driver.
- **1808** Two `expect:` lines flip to `verified`, each only with exactly that outcome (§3, "Flips"); any other is one
  question after the survey.

**Settled by the planner, for the owner's review** (each fails closed, or is sound and weaker, or has no soundness content):
- **1809** A table function is a *view*: a function without a body whose contract the encoder builds (the precedent is the
  heap's typed view). **A contract, not a definition:** measured, callers verify in 9 to 16 s from a contract and do not
  finish from a definition. `__builtin_expect` alone is its first argument.
- **1810** The views A1 can build are a finite grid (§2 item 5). Each is proved satisfiable for all arguments, once, in the
  VIR self-test; and each clause is written once, as a tree that is rendered both as the view and as C text, so that the
  CPU runs the table's own clauses.
- **1811** The verdict line does not count views (a builtin is part of the tool's reading of C, as `<<` is); it names the
  `-m` flags when one is given.
- **1812** Stay refused, as today: a call the front end folded (`__builtin_ctz(8u)`); a builtin in a contract, a `pure`
  function, a predicate, a lemma or ghost code; `__builtin_trap` and `__builtin_unreachable` (their pins are not touched).
  Under `--strict-init` the result pointer of a view follows that profile's rule for `must_init` (`&x` of an unmarked
  local is refused there), so `__builtin_add_overflow(sum, x, &sum)` needs the default profile.
- **1813** `popcount` and `parity` state what is cheap and true (the range, zero, all ones, `r <= x`): the exact 64-term bit
  sum costs every caller over 20 s and does not decide `popcount(1 << k) == 1` in 150 s (measured). `_pdep` and `_pext`
  state bounds only (`r <= m`; for `_pext` also `r <= x`): an exact clause per constant mask would be a view the suite
  cannot prove satisfiable in advance. Exact statements need a specification function a user can name: M8.
- **1814** Type siblings cost a table line and are built: `ctzl`, `ctzll`, `clzl`, `clzll`, `ffsl`, `ffsll`, `popcountl`,
  `popcountll`, `parityl`, `parityll`, `bswap16`, `bswap32`, the eighteen typed `__builtin_{s,u}{add,sub,mul}{,l,ll}_overflow`,
  `_addcarry_u32`, `_subborrow_u32`, `_lzcnt_u32`, `_tzcnt_u32`, `_pdep_u32`, `_pext_u32`, `_rdrand16_step`,
  `_rdrand32_step`. Not built: `_mulx_u32` (gcc on x86-64 has none, so nothing could run it); the `<x86intrin.h>` names of
  built builtins (`__bswapq`, `_popcnt64`, `__bsfq` ...) and the rotates: refused as today, built on request.
- **1815** Feature flags: a closed list, `-mbmi`, `-mbmi2`, `-mlzcnt`, `-mrdrnd`, each "verify the program as built with it".
  An intrinsic is accepted only with the flags that clang 21 **or** gcc 16 demands (the stricter reading). A `target`
  attribute on a user's function stays `unsupported_attribute` (A5).
- **1816** OpenSSL's unsigned helpers of `safe_math.h` end in `return a + b;` after the overflow was found. That wraps, and
  cerastes reports `overflow` (record 0022; modular arithmetic by opt-in is M8). A1 verifies them with `return r;` and pins
  the form as written.
- **1817** `<stdbit.h>` stays with the vlibc session of question 1030 (verified bodies under `vlibc_` names); A1 owns none
  of it. `<stdckdint.h>` needs nothing: clang's `ckd_add` is a macro over the builtin.
- **1818** A program's own contract on a redeclaration of an intrinsic means what it means today: where it is accepted
  (in C, for a name that does not begin with `__`; in C++ not for the four multiversion ones) the table steps back and the
  contract is the program's, trusted as before. No accepted program changes, and a user can state more than the table
  does. Any other redeclaration of a table function by the program refuses the call.
- **1819** Fable by 1401 (§5); full checks by lane rule 3: sessions 2, 4 and the last end with one (§7). **1820** The
  planning's commit is on `main` (documents only); record number **0079** and questions 1804 to 1849 are A1's.

**The spikes** (S15's frozen build of `9e83b3fe0d`; `internal/pending/ma/a1/planning/spikes.md` and `spikes/`):
- **IL.** A builtin call is an ordinary call of a routine with `builtin_function_kind` set and no declaration. The overflow
  builtins are `bool (...)`: the arguments carry their own types, with no promotion (`short` stays `short`).
  `__builtin_ctz(8u)` is a constant 3 whose original expression is the call; `__builtin_expect(1, 1)` is not folded.
- **Intrinsics.** All nine parse in C and C++ with no `-m` flag (the front end does not enforce features). The callee is the
  header's function: `_addcarry_u64`, `__tzcnt_u64` (`_tzcnt_u64` is a macro), `__rdtsc` (a builtin in clang). In C each is one
  `static` routine defined in the header. **In C++ the four with a `target` attribute (`_mulx_u64`, `_pdep_u64`, `_pext_u64`,
  `_rdrand64_step`) are two routines:** a representative (`is_ifunc`, not defined) that the call names, and one
  target-specific version with the body. `_pdep_u64(1ull, 3ull)` is not folded in C++.
- **Today.** Each call is `call_without_contract`. A user's contract on a redeclaration of `_addcarry_u64` in the program's
  own file is accepted and trusted (C: 8 s; C++ with the header's spelling: 15 s; the wrong twin fails).
- **Contracts** (stand-in functions with the contract A1 would build, and callers): `ctz` at 64 bits with "the shifted value
  is odd" 12 s; OpenSSL's `idx = __builtin_ffs(n) - 1` 11 s; `clz` 7 s; `bswap` 12 s; `safe_add_int` as OpenSSL writes it
  9 s; `safe_mul_int64` 16 s; `safe_mul_size_t` with `return r;` 10 s, as written `overflow`; `_mulx_u64` and a two-limb
  `_addcarry_u64` chain 8 s. The lint is clean on the Viper of every model.
- **Witnesses.** A flat chain body proves `ctz`'s contract in 16 s at 32 bits and 45 s at 64: fit for the suite, not for
  every user program.
- **The CPU.** `g++-16 -std=c++26 -fcontracts -DCERASTES_RUN_CONTRACTS=2` runs a wrapper's contract around `__builtin_ctz`
  and `__builtin_add_overflow` silently at `-O0` and `-O2`; a contract wrong by one stops with `post`.

**The surveys** (seven; `survey-*.md` there): OpenSSL's C on x86-64 with gcc or clang uses only the three overflow
builtins, `__builtin_expect`, `ffs`, `ctz`, `ctzll` (and `__builtin_alloca`), and no general-register intrinsic; its
rotates and byte swaps are inline asm (A3).

**The cold reads** (Opus, two; `cold-read-1.md` and `-2.md` there) found no false clause in item 5 and these faults, all
repaired here. The first: the nets did not test a clause's truth where the value is not pinned (now one clause tree,
rendered twice); two view families were open-ended (now a grid; no clause per mask); the branch skipped the redirection
check (item 2); the self-test and the encoder would have built different out-parameter views (item 4); a note at another
call's line (one view per call); a tag with no test in its commit (Part G); four missing places (§1); three undeclared
narrowings (1812, 1813, 1818). The second, on the repairs: a generic overflow call cannot go through `call_arguments`
(item 4); its wrappers need real operand types (item 6); an unsigned product into a signed type (item 5); nothing tied
the encoder to the grid (item 5); `SUITES` (§1); a rendering fault on a bounds-only clause (the twins of item 6); 1818's
reach.

## 1. Base, worktree, the lane's rules, the places

- **When and where.** After M4.8's close, from `main` of that day (it holds the pin move, S15 and S18). The owner's
  command: `git -C /home/matt/Documents/cerastes/cerastes worktree add .claude/worktrees/ma-a1 -b ma-a1 main`,
  then in that worktree `claude --agent orchestrator --model opus --effort xhigh`, first message
  `MA A1, session 1, from Step 0 (.claude/plans/ma-a1-builtins-and-intrinsics.md)`.
- **Worktree** `W` = `.claude/worktrees/ma-a1`, branch `ma-a1`. Submodules by `git -C W submodule update --init --reference`
  against the main checkout's modules, then `scripts/bootstrap.sh --build-only`. Session directory `S` = `W/build/ma-a1/s<k>`;
  builds under `flock W/build/ma-a1/build.lock`; kept reports in `internal/pending/ma/a1/s<k>/`. **Never `cd` into a
  worktree.** Tools: copies of `internal/pending/s15/s1/tools/` (`memrun`, `proof.sh`, `snap.sh`, `boxcheck.sh`) re-pointed
  to `W` and the slice `cerastes-ma-a1.slice`, never the originals.
- **Read at start (the orchestrator):** this plan; `internal/handoff.md`; `internal/notes/ma.md` section 2;
  `.claude/agents/orchestrator.md`; record 0015 item 6, 0046 item 10, and of 0021 item 3 the "Accepted" and "Rejected"
  paragraphs: about 130 KB with the handoff of the planning day (59 KB). Records 0047 items 2 and 4 (the typed view,
  12 KB) and 0011 item 4 (59 KB: only its paragraphs on configuration macros and the two readings) go to briefings.
- **The lane's rules** (`ma.md` section 2) hold: code in new files behind named places; every commit shows the Viper of
  every existing test byte for byte and the rejection corpus unchanged but for the Flips; no fork commit, no pin move.
- **The places in shared files** (this replaces A1's line of `ma.md`'s table; Step 0 reads every live branch's diff against
  it, and every later planning of M5 and M6 routes around it):

  | File | A1's place, and nothing else |
  |---|---|
  | `src/backend/encode.cpp` | `Encoder::call`: one branch after the `is_spec_routine` refusal and before `heap_shape_of`; one `#include "encode_builtins.inc"` in the class body, beside `heap_call`. `bodiless_callee_usable`, `callee_for_call`, `sdk_assert_condition`, `lib_trust`, `finish_atoms`, `reject_redirected_call` and `Encoder::run` are read or called, **not** edited |
  | `src/backend/annotation_checks.cpp` | `check_macros_in_il`: its test for a protected macro name also holds the flags' macros (Part F) |
  | `src/backend/diagnostics.def` | one new tag, `target_feature` (Part G, with its first test) |
  | `src/backend/verify_config.h`, `.cpp` | one field: the features on |
  | `src/driver/verify_main.cpp` | `parse_args`, `kUsage`, `Args`, `build_edg_command`, the success note; `edg_args.cpp` untouched |
  | `src/vir/vir.h` | the comment of `Function::vlibc_routine` (it also marks a view of this record); no member, no node |
  | `src/viper/selftest.cpp` | one include and one registration of `selftest_builtins.inc` |
  | the CMake lists of `src/backend`, `src/vir`, `src/viper` | a source line each; one new target, the contract printer |
  | `scripts/run_tests.py`, `scripts/rejections.py`, their self-tests, `tests/README.md` | the five area lists (`NATIVE_POLICY_DIRS`, `NEGATIVE_DIRS`, `TWIN_AREAS`, `ERROR_TWIN_AREAS`, `DUAL_MODE_DIRS`) and `REJECTED_DIRS` for `tests/intrinsics/`; `VERIFY_OPTIONS_ALLOWED`; `native_command` |
  | `scripts/run_contracts.py`, its self-test | an additive flags line, an x86-64 filter, a CPU-feature skip, a count of skips |
  | `scripts/run_selftests.py` and its two pins (`test_run_selftests.py`, `test_run_tests.py`) | `SUITES`: the one new suite |
  | `scripts/check.sh` | the two floors `VIR_CASES_MIN` and `VIR_REJECTIONS_MIN`, raised to what the tree states (on a merge: the merged tree's count) |
  | `doc/.../verifying.adoc`, `nav.adoc` | the driver's option list and one sentence on builtins; one nav line |
  | `lower.cpp`, `check.cpp`, `emit.cpp`, `scripts/lint_viper.py`, any other line of `vir.h` or `check.sh` | **nothing.** A need for a change there is a stop and a question |
- **New files:** `src/vir/builtin_views.{h,cpp}` (the clause trees, their two renderings, the witnesses; VIR only, so the
  self-test links it), `src/vir/builtin_contracts_main.cpp` (prints every grid view's contract as C), `src/backend/builtins.{h,cpp}`
  (which routine is which entry), `src/backend/encode_builtins.inc` (the encoder's members), `src/viper/selftest_builtins.inc`,
  `scripts/builtin_contracts.py` with `scripts/test_builtin_contracts.py`, `tests/intrinsics/` with `negative/` and
  `trusted_contracts.txt`, `tests/run_contracts/builtin_*` and `intrin_*`, `doc/modules/ROOT/pages/intrinsics.adoc` with
  `examples/intrinsics/`. Every new source file gets `git add -N` at once (`format.sh` reads `git ls-files`).

## 2. Record 0079: the rule text (the orchestrator files it in Commit R, after the advisor's read; then the record wins)

**1. Which calls.** A direct call whose callee is a **table function**:
- (a) a *compiler builtin*: a routine with `special_kind == sfk_none` (tested first: the kind shares a union), a
  `builtin_function_kind`, `compiler_generated`, no declaration position, and a name of the table; or
- (b) an *intrinsic*: a function **defined in a platform system include directory** (its body's file is under
  `verify_config().system_dirs`: not vlibc's directories, not `<cerastes.h>`, not the test fixture), with internal linkage
  or `inline`, no class member and no template, whose name is in the table and whose result and parameter types are
  exactly the table's, and **on which the program wrote no contract and no marker** (looked for on the representative and
  on every version; 1818: with one, the call goes the ordinary way, as today); in C++ also the multiversion representative
  (`is_ifunc`) of exactly one such version (table T-X); `__rdtsc` is clang's builtin and goes by (a).
- The operand width is what the routine's own type says (`long` is 64 bits here), never the name's suffix. Every other
  builtin and intrinsic is as before (`call_without_contract`).

**2. Where it is read.** In `call`, after the existing refusals, so these stay: a call the front end folded
(`unsupported_expression`, record 0024); a call in a contract, a `check`, an invariant, a `pure` body, a predicate, a lemma or
ghost code (`call_in_annotation`); a static assertion that calls one (skipped as today, M5.0's). The condition of an
`assert` is code, so a builtin there is read. Refusals at the branch, each `unsupported_expression` with its text unless
named: a wrong argument count; a table function that the program declared again without a contract (for a compiler
builtin the declaration itself is refused first, `unsupported_declaration`, as today), or that `reject_redirected_call`
would refuse (an `asm` label, `weak`, `alias`, `redefine_extname`; `is_ifunc` is exempt only for T-X's representative);
for the overflow builtins an operand or a result pointee that is `bool`, an enumeration or 128 bits
wide, or a `const` pointee; a feature that is off (item 7: `target_feature`).

**3. `__builtin_expect(e, c)`** is `e` (type `long`), encoded once where it stands. `c` must be an integer constant (the IL
node is a constant); otherwise refused. Nothing is assumed about `e`. The `assert` recognizer is untouched and runs first.

**4. Views.** Every other table function is called through a view: a `vir::Function` without a body, complete as
`vir::builtin_view` returns it (signature, clauses, the `owns` atoms with their amounts, `init = MustInit` on an
out-parameter, `vlibc_routine` so that a pointer passed in is not counted as kept, `trusted_reason` "`<name>`: what the
builtin computes, record 0079 item 5"); **the encoder adds nothing to it** and does not run `finish_atoms` on it, so the
self-test proves the very function the encoder calls. One view per call site, positioned at the call: a failed `requires`
is reported at the call's line with the builtin's name, and its note points at the same line. A fixed-type entry is
called by `call_arguments` with the view: arguments are evaluated once and paired for sequencing like any call's (record
0021), and the front end's conversions to the parameter types are checked as for any call (a negative `int` passed to
`__builtin_popcount` is a `conversion` error). The generic overflow builtins have no parameter types, so a member of
`encode_builtins.inc` builds their call as `heap_call` builds its own: it encodes each argument, widens the two operands
(item 5), and repeats what `call_arguments` does for such a call (the count, the `--strict-init` and `--strict-owner`
argument rules through the existing members, the result type); Audit V reads that list against `call_arguments`. The view
enters neither `fns_` nor `atom_edges_`.

**5. The grid and the contracts.** `W` is the operand's width, `r` the result, `e` an exact value in a 128-bit VIR type.
The views are exactly: each fixed-type entry at the widths its routine types have (8, 16, 32, 64); and for the three
generic overflow builtins one view per operation, result type `T` (the ten integer types from `signed char` to `unsigned
long long`, by width and signedness) and operand class: one for `add` and for `sub`, three for `mul` (both operand types
signed; one of each, the signed one passed first; both unsigned). The operands are widened at the call, a conversion that
cannot fail: to `__int128` (every case fits: at worst `-2^63 * (2^64 - 1)`), and for `mul` of two unsigned operands to
`unsigned __int128`. Each view's `requires` states its class's operand ranges, so `e` is in range by its contract.
**`builtin_view` builds a view only for a site that the grid's enumeration yields** (the one function that the self-test,
the printer and the generator iterate); any other site is an internal error, with a self-test. *Reduced into `T`*:
`BitAnd(e, 2^W - 1)` for unsigned `T` (the lowering's Euclidean remainder, right for negative `e`);
`BitAnd(e + 2^(W-1), 2^W - 1) - 2^(W-1)` for signed `T`, the `BitAnd` converted to `__int128` before the subtraction where
`e` is unsigned (there "outside `T`'s range" is `e > T`'s maximum alone).

| Entry | `requires` | `ensures` |
|---|---|---|
| `__builtin_ctz`, `ctzl`, `ctzll` | `x != 0` | `0 <= r < W`; bit `r` of `x` is 1; `x mod 2^r == 0` |
| `__builtin_clz`, `clzl`, `clzll` | `x != 0` | `0 <= r < W`; `2^(W-1-r) <= x < 2^(W-r)` |
| `__builtin_ffs`, `ffsl`, `ffsll` (`u` = `x` reduced into the unsigned type) | | `x == 0 ? r == 0 : 1 <= r <= W`, bit `r-1` of `u` is 1, `u mod 2^(r-1) == 0` |
| `__builtin_popcount`, `l`, `ll` | | `0 <= r <= W`; `r <= x`; `(r == 0) == (x == 0)`; `(r == W) == (x == 2^W - 1)` |
| `__builtin_parity`, `l`, `ll` | | `0 <= r <= 1`; `r <= x` |
| `__builtin_bswap16`, `32`, `64` (`n` bytes) | | `r ==` the sum over `k < n` of `((x div 2^(8k)) mod 256) * 2^(8(n-1-k))` |
| the overflow builtins, generic and typed; `e` = `a op b` | `owns(*res)`; the operands' ranges | `owns(*res)`; `r == (e` is outside `T`'s range`)`; `*res == e` reduced into `T` |
| `_addcarry_u32`, `_u64(c, a, b, out)`; `e = a + b + (c != 0 ? 1 : 0)` | `owns(*out)` | `owns(*out)`; `*out == e` reduced; `r == (e >= 2^W ? 1 : 0)` |
| `_subborrow_u32`, `_u64`; `e = a - b - (c != 0 ? 1 : 0)` (signed) | `owns(*out)` | `owns(*out)`; `*out == e` reduced; `r == (e < 0 ? 1 : 0)` |
| `_mulx_u64(a, b, hi)`; `e = a * b` (unsigned) | `owns(*hi)` | `owns(*hi)`; `*hi == e div 2^64`; `r == e` reduced |
| `_lzcnt_u32`, `_u64` | | `x == 0 ? r == W :` `clz`'s clause |
| `__tzcnt_u32`, `_u64` (the macros `_tzcnt_*`) | | `x == 0 ? r == W :` `ctz`'s clause |
| `_pdep_u32`, `_u64(x, m)` | | `r <= m` |
| `_pext_u32`, `_u64(x, m)` | | `r <= m`; `r <= x` |
| `__rdtsc()` | | none: any value of the type |
| `_rdrand16`, `32`, `64_step(p)` | `owns(*p)` | `owns(*p)`; `r == 0 \|\| r == 1` (the stored value is unknown) |

Each clause is one tree in `builtin_views.cpp`, over the nodes the planning's models use (comparisons, `+ - *`, `Div` and
`Rem` on non-negative operands, `BitAnd` with a constant mask, shifts by a count in range, conditionals). It has two
renderings: `builtin_view` (VIR) and `builtin_contract_c` (the same clause as C over a wrapper's parameters). Each
rendering is one function over the node kinds and treats no entry specially, so a fault in a rendering shows on every
clause with that node, the pinned ones included.

**6. Three nets, all in `check.sh`.**
- *Satisfiable.* For every view of the grid the self-test builds the same `vir::Function` and gives it a witness body from
  `vir::builtin_witness` (a flat chain, a formula, a store; for `popcount` and `parity` the bit count itself, written as
  64 straight-line steps: table T-W); Silicon proves the contract from the body, for all arguments. A second case per view
  has a witness wrong in one place and must fail; `__rdtsc`, whose contract is empty, has the first case only and is
  exempt by name. The self-test iterates the grid: a view without its cases fails.
- *The same clauses, on the CPU.* `cerastes-builtin-contracts` prints every grid view's contract as C; for a generic
  overflow view once per operand pair of a fixed list (the four sign pairs at 64 bits and one narrow pair), over those
  types, without the range clauses the types imply. `tests/intrinsics/trusted_contracts.txt` is that list, a golden that
  the audits read. `scripts/builtin_contracts.py` writes one wrapper per line into `tests/run_contracts/`: a function with
  `const` parameters that returns the call under exactly the printed contract, and a `main` of straight-line calls on edge
  values and fixed pseudo-random constants. Its `check`, run by `test_builtin_contracts.py` in the self-test stage, fails
  when the list or a wrapper differs from what the tool prints. Each wrapper is `expect: verified` (the view implies its
  own rendering) and runs under g++ 16 at both levels and both optimization levels: a clause the CPU contradicts fails
  the stage.
- *No more than the clauses.* Per entry and width, hand-written tests: a must-verify use; a must-fail twin one past each
  clause and one per broken `requires`; where the contract pins the value, a converse (`CERASTES_CHECK(r == r0)` for any
  `r0` the C text admits); where it does not (`popcount`, `parity`, `_pdep`, `_pext`, `_rdrand*`), twins at concrete
  arguments that claim each of two admitted values (`_pdep_u64(~0ull, 1)`: `r == 0` and `r == 1` must both fail). In C
  and, where built, in C++.

**7. Feature flags.** `cerastes verify` takes `-mbmi`, `-mbmi2`, `-mlzcnt`, `-mrdrnd` and no other `-m` option; on a host
that is not x86-64 each is refused. A flag defines its one macro to 1 for the front end (`__BMI__`, `__BMI2__`, `__LZCNT__`,
`__RDRND__`: measured, clang 21 and gcc 16 define exactly that and change nothing else), beside `__CERASTES__`, so both
readings and the pragma gate see it; a program's `#define` or `#undef` of such a macro is refused as for a predefined one.
The success line ends "... built with -mbmi2". **A call of an intrinsic whose feature is off is `rejected
cerastes-target_feature`,** naming the flag: `_mulx_u64`, `_pdep_*`, `_pext_*` need `-mbmi2`; `_lzcnt_*` `-mlzcnt` (gcc's
demand; clang's header asks nothing); `__tzcnt_*` `-mbmi` (the same); `_rdrand*_step` `-mrdrnd`; the carries and `__rdtsc`
none. Stated, not closed: a program built with a flag it was not verified with reads `#ifdef __BMI2__` otherwise (question
672's residual, narrowed by the flag).

**8. What is trusted, and the page says it:** each clause of item 5 on every argument the run did not try (at `-O2` the
compiler may fold a wrapper's call on constants; the `-O0` run executes the instruction); that the VIR rendering of a
clause says no more than its C rendering (proved where the value is pinned, tested by twins elsewhere); the encoder's
choice of view and its widening; that the platform's header function of a table name is that instruction, in clang's
header as in gcc's, whose function the run executes; that the CPU the program runs on has the features it was built for.

**9. Amends** 0015 item 6 (its sentence "Any other use of `__builtin_expect` ... is rejected"), 0046 item 10 ("the
`__builtin_` functions ... stay as they are"), 0047 (its two sentences that the encoder has no table keyed by a name), 0011
(the driver's options). **Not built:** §9.

## 3. Step 0 and the tables (session 1; each: outcome, then what is built; anything else is a stop and a question)

**Step 0.** *edg-backend:* worktree, submodules, build, tools, a frozen base with its regeneration and rejection record
(README last). *il-analyst:* run `internal/pending/ma/a1/planning/spikes/` again on the base (`spikes.md` lists each file
with its expected output); a difference is reported before any code. *The orchestrator:* the places table against every
live branch (`git -C <worktree> diff HEAD`, briefings); the handoff's §8; the record's number (0079, or the next free one
if a branch has taken it).

- **Flips** (approved, 1808): `tests/scalar/negative/reject_builtin_expect.c` and `reject_assert_shape_callee.c`, both
  `rejected cerastes-call_without_contract`, become `expect: verified` and move to `tests/intrinsics/`. The proof is run
  once with both files still in place (the comparison then shows these two rows and no other), then they move. The three
  macOS shape tests keep their line (`__assert_rtn` has no contract; they do not run on Linux: pre-registered). Another
  changed row is one question, no further code.
- **T-V, the out-parameter of a view** (before Part B): a view as item 4 says passes `check_program`, lowers, the lint
  takes its Viper, and the planning's callers verify against it (`o1.c`, `m_store.c`; also `__builtin_add_overflow(*sum, x,
  sum)` and `&x` of an initialized local) → item 4 as written. Otherwise → the flag forms (overflow, carry, borrow) in line
  as `Cond(fits, Comma(StoreE(p, v1), flag1), Comma(StoreE(p, v2), flag2))` with operands that have no side effect (others
  refused; `o4.c` verifies this shape), and `_mulx_u64` and `_rdrand*_step` wait for a question.
- **T-W, the witness cases:** the self-test links `src/vir/builtin_views.cpp`, attaches a body and writes a lowering case
  that `run_tests.py` verifies → item 6. If a body cannot be attached there → the witness as a driver self-test hook
  (`--cerastes_verify_selftest=`), one more place in `src/driver` and the harness list. **The bit-count witness** of
  `popcount` and `parity` (not measured at the planning): it proves the clauses inside the stage's time → kept. Otherwise →
  a plain witness that meets the clauses (`x == 0 ? 0 : x == 2^W - 1 ? W : 1`); their truth then rests on the CPU run of
  the same clauses and on the twins, and the record says so.
- **T-X, C++ multiversion** (Part H): the representative's `targeted_versions` holds exactly one version, defined in a
  platform directory, whose `target` attribute text is the table's feature → C++ built. Otherwise → a stop and one
  question: the run-time lane is C++ only, so without C++ the wrappers of these four cannot both verify and run.

## 4. The parts (each a commit and a split point; the proof of each is lane rule 2's pair on the frozen base)

| Part | What | Who | Audit |
|---|---|---|---|
| **R** | Record 0079 (§2) and the four amendments | orchestrator; the `advisor`'s read first (Fable) | |
| **A** | The branch, `builtins.{h,cpp}`, `encode_builtins.inc`, `builtin_views.{h,cpp}` with the clause tree and its two renderings (an interface note first); `__builtin_expect`; the area `tests/intrinsics/` in the harness lists, `rejections.py` and `tests/README.md`; the two flips; pins of item 2's refusals | edg-backend (encoder), il-analyst (views), test-mutator (harness, tests) | H (Opus): identification, the order of the gates, nothing reachable from an annotation, the flips |
| **B** | The overflow family (the grid of item 5) with its typed forms; `ckd_*`; OpenSSL's `safe_math.h` helpers (signed as written; unsigned with `return r;`; as written pinned `error overflow`); the witness cases, the printer, the golden list and the generated wrappers begin here | the same three | **V (Fable):** the view with an out-parameter (atoms, frame, initialization, sequencing, the kept-pointer flag) and the overflow clauses over the grid |
| **C** | `ctz`, `ffs`, `clz`, `popcount`, `parity`, `bswap`, with their witnesses and wrappers | il-analyst (clauses, witnesses, self-test), edg-backend (table), test-mutator | **T (Fable, session 2):** each clause against GCC's documentation; the three nets as built: what each proves and what it leaves |
| **D** | `intrinsics.adoc` (builtins), `nav.adoc`, examples; OpenSSL's `ossl_likely`, `__builtin_ffs(n) - 1`, `NUMTRAILINGZEROS`; the converses | test-mutator; orchestrator (page) | N (Opus): the harness and the generator; a page audit (Opus) |
| **F** | Item 7 without the tag: the driver, `VerifyConfig`, `check_macros_in_il`, the success note; harness: `VERIFY_OPTIONS_ALLOWED`, `native_command`, `run_contracts.py`'s additive flags, x86-64 filter, CPU-feature skip and count; pins (`-mavx2` refused, a `target` attribute refused, `#undef __BMI2__`, a flag on a non-x86 host: macOS, pre-registered) | edg-backend (driver), test-mutator (harness) | F (Opus): which program is verified under a flag |
| **G** | Item 1 (b) and the tag `target_feature`; `_lzcnt_*`, `__tzcnt_*`, `_addcarry_*`, `_subborrow_*`, `__rdtsc`; C and C++; item 2's refusals for a redeclared table function; 1818's program contract | all three | **I (Fable, session 3):** who else can be called by a table name; the clauses against the Intel manual |
| **H** | `_mulx_u64`, `_pdep_*`, `_pext_*`, `_rdrand*_step`; T-X; the page's second half, with a user's own contract on an intrinsic in C and where it is refused | all three; orchestrator (page) | **J (Fable, session 4):** the same for these; a page audit (Opus) |
| **M** | The mutation tables (§6); `internal/encoding.md` section 8, `il-inventory.md`; what the audits left; the row's close | test-mutator in a background lane; edg-backend | re-reads (Opus) |

A fix gets a re-read scoped to its diff (Opus, time-boxed 30 minutes); a wrong program that verifies always blocks; a
fail-closed finding open after three rounds is pinned with a home.

## 5. The ensemble

- **Orchestrator** (Opus `xhigh`): the record, the pages, the status entry and handoff, every commit by snapshot
  (`internal/notes/process.md`). It writes each briefing at spawn and the interface note of `builtin_views.h` before Part A
  (`enum class BuiltinKind`; the site: entry, operand and result types; the clause tree; `builtin_view`,
  `builtin_contract_c`, `builtin_witness`; the grid's enumeration, which the self-test and the printer share).
- **edg-backend** (Sonnet): `src/backend/builtins.*`, `encode_builtins.inc`, the two lines in `encode.cpp`,
  `annotation_checks.cpp`'s one test, `src/driver`, the CMake lists, `internal/encoding.md`, `internal/il-inventory.md`. One
  holder of `encode.cpp`.
- **il-analyst** (Sonnet): `src/vir/builtin_views.*`, `builtin_contracts_main.cpp`, `src/viper/selftest_builtins.inc` and
  its line in `selftest.cpp`, the `vir.h` comment; the IL probes of every table name in C and C++ on the base.
- **test-mutator** (Sonnet): `tests/`, the doc examples, the harness scripts and their self-tests, `tests/README.md`,
  `scripts/builtin_contracts.py`, `SUITES`, `check.sh`'s two floors, the mutation tables. One `run_tests.py` runner.
- **soundness-auditor:** a fresh instance per round, read-only, its report to a scratch file. **Fable:** the advisor's read
  of the record (session 1) and Audits V, T, I, J, one a session; every other round and re-read is Opus (`model: opus`). A
  Fable call refused for the limit is Opus's and the same read is owed, named in the handoff with its commits; the critical
  path's calls come first (lane rule 8).
- **counsel** (Opus): the orchestrator's checkpoints (before each commit, each split point, the close); each Sonnet may call
  it three times a part. No lint-owner: the lint does not change.
- Agents write reports to `S/<role>-report-<n>.md`; an agent is replaced at about 350k tokens.

## 6. Tests, runs, machines

- **Per commit:** `regen_vpr.py` over every test against the frozen base with `vprdiff.py` (byte for byte; new files
  counted), `rejections.py --base` and the raw texts (`rejtexts.py`); `run_tests.py tests/intrinsics tests/run_contracts`
  and the touched examples; `run_contracts.py`; the suite of each changed script, run alone (`python3 scripts/test_<x>.py`),
  and `test_builtin_contracts.py`; the witness cases (`cerastes-vir-selftest`, then its cases through `run_tests.py`);
  `format.sh --check`.
- **Per session close:** `check.sh` in the pull-request tier (`CERASTES_CHECK_BASE=<the session's base>`), green; the
  run-time lane's closing run on this workstation skips no test (its count of skips is 0 and is in the status entry).
- **Mutation tables** (Part M, own build directory): `mutate.py tests/intrinsics`; and a table battery, each fault seeded
  in a scratch build and each to turn a named test, wrapper or witness case red: per clause a weakening, a strengthening
  that stays satisfiable, and a fault in one rendering only; per test of item 1 and item 2 its removal. A survivor is a
  missing test, written before the close.
- **Machines.** Builds on this workstation. Targeted runs on the old computer (`mborland@192.168.1.167`, lane
  `~/cerastes-lanes/ma-a1`): look at its load first, at most 12 verifier runs or 5 heavy over all workers, `memrun` at 24 GB
  for the session; read its `/proc/cpuinfo` for `bmi2`, `lzcnt`, `rdrand` first, and run the x86 wrappers where they do not
  skip. Full checks on clang4 by the handoff's §4 recipe, a lane of the session's own, cleaned up after. **macOS** runs
  only in CI: the builtins' tests run there too (pre-registered; a correction of a new test's line by question 160), the
  x86 tests carry `platform: linux`, and the run-time lane skips the `intrin_*` files there by its filter.
- **Budget:** 103 grid views (50 generic overflow, 18 typed overflow, 18 other builtins, 17 intrinsics), each with two
  witness cases; about 300 generated wrappers (five operand pairs for each generic view); about 120 hand-written tests
  (uses, twins, converses), 35 pins, 12 examples; no test in `tests/long/`.

## 7. Sessions, split points, full checks

| Session | Parts | Ends with |
|---|---|---|
| 1 | Step 0, R, A, B | PR tier |
| 2 | C, D | **a full check** (rule 3: two closed sessions would wait) |
| 3 | F, G | PR tier |
| 4 | H | **a full check** |
| 5 | M, the close | **a full check**, unless a joined one took session 4's commits |

Likely 6: a session that reaches about 10 hours or a compaction stops at its next commit, and the parts not begun run as
the next session of this plan. A full check is first proposed as a joint one with a critical-path session closing the same
day; otherwise the lane runs it on its tree joined with `main`. The commits reach `main` only inside a joined tree whose
full check is green or accepted by the owner. **The tripwire:** `plan.md` said 2 (3) before the scope was set; this plan
is 5 (6) by 1806 and 1807; each status entry states sessions used of 5, and at 10 the next step is a question.

**Questions** go to `counsel` first; one that blocks goes to the owner at once by the handoff's §4 (a push, the text, a
15-minute timer, then the fail-closed default); an `expect:` line never changes without his word. Numbers 1821 to 1849.

## 8. Acceptance (the row)

1. Record 0079 filed after the advisor's read; the four amendments.
2. Every view of the grid: its witness cases; its line in `trusted_contracts.txt`; its generated wrapper `ok` at levels 1
   and 2, `-O0` and `-O2`. Every entry and width: a must-verify use, its twins, its converse where the value is pinned, in C
   and where built in C++.
3. OpenSSL's forms verify, each test naming its source file and carrying OpenSSL's Apache-2.0 notice: `ossl_likely` and
   `ossl_unlikely`; `safe_add_int`, `safe_sub_int`, `safe_mul_int64` as written; the unsigned helpers per 1816;
   `idx = __builtin_ffs(n) - 1`; `NUMTRAILINGZEROS`.
4. At every commit the Viper of every existing test is unchanged byte for byte and the rejection corpus differs by the two
   Flips only.
5. `-mbmi2` and its three siblings: a file whose `#ifdef __BMI2__` path calls `_pdep_u64` verifies with the flag and reads
   the other path without it; a call with the feature off is `target_feature`; every other `-m` option is refused.
6. `intrinsics.adoc` with every example a test; the option list of `verifying.adoc`; what is trusted, said as item 8 says it.
7. The mutation tables with no unexplained survivor; every audit round closed or pinned by the three-round rule.
8. The checks of §7; the cleanup on every machine; `ma.md` and `plan.md`'s row brought up to date for A2's planning.

## 9. Not built (each refused as today, with its home)

Rotates and `__builtin_addc*`/`subc*` (1806; a clang-only builtin cannot run under g++: on request, with a clang lane);
`__builtin_trap`, `__builtin_unreachable`, `__builtin_constant_p`, `__builtin_prefetch`, `__builtin_alloca`,
`__builtin_expect_with_probability`, the `__atomic_*` builtins (M8); a builtin in a contract or a `pure` function, and exact
`popcount`, `parity`, `_pdep` and `_pext` (M8: a specification function a user can name; until then a user's own contract
states it for an intrinsic where 1818 lets a program declare the name); 128-bit, `bool` and enumeration operands of the
overflow builtins (M8); a folded call (record 0024); `<stdbit.h>` (the vlibc session of 1030); the `<x86intrin.h>` names of
built builtins, `_mulx_u32`, `_addcarryx_*`, `_rdseed*`, `__rdtscp`, `_bextr`, `_bzhi`, `_blsr` and the other BMI names (on
request; a user's own contract serves in C for a name without `__`); a `target` attribute, vector types and `_mm_*` (A5);
MSVC's `_umul128` (M8, with Win64).

## Verification

- **The execution, end to end:** `build/cerastes verify` on OpenSSL's forms of §8 item 3 says `verified`, and on their
  twins the named error; when one clause of `builtin_views.cpp` is changed by one, `python3 scripts/builtin_contracts.py
  check` fails, and after `write` so does `python3 scripts/run_contracts.py`; `check` also fails when a wrapper or the
  golden list is edited by hand; `build/cerastes-vir-selftest` states the witness cases and they pass through `run_tests.py`;
  `scripts/regen_vpr.py` against the base shows no existing file changed; `scripts/check.sh` in the pull-request tier at
  each close and the full checks of §7.
