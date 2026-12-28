# Formalizations of C, measured against the verifier's C feature list

Researched 2026-12-27. Nothing was built, run or executed.

Marks: **[read: src]** = read today (URL, or file in a shallow clone of the repository). **[memory]** = training knowledge, not confirmed today.
**[inferred]** = my conclusion from what was read. **[note §6]** / **[note §10]** = the project's existing assessment, not redone.
"not found" = looked, did not find.

## 0. Headline

1. There are executable oracles for almost every feature row: Cerberus (BSD-2, maintained) and CompCert's interpreter (non-commercial,
   except listed files), with CH2O and K/kcc as older second opinions.
2. No semantics matches the verifier's arithmetic rule. CompCert *wraps* signed overflow; everyone else wraps unsigned arithmetic.
3. No mechanized C semantics with a C23 target was found. No mechanization of ISO/IEC TS 6010 was found.
4. No candidate gives a program logic that reports leaks, or a proof connecting an SMT permission-based typed-cell encoding to a C semantics.

Suggested order of work (details in section 4): G0 (oracle harness, D2) -> G1 (rule-to-reference table, D2) -> G2 (verifier-IR semantics and
strengthening statement, D3) -> G3 (typed cells refine a block/offset memory, D4) -> G4/G5 (pointers, sequencing) -> the rest.

## 1. Sources read today, and what was not read

Read:
- Project notes `references.md` §6 (CH2O) and §10 (Safe C) only.
- Shallow clones, read with grep only: CompCert (16ab143, 2026-12-23; `LICENSE`, `README.md`, `configure`, `VERSION`, parts of `cfrontend/Cop.v`,
  `Csyntax.v`, `Ctypes.v`, `common/Memory.v`, `Values.v`, `AST.v`, `driver/Driver.ml`), Cerberus (c36d9da, 2026-12-14; `LICENSE`,
  `THIRD_PARTY_FILES.md`, `SWITCHES`, `README.md`, `tests/README`, parts of `memory/concrete/impl_mem.ml`, directory listings),
  CH2O (1afb3f6, 2022-01-25; `README`, `LICENSE`, test directory).
- GitHub metadata and LICENSE/README files: VST, CN, kframework/c-semantics, seL4/l4v (C parser, AutoCorres), VeriFast (incl. `soundness.md`),
  Vellvm, OathTech/cerberus-lean, OathTech/refinedc-lean, septract/lean-c-semantics, Certora/clean (LICENSE), scidonia/sealean, jeffbaumes/lean-c.
- RefinedC on gitlab.mpi-sws.org: LICENSE, README, `theories/caesium/lang.v`, file list.
- Pages: Cerberus web page, AFP AutoCorres2 entry, arXiv 2308.15567 abstract, Certora zlib blog post.
- Search-result summaries only (not the documents): TS 6010, VST-A, Appel-Naumann malloc, Featherweight VeriFast, Krebbers POPL 2014, Norrish TR-453.

Not read: any paper body or thesis (beyond note §6); CompCert's `Csem.v`, `Cexec.v` bodies; VST's sources; K's semantics files; CN's proofs;
Caesium's `heap.v` / `val.v` (server rate limit); the ISO standard or TS 6010 text; Frama-C sources or its licence; Tuch's work; RV-Match's
current terms.

## 2. Catalogue

"Act." = last push or release as reported today.

| Name | What it formalizes | Prover / tool | Executable? tested against | Program logic proved sound? | C std | Licence | URL | Act. | Status |
|---|---|---|---|---|---|---|---|---|---|
| **CH2O** (Krebbers) | Sequential C: operational, executable, axiomatic; tree-shaped memory, indeterminate bits | Coq; README: "known to compile with Coq 8.13.2 or higher", stdpp 1.6.0 [read: clone `README`] | Yes. Own tests: 24 defined, 26 undefined, 82 + 270 "ellison" `.c` files [read: clone `tests/`]; pass rate not checked | Yes, separation logic [note §6] | C11 [note §6] | BSD-3 text; 4 parser/printing files GPL-2.0 from CompCert; CIL parser BSD [read: clone `LICENSE`] | https://github.com/robbertkrebbers/ch2o | push 2022-02-09; stale. Build with current Rocq: **not confirmed** | CONFIRMED (repo state); semantics [note §6] |
| **CompCert C / Clight / Cop.v / Memory.v / Cexec** | Large C subset down to assembly; block+offset memory with permissions `Freeable/Writable/Readable/Nonempty`, `Vundef` | Rocq 9.0-9.2 or Coq 8.15-8.20.1 [read: clone `configure`]; v3.18 | Yes: `ccomp -interp`, with `-random` and `-all` evaluation orders [read: clone `driver/Driver.ml`] | Compiler correctness, not a program logic (VST supplies one) | ISO C99-like [memory]; `_Alignas` from C11 [read: `Ctypes.v`] | **INRIA Non-Commercial** overall. LGPL-2.1+ dual: all of `lib/`, `common/`, `cparser/`, `export/`, and in `cfrontend/` `C2C.ml Clight.v ClightBigstep.v Cop.v CPragmas.ml Csem.v Cstrategy.v Csyntax.v Ctypes.v Ctyping.v PrintClight.ml PrintCsyntax.ml`. **`Cexec.v` and `driver/Interp.ml` are not in the dual list.** `flocq/`, `MenhirLib/` LGPL-3+; `runtime/` BSD-3 [read: clone `LICENSE`] | https://github.com/AbsInt/CompCert | pushed 2026-12-27; release v3.18 2026-08-30 | CONFIRMED |
| **VST** (Verifiable C, Floyd) | Higher-order concurrent separation logic over Clight | Coq/Rocq (version not checked) | No (proof tool) | Yes, sound w.r.t. Clight [memory] | CompCert's C | BSD-2 for VST; `compcert/` dual; **`compcert_new/` contains non-dual files** [read: VST `LICENSE`] | https://github.com/PrincetonUniversity/VST | pushed 2026-12-18; v2.17 2026-09-22 | CONFIRMED |
| **VST-A** | Annotation verifier: reduces annotated C to VST triples, reduction proved sound | Coq | No | Yes (on VST) | as VST | not found | https://zenodo.org/records/10125129 (POPL 2024) | 2024 artifact | partly (search) |
| **VST malloc/free** (Appel, Naumann, ISMM 2020) | A segregated-free-list allocator verified in VST; resource-aware `malloc` spec | VST | No | instance of VST | - | as hosting repo (not checked) | https://www.cs.princeton.edu/~appel/papers/memmgr.pdf | 2020 | partly (search) |
| **Cerberus** | Elaboration of C into a Core calculus plus pluggable memory object models: `concrete` (PNVI variants incl. PNVI-ae-udi as switches), `vip`, `cheri-coq` | OCaml + Lem | **Yes**, `cerberus --exec`, several TUs. Test dirs incl. gcc-torture, csmith, pnvi_testsuite (44 `.c`), ci (377 `.c`) [read: clone] | No for Cerberus itself; RefinedC and CN build on it | **ISO C11** plus de facto [read: https://www.cl.cam.ac.uk/~pes20/cerberus/] | **BSD-2**; exceptions: musl libc fragment MIT, BSD-3/4, ISC files; **`tests/gcc-torture` GPL** [read: clone `LICENSE`, `THIRD_PARTY_FILES.md`] | https://github.com/rems-project/cerberus | commit 2026-12-14 | CONFIRMED |
| **CN** | Separation-logic refinement types on Cerberus; SMT; runtime testing of specs | OCaml; `coq/` (Prooflog, resource-inference files); lemma export to Rocq and Lean (`lib/lemmata.ml`, `lemmata_lean.ml`) | Test generation, not an oracle for C | Paper soundness argument (POPL 2023) [memory]; Rocq certificate checking in the repo, extent **not checked** | C11 subset | BSD-2 with exceptions (CDECL, CIL files) [read: repo `LICENSE`, file list] | https://github.com/rems-project/cn | pushed 2026-12-26 | partly |
| **RefinedC / Caesium / Lithium** | Ownership+refinement types; Caesium is a deep-embedded C-like core; Lithium the proof search | Coq + Iris; "known to compile with Coq 9.3.0" [read: README]; Cerberus front end (`cerberus-lib`) | No interpreter found | **Yes**, foundational, in Iris | not stated | **BSD-3** [read: gitlab `LICENSE`] | https://gitlab.mpi-sws.org/iris/refinedc | commit 2026-12-17 | CONFIRMED |
| **refinedc-lean** | Port of RefinedC to Lean 4; self-described "AI-built ... pre-alpha"; 239 of 296 upstream theorems built | Lean 4 | No | claims typing judgement only | as RefinedC | BSD-3 | https://github.com/OathTech/refinedc-lean | pushed 2026-12-22 | CONFIRMED (README claims) |
| **K C semantics** (Ellison-Rosu POPL 2012; Hathhorn et al. PLDI 2015), `kcc` | Executable semantics with the undefined behaviours as stuck states | K framework | **Yes**, `kcc prog.c`; own test suites | No | C11 (C18 DR notes) [read: `C18.md`] | **University of Illinois/NCSA** [read: `LICENSE`] | https://github.com/kframework/c-semantics | last commit 2022-02-01; stale. RV-Match (commercial successor) [memory] | CONFIRMED (repo); coverage [memory] |
| **Norrish, C in HOL** | Operational semantics of a C subset, evaluation order | HOL | No | Hoare rules [memory] | C90 [memory] | not found | https://www.cl.cam.ac.uk/techreports/UCAM-CL-TR-453.pdf | 1998 | historical |
| **seL4 C parser + Simpl; AutoCorres / AutoCorres2** | "StrictC", a large C99 subset translated to Simpl; byte-level memory with typed heaps (Tuch) [memory for Tuch]; AutoCorres abstracts with proofs | Isabelle/HOL | No | **Yes** (Simpl VCG; AutoCorres refinement proofs) | C99 subset. README: the memory model "admits more behaviours than the C standard" [read: c-parser README] | per file: parser files BSD-2, Simpl BSD-3; repo also has GPL-2.0 kernel proofs [read: SPDX headers, `dep5`]. AutoCorres2 BSD [read: AFP] | https://github.com/seL4/l4v/tree/master/tools/c-parser ; https://www.isa-afp.org/entries/AutoCorres2.html | l4v pushed 2026-12-22; AutoCorres2 entry 2024-04, note 2025-02 | CONFIRMED |
| **Krebbers POPL 2014** (non-determinism, sequence points) | Operational + separation logic for unsequenced effects; folded into CH2O | Coq | - | Yes | C11 | paper | https://doi.org/10.1145/2535838.2535878 | 2014 | partly |
| **PNVI-ae-udi** (Memarian et al. POPL 2019); **ISO/IEC TS 6010:2025** | Pointer provenance; TS published May 2025 | prose; executable form in Cerberus; an Isabelle equivalence proof for an earlier axiomatic model (per search summary) | Via Cerberus | No | C18 + TS | ISO text is copyrighted | https://www.iso.org/standard/81899.html | 2025 | partly; **mechanization of the TS: not found** |
| **VIP** (POPL 2022) | Integer-pointer casts model for verification | Cerberus `memory/vip`; RefinedC extension [memory] | via Cerberus | [memory] yes, in RefinedC | C11 | as Cerberus | https://www.cl.cam.ac.uk/~pes20/cerberus/ | 2022 | partly |
| **Featherweight VeriFast** (Vogels, Jacobs, Piessens) | Symbolic-execution verifier on a tiny language, soundness mechanized | Coq 8.4 | executable definition | Yes, of the *verifier algorithm* | not C (toy) | not found | https://arxiv.org/abs/1507.07697 | 2015 | partly |
| **VeriFast certificates** (Wils, Jacobs 2023) | Emits a Coq proof per successful run against **CH2O's** small-step semantics | Coq + VeriFast | - | per-run certificate | C11 | VeriFast MIT [read: `LICENSE.md`]; CH2O as above | https://arxiv.org/abs/2308.15567 | 2023; code location in master **not found** | partly |
| **VeriFast `soundness.md`** (not a formalization) | Target soundness statement and known unsoundnesses: strict aliasing ignored, `char` = `signed char`, side-effect-free loop deletion, preciseness | prose | - | - | C11/C18 | MIT | https://github.com/verifast/verifast/blob/master/soundness.md | repo pushed 2026-10-09 | CONFIRMED |
| **Frama-C/WP memory models** | Hoare, Typed, Bytes... models | Why3 etc. | - | **mechanized soundness proof: not found** | C99/ACSL | not checked | - | - | not found |
| **ACSL by Example** | Corpus of verified C algorithms with ACSL contracts | Frama-C | tests, not semantics | - | C | **MIT** [read: GitHub API] | https://github.com/fraunhoferfokus/acsl-by-example | pushed 2026-09-05 | CONFIRMED |
| **Lean: cerberus-lean** | Cerberus's Lem semantics generated into Lean 4, differentially tested against OCaml; AI-built research prototype | Lean 4 | Yes | No | C11 (via Cerberus) | Cerberus licence (BSD-2 + exceptions) | https://github.com/OathTech/cerberus-lean | pushed 2026-12-26 | CONFIRMED (README claims) |
| **Lean: Certora CLean** | Clight semantics ported to Lean with a separation logic; differential tests against `ccomp -interp` (516 programs) | Lean 4 | Yes | separation logic; soundness not checked | CompCert's C | **CompCert licence** [read: `LICENSE`] | https://github.com/Certora/clean ; https://www.certora.com/blog/formally-verifying-zlib-memory-safety-with-lean | pushed 2026-09-08 | CONFIRMED (claims) |
| **Lean: SeaLean; lean-c** | C-subset semantics + contracts; a Low*-style C-like language | Lean 4 | lean-c has an interpreter | lean-c yes (separation logic) | subsets | Apache-2.0; MIT | https://github.com/scidonia/sealean ; https://github.com/jeffbaumes/lean-c | 2026-12-20; 2026-11-21 | CONFIRMED (metadata, README) |
| **Vellvm** | LLVM IR semantics. Gives no C-level oracle (C-to-LLVM is unverified) [inferred] | Rocq | yes, for IR | - | - | MIT | https://github.com/vellvm/vellvm | pushed 2026-12-23 | CONFIRMED (metadata) |
| **Safe C Lean models** | Ownership rules only, no C semantics | Lean 4 | - | - | - | Apache-2.0 WITH LLVM-exception | [note §10] | - | [note §10] |

## 3. Coverage matrix

Y covered, P partial, N excluded, ? not checked. **Reliability differs by column:** CompCert and Cerberus cells rest partly on files read today;
CH2O on note §6; Caesium on `lang.v`; **K, VST, seL4 columns are mostly [memory] and need confirming.**

| # | Feature | CH2O | CompCert C | Cerberus | K/kcc | VST | Caesium | seL4 C parser |
|---|---|---|---|---|---|---|---|---|
| 1 | integers, promotions, conversions | Y | P: signed `+ - *` wrap | Y | Y | P (inherits wrap; Floyd side conditions) | P: signed UB, unsigned wraps | Y (guards) |
| 2 | bitwise, shifts, masks | Y | P | Y | Y | Y | P (`bitfield.v` present) | Y |
| 3 | enums, constants, sizeof, static_assert | P ? | Y (static_assert front end ?) | Y | Y | P (after clightgen) | P (front end) | P |
| 4 | control flow incl. switch, goto | Y | P: structured switch only, `default` last | Y | Y | P: goto limited | Y (goto, switch) | P: no goto; restricted switch |
| 5 | termination | N | N | N | N | N (partial correctness) | N | P (total-correctness logic in Simpl) |
| 6 | indeterminate locals | Y (UB) | P: `Vundef` propagates, stuck only when used | P: unspecified values; UB only with `strict_reads` | Y | P | P: `MPoison` | P: ? |
| 7 | sequencing / unsequenced | Y (lock-based) | P: non-deterministic order, no unsequenced-race UB | Y: `UNSEQUENCED_RACE` | Y | N (Clight fixes order) | P: ? | N: restricts side effects in expressions |
| 8 | address-taken, pointers, lifetime | Y | Y (comma: no block scopes) | Y | Y | Y | Y | P: restricted `&` on locals |
| 9 | globals, static, initialization | Y ? | Y | Y | Y | Y | P | Y |
| 10 | structs, values, padding | Y | P: padding not modelled as bits | Y | Y | P: struct by value limited | P | P |
| 11 | heap, leaks | P: typed alloc only; leaks allowed | P: `malloc/free` externals; no realloc; leaks allowed | P: malloc family; no leak report found | P: leaks ? | P: library spec | P: typed `Alloc/Free`; failure loops, not UB | N: allocator is just code |
| 12 | arrays | Y | Y | Y | Y | Y | Y | Y |
| 13 | pointer arithmetic/comparison/provenance | Y, strict | P: block-based; no int-ptr provenance | Y: PNVI variants, switches | P | P (CompCert's) | P: provenance; same-object `<` | P: flat addresses |
| 14 | chars, strings, `<string.h>` | N (no library) | P: literals yes, library no | P: musl-derived `string.c` | P: library subset | P: `progs/strlib.c` + `verif_strlib.v` | N | N |
| 15 | function pointers | Y | Y | P (tests/README lists a fun-ptr defect, possibly old) | Y | Y (funspecs) | Y | P ? (`fnptr` session in AutoCorres2) |
| 16 | const | N | P: read-only permission for const globals | Y ? | Y | P (shares) | ? | N ? |
| 17a | unions, effective types | Y | P: unions; no effective types | P | P | P: no unions proofs to speak of | P: ? | P (AutoCorres2 anonymous unions) |
| 17b | byte access | Y | P | Y | Y | P | Y (byte-level) | Y (byte heap) |
| 17c | bit-fields | N | Y (recent versions) [memory] | P ? | Y | P ? | Y ? | P |
| 17d | floating point | N | Y (Flocq) | P | Y | Y | N | N |
| 17e | volatile | N | Y (events) | P ? | P | P | N ? | P |
| 17f | atomics, concurrency | N | N | P (BMC backend, C11 model) | P | Y (SC atomics) | P (SC, `CAS`) | N |
| 17g | variadic | N | P | P | Y | P ? | N ? | N |
| 17h | VLA | N ? | N | N ? | P ? | N | N | N |
| 17i | setjmp/longjmp | N | N | N ? | P ? | N | N | N |
| 17j | several TUs, linkage | Y ? | Y (`Linking.v`) | Y | Y | Y (VSU) | P ? | P |
| 17k | int-pointer casts | N (UB) | P: not arithmetic on pointer values | Y | P | P | Y (`CastOpPI`, `CopyAllocId`) | Y |
| 17l | `_BitInt`, C23 | N | N | P: parser has C23 keywords and `typeof`; extent ? | N | N | N | N |

Basis for the CompCert cells: `Cop.v` (`sem_add` uses `Int.add` unchecked; `sem_div` undefined on 0 and MIN/-1; `sem_shift` undefined only for
amount >= width), `Csyntax.v` (switch comment), `AST.v` (`EF_malloc`, `EF_free`) [read: clone]. Cerberus: `SWITCHES`, `impl_mem.ml`,
`core_reduction.lem` [read: clone]. Caesium: `lang.v` [read: gitlab].

### Where the formalizations disagree (state a reference for each)

- **Row 1.** Signed overflow: UB in CH2O [note §6/memory], Cerberus and K [memory], Caesium [read]; **wraps in CompCert** [read]. Unsigned
  overflow: wraps everywhere; the verifier's report is a deliberate strengthening. `MIN % -1`: undefined in CompCert's division family [read for
  `/`]; Caesium has a TODO and defines it [read].
- **Row 2.** Left shift of a signed value: Caesium requires a non-negative operand and an in-range result [read]; CompCert checks only the shift
  amount [read]. Right shift of a negative: Caesium makes it stuck (stricter than the implementation-defined rule) [read]. C23's two's-complement
  changes: no model confirmed to follow them.
- **Row 6.** CH2O: reading an indeterminate `int` is UB, `unsigned char` may carry indeterminate bytes [note §6]. CompCert: loading `Vundef` is
  fine, using it in an operator gets stuck [read `Values.v` / inferred]. Cerberus: unspecified value by default, UB only under `strict_reads`
  [read]. This row needs the project's own decision.
- **Row 7.** CH2O, Cerberus, K call unsequenced conflicts UB; CompCert C does not (it only chooses orders) [inferred]; Clight and VST never see
  them. Do not use CompCert to test sequencing rules.
- **Row 11.** Allocation failure: Caesium treats it as divergence, not UB [read]; CompCert's `malloc` returns a fresh block [memory]. `free(NULL)`
  is allowed by default in Cerberus, forbidden only with `forbid_nullptr_free` [read].
- **Row 13, `==` across objects.** Cerberus: non-deterministic between "false by provenance" and "compare addresses" unless
  `strict_pointer_equality` [read]. CH2O: defined for strict pointers, one-past against another object is UB [note §6]. CompCert: defined as
  unequal only if both pointers are valid, so one-past against another block is undefined [read `cmpu_bool`].
- **Row 13, `<` across objects.** UB in CH2O [note §6], CompCert [read], Caesium [read]; **Cerberus compares addresses by default** and reports it
  only with `strict_pointer_relationals`, whose code carries a "TODO: one past case" [read]. The oracle must be run with switches chosen
  per rule.
- **Row 13, difference.** Cerberus: same allocation required by default [read]; CH2O requires the same *array object*, stricter [note §6];
  Caesium: same provenance and both valid [read].
- **Row 13, out-of-bounds arithmetic.** Cerberus permits it unless `strict_pointer_arith` [read] (and that switch misses `++/--` and member
  offsets, per `SWITCHES`); CH2O and Caesium make it UB.
- **Row 14/17b, byte access.** CH2O: only `unsigned char` and `void` views [note §6]; VeriFast ignores effective types altogether and treats
  `char` as `signed char` [read `soundness.md`]; seL4's model is permissive by design [read].
- **Row 17k.** Int-pointer casts: UB (CH2O), PNVI-ae-udi (Cerberus, TS 6010), VIP, address+provenance bytes (Caesium), unrestricted (seL4).

## 4. Gaps

Difficulty: D1 days; D2 1-4 weeks; D3 1-3 months; D4 more than 3 months or research-level. Sizes are my estimates [inferred], for one person
with the needed prover experience. Priority P1 (needed to trust today's rules), P2, P3.

| ID | Pri | What must be produced | Built on | Diff | Why that difficulty | Depends on |
|---|---|---|---|---|---|---|
| **G0** | P1 | Oracle harness: run each must-verify / must-fail program (with a `main`) through Cerberus (chosen switches) and `ccomp -interp -all`; record agreement. Seed with CH2O's and K's test programs | Cerberus, CompCert, CH2O/K tests | D2 | Tooling; the work is triaging disagreements and programs outside each subset. K tests under NCSA, gcc-torture GPL (keep in the private folder) | none |
| **G1** | P1 | Rule-to-reference table: every verifier rule names a definition (file, rule, standard clause) it is justified by, with the deviation stated | section 3; the standard | D2 | Reading, no proofs; C23 clause numbers must be read from a draft | none |
| **G2** | P1 | Formal semantics of the verifier's C fragment / IR with "checked arithmetic": state **"if the program is safe here, it has no undefined behaviour in reference semantics S, and computes the same results"**. Includes no-wrapping as a sound strengthening (simulation: checked execution is a sub-execution of wrapping/UB execution), promotions and conversions | CompCert `Cop.v` / `Ctypes.v` (LGPL-dual) in Rocq; or lean-c / Certora CLean shape in Lean | D3 | The strengthening lemma itself is D2; writing the fragment's semantics and keeping it in step with the implementation is the bulk. Against CompCert the signed case needs an added UB check, since CompCert wraps | prover choice |
| **G3** | P1 | **Typed-cell memory refines the standard's memory**: permissions to typed cells (fields, array elements) correspond to disjoint byte/offset ranges of a block; `acc` = `Freeable`/`Writable` ownership; fold/unfold preserves the footprint; padding | CompCert `Memory.v`/`Memtype.v` (LGPL-dual) or Caesium `heap.v` (BSD-3); CH2O's tree memory as the design of reference | D4 (D3 for no unions/bytes/casts) | No published proof for a Viper-style encoding of C was found; must also account for Viper/Silicon's own model (other formalizations report) | G2 |
| **G4** | P1 | Pointer model: block/offset + one-past, `==`, `<`, difference, `p+i` bounds, dangling values, null, lifetime end; lemma that each verifier precondition implies definedness | CompCert `cmpu_bool`, `Cop.v`; CH2O §6.3 rules; PNVI-ae-udi only when casts arrive | D2 as a transcription with tests; D3 with proofs | Definitions exist; the choice between disagreeing references is the work | G1 |
| **G5** | P1 | Sequencing: the permission-based "unsequenced" check rejects every program with an unsequenced race or order-dependent UB | Krebbers POPL 2014 / CH2O rule `{P1*P2} e1 op e2 {Q1*Q2}`; Cerberus as oracle | D3 | A known logic rule exists to copy; function calls (indeterminately sequenced) and compound assignment need care | G2 |
| **G6** | P1 | Indeterminate values: the rule "every read needs an initialized cell" is sound; state what is deliberately stricter (byte copies, partly initialized struct copy) | CH2O indet rules | D1-D2 | Strengthening argument, small | G2 |
| **G7** | P2 | **Leak freedom**: define it (at exit, or at function return relative to the contract) and show permission-leak checking implies it | an allocation-set on CompCert or CH2O memory; VST/Iris "adequacy with resources" only as background | D3 | No reference C semantics treats a leak as an error (none found); Viper/Iris-style logics are affine, so leak checks are the verifier's own device | G3 |
| **G8** | P2 | Heap API contracts: `malloc/calloc/realloc/free` (failure, size 0, C23 `realloc(p,0)` UB, double free) as axioms checked against a model | Cerberus `stdlib.c`/memory model; VST malloc spec (Appel-Naumann) as the shape | D2 | Specs exist; realloc has no verified reference found | G4 |
| **G9** | P2 | `<string.h>` contracts and string literals: each library contract proved against a reference C implementation or at least differentially tested | VST `progs/strlib.c`+`verif_strlib.v` (BSD-2, small); Cerberus `string.c` (MIT, musl); ACSL by Example contracts (MIT) | D2 per testing; D3 per proofs | No complete mechanized `<string.h>` specification was found | G3, G6 |
| **G10** | P2 | **Contract/annotation semantics**: meaning of requires/ensures, `old`, `owns`, ghost code, pure functions, quantified permissions, wands, over C states; **ghost erasure** (specs do not change behaviour); contract-expression definedness (no-wrap vs mathematical integers in specs) | VST-A (reduction soundness), CN, RefinedC as designs; none shares the syntax | D4 | Nobody else will write it; needed to say what "verified" means | G2, G3 |
| **G11** | P2 | Encoding soundness: C fragment -> IR -> Viper preserves failures (per rule, then as a theorem) | Viper's own mechanizations (outside this report) | D4 | Research-level for the whole; a per-rule paper argument is D3 | G2, G3, G10 |
| **G12** | P2 | Termination and recursion: `decreases` implies termination; plus the C "side-effect-free loop may be assumed to terminate" point VeriFast lists | none among C semantics proves total correctness except Simpl | D2 | Standard well-founded argument | G2 |
| **G13** | P2 | Control flow: invariant rules for `switch` fall-through, `goto`, `break/continue/return`, `noreturn` | CH2O / Caesium (goto, switch); **not** CompCert C (structured switch only) | D2 | Known logic rules (CH2O's) | G2 |
| **G14** | P2 | Const objects, function-pointer contract refinement, globals/static initialization and linkage | VST funspec subtyping [memory]; CompCert read-only permissions and `Linking.v` | D2 each | Copyable | G3 |
| **G15** | P3 | C23 delta: a list of C11/C18 -> C23 semantic changes affecting each rule (`realloc(p,0)`, two's complement, `constexpr`, `nullptr`, `_BitInt`, attributes `[[noreturn]]`, unsequenced attributes) | standard drafts; **no mechanized C23 semantics found** | D2 | Document and tests; `_BitInt` semantics alone is small | G1 |
| **G16** | P3 | Unions, effective types, byte access, padding | CH2O (design of reference); Cerberus oracle | D4 | Effective types remain disputed in the standard | G3 |
| **G17** | P3 | Int-pointer casts | PNVI-ae-udi / TS 6010, VIP | D4 | TS exists as prose; no mechanization found | G4 |
| **G18** | P3 | Atomics/concurrency; floating point; volatile; variadics; VLA; setjmp/longjmp | VST concurrency; Flocq (LGPL-3+); no reference for setjmp found | D4 concurrency; D3 floats; D2-D3 others; setjmp D4 | | G3 |

Also: **different C++ reading.** The project runs `.c` tests as C++20 too [note §6]; none of the semantics above covers C++ sequencing or object
lifetime. That belongs to the C++ report.

## 5. Recommended oracle per feature row

"Run" = an executable oracle exists. Differential testing gives only one direction cheaply: a program the oracle calls UB must not verify. A
program that verifies and runs cleanly is weak evidence (one input, one order, unless `-all`/exhaustive mode).

| # | State the rule against | Run | Why |
|---|---|---|---|
| 1 | CompCert `Ctypes.v`/`Cop.v` for conversions; ISO for overflow | Cerberus; (compiler UBSan for bulk runs [memory]) | CompCert wraps, so not for overflow |
| 2 | ISO text; Caesium as stricter reading | Cerberus | references differ |
| 3 | ISO; compilers | gcc/clang `static_assert` | constants need no semantics |
| 4 | CH2O | Cerberus | CompCert restricts `switch` |
| 5 | own (G12) | none | no oracle |
| 6 | CH2O | Cerberus `strict_reads`; K | only explicit treatments |
| 7 | CH2O / Krebbers 2014 | Cerberus (exhaustive mode [memory]); K | CompCert lacks race UB |
| 8 | CompCert memory model | Cerberus; CompCert interp | mature, two independent |
| 9 | CompCert | either | agreement expected |
| 10 | CH2O (padding), CompCert (copy) | Cerberus | |
| 11 | ISO + VST malloc spec | Cerberus (no leak report found); Valgrind/ASan for leaks [memory] | leaks have no semantic oracle |
| 12 | CompCert | either | |
| 13 | CH2O §6 as the strict reading; TS 6010 for provenance | Cerberus with `strict_pointer_arith`, `strict_pointer_relationals`, `strict_pointer_equality`; CompCert interp as second | the row needing most care |
| 14 | ISO; VST strlib | Cerberus (runs its `string.c`); kcc | |
| 15 | CompCert | either | |
| 16 | ISO; CompCert read-only globals | Cerberus, K (verify they catch it) | |
| 17 | unions/bytes: CH2O; floats: CompCert+Flocq; concurrency: C11 model (Cerberus BMC); casts: PNVI-ae-udi; setjmp, VLA: ISO only | Cerberus where it parses | |

**One recommendation:** adopt Cerberus as the primary executable oracle (BSD-2, maintained, strictness switchable, C11) and CompCert's memory
model and `Cop.v` (the LGPL-dual files) as the definition base for proofs; use CH2O as the written arbiter for strict cases. kcc is a useful
third opinion on undefinedness but is unmaintained since 2022. Cerberus-lean is the route if Lean is chosen (prototype).

Licence warnings for the Apache-2.0 WITH LLVM-exception verifier: copy nothing from CompCert (LGPL at best, non-commercial for `Cexec.v`,
the interpreter and the proofs), from CompCert-derived ports (Certora CLean), from `gcc-torture`, or from CH2O's four GPL files. Cerberus,
RefinedC, VST proper, CH2O proper, seL4 parser files are BSD (attribution needed); K is NCSA; VeriFast, Vellvm, ACSL by Example, lean-c are MIT.

## 6. To be confirmed by building or running

1. Does Cerberus build today, and how much of the project's test corpus does it accept (C23 spellings, attributes; contract attributes must be
   ignored or stripped)? What do its default and strict switches report on the CH2O §2/§6.3 examples?
2. Is exhaustive exploration of evaluation orders in Cerberus usable at test-program size?
3. `ccomp -interp -all` on the same set; which tests exceed CompCert C's subset.
4. Does CH2O build on any current Rocq (stated: Coq 8.13.2+, last commit 2022)? Same for Featherweight VeriFast (Coq 8.4) and VeriFast certificates.
5. Does kcc still build against any available K release?
6. Cerberus: whether leaks, const writes and `free` of non-heap pointers are reported; `_BitInt`, `nullptr`, `constexpr` support.
7. RefinedC's Caesium: `heap.v`/`val.v` (pointer equality, `MPoison` reads) not read here.
8. The [memory] cells of the matrix, especially the K, VST and seL4 columns.
9. CN's Rocq certificate coverage; whether `refinedc-lean` / `cerberus-lean` claims hold.
10. Frama-C licence and whether any WP memory-model proof exists.
