# Plan: milestone MA, x86-64 assembly and intrinsics, as a lane beside M5 to M7

*The plan as the owner approved it on 2026-12-26, unchanged below. The planning commit wrote what it says;
`internal/notes/ma.md` is the later and fuller text (eleven lane rules for the seven here, the hook table checked
again), and where the two differ, `ma.md` holds.*

## Context

The owner wants cerastes to verify C that uses intrinsics or assembly, with OpenSSL as the motivating example, and
wants it built **beside** M5 and M6, not between M4 and M5 (2026-12-26: "concurrent work is the best kind for this
project as we have been moving somewhat slow along the critical path"). This planning session inserts the milestone
into `plan.md`, with every layer, the verified references and the rules that let it run as a second lane. It changes
documents only; each row then gets its own planning session, as the Session protocol says.

**Verdict on concurrency: possible, for every layer.** No row needs anything M5 or M6 build, and they need nothing
from it. What limits it is operational (the full-check queue, shared monolith files, two streams of owner questions,
Fable calls per session), and the lane rules below answer each. The lane is longer than M5 and M6 are planned to be
(about 41 sessions, likely 65, without A7), so it continues beside M7.

**The owner's answers at this planning** (to be logged as questions 1800 to 1802):
- Layer 4's first acceptance: bignum first (`bn_mul_mont`); SIMD assembly is a later row, sized afterwards.
- Later rows: SIMD intrinsics and constant-time. AArch64, and Intel syntax with Win64, go to M8.
- Start: planning from M5b's pin move on; execution from M4.8's close; the lane gets a security evaluation of its own.

## Facts the plan rests on (read in this session)

- `asm` is refused today: `statement_by_kind` (`src/backend/encode.cpp:48511`, `stmk_asm`), the file-scope walk
  (`:52210`), pure and predicate bodies (`mention_statement`, `:22733`), lemmas (`lemma_kind_text`, `:40606`).
- EDG already parses GNU extended asm in our configuration. `--il_display` of
  `internal/pending/m4.7/s6/il-analyst-c/at/v2.c` shows `stmk_asm` → `asm-entry` with `asm_string` (uninterpreted),
  `gnu_asm_form`, operands (`aom_output`, a parsed constraint, the expression) and clobbers
  (`third_party/edg/src/il_def.h:13432`). No fork commit is needed for the operand interface.
- A system file's function is used only through a contract and its body is never read (`verifying.adoc:103-111`), so
  clang's `<immintrin.h>` intrinsics are refused for lack of one. vlibc's pattern (a contract header that includes
  the system's and declares again) is the model.
- A bodiless declaration with a contract is trusted today (the single-unit assumption). So C callers of OpenSSL's
  assembly routines can be verified now; layer 4 discharges that trust.
- `__int128` and the bitwise shapes are supported (`tests/scalar/int128_arith.c`, `bit_int128.c`); modular
  arithmetic is written out with a wider type and `%` (`integer-semantics.adoc`, "Modular arithmetic, written
  out"). Lifted assembly can therefore be stated in today's VIR; A3's spike confirms or refutes it.
- VIR's `Goto` only jumps forward to a label of an enclosing block (`src/vir/vir.h:864`, `:2203`), so a loop inside
  an asm block needs structure recovery or a lowering of its own.
- OpenSSL master: 217 perlasm scripts, about 48 for x86-64 by name; `crypto/bn/asm/x86_64-gcc.c` has 20 uses of
  `asm`, among them a `bn_add_words` with a loop and memory operands; `value_barrier` in
  `include/internal/constant_time.h` is an empty template.
- `plan.md` is 45,599 bytes against its budget of about 45 KB; the handoff is 235 lines of 250.

## The section to insert in `plan.md` (after M4's rule, before "Before M5: M5.0")

> ## MA — x86-64 assembly and intrinsics: a lane beside M5, M6 and M7 (owner, 2026-12-26)
>
> **Goal:** C that uses intrinsics or assembly is verified, not refused. The motivating example is OpenSSL (217
> perlasm scripts, about 48 for x86-64; one C file with inline asm, `crypto/bn/asm/x86_64-gcc.c`). GNU extended asm,
> AT&T syntax, System V; every other form stays refused (invariant 3).
>
> **A lane of its own** (questions 1800 to 1802). No row needs M5 or M6, and they need none of it. Planning from the
> pin move on; execution from M4.8's close, one session at a time. The lane's rules: `internal/notes/ma.md`, "Beside
> the critical path".
>
> | Row | Scope | What is trusted | Estimate (likely) |
> |---|---|---|---|
> | **A1 Scalar intrinsics and builtins** | contracts for `__builtin_bswap*`, `clz`, `ctz`, `popcount`, `*_overflow`, `<stdckdint.h>`, `<stdbit.h>`, `_addcarry_u64`, `_mulx_u64`, rotates | each contract against the instruction, run against the CPU | 2 (3) |
> | **A2 Opaque inline asm** | an `asm` statement with a contract the user writes; refused: no contract, `asm goto`, a `memory` clobber without a stated footprint, file-scope asm | the whole block; the verdict counts them | 2 (3) |
> | **A3 Verified inline asm** | the template is read: registers, flags, memory operands as the C places they are, labels and loops with invariants. Acceptance: `x86_64-gcc.c` | the instruction table, the compiler's operand rules | 8 (12) |
> | **A4 Standalone assembly, bignum first** | an assembly routine verified against the contract of its C declaration through the System V ABI; its planning starts with a spike. Acceptance: `bn_mul_mont` | the table, the decoder, the ABI statement | 15 (25) |
> | **A5 SIMD intrinsics** | vector types, `_mm_*` contracts per consumer | as A1 | 6 (10) |
> | **A6 Constant-time** | secrecy annotations; branches, addresses and variable-time instructions independent of secrets, in C and in assembly | nothing new | 6 (10) |
> | **A7 SIMD assembly** | AES-NI, GHASH, SHA; sized at A4's close | as A4 | open |
> | **A8 Security evaluation of the lane** | as S10, and a session for its fixes | | 1, and 1 |
>
> Order: A1 to A4; A5 to A7 in the order set at A4's close; A8 last. Each row: a planning first, a record, its page
> (`intrinsics.adoc`, `assembly.adoc`), a tutorial chapter at A3. **To M8** (question 1801): AArch64; Intel syntax,
> NASM, MASM and Win64. References: `internal/notes/references.md` section 12.

Also in `plan.md`: one clause in the header's "last change" sentence; "assembly: MA" in "Deferred beyond M4". To stay
inside the budget, rows 1 and 2 of M4's table (M4.6 and M4.7, both done; 861 and 529 bytes) shrink to one line each
with a pointer to `internal/notes/done.md`, and the italic assessments under the reference paragraphs shrink to
pointers into `references.md`, where each stands in full. The owner's own sentences stay. No line that a live
branch edits is touched (`s18` edits line 212 only; `s15` will edit row 8; the pin move its own paragraph).

## The lane's rules (to `internal/notes/ma.md`, "Beside the critical path")

1. **Code in new files, behind named hooks.** `src/backend/asm_*.cpp`, `src/backend/builtins.cpp`, later `src/asm/`.
   The hooks in shared files, which every M5 and M6 planning routes around and which the lane's plannings re-read
   against the live diffs:

   | File | The lane's hook |
   |---|---|
   | `src/backend/encode.cpp` | `statement_by_kind`, the `stmk_asm` case; `mention_statement`; `lemma_kind_text`; the file-scope asm rejection; `callee_for_call` for a builtin routine |
   | `src/driver/verify_main.cpp` | `parse_args`, from A4 on (an assembly input); M5e changes the driver too |
   | `src/vir/vir.h`, `lower.cpp`, `check.cpp` | additions only, and none before A3's spike says one is needed |
   | `doc/.../verifying.adoc` | the two lists of refused forms (near lines 1847 and 1908), one-line edits |
2. **Every lane commit regenerates the Viper of every existing test byte for byte** (the differential the sessions
   already use). With that proof and its own test directories green, a lane session closes with its full check
   owed to the critical path's next one, on the joined tree (the owner's rule of 2026-12-24).
3. **Tests** in `tests/intrinsics/` and `tests/asm/` (`platform: linux`, as `register_asm_label.c`); targeted runs on
   the old workstation, so the critical path keeps this one and the box.
4. **The lane never moves the EDG pin** and writes no fork commit; a need found by a spike is queued for a pin move
   planned for it.
5. **Numbers.** Each row's planning reserves its record number and its question range in `plan.md` and the handoff.
6. **Where the lanes meet**, tested by whichever lands second: a call of an intrinsic in a template (M5a: a call
   like any other; a builtin it does not know falls back); an `asm` statement in a template body (not eligible).
7. **The tripwire holds per row:** sessions used against planned in each status entry; at twice the plan, a question.

## Each row's planning starts with these spikes (`ma.md`, each with its decision table)

- **A1:** how EDG shows a call of `__builtin_bswap64` and of clang's `_addcarry_u64`; whether a contract header
  can declare a `static __inline__` system function again (if not: contracts by name in the encoder's table).
- **A2:** where a contract attaches to an asm statement (the statement's `attributes`, or a macro pair).
- **A3:** the C that the lifter would write for `mul_add` and `bn_add_words`, verified with today's tool; the
  operand rules (early clobber, tied operands, alternatives).
- **A4:** one routine by hand in Viper, to measure the proof; whether Silicon takes its loops; object code or `.s`.

## References (the full table, with URL, licence and status, goes to `references.md` section 12)

Checked by a search agent on 2026-12-26; what it could not confirm is marked there.

- **Layers 3 and 4, method:** Vale (USENIX Security 2017); Fromherz et al. (POPL 2019); EverCrypt (S&P 2020);
  s2n-bignum; SAW with `llvm_verify_x86` and AWS-LC (CAV 2021); CryptoLine (CONCUR 2018); CASM-Verify (CGO 2019);
  Vx86 (AMAST 2008); Verve (PLDI 2010); Ironclad (OSDI 2014); Jasmin (CCS 2017, S&P 2020); Fiat Cryptography and
  CryptOpt; seL4's translation validation (PLDI 2013); Verbeek et al. (PLDI 2022).
- **Layer 2 and inline asm:** Frama-C's `-asm-contracts`; TInA (ASE 2019); RUSTInA (ICSE 2021).
- **Instruction semantics and decoders:** the K semantics (PLDI 2019), ACL2 x86isa, Sail x86, Strata, XED, Capstone.
- **Constant-time:** ct-verif (USENIX Security 2016), Binsec/Rel (S&P 2020).
- **SIMD intrinsics:** HACL×N (CCS 2020), libcrux's core models, Minotaur's x86 intrinsics in Alive2.
- **Found by the search:** mlkem-native (C under CBMC contracts, its assembly proved in HOL Light: the closest model
  of layer 4's split); CryptoLEC (ESORICS 2024, OpenSSL ChaCha20, SHA-256, SHA-3); relational Hoare logic on
  s2n-bignum (CAV 2025, constant-time); Bosamiya et al. (VSTTE 2020); DimSum (POPL 2023); CompCertM (POPL 2020);
  Galápagos (CCS 2023); Schmaltz and Shadrin (VSTTE 2012); Rigger et al. (VEE 2018: which instructions real inline
  asm uses); a 2026 preprint of a new Sail x86 model, to be read at A4's planning.
- **Three corrections to what I said earlier:** only CryptoLine's CONCUR 2018 paper verified OpenSSL assembly (from
  traces, `bn_mul_mont` for 2 and 4 limbs among them); Frama-C takes its `assigns` from the operands alone and only
  warns on a `memory` clobber, which is not sound, so A2 does not copy it; Islaris covers Arm and RISC-V, not x86.
- No Viper-based verifier for assembly was found; VeriFast has no support for `asm`.

## What the planning commit writes (documents only; nothing in `src/`, `tests/`, `scripts/` or `doc/`)

1. `plan.md`: the section above and the cuts named with it.
2. `internal/notes/ma.md` (new): the lane's rules, the hook table, each row's scope list, trust statement, spikes
   and decision tables, the OpenSSL facts; listed in `internal/notes/README.md`.
3. `internal/notes/references.md`: section 12, the verified table.
4. `internal/notes/m8.md`: the two entries the owner sent there.
5. `internal/questions.md`: 1800 to 1802 with the owner's words.
6. `internal/handoff.md`: an owner step (A1's planning can start after the pin move), a paragraph in §3, the lane's
   question numbers (1800 to 1899) in §2 step 10; inside 250 lines.
7. `internal/status.md`: this session's entry. `.claude/plans/ma-assembly-lane.md`: this plan.
8. One cold read of the new section and `ma.md` by `counsel` against the paths above, before the commit.
9. One commit on local `main`, no attribution trailer, not pushed. After it, a memory note: the owner prefers lanes
   beside the critical path.

## Verification

- `wc -c plan.md` at most 45,599; `wc -l internal/handoff.md` at most 250.
- `git diff --stat` names documents only; no `check.sh` is owed (nothing it reads changes).
- `git merge-tree --write-tree main <branch>` for `s15`, `m5b` and `s18` shows no new conflict in `plan.md`.
- Every path, line number and count in the new texts is read again before the commit.
