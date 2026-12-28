# Formalizations below the source language: Viper, its back ends, front-end soundness, SMT trust

Research report, 2026-12-27. Markers: **[read: X]** read today; **[memory]** from training, not confirmed;
**[inferred]** my judgement. "Artifact files" means the Zenodo archives, downloaded and grepped, never built.

Difficulty: **D1** days; **D2** 1 to 4 weeks; **D3** 1 to 3 months; **D4** more than 3 months or research-level.
The D values are all [inferred] and assume someone already fluent in the prover. Add a learning cost otherwise.

## 0. Headlines

1. The best starting point is the Isabelle/HOL Viper formalisation of Dardinier and coauthors
   (POPL 2025, PLDI 2024, later `viper-roots`), MPL-2.0. No Rocq or Lean semantics of Viper was found.
2. Its **verified symbolic execution covers a very small fragment**: field permissions, `inhale`, `exhale`,
   `if`, sequence, assignment, `havoc`. It rejects calls, loops, `fold`, `unfold`, `package`, `apply`, labels,
   `old`, `perm`, functions, `unfolding`, quantifiers, predicate instances and wands
   [read: artifact `SymEx/SymbolicExecDef.thy` of the thesis artifact, "Not supported ..." cases]. "Silicon's
   back end has been proved sound" would be false for this project's programs.
3. It is also a re-implementation inside Isabelle that follows Silicon's design, **not a proof about the Scala
   code** [read: arXiv 2407.20002 section 4.1].
4. Quantified permissions, `forperm`, the termination plugin, `goto` and back-end types have **no mechanised
   semantics found**.
5. Silicon has open unsoundness reports in features this project uses (section 2, "Testing").

## 1. Sources read today, and what was not read

Read:
- arXiv 2407.20002 (POPL 2025, extended version): front matter, sections 3.1, 3.2, 4, 5, related work.
- arXiv 2404.03614 (PLDI 2024, extended version): subset, implementation, evaluation, related work (grep and
  excerpts).
- Zenodo 13938950 (`mechanization.zip`), 10802176 (`artifact.tar.gz`, `viper_proof_gen.tar.gz`, README),
  17120271 (thesis artifact), 22228778 (OOPSLA 2026 artifact): records, licences, file lists, selected `.thy`.
- Dardinier's thesis: contents only. dardinier.me publication list.
- arXiv 2603.20001 (state encodings): abstract, introduction, grep. arXiv 2311.07559 (Zimmerman et al.): abstract,
  section 2, grep. arXiv 2607.15383 (Torek et al.): abstract, grep.
- arXiv 2601.13727 (Foundational VeriFast): abstract. Xiao's MSc thesis: title page and contents.
- GitHub facts via `gh api`; Silicon issues 1045, 1046, 1016, 1039, 656, 573 (first 500 characters).
- AFP author page and licence lines; cvc5 Alethe documentation page; lean-smt README page; XDsmith (ISSTA 2022)
  abstract; Donaldson, "From Formal Methods to Fuzzing and Back" (grep).
- `internal/notes/references.md` sections 1, 7, 8; the pinned Silicon tree (plugin and decider file names; HEAD
  `6b540aa`, dated 2026-08-27).

Not read (claims about these are [memory]): Schwerhoff's thesis; the VMCAI 2016 overview paper; the CAV 2016
quantified-permissions paper; Parkinson and Summers; Heule et al. (ECOOP 2013); the CAV 2021 Boogie paper;
Parthasarathy's PhD thesis (not searched for); the inlining paper; VST, CakeML, Melocoton, Frama-C WP.
Nothing was built or checked with Isabelle, so "proved" means "the authors' theorem, present in the files".

## 2. Catalogue

### 2.1 Mechanised or per-run work on Viper and Boogie

| Name | What it formalises | Tool | Level | Licence | Where | Activity | Status |
|---|---|---|---|---|---|---|---|
| Dardinier, Sammler, Parthasarathy, Summers, Müller, "Formal Foundations for Translational SL Verifiers" (POPL 2025) | CoreIVL (operational + axiomatic semantics, proved equivalent); ViperCore instance; soundness of a symbolic execution and of the VCG semantics against it; a sound front end from a toy parallel language (ParImp) | Isabelle/HOL 2024 | mechanised | MPL-2.0 [read: Zenodo record, `LICENSE`] | zenodo.org/records/13938950, arXiv 2407.20002 | artifact 2024-10 | CONFIRMED |
| `viperproject/viper-roots` | The living repository of the above and of PLDI 2024, plus `fixed-point/` (predicates) | Isabelle/HOL | mechanised | MPL-2.0 [read: gh] | github.com/viperproject/viper-roots | 7 stars; pushed 2026-05-27; newest default-branch commit seen 2025-01-29 | CONFIRMED |
| Parthasarathy, Dardinier, Bonneau, Müller, Summers, "Towards Trustworthy Automated Program Verifiers" (PLDI 2024) | Per-run proof that the Viper-to-Boogie (Carbon) translation is sound, for a subset without loops, predicates, wands, iterated conjunctions, functions, domains [read: paper section 2] | Isabelle/HOL; instrumented Carbon | per-run certificate | MPL-2.0 [read: Zenodo record; bundled `LICENSE` files] | zenodo.org/records/10802176, arXiv 2404.03614 | artifact 2024-03 | CONFIRMED |
| Parthasarathy, Müller, Summers, "Formally Validating a Practical VC Generator" (CAV 2021) | Per-run certificates for Boogie's VC generation | Isabelle/HOL | per-run certificate | `foundational-boogie` files MPL-2.0 [read: bundled `License.txt`] | cs.ubc.ca/~alexsumm/papers/ParthasarathyMuellerSummers21.pdf | | partly |
| Dardinier thesis artifact, "Formal Foundations for Automated Deductive Verifiers" (2025) | Consolidates CoreIVL, ViperCore, SymEx, VCG, front end, fractional resources, package logic | Isabelle 2025 | mechanised | MPL-2.0 [read] | zenodo.org/records/17120271; dardinier.me/papers/PhD_thesis.pdf | 2025-09 | CONFIRMED. **Best single download** |
| "Sound Automation of Magic Wands" (CAV 2022) | Package logic: what a sound `package` algorithm may do | Isabelle/HOL | mechanised | AFP: BSD [read]; Zenodo VM: CC BY 4.0 [read] | isa-afp.org/entries/Package_logic.html; zenodo 6525310 | | CONFIRMED |
| Combinable wands (AFP, 2022) | A restricted wand that combines fractions | Isabelle/HOL | mechanised | AFP: BSD [read] | isa-afp.org/entries/Combinable_Wands.html | | CONFIRMED |
| "Fractional Resources in Unbounded Separation Logic" (OOPSLA 2022) | Fractions of predicates and wands, recursive definitions by fixed points | Isabelle/HOL | mechanised | AFP: BSD [read]; Zenodo: CC BY 4.0 [read] | isa-afp.org/entries/Separation_Logic_Unbounded.html; zenodo 7072457 | | CONFIRMED |
| "Verification-Preserving Inlining" (OOPSLA 2023) | Inlining in a parametric IVL | Isabelle/HOL | mechanised [read: dardinier.me says so] | MPL-2.0 (Zenodo) [read] | zenodo 7711788 (8 GB VM) | | partly |
| Ling, Dardinier, Arlt, Müller, "Sound State Encodings in Translational SL Verifiers" (OOPSLA 2026) | Front-end soundness when source and IVL **state models differ**; a condition "backward satisfiability"; three encodings into Viper | Isabelle 2025 | mechanised | MPL-2.0 [read] | arXiv 2603.20001; zenodo 22228778 | artifact 2026-09 | CONFIRMED. **Closest model for a C encoder** |
| Xiao, "A Semantics for Predicates in Automated SL Verifiers" (MSc, ETH, 2024) | Predicates with a nested permission mask; `inhale`, `exhale`, `fold`, `unfold`; forward simulation | Isabelle [search summary only] | mechanised? | not found | ethz.ch/.../Theses/Yushuo_Xiao_MA_Report.pdf | 2024-10 | partly |

### 2.2 Paper-only formalisations

| Name | What it formalises | Level | Licence | URL | Status |
|---|---|---|---|---|---|
| Zimmerman, DiVincenzo, Aldrich, "Sound Gradual Verification with Symbolic Execution" (POPL 2024) | Silicon-style symbolic execution for a core subset (methods, loops, recursive predicates, `fold`/`unfold`; no arrays, no quantifiers), sound against a run-time semantics; found a bug in Gradual C0 [read: arXiv 2311.07559] | paper (the POPL 2025 related work and PLDI 2024 both say not mechanised) | arXiv | arxiv.org/abs/2311.07559 | CONFIRMED |
| Torek, Nguyen, Gupta, DiVincenzo, Aldrich, "Gradually Verifying Unfolding Expressions & Pure Functions" (2026) | Adds `unfolding` and heap-dependent pure functions to that system; says the results apply to Silicon-style verifiers [read: arXiv 2607.15383 abstract] | paper | arXiv | arxiv.org/abs/2607.15383 | CONFIRMED. The only soundness proof found for functions under symbolic execution |
| Schwerhoff, "Advancing Automated, Permission-Based Program Verification Using Symbolic Execution" (PhD, ETH) | The design of Silicon: chunks, consolidation, quantified permissions, wands, joining | paper | not checked | ETH research collection | from memory |
| Müller, Schwerhoff, Summers, "Viper" (VMCAI 2016) | Overview of the language | informal | | | from memory |
| Müller, Schwerhoff, Summers, "Automatic Verification of Iterated Separating Conjunctions" (CAV 2016) | Quantified permissions, inverse functions, triggers | paper; no soundness mechanisation found | arXiv 1603.00649 | | from memory (existence seen in a search) |
| Parkinson, Summers, "The Relationship Between Separation Logic and Implicit Dynamic Frames" (ESOP 2011; LMCS 2012) | IDF and separation logic in one total-heap model | paper. POPL 2025's IDF algebra covers the same need, mechanised | LMCS is open access | | from memory |
| Heule, Kassios, Müller, Summers (ECOOP 2013) | Encoding of abstract predicates and heap-dependent functions for VC generation | paper | | | from memory |
| Viper termination plugin | Termination measures for methods, functions, predicates-as-measures | no formalisation found | MPL-2.0 (Silver) | in the pinned Silver, `plugin/standard/termination` [read] | from memory for the theory |

### 2.3 Front ends: is any proved sound?

| Front end | Soundness of the encoding | Licence [read today] | Activity |
|---|---|---|---|
| POPL 2025 ParImp | **mechanised**, about 5,700 lines of theory for the front-end folder [read: `wc`] | MPL-2.0 | |
| OOPSLA 2026 encodings | **mechanised**, three encodings inspired by real front ends, not the tools themselves | MPL-2.0 | |
| Prusti | none found for the implementation | MPL-2.0 with exceptions [read: `LICENSE`] | pushed 2026-12-21, 1865 stars |
| Gobra | none found | MPL-2.0 with exceptions [read] | pushed 2026-12-25, 294 stars |
| Nagini | none found | MPL-2.0 [read: gh] | pushed 2026-12-25 |
| VerCors | none found for the whole translation | MPL-2.0 [read] | pushed 2026-12-27 |
| Voila | paper (proof sketches) [read: POPL 2025 related work, Wolf et al. 2022] | MPL-2.0 with public-domain folders [read] | pushed 2022-04 |
| Gradual C0 (`gvc0`) | paper (Zimmerman; above) | MIT [read] | pushed 2026-12-18 |

The OOPSLA 2026 paper states that violations of its requirements underlie previously reported soundness bugs in
Prusti, Nagini and VerCors [read: arXiv 2603.20001 introduction].

### 2.4 Verified translational verifiers elsewhere (models)

| Name | Level | Status |
|---|---|---|
| **Jacobs, "Foundational VeriFast" (2026)**: VeriFast records hints from its symbolic execution; a Rocq script replays the run against an axiomatic semantics of Rust | per-run certificate, Rocq; "early result"; arXiv under CC BY 4.0 [read] | CONFIRMED (abstract). **The most relevant alternative design** |
| Herms: C to a Why3-like IVL, proved in Coq and extracted | mechanised [read: PLDI 2024 related work] | partly |
| Backes et al.: Dminor to the Bemol IVL in Coq | mechanised, not tied to the implementation [read: same] | partly |
| Cohen and Johnson-Freyd (2024): formal semantics for Why3's logic | cited by POPL 2025 [read] | partly |
| Lööw et al. (OOPSLA 2025): memory-model-parametric compositional symbolic execution (Gillian family) in Rocq | mechanised, with stated holes [search summary, arXiv 2508.15576] | partly |
| VST (foundational, not translational); Frama-C WP; CakeML; Melocoton | | from memory |

### 2.5 SMT trust

| Tool | What it gives | Theories | Licence | Status |
|---|---|---|---|---|
| Z3 (pinned 4.16.0 [read: project notes]) | Can emit proofs; Isabelle's `smt` method replays them [memory] | floating-point proof checking: none found | MIT [read] | partly |
| SMTCoq | Rocq checker for solver certificates | [memory: EUF, linear integers, bit vectors, arrays; no FP] | CeCILL-C [read] | active, pushed 2026-12-25 |
| lean-smt | Replays cvc5 proofs in Lean; unreplayed steps remain as goals | UF, linear integer/real arithmetic, quantifiers; bit vectors experimental [read: README] | Apache-2.0 [read] | active |
| Carcara | Independent Alethe proof checker (Rust) | follows Alethe [memory] | Apache-2.0 [read] | active |
| cvc5 | Alethe output: EUF, linear arithmetic, bit vectors, parts of strings; FP not listed [read: docs] | | modified BSD [read: `COPYING`] | active |
| Silicon with cvc5 | The pinned Silicon has `Cvc5ProverStdIO` and `--cvc5Exe` [read: source] | how complete it is: not checked | MPL-2.0 | partly |

No route was found to **checked** proofs for quantifiers plus arithmetic plus floating point together.

### 2.6 Testing instead of proving

| Work | What it did / recommends | Status |
|---|---|---|
| Irfan et al., XDsmith, "Testing Dafny" (ISSTA 2022) | Random programs with **known** verification outcome, plus differential testing; 31 confirmed bugs across verifier and compilers [read: abstract]; 3 soundness + 8 precision in the verifier [search summary] | CONFIRMED / partly |
| Donaldson, "From Formal Methods to Fuzzing and Back" (FSTTCS 2026) | Survey; metamorphic oracles | partly (grep) |
| Nauta, Gerhold, Huisman, "Crash-free Deductive Verifiers" (2026) | Fuzzing VerCors for crashes, also applied to Viper and others [search summary, arXiv 2604.19448] | partly |
| Silicon's issue tracker | 18 issues labelled `unsoundness`, 84 mentioning "unsound" (all states) [read: gh search] | CONFIRMED |

Open reports that touch this project's features [read: GitHub, titles and first lines; not reproduced]:
- #1045 (2026-12-23): a function's postcondition can be used to prove itself.
- #1046 (2026-12-23): `wildcard` assumed smaller than infinitely many amounts (quantified permissions).
- #1039 (2026-11-28): snapshot maps in functions unconditionally defined (functions + predicates + quantifiers).
- #1016 (2026-10-05): guarded function call inside a wand evaluated without its guard.
- #656, #573: `old` inside wands in postconditions; unsound package footprint.

**Checking which of these reach the emitted program shapes at the pinned commit is D1 and should be first.**

## 3. Coverage matrix

Columns: **Core** = CoreIVL/ViperCore operational semantics; **SE** = its verified symbolic execution;
**VCG** = total-heap semantics of `viper-total-heaps` (basis of the Boogie certificates);
**Cert** = what PLDI 2024 actually certifies per run; **W/F** = package logic and unbounded SL;
**Paper** = Zimmerman + Torek (Silicon-style, on paper).
Y / P (partly) / N / ? (not determined). Read from the artifacts unless noted.

| # | Feature | Core | SE | VCG | Cert | W/F | Paper |
|---|---|---|---|---|---|---|---|
| 1a | method calls with pre/post | P (to be desugared to exhale/havoc/inhale) | N | Y | Y | N | Y |
| 1b | loops with invariants | P (desugared by the front end) | N | **N** (rules commented out) | N | N | Y |
| 1c | labelled `old`, labels | N | N | Y | ? | N | ? |
| 1d | `goto` | N | N | N | N | N | N |
| 2 | fields, `acc`, fractions, self-framing | Y | Y | Y | Y | Y | Y (fractions: ?; Gradual C0 has none [memory]) |
| 3 | predicates, `fold`/`unfold`/`unfolding` | **N** (`compile` maps `fold`/`unfold` to `Skip`) | N | P (rules exist; `unfolding` too) | N | P (recursive definitions semantically) | Y |
| 4 | quantified permissions | N (syntax has `ForAll`; its meaning is commented out) | N | N | N | N | N |
| 5 | magic wands | P (semantic `--*` in assertions; `package`/`apply` are `Skip`) | N | N | N | Y (package logic; not Silicon's code) | N |
| 6 | heap-dependent functions | N (`FunApp` has no rule) | N | **N** (rule commented out) | N | N | P (Torek) |
| 6b | termination measures | N | N | N | N | N | N |
| 7 | domains, axioms, `Seq`, integers | P (integers; no domains, no `Seq`) | P (integers) | P (abstract values; uninterpreted types) | P | N | N |
| 8a | `perm` | N | N | Y | ? | N | N |
| 8b | `forperm` | N | N | N | N | N | N |
| 8c | exhale modes, `--exhaleMode=2` | P (angelic semantics could justify any footprint choice) | P (abstract `extract`, `consolidate`) | N/A (Carbon) | N/A | N | N |
| 8d | `inhale`/`exhale` statements | Y | Y | Y | Y | N | Y |
| 9 | back-end types (FP) | N | N | N | N | N | N |
| 10 | Silicon: chunks, consolidation, joining | | P (chunks and abstract consolidation; no joining, no QP chunks) | | | | P |
| 11 | Z3 answers | assumed | assumed (Isabelle logic) | assumed | Boogie + SMT assumed | | assumed |

## 4. Gaps: what would have to be stated, on what, how hard

Ordered by priority [inferred]: first what could hide a false "verified" in today's output.

| Pri | Gap | What to state | Build on | D | Depends on |
|---|---|---|---|---|---|
| 1 | Open Silicon unsoundness reports | Which emitted shapes reach #1045, #1046, #1039, #1016, #656, #573 at the pin | the issue reproducers | **D1**: run and compare, no theory | nothing |
| 2 | Domain axioms (row 7) | Every axiom the encoder emits has a model (consistency), and each states only what the C semantics justifies | any prover; the integer and sequence theories; Silicon's sequence axiom files are also trusted | **D1 to D2** per group: ordinary lemmas | a list of emitted axioms (the lint already finds them) |
| 3 | Tagged `inhale`/`assume` | For each tag: the assumed fact is true in every source state at that point | the source semantics of section 5 | **D2** for the audit on paper, D3 mechanised | section 5 |
| 4 | Leak check by `forperm` / `perm` (row 8) | Completeness of the check: if the `forperm` assertion passes, no permission to a leaked object exists, including inside predicates and wand instances | new: IDF state from Core; `perm` rules of VCG | **D3**: nothing mechanised has `forperm`, and it must be stated against Silicon's chunk heap, not the abstract state | predicates and wands (rows 3, 5) |
| 5 | Quantified permissions (row 4) | Semantics of `forall ... ==> acc(...)` as an iterated star with injective receivers; soundness of inhale/exhale; then Silicon's inverse functions, triggers, snapshot maps | semantics: add the `ForAll` case in `Instantiation.thy`; algorithm: CAV 2016, Schwerhoff | semantics **D2**; symbolic-execution algorithm **D4**: no mechanisation to copy | row 2 |
| 6 | Predicates under symbolic execution (row 3) | `fold`/`unfold`/`unfolding` with isorecursive meaning and snapshots; agreement with the least-fixed-point meaning | VCG `fold_rel`; `viper-roots/fixed-point`; Unbounded SL; Zimmerman; Xiao | **D3** for the semantics; **D3 to D4** to add to `sexec` | row 2 |
| 7 | Heap-dependent functions and termination (row 6) | Well-definedness, the function axiom, postconditions only after termination and no self-use; soundness of `decreases` | Torek (paper); Heule et al.; VCG commented rule | functions **D3 to D4** (the self-proof report #1045 shows the subtlety); termination **D3** | rows 3, 6b |
| 8 | Loops, calls, `goto`, labels (row 1) | Loop rule as exhale/havoc/inhale; `goto`-with-invariant; `old[l]` | POPL front-end lemmas "inhale-translation-exhale" and "exhale-havoc-inhale" (both proved); VCG labels | loops and calls **D2**; `goto` into or out of loops **D3** (no semantics anywhere) | row 2 |
| 9 | Wands (row 5) | `package` with a proof script and `apply`; leak of an unapplied wand | package logic (mechanised) for soundness of footprint choice; Silicon's algorithm not connected | **D3**; D4 to verify Silicon's own strategy | rows 2, 3 |
| 10 | Floating point back-end types (row 9) | `FloatFactory` types and operations denote IEEE 754 operations; agreement with the C floating semantics chosen | SMT-LIB FP definition; Isabelle `IEEE_Floating_Point` (BSD [read]); Flocq; FloatLib | **D2** for the denotation; checked solver answers **D4** | source semantics |
| 11 | Symbolic execution engine as run (rows 8c, 10) | The Scala engine refines the semantics | none; per-run certificates instead (Foundational VeriFast design, PLDI 2024 method) | **D4**: proving the Scala implementation itself is not realistic [inferred]; a certifying replay is research-level | rows 3 to 7 |
| 12 | Z3 (row 11) | Answers are correct | cross-check with cvc5; lean-smt / SMTCoq / Alethe for UF + linear arithmetic only | cross-solver run **D1 to D2**; checked proofs **D4** (FP and nonlinear unsupported) | a proof-producing path out of Silicon, none found |

## 5. What "the translation from C to Viper is sound" would say

### 5.1 The statement

Following POPL 2025 (Theorems 8 and 9) plus OOPSLA 2026 for the state mismatch:

> Let `C` be a translation unit of the supported subset with contracts `{P} f {Q}`, and `T(C)` the emitted Viper
> program. If every member of `T(C)` is **correct** in the Viper semantics, then for every function `f` and every C
> state `s` satisfying `P`, no execution of `f` from `s` reaches undefined behaviour, a failed check or a leak,
> and every terminating execution ends in a state satisfying `Q`. With `decreases`, every execution terminates.

The full chain has three separate links, and only the third is this project's alone:

1. `Silicon accepts T(C)` implies `T(C) is correct in the Viper semantics` (back end; rows 3 to 10).
2. `SMT answers are right` (row 11).
3. `T(C) correct` implies `C meets its contracts` (front end).

Link 3 can be proved while links 1 and 2 stay **named assumptions**. That is the honest first theorem.

### 5.2 What must be defined on the source side

- An **operational semantics of the C subset** in which undefined behaviour is an explicit `abort`, with objects,
  blocks, lifetime, padding and whatever evaluation-order freedom C leaves. The choice of semantics is the largest
  decision; see section 6.
- The **meaning of contracts** (`owns`, `old`, ranges) as predicates over C states and fractions.
- Either a **source program logic** with an adequacy theorem (POPL 2025's route: their logic is Vafeiadis-style
  concurrent separation logic, proof "convertible" per statement), or a **direct forward simulation** from C steps
  to Viper states (PLDI 2024's method, big-step).
- An **encoding relation between states**: C blocks and offsets to Viper references and fields. The OOPSLA 2026
  result says this relation should be homomorphic and backward-satisfiable, or exhale/inhale reasoning can be
  unsound [read: abstract and introduction]. Those two conditions are a **cheap checklist to apply on paper now**
  to the block-and-offset, range and predicate encodings (D2), even with no mechanisation.
- The translation `T` itself as a function in the prover. The real `T` is C++ over a commercial front end's IR;
  the proof is about a model of it unless the output is validated per run.

### 5.3 Levels of ambition

| Level | Content | D | Shows | Does not show |
|---|---|---|---|---|
| (0) | Paper rules: each decision record states a lemma "if the emitted code succeeds then the C step is defined and matches"; plus testing (mutants, programs with known outcome, run-time comparison, cvc5 cross-check) | **D2** to start, ongoing | Finds bugs, records the argument | No proof |
| (a) | Each encoding rule as a lemma in a prover: C step on one side, the rule's Viper fragment's Core semantics on the other | **D3** for the framework and first ten rules; **D4** for all | Local correctness of the rule, assuming a frame and state relation | Rule composition, evaluation order between rules, that the C++ code emits that fragment |
| (b1) | Per-run comparison of emitted Viper with a second, small reference encoder | **D3** | Two implementations agree | That either is right |
| (b2) | Per-run certificate: the encoder writes hints, the prover checks `T(C)` correct implies the C triple (PLDI 2024, Foundational VeriFast) | **D4** | Soundness of **this** run, covering the real encoder's output; the encoder need not be verified | Silicon and SMT unless also replayed; programs outside the certified subset |
| (c) | Mechanised theorem for a core subset (integers with checked overflow, locals, pointers to single objects, calls, loops) on CoreIVL | **D3** if the C semantics is small and written for the purpose; **D4** over a full existing C semantics | A real end-to-end front-end theorem for the subset | Anything outside; model-to-code gap |
| (d) | The whole encoder | **D4** (years) | Front-end soundness | Still not Silicon or Z3 |

The cheapest worthwhile proof is (c): CoreIVL already has what that subset needs (field permissions, inhale, exhale,
havoc, if), because loops and calls reduce to exhale-havoc-inhale. The emitted program uses Viper's own `while` and
method calls, so that reduction has to be proved too (D2; the VCG semantics has calls but no loops).

## 6. Which proof assistant, and can the pieces be connected?

**All the Viper-side work found is Isabelle/HOL** (POPL 2025, PLDI 2024, wands, fractions, state encodings, inlining,
the Boogie semantics). Exceptions: Lööw et al. and Foundational VeriFast are Rocq but are not about Viper.
No Rocq or Lean semantics of Viper was found (searched; absence, not proof).

For a project whose C/C++ references are Rocq and whose floating point is Lean 4:

- There is **no practical way to compose theorems** across the three. Proof exchange efforts (Dedukti and similar)
  exist but I know of none that would carry these developments [memory]. So a cross-prover link is a **trusted,
  hand-compared statement**.
- Option A, **stay in Isabelle** for the front-end theorem: reuse ViperCore and CoreIVL; take the source semantics
  from the AFP (`AutoCorres2` with its C parser, `Simpl`, `CoreC++`, `IEEE_Floating_Point`, all BSD [read: AFP
  licence lines]; fitness for this subset not assessed). Rocq and Lean references are then design documents.
  D as in section 5.
- Option B, **restate a Viper core in Rocq** next to a Rocq C semantics: port the IDF algebra, ViperCore and the
  two soundness lemmas needed. **D3** for the core fragment [inferred], after which every later Viper feature is
  also yours to port. Iris is an affine, step-indexed separation logic and not an IDF logic out of the box
  [inferred].
- Option C, per-run certificates in Rocq that bypass a Viper semantics: replay Silicon's run directly against a C
  separation logic (the Foundational VeriFast design). It skips link 1 and Viper altogether, but needs hints from
  Silicon, which would mean changing Silicon. **D4**.

Recommendation [inferred]: Isabelle for anything about Viper; do not try to join provers. Cite FloatLib and BRiCk
across the boundary as specifications, with each crossing listed as an assumption.

**From Viper or this project's IR to Lean (the Vermilion design).** It would need: a serialised, versioned form of
the IR at the point before heap reasoning is encoded; a Lean generator of one theorem per obligation; and a Lean
model of the heap and permissions, which Vermilion itself does not cover [read: references.md section 1]. From
Viper text it would need a Lean Viper semantics that does not exist. From the IR, pure obligations are **D3**;
heap obligations **D4**. It checks solver answers and part of link 1 for those obligations, not the encoder.

## 7. To confirm by building or reading further

1. Run the reproducers of Silicon #1045, #1046, #1039, #1016, #656, #573 on the pinned jar, then in the emitted
   shapes (D1). Highest value per hour.
2. Build the thesis artifact with Isabelle 2025 and check `oops`/`sorry`. I saw `oops` lemmas in the POPL
   mechanisation (for example in `AbstractRefinesTotal.thy` and `ViperBoogieEndToEnd.thy`), which Isabelle
   discards; I did not check that no main theorem needs them, though by construction an `oops` fact cannot be
   used. I saw no `sorry` with a line-start or `by sorry` pattern; a thorough check needs a build.
3. Whether `viper-roots` has branches beyond `main` with loops, functions or quantified permissions (not checked).
4. Xiao's thesis in full: whether its predicate semantics is mechanised and merged.
5. Read Schwerhoff's thesis for the soundness argument (or its absence) for consolidation, joining and quantified
   chunks; Parthasarathy's PhD thesis (not searched).
6. OOPSLA 2026 paper sections on requirements, applied to this project's encodings.
7. Whether Silicon with cvc5 runs the emitted programs at all (flags, FP types, exhale mode).
8. Whether Silicon can emit its SMT session in a form a proof-producing solver can replay (`--logFile` style
   options [memory]), which decides if per-obligation checking is possible.
9. The AFP C semantics for fitness (platform model, C version, C++).
