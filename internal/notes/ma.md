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
was measured. Each row's planning replaces its row's figure after its spikes.

## 1. Facts (read on 2026-12-26 at `6be6ba957d`, pin `c8a18a5c47`; read each again before a plan rests on it)

Line numbers are of that tree. On the pin move's Commit 1 (`9e83b3fe0d`) `an_asm_entry` is at `il_def.h` line 13473
and the encoder's lines are about 27 further down; the function names hold.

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
- **A call of a compiler builtin** is an ordinary call of a routine whose `builtin_function_kind` is set
  (`internal/il-inventory.md`, lines 1618 to 1622). It goes `call` (`encode.cpp:31562`) → `callee_for_call` (39576)
  → `bodiless_callee_usable` (39555), which refuses it with `call_without_contract`;
  `tests/scalar/negative/reject_builtin_expect.c` and `reject_builtin_unreachable.c` pin that. `enk_builtin_operation` is for
  `__builtin_offsetof` and the type traits. Not determined: a call with constant arguments, which the front end
  may fold (record 0024).
- **System headers.** A function declared in a system file is used only through a contract and its body is never
  read (`doc/modules/ROOT/pages/verifying.adoc`, "A system file is not verified"). The front end emulates clang, so
  `<immintrin.h>` is clang's: its intrinsics are `static __inline__` functions with bodies, some of them macros over
  another name (in clang 21 `_bswap64`, `_popcnt64` and `_rdtsc` are macros over `__bswapq`, `__popcntq` and
  `__rdtsc`: `ia32intrin.h`). vlibc's pattern is the model: a contract header with the standard header's name that
  includes the system's and declares the functions again.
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
   | `src/backend/encode.cpp` | `statement_by_kind`, the `stmk_asm` case; `mention_statement`; `lemma_kind_text`; the file-scope walk's asm rejection; `bodiless_callee_usable` and `callee_for_call`, for a compiler builtin and a header intrinsic |
   | `src/backend/il_query.cpp` | the collection of file-scope asm entries, only if that refusal ever changes |
   | `src/driver/verify_main.cpp` | `parse_args`, from A4 on (an assembly input); M5e changes the driver too: the later of the two plans names the functions |
   | `src/vir/vir.h`, `src/vir/lower.cpp`, `src/vir/check.cpp` | additions only, never a changed meaning of an existing node; none before A3's spike says one is needed |
   | `scripts/mutate.py` | its handling of asm by name, for A3's mutation class |
   | `doc/modules/ROOT/pages/verifying.adoc` | the two lists of refused forms ("Statements": `asm`; the types: vector types), one-line edits; the lane's text is in its own pages |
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
   instruction and per intrinsic: at least one must-verify and one must-fail test each.
5. **Machines.** The lane's targeted runs go to the old computer (`mborland@192.168.1.167`), by the handoff's §4:
   look at its load first, at most 12 concurrent verifier runs or 5 heavy over all workers together, never the
   long tier beside the normal tests. The critical path keeps this workstation and the test server. Prover runs go
   through a copy of `memrun` (handoff §4) with the session's own slice name and, on that machine of 31 GB, a
   session limit of 24 GB in place of the script's 34.
6. **The EDG pin.** The lane never moves it and writes no fork commit. A need that a spike finds is written to
   `internal/notes/m5b.md` for a pin move planned for it. A4 does not read assembly through EDG at all.
7. **Numbers.** Each row's planning reserves its record number and its question range in the handoff's §2 before
   any text uses them. The lane has 1800 to 1899: this planning used 1800 to 1803; A1's planning and sessions have
   1804 to 1849, A2's 1850 to 1899; later rows take a new range at their planning.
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

### A1 Scalar intrinsics and builtins

- **Scope (candidates).** Compiler builtins, which have no declaration: `__builtin_add_overflow`, `sub`, `mul`
  (used by OpenSSL's `safe_math.h`); `__builtin_bswap16/32/64`, `clz`, `ctz`, `popcount`, `parity` and their
  `l`/`ll` forms, the rotates, clang's `__builtin_addcll` and `subcll`. C23's `<stdckdint.h>` and `<stdbit.h>`.
  Header intrinsics of one instruction on general registers: `_addcarry_u64`, `_subborrow_u64`, `_mulx_u64`,
  `_lzcnt_u64`, `_tzcnt_u64`, `_pdep_u64`, `_pext_u64`, the byte swaps, counts and rotates of `<x86intrin.h>`;
  `__rdtsc` and `_rdrand64_step` as functions whose result is unknown. The names are from memory of clang's
  headers but for the three macros of section 1: the planning reads them in the installed headers.
- **What is trusted.** Each contract, against the instruction. The net: the contracts run (S17's
  `scripts/run_contracts.py`), each intrinsic against the CPU on random and edge inputs, in `check.sh` on x86-64. A
  contract that the CPU contradicts fails the build. Whether the verdict line names the trusted intrinsic contracts
  a program used, as it will count A2's blocks, is for A1's record.
- **Fail closed.** `clz` and `ctz` of 0 are undefined for the builtins and defined for `_lzcnt_u64`: a
  `requires`. An intrinsic that needs a CPU feature (`adx`, `bmi2`) is called only where the feature is known; the
  record says how (a precondition, or the build's `-m` flags read from the front end's macros).
- **Records it amends:** 0046 item 10 ("the `__builtin_` functions stay as they are") and, if `<stdbit.h>` is
  built, 0048 item 2. **An open question to the owner touches the same header:** whether `<stdbit.h>` and
  `<ctype.h>` contracts may live in vlibc (`vlibc-more:internal/notes/vlibc-more.md`, section 2; no number taken).
  A1's planning reads its answer first, and says which of the two rows owns `<stdbit.h>`.
- **Spikes at its planning, each with its outcome and what is built:**
  1. How EDG shows a call of `__builtin_bswap64`, with a variable and with a constant argument, and a call of
     clang's `_addcarry_u64` (an inline body that calls `__builtin_ia32_addcarryx_u64`). The spike names the fields
     the table keys on, and says what a folded call leaves in the IL.
  2. The compiler builtins have no declaration, and some are generic over types, so their contracts are a table in
     `src/backend/builtins.cpp` in either case, keyed by name and checked against the call's types. The spike is
     about the header intrinsics only: whether a contract header in vlibc's pattern can declare a `static
     __inline__` function of a system header again with a contract. Yes: a header library (in vlibc, or a sibling
     repository: a question to the owner at the planning). No: they join the table, and the run against the CPU
     needs generated C.
  3. A second net for a contract, where the header's body is plain C: clang's `_mulx_u64` computes in
     `unsigned __int128` and ends in a cast that drops the high half, which is a `conversion` error here, so the
     body as written does not verify. A copy with the reduction written out, verified against the contract, is the
     net; the spike says whether it is worth its seconds.

### A2 Opaque inline asm

- **Scope.** An `asm` statement that carries a contract the user writes is accepted and not read. The outputs come
  from EDG's operand list; the contract says what they hold afterwards and which memory the block reads and writes.
  Consumers: `value_barrier`, `rdtsc`, `cpuid`, and any instruction A3's table does not hold.
- **What is trusted.** The whole block: that the template does what the contract says; that it writes nothing
  outside its outputs and its stated memory; that its operand and clobber lists are right, so also that it writes
  no register it does not name. Nothing of this is checked. The verdict line counts the trusted blocks, as it
  names the single-unit assumption today. Operand lists in real code are often wrong (RUSTInA, `references.md`
  section 12), so A2 is the escape and A3 the rule.
- **Refused** (each a must-fail test): an asm statement without a contract (as today); `asm goto`; a `memory`
  clobber, or a pointer among the inputs, without a stated footprint; the stack pointer among the clobbers;
  file-scope asm; `stmk_asm_func_body`; an asm statement in a pure function, a predicate, a lemma or ghost code. A
  callee-saved register named as a clobber is correct code (the compiler saves it; `cpuid` with `rbx`) and is
  accepted.
- **Not Frama-C's rule.** Its `-asm-contracts` takes `assigns` from the operands and only warns on a `memory`
  clobber; that accepts wrong programs.
- **Record it amends:** 0012 item 12, which refuses `asm`.
- **Spike:** where the contract attaches: the statement's `attributes` (the IL has the field), or a macro pair
  around the statement, read like the other statement annotations. The outcome picks the syntax of the record.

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
