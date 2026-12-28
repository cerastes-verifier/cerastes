# Existing formalizations: floating point and math, standard libraries, x86-64 assembly

Researched 2026-12-27. Marks: [read: source] read today; [memory] from training, not confirmed; [inferred] my
judgement. "Repo API" means `gh api repos/OWNER/REPO` today (licence id, last push, stars). `NOASSERTION` is GitHub
failing to classify a licence file, not the absence of a licence. The verifier is Apache-2.0 WITH LLVM-exception.

## 0. Findings that change the picture

1. A mechanized model of the SMT-LIB floating-point theory exists, in **Isabelle** (Torstensson and Weber, AFP
   `IEEE_Floating_Point`). No Rocq or Lean correspondence with SMT-LIB FP was found.
2. Flocq has a single-NaN model (`BinarySingleNaN`) beside the payload one, so Rocq is structurally close to SMT-LIB
   [inferred]; closeness is not a proof.
3. VSTlib already states `<math.h>` contracts in Rocq (ulp error bounds, **axiomatized**, no errno seen).
4. s2n-bignum's HOL Light x86 model carries an **observable-event trace** (a leakage model) and a System V register
   predicate, under Apache-2.0 OR ISC OR MIT-0.
5. A Lean project has a **mechanized (trusted-contract) semantics of GNU extended asm** (kim-em/lean-verified-c-compiler,
   merged 2026-12-16). It covers operands, clobbers and `"memory"`, not the template text.
6. CompCert's `x86/Conventions1.v` and `x86/Asm.v` are under the **INRIA Non-Commercial License only**, not LGPL.
7. sail-x86's floating point is **external C++ on the host FPU**, so it is no formal FP model.
8. brick-libcpp's repository licence says BSD-3-Clause, but `vector/spec.v`'s header says "BedRock Open-Source License".

## 1. Sources read today, and what was not read

Read:
- the project's `internal/notes/references.md` sections 1 (with "FloatLib's semantics" and "Pinned Viper"), 2 to 5 and
  12; headings and "trusted" lines of `internal/notes/ma.md`;
- repository facts through the GitHub API for the repositories named below;
- files fetched through the API: CompCert `LICENSE`, `x86/{Conventions1,Asm,Builtins1}.v`, `common/Builtins0.v`,
  `lib/Floats.v` (header and grep), `flocq/IEEE754/Binary.v` (header); VST `LICENSE`, `lib/README.md`,
  `lib/proof/spec_math.v` (parts); s2n-bignum `x86/proofs/{x86,instruction,consttime}.ml` (parts), `LICENSE`;
  hacl-star `vale/specs/hardware/Vale.X64.{Instructions_s.fsti,Leakage_s.fst}`, `specs/interop/Vale.Interop.X64.fsti`
  (grep); brick-libcpp tree and `vector/spec.v` (head); READMEs of sail, sail-x86-from-acl2, VCFloat, LAProof, VerKer,
  ACSL by Example, FloatLib (grep), cn, cerberus; a Frama-C `string.h` header (2020 snapshot mirror);
- shallow clones of `shina-lab/sail-x86` and `rems-project/sail-x86-from-acl2` (read with grep, removed);
- pages: arXiv 2611.40606 (abstract, pages 1-2), BTRW15 (pages 1-2 and a grep), Torstensson and Weber (pages 1-3 and a
  grep), Boldo et al. JAR manuscript (pages 1-3 and passages), AFP entry page; opam metadata for Flocq, CoqInterval,
  gappalib-coq.

Not read: any Inria GitLab page (bot protection; not retried); the CORE-MATH site (no answer); ACL2 x86isa itself;
CompCertM, DimSum, FoxDec sources; CRlibm, RLibm, MetaLibm, LLVM libc; Cerberus libc beyond one file head; CN specs;
Efremov's paper text; Russinoff's book; PVS libraries; the Harrison papers; CompCert's manual today; ISO C text.

## 2. Catalogue

Status: C = confirmed today, P = partly, M = from memory. "Exec" = executable; "tested" = compared with hardware or
reference vectors.

### 2.1 Floating point

| Name | Formalizes | Tool | Exec / tested | Licence | URL | Activity | St |
|---|---|---|---|---|---|---|---|
| FloatLib | IEEE 754 formats, ops with flags, correctly rounded elementary functions, error tactics (see references.md) | Lean 4 | exec; TestFloat (not binary80) | MIT [read: repo API] | https://github.com/lean-dojo/FloatLib | pushed 2026-12-22, 115 stars; README still says `is754version2019` false and names no binary80 or x87 [read: README grep] | C |
| Flocq 4.2.2 | formats and rounding over reals, generic radix; IEEE binary with NaN payloads (`Binary.v`), single NaN (`BinarySingleNaN.v`) [read: CompCert `lib/Floats.v` imports]; error-free transformations [memory] | Rocq | computable [memory] | LGPL-3.0-or-later [read: opam; file headers] | https://flocq.gitlabpages.inria.fr/ | release 2026-02-19 [read: opam] | C |
| CompCert `Floats.v` | binary64/32 with per-architecture NaN payload rules | Rocq on Flocq | exec (CompCert); [memory] | dual INRIA non-commercial or LGPL-2.1+ for `lib/` [read: LICENSE] | https://github.com/AbsInt/CompCert | pushed 2026-12-27 | C |
| Boldo, Jourdan, Leroy, Melquiond, "Verified Compilation of Floating-Point Computations" (JAR) | what CompCert fixes of C FP | Rocq | paper | n/a | https://xavierleroy.org/publi/floating-point-compcert.pdf | | C |
| CoqInterval 4.11.5 | interval and Taylor-model proofs of real bounds | Rocq tactic | proof-producing | CeCILL-C [read: opam] | https://coqinterval.gitlabpages.inria.fr/ | 2026-09-16 | C |
| Gappa / gappalib-coq 1.11.0 | round-off and range bounds with certificates | C++ tool, Rocq tactic | proof-producing [memory] | gappalib-coq LGPL-3.0-or-later [read: opam]; Gappa tool not read | https://gappa.gitlabpages.inria.fr/ | 2026-06-02 | P |
| VCFloat2 | round-off analysis of C expressions, connects to VST | Rocq | automation | LGPL-3.0+ [read: README] | https://github.com/VeriNum/vcfloat | pushed 2026-09-23 | C |
| LAProof | backward and forward error of dot, matrix-vector, matrix-matrix, with underflow; one proved CSR multiply in C | Rocq (MathComp) | proofs | MIT [read: repo API] | https://github.com/VeriNum/LAProof | pushed 2026-12-21 | C |
| Appel, Bertot, "C-language floating-point proofs layered with VST and Flocq" | layering a functional FP model between C and reals | Rocq | paper | n/a | not fetched | | M |
| FloVer / Daisy | certified checker for round-off bounds / analyser | Rocq, HOL4 / Scala | Daisy exec | Daisy Apache-2.0 [read: repo API]; FloVer not read | https://github.com/malyzajko/daisy | pushed 2026-09-03 | P |
| Icing (CakeML) | semantics of fast-math-like rewrites in a verified compiler | HOL4 | | not read | | | M |
| PRECiSA | round-off bounds with PVS certificates | PVS | exec | no licence detected [read: repo API] | https://github.com/nasa/PRECiSA | pushed 2026-09-24 | P |
| HOL Light `IEEE/` and Harrison's transcendental proofs | IEEE model (`ieee.hl`, `float.hl`, `fixed.hl`); exp, sin, log, atan proofs, largely for Intel | HOL Light | proofs | HOL Light's BSD-style licence [read: LICENSE head] | https://github.com/jrh13/hol-light , https://www.cl.cam.ac.uk/~jrh13/fpv/index.html | pushed 2026-12-26 | P (the proofs' files not located) |
| Isabelle `IEEE_Floating_Point` with a single-NaN, SMT-LIB model | IEEE 754; a model that implements the SMT-LIB FP theory | Isabelle/HOL | code generation | BSD [read: AFP page] | https://www.isa-afp.org/entries/IEEE_Floating_Point.html | SMT-LIB part added 2023-05-22 | C |
| Russinoff, RTL library and "Formal Verification of Floating-Point Hardware Design" | FP hardware | ACL2 | | not read | | | M |
| Brain, Tinelli, Rümmer, Wahl, "An Automatable Formal Semantics for IEEE-754 FP" (revised 2015-06-11) | **the** definition of SMT-LIB FP, on paper | many-sorted first-order logic | no | n/a | https://smt-lib.org/papers/BTRW15.pdf | | C |
| Berkeley SoftFloat / TestFloat | reference implementation and vectors (includes extF80 [memory]) | C | exec | BSD-3-Clause [memory]; API says NOASSERTION | https://github.com/ucb-bar/berkeley-testfloat-3 | pushed 2026-12-22 | P |
| CORE-MATH | correctly rounded C implementations; binary32 tested exhaustively in four modes | C | exec, exhaustive; no formal proof seen | MIT (second-hand [read: search results]) | https://core-math.gitlabpages.inria.fr/ | | P |
| CRlibm | correctly rounded binary64 with paper and Gappa proofs | C, Gappa | exec | LGPL [memory] | not fetched | dormant [memory] | M |
| RLibm, MetaLibm | generated correctly rounded functions / generator | C, OCaml/Python | exec, exhaustive for 32-bit [memory] | not read | | | M |
| LLVM libc math | many functions claimed correctly rounded, tested | C++ | exec | Apache-2.0 WITH LLVM-exception [memory] | https://github.com/llvm/llvm-project | pushed 2026-12-27 | M |
| VSTlib `spec_math.v` | `<math.h>` VST contracts: ulp bounds from the glibc manual's table, per architecture | Rocq (VST, VCFloat, CompCert floats) | **axiomatized**, not proved [read: lib/README] | VST opam parts BSD-2-Clause [read: LICENSE; whether `lib/` is one of them is not stated] | https://github.com/PrincetonUniversity/VST/tree/master/lib | repo pushed 2026-12-18 | C |
| Faissole, Geneau de Lamarlière, Melquiond (ITP 2024) | end-to-end proof of a fast approximation | Rocq | | | not fetched | | P (seen only as a reference) |
| Decimal FP / `_FloatN` | Flocq is radix-generic; FloatLib has decimal32/64/128; `_Float16/128` need only format parameters [inferred] | | | | | | |

Rows seen in search results but not verified (treat as leads): a Lean project "VerifiedLibc" claiming a proof of a
binary32 `expf` (the repository URL returned 404), "OddDot" (arXiv 2612.14038), "Ziv" (arXiv 2611.30346),
`Beneficial-AI-Foundation/FloatSpec` (Lean port of Flocq, Apache-2.0, pushed 2026-09-12 [read: repo API]).

**SMT-LIB FP against a prover's model.** What exists is the Isabelle model: a new single-NaN type as a quotient of the
AFP type, covering "all operations that are available in the SMT-LIB floating-point theory"; unspecified results (for
example NaN to real) are given definitions, so it is "an implementation of the SMT-LIB specification" [read:
Torstensson and Weber, section 3]. Building it needed changes (a missing rounding mode, NaN collapse) and found a bug
in the remainder definition [read: same]. The statement "implements" is argued on paper; SMT-LIB FP has no
machine-checked definition of its own [inferred from BTRW15]. Nothing covers Z3's implementation of the theory.

**C floating-point semantics.** No mechanized model of `fenv`, `errno`, `math_errhandling` or `FP_CONTRACT` as C
states them was found (one search, not exhaustive). CompCert is the one mechanized choice, and it is a fixed subset
[read: JAR manuscript]: intermediates at static-type precision; conversions discard excess precision; no contraction
(FMA only by explicit builtin); round-to-nearest-even only; no run-time rounding-mode change; literals rounded to
nearest. The paper also gives a nondeterministic "reformat" rule that models excess precision and FMA, including
`extended80`. **binary80:** covered by Flocq's genericity and used in that rule [read]; today's CompCert `Floats.v`
showed no extended80 definition in a grep; FloatLib's README names none. The x87 explicit integer bit and its
pseudo-values are in no model read today [inferred]; a Saarland diploma thesis specifies x87 (not read).

### 2.2 Library specifications

"Proved" = machine-checked against an implementation. "Contracts" = stated, not proved.

| Name | Covers | Tool | Proved or contracts | Licence | URL | Activity | St |
|---|---|---|---|---|---|---|---|
| VST `progs64/strlib` | some string functions | VST | proved (small examples) | BSD-2-Clause [read] | https://github.com/PrincetonUniversity/VST | pushed 2026-12-18 | C (which functions not read) |
| VSTlib `spec_malloc` | malloc/free interface (ASI) | VST | **axiomatized** as the system allocator; a proved `memmgr` is marked "soon" [read: lib/README] | as VST | same, `lib/` | | C |
| Appel, Naumann, "Verified Sequential Malloc/Free" (ISMM 2020) | segregated free-list allocator | VST | proved | as VST [inferred] | https://doi.org/10.1145/3381898.3397211 | | P |
| VST `sha/SHA256.v`, `spec_sha.v`, HMAC, HKDF specs | checksum and MAC functional specs | Rocq | proved against C | BSD-2-Clause [read] | same repo | | C |
| ACSL by Example 33.0.1 | C algorithms on arrays (find, search, sort, heap, etc.) with ACSL contracts | Frama-C/WP | proved by automatic provers | MIT [read: repo API] | https://github.com/fraunhoferfokus/acsl-by-example | pushed 2026-09-05 | C |
| Frama-C libc headers | ACSL contracts over the whole libc surface | Frama-C | **contracts only** [memory] | LGPL-2.1 [read: `string.h` header] | https://github.com/Frama-C/Frama-C-snapshot (old mirror, 2020) | current tree at git.frama-c.com not read | P |
| VerKer (Efremov, Mandrykin, Khoroshilov 2018) | Linux kernel `lib/` string functions and the like | Frama-C/WP (earlier AstraVer) | proved; per-function status table | GPL-3.0 [read: repo API] | https://github.com/evdenis/verker | pushed 2026-09-21 | C |
| CN | refinement types for C; bundled library specs not located | CN | | BSD-style [memory; LICENSE names authors] | https://github.com/rems-project/cn | pushed 2026-12-26 | P |
| Cerberus libc | C implementations run by the C semantics | Cerberus (Lem/OCaml) | executable reference, not specs | `LICENSE` not classified | https://github.com/rems-project/cerberus/tree/master/runtime/libc | pushed 2026-12-14 | P |
| CompCert external functions | `malloc`, `free`, `memcpy` as built-in external-call semantics | Rocq | axiomatized semantics [memory] | `common/` dual LGPL-2.1+ [read] | CompCert | | P |
| seL4 l4v | kernel's C, including its few string routines | Isabelle | proved [memory] | per file | https://github.com/seL4/l4v | pushed 2026-12-22 | M |
| klee-uclibc | a libc implementation, no specs | C | none | LGPL-2.1 [read: repo API] | https://github.com/klee/klee-uclibc | pushed 2024-05-31 | C |
| brick-libcpp | specs for `std::` array, vector, string, memory, atomic, mutex, `cstring`, `cstdlib` and others | BRiCk (Rocq) | specs; some proofs; which are axiomatic not checked | root `LICENSE` BSD-3-Clause; `vector/spec.v` header names a BedRock licence whose file is not at the root [read] | https://github.com/SkyLabsAI/brick-libcpp | pushed 2026-12-26 | P |
| verify-rust-std | challenges on Rust std (Vec, Rc, Arc, strings, SIMD intrinsics) with Kani, VeriFast and others | several | partial | not classified | https://github.com/model-checking/verify-rust-std | pushed 2026-12-24 | C |
| Mathlib `List.Perm`, `Sorted`, `Multiset`; stdpp; Rocq `Permutation`; Isabelle `multiset`, `sorted` | mathematics for sorting and searching contracts | Lean, Rocq, Isabelle | definitions and lemmas | Mathlib Apache-2.0 [read: repo API]; Rocq stdlib LGPL-2.1 [read]; stdpp BSD [memory] | | active | P (names from memory) |

`printf`/`scanf` format semantics, `strtol`, `qsort`, `bsearch`, `<ctype.h>`, `<stdbit.h>`: no dedicated mechanized
specification was found (searches were short). Frama-C ships contracts for several and a format checker in its
variadic plugin, which is a checker and not a semantics [read: search result]. A verified `std::vector` or
`std::unique_ptr` outside BRiCk was not found.

### 2.3 Assembly, builtins, ABI, constant time

| Name | Formalizes | Tool | Exec / tested | Licence | URL | Activity | St |
|---|---|---|---|---|---|---|---|
| sail-x86 (Ueyama, Shinagawa; arXiv 2611.40606 v2, 2026-12-21) | x86-64 incl. system level; 4,043 of 4,218 manual instructions; AES-NI, AVX2, AVX-512, x87; BMI/ADX forms listed | Sail; Isla and SMT for equivalence | emulators boot Linux; differential tests on Intel and AMD through KVM; LLM-assisted translation with manual review | MIT [read: LICENSE] | https://github.com/shina-lab/sail-x86 | pushed 2026-12-23, 52 stars | C (preprint; venue EuroSys '27 seen only in a PDF summary) |
| Sail x86 from ACL2 | x86isa's subset | Sail | exec | BSD-2-Clause; model BSD-3-Clause plus ACL2 model's [read: LICENCE] | https://github.com/rems-project/sail-x86-from-acl2 | pushed 2024-11-29 | C |
| Sail itself | exports: Rocq, Isabelle, HOL4 [read: README]; **Lean back end present** in `src/sail_lean_backend` [read] | Sail | C/OCaml emulators | BSD-2-Clause [read: LICENSE] | https://github.com/rems-project/sail | pushed 2026-12-27 | C |
| ACL2 x86isa | x86-64 executable model | ACL2 | co-simulated | BSD-3-Clause [memory] | `acl2/acl2`, `books/projects/x86isa` | active [memory] | M |
| K x86-64 semantics | 3,155 Haswell user-level variants | K | tested; exports only to K [inferred] | UIUC/NCSA [from references.md] | https://github.com/kframework/X86-64-semantics | pushed 2020-03-04 | C |
| Strata (Stanford) | learned semantics of about 1,620 variants (no memory-wide system level) | SMT circuits | learned from hardware | Apache-2.0 [read] | https://github.com/StanfordPL/strata | pushed 2016-04-11 | C. `strata-org/Strata` (Apache-2.0) is a different project; no x86 model in it was checked |
| CompCert `x86/Asm.v` | the instructions CompCert emits | Rocq | extraction, not an ISA test | **INRIA non-commercial only** [read] | CompCert | | C |
| Vale x64 (`Vale.X64.Instructions_s`, `Machine_Semantics_s`) | a trusted subset for crypto | F* | extracted and run through HACL* | Apache-2.0 [read] | https://github.com/hacl-star/hacl-star/tree/main/vale/specs/hardware | pushed 2026-12-27 | C |
| s2n-bignum x86 model | decode and semantics over bytes, flags, memory, events | HOL Light | `simulator.ml`, `x86simulate` co-simulation [read: file names] | Apache-2.0 OR ISC OR MIT-0 [read] | https://github.com/awslabs/s2n-bignum | pushed 2026-12-23 | C |
| Alive2 | SMT semantics of LLVM IR, intrinsics and x86 SIMD intrinsics (`x86_intrinsics_*.inc`) | C++/Z3 | exec | MIT [read] | https://github.com/AliveToolkit/alive2 | pushed 2026-12-27 | C |
| CompCert `Builtins0/1.v` | `__builtin_bswap{16,32,64}`, 64-bit add/sub/mul-high/div, fsqrt, fabs, select, x86 fmin/fmax | Rocq | exec | `common/` and `Builtins1.v` dual LGPL-2.1+ [read] | CompCert | | C (no clz/ctz/popcount/overflow in the lines read) |
| Lean core `BitVec` | `clz`, `ctz`, `cpop`, `reverse`, `uadd/sadd/usub/umul/smulOverflow` | Lean 4 | exec | Apache-2.0 [memory] | https://github.com/leanprover/lean4 | active | C (names) |
| Vale `Leakage_s` and `code/arch/x64/Vale.X64.Leakage*` | taint-based leakage analyser, proved sound | F* | | Apache-2.0 | hacl-star | | C |
| s2n-bignum events and `consttime.ml` | load/store addresses, jumps, `POPCNT`, `PEXT` operand events; constant-time tactics | HOL Light | | as s2n-bignum | | | C |
| Barthe et al., POPL 2020, constant-time preserving CompCert; CSF 2018 method | leakage traces on CompCert languages | Rocq | | paper CC BY 4.0; artifact licence not read | https://eprint.iacr.org/2019/926 | | P |
| Jasmin | leakage in the source and compiler proofs; EasyCrypt extraction `-CT` | Rocq, EasyCrypt | compiler exec | MIT [read] | https://github.com/jasmin-lang/jasmin | pushed 2026-12-21 | C |
| ct-verif | product-program reduction over LLVM via SMACK/Boogie | Boogie (Rocq soundness proof [memory]) | exec | none detected [read] | https://github.com/imdea-software/verifying-constant-time | pushed 2017 | C |
| CT-Wasm | constant-time type system for Wasm | Isabelle [memory] | | none detected [read] | https://github.com/PLSysSec/ct-wasm | pushed 2018 | P |
| GNU extended asm semantics in lean-verified-c-compiler | each block is an environment event under a trusted contract (`pre`, `allowed`, `diverge`); operand evaluation, memory permissions with and without `"memory"` | Lean 4 | 37 semantic tests; compiler still refuses `asm` | Apache-2.0 [read] | https://github.com/kim-em/lean-verified-c-compiler/pull/158 | merged 2026-12-16; 2 stars | C |
| RUSTInA, TInA | operand/clobber compliance; lifting of templates to C | tools, not mechanized proofs | exec | not found | references.md section 12 | | P |

**Instruction coverage** (mnemonic grep of each model's definition files; presence is not correctness; absence means no
mention in the files searched).

| | mulx, adcx, adox | adc, sbb | shld, shrd | cmov | bsf, bsr, lzcnt, tzcnt, popcnt | bswap | AES-NI, PCLMUL | SHA | AVX2 |
|---|---|---|---|---|---|---|---|---|---|
| sail-x86 | yes | yes | yes | yes [inferred: README] | yes [inferred: README] | [inferred] | yes | yes | yes |
| x86isa via Sail (2024 snapshot) | **no mention** | yes | yes | yes | popcnt only | no mention | no semantics seen (pclmul in the VEX dispatch only) | no | not established |
| s2n-bignum `instruction.ml` | yes | yes [inferred] | yes | yes | yes | yes | AES, PCLMUL yes | no mention | some (`vpaddq`; no `vpmuludq`) |
| Vale | yes (64-bit) | add-with-carry, Sbb64 | not in the list | `Cmovc64` | no | `Bswap64` | yes | SHA-256 | some |
| CompCert `Asm.v` | no | yes | `Pshld_ri` (no shrd) | yes | bsf, bsr | yes | no | no | no |
| K, Strata | Haswell has mulx; no ADX [inferred] | yes [memory] | [memory] | [memory] | [memory] | [memory] | K yes [memory] | no [memory] | yes [memory] |

**Calling convention.** Smallest statements seen:
- s2n-bignum `x86.ml`: `C_ARGUMENTS`, `C_RETURN`, `PRESERVED_GPRS = [RSP; RBX; RBP; R12; R13; R14; R15]`,
  `MAYCHANGE_REGS_AND_FLAGS_PERMITTED_BY_ABI`; its comment says "We don't talk about the stack or FP arguments yet"
  [read]. Stack and red zone are per-theorem there [inferred].
- CompCert `Conventions1.v` (470 lines): callee and caller saved sets, ELF64 integer and SSE argument registers, stack
  argument locations, alignment of them; no "red zone" found; non-commercial licence [read].
- Vale interop (`Vale.Interop.X64.fsti`): register and stack argument passing for C-to-assembly, Windows shadow space
  and return address [read: grep]; callee-saved in the interop assumptions [memory].
- CompCertM, DimSum, FoxDec: linking theories, much larger than an ABI table [inferred; not read].
None found states all of callee-saved, argument registers, 16-byte alignment and the 128-byte red zone together. The
primary text is the System V psABI itself [memory].

**GNU inline asm.** No mechanized semantics of the template language (substitution, modifiers, constraint letters,
early clobber, AT&T syntax) was found. A semantics of the *interface* exists (the Lean row above). This corrects "there
is nothing mechanized".

## 3. Lean (FloatLib) against Rocq (Flocq and what stands on it)

| | Lean: FloatLib (+ Mathlib) | Rocq: Flocq + CoqInterval, Gappa, VCFloat, LAProof |
|---|---|---|
| Formats | binary16/32/64/128, bfloat16, decimal, posit, FP8, fixed [from references.md] | any radix and precision; IEEE binary of any width |
| binary80 | not named, not tested | expressible by genericity; used in CompCert's paper semantics; no ready x87 encoding seen |
| NaN payloads | modelled ("NaNs") [references.md]; payload detail not re-read | `Binary.v` payloads, `BinarySingleNaN.v` single |
| Flags | returned as data | not in the core model [memory] |
| Rounding modes | five directions | five (`mode_NE/NA/ZR/DN/UP`) [memory] |
| Elementary functions | 30+ correctly rounded *specifications and Lean algorithms* with theorems | none as IEEE ops; reals from Rocq/Coquelicot, bounded with CoqInterval [memory] |
| Error-analysis automation | `roundoff`, `float_decide` | Gappa, VCFloat2, LAProof (linear algebra) |
| Interval arithmetic | `interval` | CoqInterval (mature) |
| C semantics link | none | CompCert `Floats.v`, VST, VSTlib `math.h` specs |
| SMT-LIB FP link | none found | none found (Isabelle has one; neither of these) |
| Maturity | months old, heavily tested | over a decade, used by CompCert |
| Licence | MIT | LGPL-3.0+ (Flocq, gappalib, VCFloat), CeCILL-C (CoqInterval), MIT (LAProof) |
| Connects to | instruction models via Sail's Lean back end; Lean BitVec builtins; the Lean asm semantics | CompCert, VST, BRiCk (C and C++ reference semantics), Jasmin, the CompCert CT proofs, Sail's Rocq back end |

Facts that would decide it [inferred]:
- whether the twins must ever be composed with a C or C++ semantics theorem (only Rocq can today);
- whether most twins are "`vlibm_f` equals correctly rounded f" (FloatLib states that directly; in Rocq it is stated
  with `round` over a real function) or error bounds on approximations (CoqInterval and Gappa are the proven path);
- whether x87 `long double` is in scope (neither is ready; Rocq has the generic base);
- whether the elementary proofs will be imported from CORE-MATH-style work (check the prover those use);
- who writes proofs, and the cost of one more pinned toolchain;
- licence: proofs kept as separate developments do not copy library code, so LGPL is not on the verifier [inferred, not
  legal advice].

## 4. Gaps: what the project has to generate

D1 = days, D2 = 1 to 4 weeks, D3 = 1 to 3 months, D4 = more than 3 months or research. Priority P1 (validate what is
built first) to P3.

| # | Pri | What to state | Build on | Level | Reason | Depends on |
|---|---|---|---|---|---|---|
| F1 | P1 | The C float semantics the verifier fixes: `FLT_EVAL_METHOD == 0`, contraction off (or both results), RNE only, no flag or mode access, errno as ghost state or rejected, single NaN and what rejects bit inspection, `long double` rejected | CompCert's six points; C Annex F | D2 | mostly choosing and writing; the errno and `math_errhandling` part has no precedent | none |
| F2 | P1 | Correspondence table SMT-LIB FP (as Viper `FloatFactory` emits it) to the prover's model, per operator, with partial cases (`fp.to_real`, `fp.to_ubv`, `fp.min/max` of zeros, NaN bits) | BTRW15; Isabelle model as a checklist; `BinarySingleNaN` or FloatLib | D1 to D2 for the table and differential tests | few operators | F1 |
| F3 | P3 | A machine-checked proof of F2 (define SMT-LIB's semantics in the chosen prover and prove equality) | port of the Isabelle construction | D3 | every operator and conversion; does not cover Z3's implementation | F2 |
| F4 | P1 | Contract-to-twin generator: one source, a Viper axiom and a prover theorem statement, with the translation reviewed | F2; FloatLib or Flocq | D2 | small language, but it is trusted | F2, prover choice |
| F5 | P1 | Statement twin per `vlibm_<name>`: domain, special values, rounding or ulp bound, errno | C Annex F tables; VSTlib `spec_math.v` shape; FloatLib `CorrectlyRounded` | D2 for the statements | tables are written down; edge cases are many | F1, F4 |
| F6 | P2 | Proof per `vlibm_<name>` | CORE-MATH/CRlibm algorithms, CoqInterval, Gappa, or FloatLib | D2 per easy function (sqrt, fabs, rounding ops); D4 for correctly rounded transcendental binary64 | hard cases of the Table Maker's Dilemma | F5 |
| F7 | P3 | binary80 model with x87 encodings, if `long double` is accepted | Flocq generic format; SoftFloat extF80 as oracle | D3 | explicit integer bit, pseudo-values, no SMT sort of that layout [inferred: an `(_ FloatingPoint 15 64)` value model exists, the 80-bit representation does not] | F1 |
| L1 | P1 | Written formal spec of each `<string.h>` function the C library has contracts for, checked against the contract | ACSL by Example and VerKer as readings (MIT, GPL); VST strlib | D2 | about twenty functions, known shapes; no single reference covers all | byte-array and string predicates |
| L2 | P1 | Allocator contract (`malloc`, `calloc`, `realloc`, `free`, `aligned_alloc`): failure, size 0, alignment, freshness, uninitialised bytes | VSTlib `spec_malloc`; CompCert | D2 | `realloc` and size 0 are where sources differ | memory model |
| L3 | P2 | `qsort`, `bsearch` (comparator as a mathematical total preorder), permutation and sortedness | Mathlib / stdpp multisets | D2 to D3 | comparator function pointers | function-pointer contracts |
| L4 | P2 | `strtol` family grammar, overflow, `endptr`, errno | none found | D2 | must be written from the C text | F1's errno |
| L5 | P3 | `<ctype.h>` (C locale), `<stdbit.h>` | tables; Lean/SMT bit-vector ops | D1 | finite and exhaustively testable | none |
| L6 | P3 | `printf`/`scanf` format semantics | none found | D3 | large grammar, variadics, locale, floats | L4, F1 |
| L7 | P2 | C++ container and smart-pointer specs (vector, unique_ptr, string, optional) as reference | brick-libcpp as ideas (licence unclear); verify-rust-std designs | D3 | iterator invalidation and exceptions | C++ semantics, ownership model |
| L8 | P3 | Proofs that the reference specs are met by a reference implementation in a prover | VST | D4 | a second verification of the library | L1, L2 |
| A1 | P1 | Executable model per builtin and intrinsic in the trusted list, tested against the CPU | Lean BitVec or SMT; CompCert `Builtins0`; sail-x86 | D1 per family; D2 for SIMD sets | mechanical, testable | none |
| A2 | P1 | ABI statement: argument, return and callee-saved registers (integer and SSE, MXCSR control bits, direction flag), stack alignment, red zone, struct classification as far as used | s2n-bignum predicates; psABI | D1 to D2 integer and pointer only; D3 with aggregate classification | classification of aggregates is the intricate part | none |
| A3 | P1 | Instruction table (state, flags incl. undefined ones, memory, faults) for the used subset, checked against sail-x86 | sail-x86 (SMT via Isla), s2n-bignum, CPU | D2 for bignum integer set; D3 with SIMD | undefined flags and partial registers | A-model choice |
| A4 | P2 | Automated check "table row equals Sail instruction" (SMT) rather than review | sail-x86's `verify/` pipeline design | D2 | Isla setup exists in that repository | A3 |
| A5 | P2 | GNU asm template and constraint semantics: substitution, modifiers, constraint letters, early clobber, ties, clobbers, `memory`, volatile | GCC manual; the Lean interface semantics; RUSTInA's checks | D3 (the fragment accepted); D4 (all of it) | specified only in prose and compiler source | A2, A3 |
| A6 | P2 | Leakage model: what an observer sees (branch targets, addresses) and which instructions have data-dependent time | s2n-bignum events; Vale `Leakage_s`; CompCert CT | D2 to state; D3 to relate to the verifier's encoding | the hardware claim (Intel DOIT list [memory]) stays trusted | A3 |
| A7 | P3 | Soundness of the verifier's relational encoding for constant time | ct-verif's product construction | D3 | a proof about the encoder | A6 |
| A8 | P3 | Proof that the lifting of assembly to the verifier's IR preserves the model's semantics | Vale's and Vx86's designs; Islaris | D4 | a verified translator | A3, A5 |

Confirmed or refuted from the task's examples: all are gaps. Partial exceptions: SMT-LIB correspondence (Isabelle
only), statement twins for `math.h` (VSTlib has axiomatized ulp contracts in Rocq, not correctly-rounded ones), ABI
(several partial statements), inline asm (interface semantics only), leakage (adoptable definitions exist).

## 5. Recommended reference per item, and executable oracles

| Item | State or test against | Executable oracle (cheaper than proof) |
|---|---|---|
| IEEE basic ops | the SMT-LIB definition (BTRW15) as the verifier's side; Flocq `BinarySingleNaN` or FloatLib as the prover side | TestFloat vectors against Z3, the prover model and the CPU: one harness gives the three-way check |
| C float semantics | CompCert's fixed points | g++ and clang with `-ffp-contract=off`, `fesetround` absent; compare runs |
| `vlibm` functions | correctly rounded result | CORE-MATH (exhaustive for binary32; its worst-case inputs for binary64), MPFR |
| errno, special values | C Annex F tables | host libm only for cases the standard fixes |
| string, stdlib | the C standard text, written once per function, cross-read with ACSL by Example and VerKer | the host libc under sanitizers, property tests of each contract |
| allocator | VSTlib `spec_malloc` | the host allocator, ASan |
| C++ library | the C++ standard text; brick-libcpp for comparison | libstdc++ and libc++ with hardening |
| builtins and intrinsics | Intel SDM, mirrored in Lean or SMT bit-vectors | the CPU itself (exhaustive for 8 and 16 bit, random and edge values above) |
| instruction table | sail-x86 (broadest, MIT), with s2n-bignum as a second model | the CPU; a Sail-generated emulator |
| ABI | System V psABI; s2n-bignum's register sets | compile probe calls with g++ and clang and poison registers |
| inline asm operands | GCC manual | compile every allowed allocation with g++ and clang and run |
| leakage | s2n-bignum-style event list | dynamic tools (ctgrind, dudect [memory]) as a smoke test only |

Licence handling for the private folder: record that GPL-3.0 (VerKer), LGPL (Flocq, Frama-C, VCFloat), CeCILL-C and the
INRIA non-commercial files may be kept for reference; none should be copied into the Apache-2.0 verifier or its
libraries. The non-commercial files are the most restrictive [inferred, not legal advice].

## 6. To confirm by building or reading further

1. Whether Z3 4.16 agrees with TestFloat on the operators `FloatFactory` emits, and whether Silicon accepts
   `fp.to_real` with a `Real` sort.
2. sail-x86: generate its Lean and Rocq output (not stated as supported in the paper's pages read); test its `mulx`,
   `adcx`, `adox` against the CPU; read its sections on validation and limitations (only pages 1-2 were read).
3. The x86isa snapshot's apparent lack of `bsf`, `bsr`, `mulx`, `adcx`, `adox`: check against current ACL2 x86isa.
4. brick-libcpp's licence per file, and which specs are assumed.
5. CORE-MATH's licence, format coverage and whether any function has a machine-checked proof (its site did not answer).
6. The Flocq, CoqInterval and Gappa sources and activity (Inria GitLab not readable by tools today).
7. VSTlib `spec_math.v`: errno, special values, and the `.xlsx` of math errors beside it.
8. The Isabelle SMT-LIB theory files themselves, as the checklist for F2.
9. The claimed Lean `expf` proof ("VerifiedLibc"): locate the repository before relying on it.
10. Whether any of CompCertM or DimSum's artifacts states an ABI small enough to port (licences unread).
