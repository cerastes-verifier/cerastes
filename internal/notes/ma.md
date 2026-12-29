# MA, x86-64 assembly and intrinsics: the lane's rules and each row's notes

Written by the planning of MA (2026-12-26; `.claude/plans/ma-assembly-lane.md`; one cold read by `counsel`, its
findings folded in). Read by the planning session of each row (A1 to A8), all of it; an execution session reads what
its plan cites. A session that leaves a note for a later row appends it to that row's section, with its origin in
brackets. **Outside the lane's own texts a row is written "MA A2":** "A2" and "A3" already name parts and audits of
other sessions.

**The owner, 2026-12-26:** "At the conclusion of the C support would it be possible to add support for x64 ASM? It's
not uncommon for C to include ASM or intrinsics so this may be beneficial to users. Our biggest motivating example
should be OpenSSL uses C and extensive ASM." And at this planning: "Ideally I want this to be able to be executed
along side M5 and 6 rather than being inserted in between. [...] concurrent work is the best kind for this project as
we have been moving somewhat slow along the critical path". His answers are questions 1800 to 1803
(`internal/questions.md`, "The planning of MA").

The estimates in `plan.md` are the planner's guesses, set against M4.6 and M4.7 (eleven and eight sessions); nothing
was measured. Each row's planning replaces its row's figure after its spikes. **A1 is planned** (2026-12-26,
`.claude/plans/ma-a1-builtins-and-intrinsics.md`; 5 sessions, likely 6, by the owner's scope answers 1806 and 1807): its
facts are folded into section 1, its places into rule 1, and what the later rows inherit into section 3. **A2 is
planned** (2026-12-26, `.claude/plans/ma-a2-opaque-inline-asm.md`; 4 sessions, likely 5, by the owner's answer 1851 and
two cold reads), folded in the same way.

## 1. Facts (read on 2026-12-26 at `6be6ba957d`, pin `c8a18a5c47`; read each again before a plan rests on it)

Line numbers are of that tree. On the pin move's Commit 1 (`9e83b3fe0d`) `an_asm_entry` is at `il_def.h` line 13473
and the encoder's lines are about 27 further down; the function names hold. The bullets marked *(A1)* were read or
measured at A1's planning on `9e83b3fe0d`; their evidence is `internal/pending/ma/a1/planning/` (`spikes.md`, seven
`survey-*.md`). The bullets marked *(A2)* are of A2's planning, on the same commit and on S15's tree `9604346b7e`
(`internal/pending/ma/a2/planning/`: `spikes.md`, two cold reads).

- **`asm` is refused in four places of `src/backend/encode.cpp`:** `statement_by_kind`, the cases `stmk_asm` and
  `stmk_asm_func_body` (line 48511); the file-scope walk ("a file-scope asm declaration", line 52210, over the
  entries that `src/backend/il_query.cpp` collects, lines 271 to 277); pure and predicate bodies
  (`mention_statement`, line 22733); lemma bodies (`lemma_kind_text`, line 40606, which only gives the message:
  `read_pure_statements` and `lemma_walk_statement` refuse asm by their `default:`). `src/backend/walker.cpp` has
  no asm case. An asm label is another matter (records 0046 item 8, 0076 item 8) and stays as it is. The pin of the
  refusal: `tests/scalar/negative/reject_asm.c` (record 0012 item 12), whose statement is `__asm__("");`.
- **EDG parses GNU extended asm in the cerastes configuration.** `scripts/cerastes-fe.sh --c23 --il_display
  internal/pending/m4.7/s6/il-analyst-c/at/v2.c` shows the statement (`kind: stmk_asm`, `asm_entry`) and the entry:
  `asm_string` (a string constant, uninterpreted), `gnu_asm_form`, `operands` (each with `aom_output`, a parsed
  constraint such as `m`, and its expression node), `clobbers`. The structure is `an_asm_entry`
  (`third_party/edg/src/il_def.h:13432`), with `is_volatile`, `is_asm_goto` and `labels` beside those. The display
  prints "BAD ENTRY KIND" for the constraint node; the operand's own line shows the constraint. EDG's statement
  walk visits the operands (`il_walk.c`), so the encoder's mention walk sees them. So the operand interface needs
  no fork commit; the template's text is ours to read.
- **What the front end gives of an asm statement, and what it does not** *(A2)*. An operand (`an_asm_operand`,
  `il_def.h` 6196) has `modifiers` (`aom_input`, `aom_output`, both for `+`), a list of parsed constraint kinds
  (`aoc_`, 5903 to 5976: letters, matching digits, `&`, `%`, `,` for alternatives, `aoc_cc` for `"=@ccc"`), a `name` and
  its `expression`; outputs come first. An output stays an lvalue; an input is converted to an rvalue (an `"m"` input
  too: the node keeps `orig_lvalue_type`; an array decays). Clobbers are an enumeration without positions: `memory` is
  there, **`"cc"` is dropped with warning #1205 and never reaches the IL**. The front end refuses a clobber of `rsp` or
  `rbp` (#1131) and an unknown register name (#1118: `redzone`, `ymm0`), and only warns on a `const` output (#137).
  **It checks no operand against its constraint** (`validate_expr_for_constraints` returns TRUE), not `%5` against the
  operand count, not a tied operand's type, and skips early clobber in clang mode. Basic asm in a function has no
  `gnu_asm_form` and no operands; `asm goto`, `volatile` and `inline` are parsed; extended asm at file scope is a syntax
  error; `stmk_asm_func_body` is `asm void f(void) { ... }`. The statement's position is the `asm` keyword. C++ gives
  the same `stmk_asm`. **The layout depends on the host:** `RECORD_RAW_ASM_OPERAND_DESCRIPTIONS` is 0 on Linux (parsed
  lists) and by default 1 on macOS (a raw string, other fields); `GNU_X86_ASM_EXTENSIONS_ALLOWED` follows the host.
- **An attribute written before `asm`** *(A2)* lands on the asm entry (`source_corresp.attributes`), not on the
  statement, in C and C++, at block and at file scope. The fork's registration has the target code `a` for it: with the
  targets of `requires` and `ensures` changed from `"r"` to `"r|a"` in `src/backend/register_attributes.cpp` (built once
  in a scratch tree) the argument is parsed as an expression in the function's scope, `ensures(name, e)` is the front
  end's error, and nothing else changes; without it `CERASTES_ENSURES` before `asm` is "does not apply here" (#1835).
  The cerastes readers of statement annotations read `a_statement::attributes` only (`collect`, `body_on_statement` and
  the second loop of `check_annotations` in `annotation_checks.cpp`): an attribute on an asm entry is checked by nobody
  until a route is added. Under the run-time opt-in `CERASTES_REQUIRES` is C++26's `pre`, which cannot stand before a
  statement.
- **What a contract on a statement meets in the encoder** *(A2)*. VIR has no havoc, assume or inhale; "these places hold
  unknown values that satisfy P" is a call of a function without a body (the precedents: `heap_view`, the function
  pointer's methods). A function has one result. In contract mode a local's `enk_variable` is refused and a parameter is
  an `enk_param_ref` resolved by position against `cx_.fn`; the way round is a clone of the IL with names as parameter
  references, encoded under a fresh `Ctx` (`clone_pure_expr`, `clone_renumbered`). `encode_contract` reads only a
  routine's or a type's contracts. `cerastes_old` means function entry everywhere. A plain local is a value and has no
  alias; a local whose address the code takes, an array and a structure are cells (decided at the declaration from the
  front end's `address_taken`, which an asm output does not set). **Limits that a block's contract meets** (measured):
  an equality of two pointer arguments in the `ensures` of a function without a body is refused (record 0037 item 12);
  a parameter holds one range or element atom of each kind (record 0060 item 3); `owns_range`, or a pointer cell, beside
  the address of a local in one call ends in an internal check (`internal/notes/m4.8.md`, "From the planning of MA A2");
  passing a pointer is a use with a `lifetime` row.
- **The success line** *(A2)* is built in `src/driver/pipeline.cpp` (lines 100 to 103) with a slot for a note inside its
  parentheses; the harness matches `one translation unit: .+\)$`, so text added there keeps `expect: verified`; a line
  after it, or a `note:` without an error, fails the test. No count of anything trusted reaches the driver today.
- **A call of a compiler builtin** *(A1)* is an ordinary call of a routine whose `builtin_function_kind` is set, with
  `compiler_generated` and no declaration (`internal/il-inventory.md`, lines 1618 to 1622). The field shares a union
  with `special_kind`, which is tested first; its one reader today is `sdk_assert_condition`. The call goes `call`
  (`encode.cpp:31589` at `9e83b3fe0d`) → `callee_for_call` → `bodiless_callee_usable`, which refuses it with
  `call_without_contract`; `tests/scalar/negative/reject_builtin_expect.c`, `reject_builtin_trap.c` and
  `reject_builtin_unreachable.c` pin that. `__builtin_{add,sub,mul}_overflow` have the type `bool (...)`: their arguments
  keep their own types, with no promotion. **Folding:** `__builtin_ctz(8u)` is a constant whose original expression is
  the call, and `call` refuses it before anything else (`unsupported_expression`, "evaluated at compile time");
  `__builtin_expect` of constants is not folded. `call` also refuses every call in a contract, a `check`, an invariant
  or a `pure` body before it reaches a callee, so a table of builtins placed beside `heap_shape_of` is never reached
  from an annotation. `enk_builtin_operation` is for `__builtin_offsetof` and the type traits.
- **System headers** *(A1)*. A function declared in a system file is used only through a contract and its body is
  never read (`doc/modules/ROOT/pages/verifying.adoc`, "A system file is not verified"). The front end emulates clang
  21, so `<immintrin.h>` is clang's (`/usr/lib/llvm-21/lib/clang/21/include`; `ia32intrin.h` comes only through
  `<x86intrin.h>`): its intrinsics are `static __inline__` functions with bodies (`__inline` in `extern "C"` and
  `constexpr` in C++), some of them macros over another name (`_tzcnt_u64` over `__tzcnt_u64`, `_bswap64`, `_popcnt64`
  and `_rdtsc` over `__bswapq`, `__popcntq` and `__rdtsc`; `__rdtsc` itself is a builtin in clang). gcc 16's headers
  differ in form (functions where clang has macros, `#pragma GCC target` blocks) and are what a native run compiles.
  **The front end does not enforce target features:** every intrinsic parses without an `-m` flag. In C an intrinsic is
  one `static` routine defined in the header. **In C++ a header function with a `target` attribute is two routines:** a
  multiversion representative (`is_ifunc`, not defined) that a call names, and a target-specific version with the body;
  cerastes refuses a call of an `is_ifunc` routine that has a contract (`redirection`).
- **A program's own contract on a redeclaration of a system header's function** *(A1)* is accepted today and trusted
  ("trusted, never verified: declared in a system file", `function_of`): `_addcarry_u64` verified that way in C, and
  in C++ with the header's own spelling. Not for a name that begins with `__` (`reject_reserved_name`), a
  `static constexpr` spelling in C++ (`unsupported_declaration`), or a multiversion function. vlibc's pattern (a contract
  header that includes the system's and declares again) does **not** carry over: `lib_trust` refuses a library
  contract beside a body or on a function of internal linkage, `vlibc_contracts.py` refuses the casts and
  conditionals such a header needs, and g++ runs no contract that only a redeclaration carries.
- **The driver and the two readings** *(A1)*. No real compiler runs in `cerastes verify`: the readings are cerastes's
  own executable run twice on a copy of the run's command line, so a `-D` pushed in `build_edg_command` (as
  `__CERASTES__` is) reaches both and the pragma gate. Every `-m` option and every `-D` of a reserved name is refused
  today. The predefined macros come from a file of the EDG tree read at run time, with no instruction-set mode; the
  instruction-set macros are off the list of configuration macros (question 672 (ii)), so `#ifdef __BMI2__` reads as
  false in silence (read in the code, not run). A `target` attribute on a user's function is
  `unsupported_attribute`; attributes written in system headers are exempt from the allow-list.
- **The vocabulary a contract has** *(A1)*. `& | ^ ~ << >>` lower to integer arithmetic over prelude functions with
  bodies (no bit-vectors, no axioms); a constant mask is a remainder; `Rem` on a negative operand truncates, a mask is
  Euclidean. Measured: a caller verifies in 7 to 16 s from a contract that characterizes `ctz`, `clz`, `ffs`, `bswap`,
  a carry or a 128-bit product, and does not finish in 150 s from a 32-step chain definition; a 64-term bit sum in a
  contract costs every caller over 20 s. A recursive `pure` function is opaque but for one unfolding per mention; a
  `pure` function may not be applied in code (`check_program` and the lint both refuse it), and `cerastes_forall`
  needs an element read.
- **Contracts that run** *(A1)*. `scripts/run_contracts.py` (record 0008, "Amended by S17") builds C++ only (g++ 16,
  `-std=c++26 -fcontracts`; in C the opt-in does nothing), checks a contract in the function's *definition*, needs
  `const` by-value parameters for a postcondition, reads no `platform:` line and takes compile flags only with a
  `refused` verdict; `cerastes_old` and `cerastes_forall` do not run. A wrapper function that returns a builtin's call
  under a contract does run, at `-O0` and `-O2` (measured).
- **A bodiless declaration with a contract is trusted** (the single-unit assumption). So the C callers of an
  assembly routine can be verified today, by declaring the routine with a contract; A4 replaces that trust with the
  narrower trust its row lists.
- **Integers.** `__int128` is supported (`tests/scalar/int128_arith.c`, `bit_int128.c`). Nothing wraps (record
  0022), and a written cast that loses value is a `conversion` error; modular arithmetic is written with a wider
  type and `%` (`integer-semantics.adoc`, "Modular arithmetic, written out"), and constant masks have their shapes
  (records 0023, 0026). So an instruction's effect can be stated in today's VIR: `add` as a 128-bit sum, its low
  half and its carry. A3's first spike confirms or refutes this.
- **VIR's `Goto`** jumps only forward, to a label that is a direct statement of an enclosing block
  (`src/vir/vir.h`, line 864 and the comment at 2203). A loop inside an asm block (`jnz 1b`) therefore needs its
  structure recovered into a loop with an invariant, or a lowering of its own.
- **Vector types** are refused (`verifying.adoc`, the list of refused types); `GNU_VECTOR_TYPES_ALLOWED` is 1 in the
  configuration (`src/backend/edg_il.h:69`), so the front end reads them.
- **OpenSSL** (master on GitHub, read 2026-12-26): 217 perlasm scripts under `*/asm/*.pl`, about 48 of them for
  x86-64 by file name; the 13 files written directly as `.S` or `.asm` are all for other architectures. The
  translator `crypto/perlasm/x86_64-xlate.pl` writes gas, MASM or NASM text and writes some instructions as bytes
  (`rep ret` as `.byte 0xf3,0xc3`). `crypto/bn/asm/x86_64-gcc.c` is the one x86-64 C file with inline asm: 20
  uses; the macros `mul_add`, `mul`, `sqr` and the `comba` macros (`mulq`, `addq`, `adcq`), used by
  `bn_mul_add_words`, `bn_mul_words`, `bn_sqr_words`, `bn_mul_comba8`, `bn_mul_comba4`, `bn_sqr_comba8` and
  `bn_sqr_comba4`; `bn_div_words` (`divq`); and `bn_add_words` and `bn_sub_words`, whose template holds a loop, a
  `.p2align` directive, memory operands through registers and the clobbers `cc` and `memory`. `value_barrier` in
  `include/internal/constant_time.h` is `__asm__("" : "=r"(r) : "0"(a))`. `include/internal/safe_math.h` uses the
  `__builtin_*_overflow` builtins. OpenSSL 3 is under Apache-2.0; a test taken from it keeps its notice (a licence
  note at A3's planning).
- **What OpenSSL's C uses on x86-64 with gcc or clang** *(A1; a scan of all 2,260 C files of master,
  `survey-openssl.md`)*. Builtins: `__builtin_{add,sub,mul}_overflow` (`safe_math.h`, included by 17 files; same-type
  operands), `__builtin_expect` (`ossl_likely`, `ossl_unlikely` in `include/internal/common.h`: 128 uses in 23 files),
  `__builtin_ffs` (`include/internal/packet_inline.h`), `__builtin_ctz` (`crypto/ec/curve448/curve448.c`,
  `providers/implementations/kdfs/srtpkdf.c`), `__builtin_ctzll` (`crypto/evp/dec_b64_avx2.c`, in a function marked
  `OPENSSL_TARGET_AVX2`), `__builtin_alloca` (`crypto/bn/bn_exp.c`). **No general-register header intrinsic at all**
  (`_umul128`, the rotates and byte swaps are its MSVC paths; `clz` and `bswap` builtins only on Elbrus). **Inline asm
  instead** (A3's consumers beside `x86_64-gcc.c`): `BSWAP8`/`BSWAP4` (`bswapq`, `bswapl`) in `include/crypto/modes.h`;
  `ROTR` (`rorq`) and `PULL64` (`bswapq`) in `crypto/sha/sha512.c`; the `value_barrier` family. `ROTATE` of
  `include/crypto/md32_common.inc` is plain C on x86-64. `BN_UMULT_HIGH`/`LOHI` are `uint128_t` products wherever
  `__int128` exists, so `bn_local.h`'s `mulq` branch is not reached there; whether `x86_64-gcc.c` is built depends on
  `build.info` (not read). The unsigned helpers of `safe_math.h` return a wrapped `a + b` after an overflow: cerastes
  reports `overflow` there (record 0022), whatever A1 builds. With the default assembly on, SHA, ChaCha, Poly1305 and
  X25519 are perlasm (A4, A7), not C.

## 2. Beside the critical path: the lane's rules

**The verdict of the planning:** every row can run beside M5 and M6. No row needs anything that M5 or M6 build, and
they need nothing of the lane. What limits two lanes is operational, and each limit has its rule here.

**When** (question 1802): a row's planning session any time after the pin move's Commit 1 is in `main` (a planning
changes no code); execution from M4.8's close, one session of the lane at a time. S10 evaluates the tree of M4.8's
close, which its plan names by commit; the lane's code reaches `main` later by rule 3 and is A8's to evaluate.

1. **Code in new files, behind named hooks.** The lane's code goes to `src/backend/asm_*.cpp`,
   `src/backend/builtins.cpp` and, from A4, `src/asm/`. In the shared files it has these places only; every planning
   of M5 and M6 routes around them, and every planning of the lane reads the live branches' diffs first and extends
   this table by function (the rule of 2026-12-25 for a session planned beside a live one):

   | File | The lane's place |
   |---|---|
   | `src/backend/encode.cpp` | A3, A4: `statement_by_kind`, the `stmk_asm` case; `mention_statement`; `lemma_kind_text`; the file-scope walk's asm rejection. **A2:** one call in the `stmk_asm` case, one `#include "encode_asm.inc"` in the class body, the count where `VerifyOutput::functions` is set, and at most `encode_contract`'s step for one clause as a member that both call (its T-B). **A1:** `Encoder::call`, one branch after the `is_spec_routine` refusal and before `heap_shape_of`, and one `#include "encode_builtins.inc"` in the class body beside `heap_call` (`bodiless_callee_usable` and `callee_for_call` are not edited after all) |
   | `src/backend/il_query.cpp` | the collection of file-scope asm entries, only if that refusal ever changes |
   | `src/backend/annotation_checks.cpp`, `diagnostics.def`, `verify_config.*` | **A1:** `check_macros_in_il`'s test for a protected macro name; one tag, `target_feature`; one field, the features on. **A2:** `collect`, `body_on_statement` and the second loop of `check_annotations` (the attributes of an asm entry); two tags, `asm_operand` and `asm_memory`; one field, the asm statements read |
| `src/backend/register_attributes.cpp` | **A2:** the targets of `requires` and `ensures` in `kAttributes[]` |
| `include/cerastes.h`, `include/cerastes_run.h` | **A2:** `CERASTES_ASM_REQUIRES`, `CERASTES_ASM_ENSURES` |
   | `src/driver/verify_main.cpp` | **A1:** `parse_args`, `kUsage`, `Args`, `build_edg_command`, the success note (the `-m` flags); **A2:** one line beside `po.functions = ...`, one field of `PipelineOptions` (`pipeline.h`), the success line's suffix (`pipeline.cpp`), one self-test case; from A4 on an assembly input; M5e changes the driver too: the later of the two plans names the functions |
   | `src/vir/vir.h`, `src/vir/lower.cpp`, `src/vir/check.cpp` | additions only, never a changed meaning of an existing node; A1 needs none (only the comment of `Function::vlibc_routine`); none before A3's spike says one is needed |
   | `src/viper/selftest.cpp`, the CMake lists of `src/backend`, `src/vir`, `src/viper` | **A1:** one include and registration (`selftest_builtins.inc`); a source line each and one target |
   | `scripts/run_tests.py`, `rejections.py`, `run_contracts.py`, `run_selftests.py`, their self-tests, `tests/README.md`, `scripts/check.sh` | **A1:** the area lists for `tests/intrinsics/` (A2's `tests/asm/` needs the same five lists and `REJECTED_DIRS`), `VERIFY_OPTIONS_ALLOWED`, `native_command`; additive flags, an x86-64 filter and a CPU-feature skip in the run-time lane; `SUITES`; the two VIR floors of `check.sh` |
   | `scripts/mutate.py` | **A2:** `macro_argument_ranges`: the arguments of the two asm macros are not mutated (an `ensures` there is assumed); its handling of asm by name, for A3's mutation class |
   | `doc/modules/ROOT/pages/verifying.adoc` | the two lists of refused forms ("Statements": `asm`; the types: vector types), one-line edits; the lane's text is in its own pages. **A2** also: the success line's paragraph; `annotations.adoc` (the macro table and its count), `ordinary-compilers.adoc`, `error-messages.adoc`, `dev/soundness.adoc` |
   | `plan.md`, `internal/handoff.md`, `status.md`, `questions.md` | the lane's own section, passages and entries; on a merge, each side's own text |
2. **Every commit of the lane leaves existing programs as they are, shown two ways** (the differential the sessions
   use for regressions against the base): the Viper of every existing test regenerates byte for byte, and the
   rejection corpus (`scripts/rejections.py`) is unchanged but for the flips the session's plan lists. The second
   half matters most here: the lane's work is to lift refusals, and a program that was refused has no Viper to
   compare. A commit that cannot show both is not a lane commit: it changes existing semantics and is planned as
   such, with its own audit.
3. **The full check** (question 1803). `plan.md`'s invariant 8 and `CLAUDE.md` say that `check.sh` is green before a
   session ends, without exception; the owner's rule of 2026-12-24 (questions 1303, 840 and 1705) joined the checks
   of sessions that closed together, case by case. For the lane the owner approved the same as a standing rule,
   with the plan. Its limits, which are the planner's and fail closed:
   - a lane session runs rule 2's two comparisons, its own test directories, and `check.sh` in the pull-request
     tier against its base (`CERASTES_CHECK_BASE`, record 0016 item 14: every stage, Silicon only for the tests
     changed since the base, the doc examples and a fixed sample), all green;
   - it then closes **on its branch**. Its commits reach `main` only inside a joined tree whose full check is green
     or accepted by the owner: the critical path's next one;
   - **at most one closed session of the lane waits.** If a second is about to close and no joined check has run,
     the lane runs the full check itself, on its tree joined with `main`;
   - the status entry names the commits the joined check must hold.
4. **Tests** in `tests/intrinsics/` and `tests/asm/`, each with `negative/`; x86-64 forms carry `platform: linux`,
   as `tests/memory/negative/register_asm_label.c` does (the macOS runners are Apple silicon). Invariant 2 holds per
   instruction and per intrinsic: at least one must-verify and one must-fail test each. `platform:` is by operating
   system and a test off its platform is skipped; nothing skips by architecture, and `run_contracts.py` reads no
   `platform:` line (A1 adds its x86-64 filter). Compiler builtins are not x86: their tests carry no `platform:`. A new
   area is not picked up by itself: five lists of `run_tests.py`, `REJECTED_DIRS` of `rejections.py` (rule 2's second
   half reads only the directories listed there) and their pins.
5. **Machines.** The lane's targeted runs go to the old computer (`mborland@192.168.1.167`), by the handoff's §4:
   look at its load first, at most 12 concurrent verifier runs or 5 heavy over all workers together, never the
   long tier beside the normal tests. The critical path keeps this workstation and the test server. Prover runs go
   through a copy of `memrun` (handoff §4) with the session's own slice name and, on that machine of 31 GB, a
   session limit of 24 GB in place of the script's 34.
6. **The EDG pin.** The lane never moves it and writes no fork commit. A need that a spike finds is written to
   `internal/notes/m5b.md` for a pin move planned for it. A4 does not read assembly through EDG at all.
7. **Numbers.** Each row's planning reserves its record number and its question range in the handoff's §2 before
   any text uses them. The lane has 1800 to 1899: its planning used 1800 to 1803; A1's planning used 1804 to 1820 and
   its sessions have 1821 to 1849; A2's planning used 1850 to 1863 and its sessions have 1864 to 1899; later rows take a
   new range at their planning. **Record 0079 is A1's and 0080 is A2's**; A3's planning takes the next free number.
8. **Fable.** The rule of question 1401 holds per session, so two lanes can use four calls a day. A lane plan names
   its two calls like any other; if the limit is reached, the critical path's calls come first and the lane's are
   made by Opus and owed.
9. **Where the lanes meet.** Three forms belong to both; whichever lands second writes the tests:
   a call of an intrinsic in a template body (for M5a's checker a call like any other; a compiler builtin it does
   not know makes the template fall back, fail closed); an `asm` statement in a template body (not eligible; the
   instance is verified by the lane's rules once M5e's fallback exists, and refused until then); intrinsics and asm
   in member functions (M7; refused until then).
10. **The tripwire** ("Against depth", item 3) holds per row: sessions used against planned in each status entry,
    and at twice the plan a question to the owner. A row that needs more sessions runs "session n of the same plan".
11. **Docs.** `intrinsics.adoc` (A1, A5) and `assembly.adoc` (A2 to A4, A7), each example a test; "Error messages"
    gains a section per new category; a tutorial chapter in A3 (record 0049 item 4), a multi-word addition.

## 3. The rows

Each row is planned first (the Session protocol), files one record, and names a consumer for every form it builds.
The owner's example, OpenSSL, is the first consumer; the lists below are candidates, and a row's planning names
each form's use in OpenSSL (or the owner's word for it) or drops the form.

### A1 Compiler builtins and x86 intrinsics on general registers (planned)

**The plan:** `.claude/plans/ma-a1-builtins-and-intrinsics.md` (2026-12-26; questions 1804 to 1820 in
`internal/questions.md`, "The planning of MA A1"; the evidence in `internal/pending/ma/a1/planning/`). Record 0079; five
sessions, likely six; it executes after M4.8's close. Nothing of it is built. In one paragraph, for the rows after it:

- **Built:** `__builtin_expect` (its first argument); the three overflow builtins with their typed forms and C23's
  `ckd_*`; `ctz`, `ffs`, `clz`, `popcount`, `parity`, `bswap` in every width; the intrinsics `_addcarry_*`,
  `_subborrow_*`, `_mulx_u64`, `_lzcnt_*`, `_tzcnt_*`, `_pdep_*`, `_pext_*`, `__rdtsc`, `_rdrand*_step`; the driver's
  flags `-mbmi`, `-mbmi2`, `-mlzcnt`, `-mrdrnd`.
- **How:** a table function is called through a *view*, a function without a body whose contract the encoder builds
  (one clause tree per clause, rendered as VIR and as C). Three nets in `check.sh`: every view proved satisfiable by a
  witness body in the VIR self-test; the C rendering run against the CPU under g++ 16 in generated wrappers, with a
  golden list `tests/intrinsics/trusted_contracts.txt`; hand-written twins and converses. No change to `lower.cpp`,
  `check.cpp` or the lint.
- **Left for a later row or M8** (the plan's §9): exact `popcount`, `parity`, `_pdep`, `_pext` and any builtin in a
  contract (a specification function a user can name); the rotates and `__builtin_addc*`; the `<x86intrin.h>` names
  of built builtins; `_mulx_u32`; a `target` attribute; `<stdbit.h>`, which is the vlibc session's of question 1030
  (verified bodies under `vlibc_` names), not the lane's.

### A2 Opaque inline asm (planned)

**The plan:** `.claude/plans/ma-a2-opaque-inline-asm.md` (2026-12-26; questions 1850 to 1863 in `internal/questions.md`,
"The planning of MA A2"; the evidence in `internal/pending/ma/a2/planning/`). Record 0080; four sessions, likely five; it
executes after A1's close. Nothing of it is built. In one paragraph, for the rows after it:

- **Built:** an `asm` statement that carries `cerastes::requires` or `cerastes::ensures` (the macros
  `CERASTES_ASM_REQUIRES`, `CERASTES_ASM_ENSURES`) is accepted in C and C++ on Linux x86-64, and its template is not
  read: integer operands, pointer inputs, variables and memory places as outputs, tied operands, blocks without operands,
  a footprint in atoms that needs the `memory` clobber (and the clobber an atom); the success line counts the statements
  ("trusts the contracts of N asm statements"); under the run-time opt-in `requires` is checked before the statement and
  `ensures` after it. An asm statement without a contract stays refused (`reject_asm.c` keeps its line).
- **How:** the statement is a call of a function without a body (a *view* named `asm`) whose contract is the one
  written. The values a clause reads before the block are read as code and saved; an output that is a plain variable is
  first assigned any value of its type; every saved value and new value is an argument by value; a cell or a memory
  place that is an output is owned by the view through an atom the encoder adds. No new VIR node, no `inhale`, no
  change of the lowering or the lint.
- **Trusted:** the whole block (the plan's §2 item 9); nothing checks the contract but a run under the opt-in.
- **Left for a later row or M8** (the plan's §9): the forms below in A3's section; two element outputs through one
  pointer, `static` locals, predicates and quantifiers in a clause (M8); every host but Linux on x86-64.

### A3 Verified inline asm

- **Scope.** The template is read and lifted to VIR. Registers are values of 64 bits with their sub-registers;
  flags are ghost booleans, and a flag an instruction leaves undefined is unknown afterwards; a memory operand is
  the C place it denotes (`(%3,%2,8)` with a `BN_ULONG *` in `%3` is `rp[i]`), so the existing ownership checks
  apply; a label with a backward jump is a loop and needs an invariant. Acceptance: every function of
  `crypto/bn/asm/x86_64-gcc.c` verified against contracts over its arrays, with must-fail twins.
- **The table.** The integer instructions that file uses first (`mov`, `add`, `adc`, `sub`, `sbb`, `mul`, `div`,
  `lea`, `dec`, `jnz`, `jmp`); then by measured use (Rigger et al., `references.md` section 12). `div` faults on a
  zero divisor and on a quotient that does not fit, so its entry carries both as checks. An instruction that is
  not in the table is refused by name, and so is a directive that is not on a short list (`.p2align`). AT&T
  syntax; the operand modifiers `%b0`, `%k0`, `%q0`.
- **What is trusted.** The table, the reading of the template's text, and the compiler's operand rules. The net
  for the table: each entry run against the CPU, as in A1, and compared with a published semantics where one
  covers it. The net for the operand rules: the lifted block is checked for every allocation the constraints allow
  (an output may share a register with an input unless it is marked `&`; a constraint with alternatives; tied
  operands), or the template is refused.
- **An existing pin.** `tests/scalar/negative/reject_asm.c` is `__asm__("");` without a contract. A2 keeps it
  refused. A3 reads templates, and an empty one has nothing to refuse: A3's planning either keeps "no contract and
  no operand" refused or asks the owner for the flip of that `expect:` line (invariant 1).
- **Spikes at its planning:**
  1. The C that the lifter would write for `mul_add` and for `bn_add_words`, by hand, verified with the tool as it
     is. Verifies: the lifter targets today's VIR. Does not: the missing step is named and sized (a wrapping
     primitive in `lower.cpp` is the likely one), and the row's estimate is set again.
  2. The loop: the form of an invariant over operands and registers (by label), and whether the loop is lifted to
     VIR's loop or needs a lowering of its own.
  3. The time Silicon takes for `bn_mul_comba8` (64 products): whether it needs lemmas.
- **Tests.** A mutation class for templates (an instruction replaced by its neighbour, two operands swapped, a
  dropped `adc`), by `scripts/mutate.py`.
- **[From A1's planning]** More consumers than `x86_64-gcc.c`, each one or two instructions in a statement expression:
  `BSWAP8`/`BSWAP4` (`include/crypto/modes.h`), `ROTR` and `PULL64` (`crypto/sha/sha512.c`). With `__int128` present
  OpenSSL's bignum C takes `uint128_t` products and not `bn_local.h`'s `mulq` macros; read `build.info` before the
  acceptance is fixed. A1's contracts for `_addcarry_u64`, `_subborrow_u64` and `_mulx_u64` (record 0079 item 5) state
  `adc`, `sbb` and `mul` in today's VIR and verified in 8 s in a two-limb chain: the table's entries for those
  instructions can be the same clause trees, and A1's CPU net (a C rendering run under g++) is the model for "each
  entry run against the CPU". Nothing wraps: a lifted `add` is a 128-bit sum reduced by a constant mask.
- **[From A2's planning]** *A2's reading is the frame:* a block that A3 verifies replaces the trusted view by the lifted
  body, under the same contract syntax, the same operand rules (the plan's §2 items 2 to 5) and the same run-time forms.
  The success line then needs "verified" beside "trusted", and an option that refuses trusted blocks becomes useful.
  *Forms A2 refuses that A3's planning sizes* (the owner's 1852 for the first): GNU statement expressions in code
  (`BSWAP8`, `BSWAP4`, `ROTR` and `PULL64` are an asm statement inside `({ ... })`, which cerastes refuses today:
  `enk_statement` has no case in the encoder); pointer-typed outputs (`rep movsb`'s `+D`, `+S`: record 0037 item 12
  refuses `d == cerastes_old(d) + n` between two arguments, and a pointer cell beside a range meets the internal check
  of `m4.8.md`); a fence or a compiler barrier with a `memory` clobber and no operand (A3's table can hold `mfence` and
  the empty template as instructions that write nothing); flag outputs (`"=@ccc"`) and `bool` outputs; `asm goto`.
  *What the front end leaves to A3:* section 1's bullet: no operand is checked against its constraint, `"cc"` never
  reaches the IL (on x86 the flags are clobbered by every asm statement anyway), an `"m"` input is only an rvalue in the
  IL. *Measured:* OpenSSL's `mul_add` as three trusted calls, the `add`/`adc` statement stated with a constant mask and
  the whole two-limb equation as the function's `ensures`, verified in 31 s (`m2a.c`; a weaker text took 148 s, so the
  variance is large): spike 1 has a first point. *As OpenSSL writes them,* `bn_add_words` and `bn_sub_words` give
  `"+a"(ret)` a variable without a value (the template clears it first): A2 pins `uninitialized`, and A3's reading can
  show that the block does not depend on it. `mul_add`'s operands are macro arguments such as `ap[0]`: A2 lets a clause
  name an operand's own expression under `cerastes_old` (its T-I). `constant_time_select_64` over `value_barrier` does
  not finish in 150 s (masks that are not constants, `m8.md`): A6 will meet it.

### A4 Standalone assembly, bignum first

- **Scope.** An assembly routine in a file of its own is verified against the contract of its C declaration. The
  System V ABI is the link: arguments and result in their registers, callee-saved registers and the stack pointer
  restored, the direction flag clear, the stack inside its bounds, memory at byte level under the C contract's
  ownership. Acceptance (question 1800): `bn_mul_mont` of `crypto/bn/asm/x86_64-mont.pl`. That routine chooses
  among variants by size and CPU capability (4x, 8x and `mulx` paths; from memory, not read): the spike says which
  paths the acceptance covers, and the owner is asked if it is not all of them.
- **What is trusted.** The instruction table, the decoder or the assembler's reading, the statement of the ABI,
  and that the program links the routine that was verified. Until a routine is verified, its declaration is
  trusted exactly as today.
- **Its planning starts with a spike** (one session): one routine by hand in Viper, to measure the proof. It
  decides: whether the input is the assembled object code (s2n-bignum, SAW; the translator's three flavours and
  its `.byte` lines speak for it, section 1) or the `.s` text; whether Silicon takes the routine's loops (the
  handoff's §5 note on Silver's loop detector); how C ownership of an array of 64-bit words is stated over bytes at
  addresses; how long Z3 takes on multi-limb multiplication (CryptoLine gives the algebra to a computer algebra
  system; Vale uses lemmas). The outcomes set the row's estimate.
- **Read first:** mlkem-native's split (C under contracts, assembly proved against the same interface), Fromherz
  et al. (the interop theorem), DimSum and CompCertM (C and assembly memory), Schmaltz and Shadrin.

### A5 SIMD intrinsics

Vector types (`__m128i`, `__m256i`) as values, and contracts for `_mm_*` intrinsics, each built for a consumer.
Trusted as in A1: each contract against the instruction. The models to read: HACL×N, libcrux's core models
(tested against hardware; wrong AVX2 specifications were found there, so A1's run against the CPU is a requirement
here), Minotaur's intrinsics in Alive2. A functional specification of AES or of carry-less multiplication is a
pure function of the user's, not the tool's.

**[From A1's planning]** A1 leaves A5 its mechanism, not its scope: the identification of a header function by name,
definition in a platform directory and exact type (record 0079 item 1 (b)), with the C++ multiversion form; the `-m`
flags (a closed list, each defining its one macro, an intrinsic refused with `target_feature` when its flag is off: A5
extends the list with `-msse4.1`, `-mavx2`, `-maes`, `-mpclmul` as its consumers need); the x86-64 filter and CPU-feature
skip of the run-time lane; the view with its three nets. Open for A5: a `target` attribute on a user's function
(`unsupported_attribute` today; OpenSSL's `OPENSSL_TARGET_AVX2` in `crypto/evp/dec_b64_avx2.c` is the consumer, with
`__builtin_ctzll` inside it), run-time dispatch (`__builtin_cpu_supports`, `OPENSSL_ia32cap_P`), and the scalar names A1
did not build (the `<x86intrin.h>` aliases, the rotates, `_bextr`, `_bzhi`, `_blsr`, `_rdseed*`, `_mm_crc32_*`).

### A6 Constant-time

A second property beside correctness: branches, memory addresses and the operands of variable-time instructions do
not depend on values marked secret. Secrecy annotations in contracts; C first, then A3's and A4's code. **What is
trusted:** the leakage model (which instructions take variable time, what an observer sees), and for C that the
compiler keeps the property: it need not (Binsec/Rel, `references.md` section 12), so a result on C is stated as a
result on the source, and only A3's and A4's code carries it to the instructions. ct-verif's product programs fit
an intermediate verification language; Binsec/Rel and the CAV 2025 paper work on machine code. No verdict of
another row changes.

### A7 SIMD assembly

AES-NI, GHASH and SHA in OpenSSL's perlasm output: vector registers on A4's machine model, bit-vector reasoning,
functional specifications. Trusted as in A4. Sized at A4's close (question 1800). Read first: Bosamiya et al.
(verify clean code, then prove OpenSSL's reordering equivalent), CryptoLEC (bit-level routines defeat plain SMT),
AWS-LC's proofs.

### A8 Security evaluation of the lane

As S10: a Claude Mythos 5.2 agent evaluates the lane's code, the reading of templates and the ABI statement first,
and a session fixes what it finds. S10 itself evaluates M4's tree without the lane's code (question 1802).

## 4. Not in the lane (M8; question 1801)

AArch64 assembly; Intel syntax (`-masm=intel`), NASM and MASM flavours and the Windows x64 calling convention. Each
is refused with a diagnostic until built. The lane keeps instruction semantics in a table and the ABI in one
statement, so that another architecture is a table and a statement.

## 5. From the formalizations research (2026-12-27; `internal/notes/formalizations.md`, unit U20; `references.md` section 14)

- **A2, A3:** a mechanized semantics of the *interface* of GNU extended asm now exists (operands, clobbers,
  `"memory"`, under a trusted contract): `kim-em/lean-verified-c-compiler`, Lean 4, Apache-2.0, created 2026-12-12.
  Nothing mechanized was found for the template text (substitution, modifiers, constraint letters).
- **A3, A4, the instruction table:** sail-x86 exists as section 12 hoped (MIT, tested on hardware); its floating
  point runs on the host FPU. Sail exports to Lean, Rocq and Isabelle. In a mnemonic grep, the older Sail model
  translated from ACL2 showed no `mulx`, `adcx`, `adox`, `bsf` or `bsr` (to check against current ACL2).
- **A4, the ABI statement:** no model found states callee-saved registers, argument registers, stack alignment and
  the red zone together. s2n-bignum has the register predicates and leaves the stack out. CompCert's
  `x86/Conventions1.v` and `x86/Asm.v` are under its non-commercial licence only (not among its LGPL files).
- **A6:** s2n-bignum's model carries an event trace (addresses of loads and stores, jumps, operands of `POPCNT`
  and `PEXT`) usable as a leakage model; Vale has a taint analyser proved sound (`Vale.X64.Leakage_s`).

## 6. The lane's passages of the handoff (word for word; moved here on 2026-12-29 by M4.5e1f's session 2 for the handoff's budget: its §2 step 11 and its §3)

11. **The assembly lane MA is planned, and its first row A1 too** (2026-12-26; your 1800 to 1808; `plan.md`, "MA"; `.claude/plans/ma-a1-builtins-and-intrinsics.md`). Nothing of it is built. **A1 starts after M4.8's close** (your 1805), from `main` of that day: `git -C /home/matt/Documents/cerastes/cerastes worktree add .claude/worktrees/ma-a1 -b ma-a1 main`, then `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ma-a1 && claude --agent orchestrator --model opus --effort xhigh`, first message `MA A1, session 1, from Step 0 (.claude/plans/ma-a1-builtins-and-intrinsics.md)`. Five sessions, likely six (your 1806 and 1807: the wider builtins, and all nine header intrinsics with `-m` flags; `plan.md` had said 2 (3) before the scope was set). It needs you for nothing that is known today; its sessions 2, 4 and the last end with a full check, which it first proposes to join with a critical-path session of the same day. **A2 is planned too** (2026-12-26; your 1850 to 1852; `.claude/plans/ma-a2-opaque-inline-asm.md`, record 0080; four sessions, likely five, where `plan.md` had said 2 (3): your 1851 added the run-time check, and two cold reads sized the first parts again). It starts after A1's close, from `main` if A1 is in it and otherwise from the tip of `ma-a1`: `git -C /home/matt/Documents/cerastes/cerastes worktree add .claude/worktrees/ma-a2 -b ma-a2 <base>`, then `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/ma-a2 && claude --agent orchestrator --model opus --effort xhigh`, first message `MA A2, session 1, from Step 0 (.claude/plans/ma-a2-opaque-inline-asm.md)`; its sessions 2 and 4 end with a full check. **A planning session for A3 can start any time** (it changes no code): in the main checkout, plan mode, first message `Plan A3 of MA (internal/notes/ma.md, section 3)`; it starts with the three spikes of its section and with the forms A2's planning left it (statement expressions, your 1852, first). The lane runs beside M5 to M7, so you will have two streams of questions; each row's planning asks its scope questions in one dialog.

**MA, the assembly lane** (planned 2026-12-26: `.claude/plans/ma-assembly-lane.md`; `plan.md`, "MA"; `internal/notes/ma.md`). A second lane beside M5 to M7, for C that uses intrinsics or assembly, with OpenSSL as the example: A1 scalar intrinsics and builtins, A2 opaque inline asm (trusted), A3 verified inline asm (`crypto/bn/asm/x86_64-gcc.c`), A4 standalone assembly (`bn_mul_mont`), A5 SIMD intrinsics, A6 constant-time, A7 SIMD assembly, A8 its own security evaluation. **A1 is planned** (`.claude/plans/ma-a1-builtins-and-intrinsics.md`, record 0079, five sessions, likely six, branch and worktree `ma-a1` cut from `main` at its start): a call of a compiler builtin (`__builtin_expect`, the overflow builtins and `ckd_*`, `ctz`, `ffs`, `clz`, `popcount`, `parity`, `bswap`) or of one of nine `<immintrin.h>` intrinsics is read through a contract that the encoder builds, proved satisfiable in the VIR self-test and run against the CPU; `cerastes verify` gains four `-m` flags. **A2 is planned** (`.claude/plans/ma-a2-opaque-inline-asm.md`, record 0080, four sessions, likely five, branch and worktree `ma-a2`, after A1's close): an `asm` statement that carries a contract (`CERASTES_ASM_REQUIRES`, `CERASTES_ASM_ENSURES`) is read as a call of a function without a body whose contract is the one written, its template unread and the whole block trusted; the success line counts such statements, and under the run-time opt-in the contract is checked around the statement; an asm statement without a contract stays refused, and no `expect:` line changes. **Execution from M4.8's close; A3's planning any time.** Two rules reach the other sessions: every planning of M5 and M6 reads the table of the lane's places in shared files (`ma.md`, section 2, rule 1; A1's, by function, in its plan's §1: one branch in `Encoder::call` before `heap_shape_of`, `check_macros_in_il`, `parse_args` and `build_edg_command`, the harness's area lists, `SUITES`, the two VIR floors of `check.sh`; A2's in its plan's §1: the `stmk_asm` case of `statement_by_kind`, three places of `annotation_checks.cpp`, the targets of `requires` and `ensures` in `register_attributes.cpp`, the success line, `macro_argument_ranges` of `mutate.py`) and routes around them; a session of the lane closes on its branch, having shown the Viper of every existing test and the rejection corpus unchanged, and its commits reach `main` with the next green full check of a joined tree (1803). The lane never moves the EDG pin. S10's plan names the commit it evaluates, M4.8's close (`internal/notes/s10.md`).
