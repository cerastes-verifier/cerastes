# Flocq against FloatLib, and Rocq against Lean 4 for everything

Written 2026-12-27 by the main session, after the owner chose Rocq and then asked: "What are the limits of Flocq vs
FloatLib? Would we be better doing everything in lean since that seems to be where the future of development is
headed anyway?"

**Outcome (owner, 2026-12-27, after reading the answer below):** "Let's switch to lean then. Ultimately I think we
should publicly have these theorems along side cerastes so everything has to be conforming to our licenses anyway."
The README is rewritten for both. The licence decision changes two things in this file: `FloatSpec` (a port of
LGPL Flocq, labelled Apache-2.0) and `Certora/clean` (CompCert's licence) are not sources we can build on, and the
Viper core of Z0 is written from the papers, not ported from the MPL-2.0 Isabelle files (README section 1).

**Sources read today, through the GitHub API only (nothing built or run):**
- Flocq as CompCert bundles it (`AbsInt/CompCert`, `flocq/`): the file lists of `Core`, `Calc`, `Prop`, `IEEE754`;
  `IEEE754/Binary.v` (1,450 lines) and `BinarySingleNaN.v` (3,831 lines), by grep. The upstream distribution has
  more than CompCert bundles (the legacy `Pff` theory, a link to Rocq's primitive floats) [from memory].
- FloatLib (`lean-dojo/FloatLib`): `README.md` (408 lines, whole), `TRUST.md` (whole), `lean-toolchain`, repository
  facts. Not read: its chapter 15 ("limitations and known issues", on the documentation site), its sources.
- READMEs and repository facts of `kim-em/lean-hardware-float`, `kim-em/lean-verified-c-compiler`,
  `OathTech/cerberus-lean`, `Certora/clean`, `Beneficial-AI-Foundation/FloatSpec`, `leanprover-community/iris-lean`;
  repository facts of `kim-em/lean-verified-asm`, `kim-em/lean-c-frontend`, `kim-em/kraken`; the header of BRiCk's
  `model/opsem/machine.v`.

Marks: [read] as above; [report NN] from the agents' reports; [from memory]; [inferred] my judgement.

## 1. Flocq against FloatLib, by what cerastes needs

| Need | Flocq (Rocq) | FloatLib (Lean 4) |
|---|---|---|
| IEEE basic operations | `+ - * /`, `sqrt`, `fma`, `nearbyint`, `trunc`, `frexp`, `ldexp`, `succ`, `pred`, `ulp`, `abs`, `opp`, comparison [read: the `B*` definitions]. No remainder, no minimum or maximum in the files read | "nearly all IEEE 754-2019 operations on binary and decimal formats", with an operation table that maps clause 5 and clause 9 and marks the gaps by format [read] |
| Rounding | five modes (`mode_NE`, `ZR`, `DN`, `UP`, `NA`) [read] | five directions [read] |
| **Exception flags** | **none**: no occurrence of "inexact", "exception" or "status flag" in `Binary.v` or `BinarySingleNaN.v` [read] | modelled, returned with each result; TestFloat comparisons match "on values and exception flags" [read]. Clause 8's alternate exception handling is not implemented [read] |
| NaN | payloads (`Binary.v`) and a single NaN (`BinarySingleNaN.v`) [read] | NaNs with payload operations [read] |
| Formats | any radix and precision at the level of reals (`FLX`, `FLT`, `FTZ`, `FIX`); the IEEE layer is binary only (`Binary`, `BinarySingleNaN`, `Bits`) [read] | binary16/32/64/128, bfloat16, decimal32/64/128 in BID and DPD, posits, FP8/6/4, fixed point after TR 18037 [read] |
| **Elementary functions** | **none**. `exp`, `log` and the rest exist only as real functions in Rocq's libraries; a float function is proved by hand with CoqInterval and Gappa [read: file list; report 05] | every function of IEEE 754 clause 9.2 "with exception flags", each directed result "the real function rounded once in any of the five IEEE rounding directions", for "finite inputs in the theorem's domain with a nonzero real result" [read] |
| Special functions | nothing known [from memory] | enclosure and error bounds for Gaussian tails and quantiles, gamma and beta, Hurwitz zeta, Bessel, log-sum-exp [read] |
| Complex | — | arithmetic with error bounds; `mulAnnexG` and `divAnnexG` "are C's `*` and `/`" after C23 G.5.2; complex elementary functions correctly rounded by component away from the poles [read] |
| Error analysis | theory in `Prop` (Sterbenz, the error of `+`, `*`, `/`, `sqrt`, double rounding, round to odd) [read]; automation in separate tools: Gappa, CoqInterval, VCFloat2, LAProof [report 05] | the `roundoff` tactic (forward, backward, closed-form, mixed precision, loops over arrays), `interval` (subdivision, affine arithmetic, polynomial and Chebyshev bounds), Rump's and Jeannerod and Rump's bounds [read] |
| Proof by computation | computes inside Rocq on integers; hardware floats through the primitive-float link [from memory] | `float_decide` in the kernel: 72 to 141 microseconds per binary64 operation [read] |
| `long double` (x87) | expressible by the generic formats; no ready encoding [report 05] | not in FloatLib (its TestFloat campaigns cover binary16/32/64/128 [read]); an adapter to `kim-em/lean-hardware-float`, which models "the x87 80-bit format with its control word" as `long double` under the System V ABI, and SSE/SSE2/FMA3 with MXCSR [read]. That repository was created on 2026-12-12 |
| Link to a C semantics | CompCert's `Floats.v`, VST, VSTlib's `spec_math.v` [report 05] | none: C names for operations, "a value model, without C memory or errno mutation" [references.md §1, read 2026-12-04] |
| Link to SMT-LIB FP | none found | none found |
| Validation against other implementations | through its users (CompCert); no vector campaign known [from memory] | 127,741,704 TestFloat level-1 vectors; MPFR, decimal, posit comparisons; four bugs found in MPFX [read] |
| Trust | Rocq's kernel | Lean's kernel and the three standard axioms; no `native_decide` in library proofs; `TRUST.md` lists the rest [read] |
| Age | since 2010; release 4.2.2 of 2026-02-19 [report 05] | repository created 2026-09-14; 51 commits; two contributors; Lean v4.37.0 today (v4.36.0 on 2026-12-04) [read] |
| Licence | LGPL-3.0-or-later [read: file header] | MIT [read] |

## 2. What each one's limits mean for cerastes

**Flocq's limits.**
1. **No flags.** `errno` and `fenv` behaviour in a `vlibm_<name>` contract derive from the IEEE exceptions; with
   Flocq we would define and prove the flags ourselves.
2. **No elementary functions.** Every `vlibm` twin starts from nothing but real analysis: the specification
   ("the real function rounded once") is easy to state over Flocq's `round`, but there is no library of proved
   functions or of the machinery around them. This is why N6 was D4.
3. **Binary only at the IEEE level, no x87 encoding.**
4. Its strength is the opposite of its limits: fifteen years, a small core, and every Rocq development about C
   floats stands on it.

**FloatLib's limits.**
1. **Young.** Three and a half months, two contributors. Its authors say so: "full conformance isn't proved
   (`is754version2019` is still `false`), some special cases of the clause 9.2 functions are definitions without a
   theorem", and "there are also a few extreme cases we know about and will fix later" [read].
2. **Its correctly rounded theorems are about its own Lean algorithms**, not about C code, and hold on a stated
   domain (finite inputs, nonzero real result). A `vlibm` function written in C still has to be verified by
   cerastes; FloatLib gives the specification and the mathematics.
3. **Its fast kernels are unproved:** "General error bounds for these kernels remain unproved", and "sine and
   cosine can return an invalid result if they run out of argument-reduction budget" [read].
4. **A proof shows agreement with the specification, not that the specification is the standard:** "they do not
   by themselves establish that the specifications capture the intended external standards" [read]. Hence its
   test campaigns, and hence our N2 harness either way.
5. **No C side:** no `errno`, no `fenv` state, no memory.
6. **It moves:** one Lean version in three weeks; Mathlib underneath it moves monthly.

## 3. Beyond floats: what Lean has today, and what only Rocq has

What the survey and today's reading found in Lean 4, with dates, because almost all of it is new:

| For | In Lean 4 | State |
|---|---|---|
| C, executable | `OathTech/cerberus-lean`: Cerberus's semantics generated from the same Lem model into Lean, tested differentially against the OCaml one | "a research prototype. Expect bugs"; developed "primarily by AI agents" under Mike Dodds's direction and review [read] |
| Clight | `Certora/clean`: "an experimental fork" of CompCert 3.17 with a `-lean` back end for `clightgen` and a Lean formalization of Clight [read] | 2026-08; CompCert's licence |
| A C compiler, front end to assembly | `kim-em/lean-verified-c-compiler` ("a verified optimising compiler from C to x86-64 Linux", milestone 3 in progress), with `lean-c-frontend` (C11), `lean-verified-asm`, `kraken` (instruction-set semantics) and `lean-hardware-float` [read] | all created 2026-12-12; Apache-2.0 (kraken MIT) |
| C++ | BRiCk's operational model was **written in Lean first**: `machine.v` begins "This file is a port to Rocq of the operational semantics of `SkyLabsAI/brick-lean`" [read]. That repository is not public | — |
| Flocq | `Beneficial-AI-Foundation/FloatSpec`, a port | README: no active `sorry` (a syntactic check) [read]; Apache-2.0 |
| Separation logic | `leanprover-community/iris-lean` | active (pushed 2026-12-24), partial [read] |
| x86-64 | Sail's Lean back end [report 05]; `kraken` | recent |
| RefinedC | `OathTech/refinedc-lean` | "pre-alpha", 239 of 296 theorems [report 02] |
| A verifier's back end | Vermilion (for Verus) [references.md §1] | prototype |

What only Rocq has: a public C++ semantics (BRiCk); the mature C semantics (CompCert, Caesium) and VST with its
library specifications; Flocq's tools; Iris in full.

**So the owner's sense of the direction is borne out by what we read**: in the last six months Cerberus, Clight,
RefinedC, Flocq and a whole compiler stack were ported to or started in Lean, mostly with AI agents, and BRiCk's
own authors wrote their newest part in Lean. **And the caveat is equally plain:** every one of those is a prototype
or weeks old. Today's mature references are in Rocq; the Lean ones are where the work is going.

## 4. Effect on the list (the README has since been reorganized by component: the IDs below are its pieces, in its sections 3 to 5)

| Items | Rocq | Lean 4 |
|---|---|---|
| P0; E1 to E5 | no prover | no prover |
| T1, T3 to T6 | the same work | the same work |
| T2, A1, A3 (bit-level identities) | CompCert's `Integers.v`, or an SMT solver outside | `BitVec` with `bv_decide` inside the prover (it trusts compiled checking: one more axiom [from memory], which FloatLib's own policy refuses in library proofs; we would set ours) |
| R1 (VIR semantics, run against compiled C) | an interpreter, extracted to OCaml | the interpreter is the program: Lean compiles it |
| R3 (the block model simulates C's memory) | **imports CompCert's `Memory.v`** | we write a block-and-offset memory or start from a young port: more work, weeks not months [inferred] |
| R2, R4 to R10, L1, L2; G1 to G7; X1 to X3 | statements; the references are read | the same: statements beside the Rocq texts, which are read in either case |
| Proofs against BRiCk's own C++ semantics | **possible only here** | not possible while `brick-lean` is private |
| N1 to N7 (floats) | Flocq: no flags, no functions, no x87; N6 is D4 from nothing | FloatLib: flags, every clause 9.2 function, special functions, `roundoff`, `interval`; x87 and MXCSR through `lean-hardware-float` |
| A2 to A6 (assembly) | Sail's Rocq export; CompCert's assembly and convention files are non-commercial only | Sail's Lean back end; `kraken`, `lean-verified-asm` and the extended-asm interface semantics, Apache-2.0 and MIT, two weeks old |
| Z0 (a Viper core) | a port from Isabelle | the same port |

The Rocq recommendation I gave rested on importing the source-side semantics. Reading the list again, **only R3
imports it before P5**; everything else states rules beside it. I over-weighted that.

## 5. The risks of Lean

1. **Every dependency but Mathlib is young.** Limit the hard dependencies to Mathlib and FloatLib; read the rest.
   If FloatLib stalled, FloatSpec (Flocq's port) is the fallback for the basic theory.
2. **Churn.** A Lean proof base is bumped every month or pinned and left behind. The `kim-em` repositories keep up
   with an AI agent that bumps them at every release.
3. **No public C++ semantics in Lean.** M7's statements are written beside BRiCk's Rocq text; proofs against
   BRiCk itself are out of reach.
4. **A young reference is a weaker oracle.** This does not touch E2: the executable oracles are Cerberus in OCaml
   and CompCert's interpreter, whichever prover holds the proofs.

## 6. Recommendation [inferred]

**Lean 4 for everything**, unless proofs against BRiCk's own semantics are wanted before P5.

1. The prover earns its place where Z3 cannot follow, and that is floating point: FloatLib has the flags, the
   correctly rounded functions, the special functions and the error tactics that Flocq lacks, and `vlibm` is where
   they are needed.
2. One prover, where Rocq would in practice have become Rocq and Lean (question 632's two candidates).
3. The list imports almost nothing from Rocq before its last tier (section 4).
4. The direction (section 3), with its caveat.
5. The semantics we write must also run (R1); in Lean it is one artifact.

The first week would be: T1 and T3 in Lean; build FloatLib with the hardware-float adapter; state one `vlibm` twin
(`sqrt`) and repair `real_ceiling`. If that goes badly, nothing has been lost: nothing is written in Rocq yet.
