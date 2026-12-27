# MF, the formalizations lane: the oracle first, then a component unit per feature as cerastes needs it

Written 2026-12-27 from cerastes `fceea164a0` (`main`), in one research and planning conversation with the owner;
reorganized as his decisions came. For `plan.md`'s section MF. The Lean code and the harness live in the sibling
repository `cerastes-verifier/formalizations` (clone: `/home/matt/Documents/cerastes/formalizations`); this note
and the reports stay in cerastes's `internal/`, as vlibc's plans and notes do, because they quote cerastes's
notes, questions and audit findings. Nothing of them goes into that repository.

**Eight decisions by the owner (2026-12-27) govern everything here.** They carry no question numbers: live
branches reserve numbers, and none of these is a soundness question.

1. **Lean 4.** ("Let's switch to lean then", after a first choice of Rocq; the comparison:
   `internal/pending/formalizations/research/06-rocq-or-lean.md`.)
2. **Public beside cerastes, under the libraries' two licences.** ("Ultimately I think we should publicly have
   these theorems along side cerastes so everything has to be conforming to our licenses anyway"; then: "I want
   everything under BSL-1.0 + Apache to match the other library components".) Section 1 turns it into a rule for
   every source.
3. **The scope is components, formalized as cerastes needs them, with the oracle built first.** ("I was thinking
   formalize components like virtual functions for c++ classes since that's a stated hole in the thesis"; then, of
   the order by component: "the new ordering make more sense to me. But we would still need to build our oracle up
   front as the first real task and then formalize features as we need them?") The wider reading, validating
   cerastes's own IR and encoder, is parked in section 5.
4. **CompCert's interpreter may be run as an oracle**: research use. ("It's a literal doctoral project.")
5. **The repository is `https://github.com/cerastes-verifier/formalizations`** (private on 2026-12-27; it holds
   GitHub's `LICENSE` with the BSL-1.0 text and a `.gitignore`).
6. **The first milestone's contents** (F0 and F1 of section 3) "Looks good".
7. **A cerastes bug that the lane finds is tracked "much like how we track EDG issues so that they can be
   referenced and actioned"**: `internal/cerastes_bugs/`, one numbered file each (its README has the format).
8. **It runs on this workstation** ("You may run locally"): Lean through elan, Cerberus through opam, and a Rocq
   install only to build CompCert's interpreter, installed by a bootstrap script of the formalizations
   repository. It reads cerastes's tests and its built `cpfe` and writes nothing in cerastes's tree.

**How it was made.** Five research agents, then readings of my own; each has a full report under
`internal/pending/formalizations/research/` (its `README.md` says what has changed since they were written):

| Report | By | Covers |
|---|---|---|
| `internal/pending/formalizations/research/01-cerastes-claims.md` | Opus agent, local reading only | what cerastes's records and encoder claim, the complete trusted list, what today's validation cannot show |
| `internal/pending/formalizations/research/02-c-semantics.md` | Sonnet agent, web and shallow clones | CH2O, CompCert, Cerberus, K, VST, RefinedC, seL4 and others against M4's features |
| `internal/pending/formalizations/research/03-cpp-semantics.md` | Sonnet agent, web and a BRiCk clone | BRiCk, Ramananandro, CoreC++, Norrish, K; templates, concepts, overload resolution |
| `internal/pending/formalizations/research/04-viper-pipeline.md` | Sonnet agent, web and Zenodo artifacts | mechanized Viper semantics, back-end and front-end proofs, SMT trust, testing of verifiers |
| `internal/pending/formalizations/research/05-floats-libraries-assembly.md` | Sonnet agent, web and two clones | Lean/FloatLib against Rocq/Flocq, library specifications, x86-64 models, the ABI, constant time |
| `internal/pending/formalizations/research/06-rocq-or-lean.md` | the main session, GitHub API only | Flocq against FloatLib by what cerastes needs; what exists in Lean 4 today |
| `internal/pending/formalizations/research/07-ramananandro-thesis-holes.md` | the main session, the thesis PDF | what Ramananandro's thesis covers and the holes it states (virtual functions, the free store, temporaries, templates) |
| `internal/pending/formalizations/research/08-edg-lowering-probe.md` | the main session, one probe run | EDG's own lowering of C++ to C as an oracle route and a reference: what it gives and what it erases |

Reports 01 to 05 were written before the decisions: they speak of a private folder, several weigh Rocq, and their
priorities are for the wide reading. All eight use licence classes ([port], [ideas]) that decision 2 replaced, and
call this note "the README". Their facts stand; where they differ from this note, this note holds.

**Nothing was built, and one program was run** (the probe of report 08). "Exists" means the files or the paper were read, not that a
development compiles. Each report marks every fact as read today, from memory, or inferred, and lists what it did
not read; section 10 collects what matters most. I checked against the sources the claims this plan rests on: the
four axioms and the one tagged `inhale` in `src/viper`, that the lint runs only in `check.sh`, the six open Silicon
issues, the pinned Silicon version, CompCert's licence text, BRiCk's `model/opsem` directory and its Lean origin,
Flocq's operation list, FloatLib's README and trust document, the stated holes of Ramananandro's thesis, how
cerastes's tests carry their annotations, and that the repositories named as starting points exist.

Difficulty ratings and the order are judgement [inferred], the agents' and mine.

**Who reads this.** The lane's planning sessions, all of it. A cerastes planning session reads the row of its
milestone in section 4 ("Trigger") and the note this research left in its own file (`m5.md`, `m6-m7.md`, `m8.md`,
`ma.md`, `m4.8.md`, `s10.md`). The corrections it made to the references are `references.md` section 14.

---

## 0. The plan in short

| Step | What | Size | When |
|---|---|---|---|
| **F0** | **A check that needs nothing:** try Silicon's six open unsoundness reports against the pinned jar and cerastes's emitted shapes (K1) | days | now |
| **F1** | **The oracle, the first real task:** run cerastes's tests through independent executable semantics of C (Cerberus, CompCert's interpreter) and through sanitizers, and triage every disagreement (E2, K2). Beside it, two small Lean proofs that also shake down the toolchain (T1, T3) | 1 to 4 weeks; days | next |
| **Units** | **Components, as cerastes needs them:** one unit per language feature that no reference covers, written at the planning of the milestone that builds it | weeks to months per unit | by trigger (section 4) |
| — | **Parked:** validating cerastes's own IR and encoder (the wide reading) | months | on the owner's word (section 5) |

**Why the oracle comes first.** Nothing today compares cerastes with an independent semantics of C: tests,
mutants, goldens and audits all compare it with its authors' expectations (report 01 §F). The oracle needs no
prover, covers everything M4 already built at once, and every component afterwards plugs into it: a unit's Lean
semantics is executable, so it becomes one more column beside Cerberus on the same programs.

**What a component unit is.** Four parts:

1. **The semantics** of the feature in Lean, with undefined behaviour as an explicit stuck state, executable.
2. **The rule** cerastes applies to verify the feature, stated over that semantics.
3. **The theorem** that the rule is sound for the semantics.
4. **Example programs**, run through the semantics, the oracle and the compilers (g++, clang, EDG).

Parts 1 and 4 give a precise reference where none exists. Parts 2 and 3 are what validate cerastes: the *rule*,
not that the implementation emits it on every path. That last gap is what the oracle watches, on examples.

**The component queue, in order of need** (section 4 has each unit in full):

| # | Unit | For | The hole it fills |
|---|---|---|---|
| U1 | Compile-time values | M5.0 | no semantics of constant evaluation anywhere; EDG is trusted |
| U2 | Templates verified once | M5 | Ramananandro: "templates are out of the scope of our work"; BRiCk has syntax and no logic |
| U3 | Concept-requirement contracts | M6 | nothing formal exists for C++20 concepts, with or without contracts |
| U4 | C++26 contracts as specifications | beside M6 | no formal semantics of P2900 |
| U5 | The free store: `new` and `delete` | M7 | Ramananandro: "only features objects with a lifetime controlled by statement blocks" |
| U6 | References and temporaries | M7 | Ramananandro's languages are 3-address: no temporaries |
| U7 | Construction and destruction, with contracts | M7 | the order is formalized; no proof rule over it is |
| U8 | `const` and `mutable`; C++17 evaluation order; lambdas | M7 | BRiCk only, which is ideas only |
| U9 | Virtual functions | after M7 | Ramananandro: no pure virtual functions, exact argument types, no covariant returns, no proof rule |
| U10 to U17 | C features M4 already built | on a trigger | CH2O's own holes (`const`, untyped `malloc`), and rules no reference has (no wrapping, leaks) |
| U18 to U20 | Floats and vlibm; libraries; assembly | their lanes | the C float environment; `<string.h>`; the ABI and the asm template language |

---

## 1. Two of the decisions, as rules

### Lean 4

- **Hard dependencies are kept to two:** Mathlib (Apache-2.0) and FloatLib (MIT), on Lean's core (Apache-2.0).
  Everything else in Lean is weeks or months old (`internal/pending/formalizations/research/06` §3) and is read, or adopted one piece at a time
  after a look.
- **The pin follows FloatLib's** (`lean-toolchain`, v4.37.0 today, and its Mathlib revision). It moved one Lean
  version in three weeks: the proof base is bumped on a schedule or pinned and left behind.
- **The semantics we write also run.** In Lean a definition the proofs are about compiles to the program that the
  oracle harness runs.
- **Nothing is installed yet.** This workstation has no elan, Lake, opam or Rocq (checked 2026-12-27).
- **cerastes's own pins do not change** (record 0001): the Lean toolchain belongs to the formalizations repository.
- **For cerastes's notes:** this settles the open half of question 632 (the prover for the facts Z3 cannot prove:
  Lean, with FloatLib). Its other half stands: the Rocq semantics (BRiCk, CH2O, Ramananandro) remain the
  references that records argue against.

### Published under BSL-1.0 or Apache-2.0 WITH LLVM-exception, as vlibc, vlibm and vlibcpp are

Every file of the repository carries `SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception`, and the
repository gets `LICENSE-APACHE` and `LICENSE-BSL` in the libraries' wording ("available under the Apache License
v2.0 with LLVM Exceptions, or, at your option, under the Boost Software License 1.0"). Today it holds GitHub's
`LICENSE` with the BSL text only: the first commit of F1 replaces it.

**What "everything" means for sources** (my reading, not legal advice): we can offer under both licences only what
we wrote. A file adapted from someone else's BSD, MIT or Apache file would carry that licence as well. So
**nothing is ported, whatever its licence**: every source is read, cited and restated in our own definitions, and
only dependencies and tools are used as they are. Three classes, and each unit marks its sources with them.

| Mark | Class | What we may do | Sources |
|---|---|---|---|
| **[dep]** | a dependency | import it; it keeps its own licence and is never copied into the tree | Lean core and Mathlib (Apache-2.0); FloatLib (MIT; its `third_party/` has licences of its own, to check at the pin); later, after a look: `lean-hardware-float`, `lean-verified-asm`, `lean-c-frontend` (Apache-2.0), `kraken` (MIT), iris-lean (Apache-2.0), Sail's output (Sail BSD-2; sail-x86 MIT) |
| **[read]** | everything else | read it and cite it; state our own definitions from the paper, the standard or the idea; **never translate or adapt its files** | *permissive:* EDG itself (Apache-2.0 WITH LLVM-exception): its lowering phase and the documentation of it; Cerberus (BSD-2) and cerberus-lean; RefinedC and Caesium (BSD-3); CH2O's Coq files (BSD-3 text); VST (BSD-2); the seL4 C parser files (BSD); the Isabelle AFP entries (BSD): `IEEE_Floating_Point`, the package logic, unbounded separation logic, CoreC++; K (NCSA); VeriFast, ACSL by Example, LAProof, Alive2 (MIT); s2n-bignum (Apache-2.0 OR ISC OR MIT-0); Vale in hacl-star, Vermilion (Apache-2.0); Safe C. *Copyleft, restricted or unlicensed:* BRiCk (LGPL-2.1 with a network addendum; two files AGPL-3.0); CompCert's sources (INRIA Non-Commercial; some files LGPL-2.1 dual); Flocq, VCFloat2 (LGPL-3.0+); CoqInterval (CeCILL-C); the Isabelle Viper developments, `viper-roots` and the Zenodo artifacts (MPL-2.0); Prusti, Gobra, Nagini, VerCors (MPL-2.0); VerKer (GPL-3.0); Crane (LGPL-2.1); Ramananandro's Coq archive and `robobryce/cpp-lean` (no licence granted); the Featherweight Go artifact (no derivatives); `Certora/clean` (CompCert's licence); CH2O's thesis text (CC BY-SA 4.0); the ISO standards (cite clauses, copy no text) |
| **[tool]** | a program we run | run it; its output is evidence, not part of the tree | Cerberus, sanitizers, Z3, cvc5, TestFloat, the CPU, g++ and clang, EDG's stock `cpfe`; CompCert's interpreter `ccomp -interp`, as research use (decision 4) |

Consequences worth stating once:

- **The working rule** [inferred]: whoever writes a formalization works from the paper and the standard, not with
  a [read] source open; a reader may first write a prose note of the idea, as cerastes's records do. A Lean file
  that follows a source file definition by definition is a translation. With a permissive source a slip costs a
  notice in one file; with BRiCk's AGPL files or CompCert's it costs the tree its licence. This is the rule
  cerastes already applies to VerCors and BRiCk, now for every source.
- **Test programs of other projects are inputs, not content** (assumed): the harness fetches CH2O's `tests/`,
  Cerberus's suites and K's tests into its build directory at a pinned commit and commits none of them. CH2O's
  examples are taken from its repository (BSD-3), not from the thesis text (CC BY-SA). The GPL `gcc-torture` suite
  inside Cerberus may be run and never enters the tree.
- **cerastes's own tests** are read in place from the cerastes checkout; none is copied.
- **Two labels to distrust.** `Beneficial-AI-Foundation/FloatSpec` is labelled Apache-2.0 but is a port of Flocq
  (LGPL-3.0+), and `Certora/clean` is a port of CompCert under CompCert's licence. Neither becomes a dependency.
- **CompCert's interpreter** [read today, CompCert `LICENSE`]: article 2 grants use "solely for educational,
  research, or evaluation purposes". In return: cite CompCert "in any publication or presentation containing
  research results obtained in whole or in part through the use of the Software" (article 6); no use "in
  connection with any activities which purpose is to procure a commercial gain" (article 3), so the harness keeps
  `ccomp` optional.

---

## 2. How to read the rest

**Kind.** **O** = executable oracle or differential harness (evidence, no prover). **L** = ledger (a table that is
kept). **S** = statement: definitions and the theorem's statement, on paper or in Lean, no proof. **P** =
machine-checked proof.

**Difficulty**, for one person fluent in Lean; add a learning cost otherwise. Work done by agents may go faster;
nobody has measured that here.

| | Means |
|---|---|
| D1 | days: transcribe or port existing definitions or example programs; a finite check |
| D2 | 1 to 4 weeks |
| D3 | 1 to 3 months |
| D4 | more than 3 months, or research-level: no approach to copy |

**Exposure.** **U** = if the rule were wrong, a wrong program could verify, and Silicon cannot notice. **FC** = a
mistake would refuse a right program (fail closed).

**IDs.** The letters with numbers (K1, E2, T1, G4, X2, N5 ...) name single pieces of work and are stable: the
reports and `internal/pending/formalizations/research/06` use them. A unit (U1 ...) groups the pieces that belong to one language feature.

**Deliberately absent:** loops' automatic invariants, the placement of `fold` and `unfold`, kept walks and trigger
choices. Silicon checks what the encoder emits there, so a mistake fails closed (report 01 §H).

---

## 3. Steps 0 and 1: before any component

**The first milestone, accepted by the owner (decision 6):** F0; F1's spike; the first harness over the 781
programs with a `main`; the native-against-lowered comparison of the 67 C++ tests; the two small proofs T1 and T3.
**Done when** every disagreement is triaged as a finding (a file in `internal/cerastes_bugs/`), a deliberate
strictness (a row of the ledger), or a limit of the oracle. Generated drivers for the tests without a `main` are a
second milestone. Its plan is not written yet: `.claude/plans/mf-f1-oracle.md` when it is.

### F0 (step 0). K1: Silicon's open unsoundness reports (D1, no build)

Run the reproducers of six open reports on the pinned jar (`v.26.08-release`, `6b540aa4`), then try each in the
shape cerastes emits. All six are open on 2026-12-27; none is mentioned in cerastes's handoff, notes, records,
status log or questions log (grep).

| Issue | Says | Where cerastes emits the feature |
|---|---|---|
| #1045 (2026-12-23) | a function's postcondition can be used to prove itself | `pf_`/`pg_` functions with `ensures` (records 0062, 0069) |
| #1046 (2026-12-23) | `wildcard` is assumed smaller than infinitely many amounts | 0062 item 12; getters' `unfolding acc(P, wildcard)` |
| #1039 (2026-11-28) | snapshot maps in functions are unconditionally defined | functions over predicates and quantifiers |
| #1016 (2026-10-05) | a guarded function call inside a wand is evaluated without its guard | kept walks (0077) |
| #656, #573 | `old` in wands in postconditions; the package footprint | 0077 |

### F1 (step 1). The oracle (E2 with K2; D2): the first real task

**What it is.** A harness that runs cerastes's existing tests through programs that execute C independently of
cerastes, and compares verdicts.

| Oracle | Class | Good for | Not for |
|---|---|---|---|
| **Cerberus** (C11, maintained) | [tool] | the primary oracle: undefined behaviour of memory, pointers, uninitialized reads, unsequenced races. Its defaults are permissive, so each rule runs under the strict switch it needs: `strict_reads`, `strict_pointer_relationals`, `strict_pointer_equality`, `strict_pointer_arith` | C++; leaks (no report found); whether it accepts cerastes's C23 spellings is not known |
| **`ccomp -interp -all`** | [tool], optional | a second, independent opinion on memory and pointers, exploring evaluation orders | overflow (it wraps signed arithmetic), unsequenced races (it reports none), general `switch`. Building it needs a Rocq toolchain, for the tool only |
| **Sanitizers** (`-fsanitize=undefined,address`, and clang's unsigned-overflow check since cerastes reports unsigned wrap) | [tool] | both C and C++; fast; leaks (LeakSanitizer); the oracle for C++ undefined behaviour | anything a sanitizer does not instrument: unsequenced races, most provenance rules |
| **EDG's own lowering to C** (the stock `build/edg/bin/cpfe` with `--gen_c_file_name`; the owner's suggestion, probed in `internal/pending/formalizations/research/08`) | [tool]; EDG is under cerastes's licence | a second executable route for every C++ test: compile natively with g++ and clang, and through EDG's C, and compare what the programs do. That checks the front end cerastes trusts against other compilers on every test. It also shows what EDG decided: the overload selected, the constant computed | **what is undefined in C++**: lowering erases it. In the probe, reading a destroyed temporary is a `stack-use-after-scope` natively and runs clean as lowered C. It shares EDG's reading with cerastes, so it is not independent of the front end. Its output is GNU C in the Itanium ABI (tables of `long` cast to functions), so Cerberus is unlikely to take it as it stands: not tried |

**What it has to work on** (counted by grep today):

- 3,408 test files expect `verified`; **781 of them have a `main`** (714 `.c`, 67 `.cpp`) and run as they are.
  1,172 must-fail files have a `main`.
- The annotations do not get in the way: 11,567 test files write them through the `CERASTES_*` macros and only 82
  through raw `[[cerastes::...]]` attributes, and `include/cerastes.h` defines the macros empty for a compiler
  that does not know the attributes.
- `scripts/run_contracts.py --sweep` already builds every `verified` test with a `main`: the precedent for the
  harness's selection and build step.

**What its verdicts mean.**

- **A `verified` program in which an oracle reports undefined behaviour is a finding.** This is the strong
  direction: cerastes claims there is none on any run.
- **A must-fail program in which the oracle is silent is only information.** Verification fails for some input;
  one run of `main` may not reach it. The harness records whether the reported line was executed.
- **A disagreement that is deliberate becomes a row of a ledger** (E1): cerastes is stricter than the standard on
  purpose (no wrapping, the pointer rules). That ledger of rules against references grows out of the triage; it is
  not written up front.

**In increments.**

1. **Spike (days).** Build Cerberus; run about twenty tests from different areas and CH2O's own test programs
   through it; find what it refuses. This settles whether Cerberus can be the primary oracle. In the same spike:
   the 67 verified `.cpp` tests natively and through EDG's lowering, compared; and one lowered file offered to
   Cerberus, as it is and with EDG's cfront-like ABI.
2. **Harness, first version (1 to 2 weeks).** The 714 verified `.c` programs with a `main` under Cerberus and the
   sanitizers, the 67 `.cpp` under the sanitizers, `ccomp` where it is installed; a verdict table; every
   disagreement triaged as a finding, a recorded strictness, or a limit of the oracle.
3. **Drivers (later, the larger part).** Most tests have no `main`. A generated driver calls the function from
   states that satisfy its `requires`; this is where the oracle's coverage grows from 781 programs towards 3,408.
4. **Plug-ins.** Each component's executable Lean semantics is added as a column, which also tests the semantics.

**Seeds beyond cerastes's own tests:** [read] CH2O's `tests/` (24 defined, 26 undefined, and Ellison's), Cerberus's
provenance suite, K's tests. The spike `references.md` §6 recommends (CH2O's examples as tests) is this.

**What it cannot show.** One input and, outside `ccomp -all` and Cerberus's exhaustive mode, one evaluation order.
C++ has no executable reference semantics at all (K's is unmaintained since 2022). Until a C++ unit exists, the
oracle there is the compilers with sanitizers for what is undefined, and EDG's lowering for whether the front end
reads the program as the other compilers do.

**Where it lives:** in the formalizations repository, reading cerastes's tests in place (assumed; the owner
did not object). Moving it into cerastes's `scripts/`, where `check.sh` could run it, would be a change to
cerastes for a cerastes planning session.

**What a finding becomes.** A `verified` program with undefined behaviour, or a Silicon report that reproduces in
an emitted shape, is a wrong verification: it goes to the owner at once and gets a file in
`internal/cerastes_bugs/`. The fix is a cerastes session's. A report for upstream Silicon is drafted there for the
owner to file.

### Beside step 1: two small proofs (T1, T3; days)

Worth doing while the Lean toolchain is first set up, because they are small and guard against the one failure in
which everything verifies.

| ID | What | Why now | D |
|---|---|---|---|
| **T1** | **A model of the trusted prelude.** Mechanize the paper model of records 0033 to 0036 (`Ref` as `null` or `loc(Block, Int)`, `Block` as allocated or `member(Ref, Int)`), pick the values it leaves open, and prove the four axioms and the `unique` globals hold in it; then show each family of bodiless methods (`alloc_*`, `zero_arr_*`, `copy_arr_*`, `alloc_struct_*`, `program_start`, the typed views, `fnptr_ext_*`) has a satisfiable contract | an inconsistency in the prelude makes every program verify; today it is checked by `assert false` runs over 16 subsets. Ours alone: two inductive types in plain Lean | D1 to D2 |
| **T3** | **The least-share lemma** of record 0081 item 1: a finite non-empty family of permission amounts has an attained minimum | it justifies the encoder's only `inhale` (`emit.cpp:552`); [dep] Mathlib | D1 |

---

## 4. Step 2: the components, as cerastes needs them

Each unit has the four parts of section 0: semantics, rule, theorem, examples. "Trigger" is when it is written.

### Ahead of cerastes: written at the planning of the milestone, before its design is fixed

**A source for every C++ unit below: EDG's lowering** (`internal/pending/formalizations/research/08`). `doc/source/lower_il.rst` in the EDG tree
(3,917 lines; [read], as every source is) describes how each construct is rewritten into C: virtual function
tables, covariant return types, constructor and destructor wrapper code, expression temporaries, `new` and
`delete`, arrays, pointers to members, runtime type information, exceptions, object lifetimes. It is an
operational account by the front end cerastes uses, and its output runs. Its limit is the probe's: it says what a
*defined* program does. What is undefined is each unit's own work, from the standard.

| Unit | Hole | The unit | Sources | D | Trigger |
|---|---|---|---|---|---|
| **U1 Compile-time values** | no semantics of constant evaluation exists; cerastes takes EDG's results (type traits, `constexpr`, `consteval`, `numeric_limits`) | a ledger of which values are taken, tested against g++ and clang (G6). No semantics is proposed: that would be D4 | [tool] the compilers; the prologue guard of record 0017 is the precedent | D1 | M5.0's planning |
| **U2 Templates verified once** | Ramananandro: "templates are out of the scope of our work"; BRiCk has template syntax and no logic over it; Siek and Taha and Norrish model instantiation only (report 03) | **semantics:** a small calculus with integral types and their limits, opaque types, type variables, symbolic `prom` and `common`, function templates and instantiation (G1). **Rule:** the generic method verified once, with the limits as symbolic arguments. **Theorem:** if it verifies for all limits satisfying the constraints, every eligible instantiation meets its contract; for an opaque `T`, validity over every non-empty sort covers each instance (G2). **Correspondence, checked per run:** the standard does not give it (a dependent form interpreted differently from an instantiation is ill-formed, no diagnostic required: `[temp.res]` (6.8)); since EDG holds both forms, compare each instantiation's IL with the substituted prototype IL, and prove only that the comparison is sound (G3) | papers: Siek and Taha (ECOOP 2006, not obtained); Norrish's HOL4 report; Featherweight Go for the shape of a monomorphisation proof (its artifact is [read]); `[temp.res]`, `[temp.dep]` | D2 for each statement; D3 to D4 mechanized | M5a's planning (the eligibility list) |
| **U3 Concept-requirement contracts** | nothing formal exists for C++20 concepts as standardized, with or without contracts; BRiCk's concepts are booleans computed by Clang | **semantics:** the calculus extended with concepts whose requirements carry contracts, overload sets, argument-dependent lookup and hidden friends (G1). **Rule:** a constrained body verified against the requirements' contracts only. **Theorem:** refinement with permissions, for the overload selected **at the use in the body** (not at the concept's requirement expression): `req.pre` entails `ovl.pre * F`, and `F * ovl.post` entails `req.post` (G4). The two plain implications of `plan.md` would lose or duplicate permissions. **Also:** lookup and selection for the accepted fragment, tested against three compilers; satisfaction and subsumption (G5) | papers: Liskov and Wing; Leavens and Naumann [from memory]; [read] the per-implementation checks of Prusti, Nagini and Gobra (`references.md` §11); [read] K's `overloading.k`; `[temp.constr]`, `[over.match]` | D2 for the refinement statement; D3 for selection; D4 mechanized whole | M6 step 1 (the syntax decision) |
| **U4 C++26 contracts as specifications** | no formal semantics of P2900 was found | what `pre`, `post` and `contract_assert` mean when a verifier reads them: parameters in `post`, constification, side effects, evaluation semantics (G7) | `[basic.contract]`, P2900R14 | D2 | `standard-contracts.md` Part B |
| **U5 The free store** | Ramananandro: "Our κ++ language only features objects with a lifetime controlled by statement blocks" (§12.4.1.1); CH2O is C | **semantics:** `new`, `delete` and the array forms as allocation, construction, destruction, deallocation; mismatched forms and double deletion as undefined. **Rule:** cerastes's allocation tokens (record 0047) carried to C++. **Theorem:** the rule is sound, leaks included | `[expr.new]`, `[expr.delete]`; [read] BRiCk `new_delete.v` | D2 | M7's planning |
| **U6 References and temporaries** | Ramananandro's languages are 3-address: no unnamed objects (§12.4.1.2) | **semantics:** reference binding, the lifetime of temporaries and its extension, a dangling reference as stuck. **Rule:** references as pointers. **Theorem:** soundness | `[dcl.init.ref]`, `[class.temporary]`; [read] BRiCk `expr.v`, `destroy.v`. **BRiCk's authors state its rules accept a member call after the object's lifetime ended**: do not follow it there | D2 | M7's planning |
| **U7 Construction and destruction, with contracts** | the order is formalized (Ramananandro, POPL 2012), with no free store and **no program logic**: no rule for a constructor or destructor | **semantics:** member order restated from the paper (bases and virtual bases later). **Rule:** a constructor establishes and a destructor consumes its class's contract. **Theorem:** soundness | the paper; [read] its Coq archive and BRiCk `initializers.v`, `destroy.v` | D2 for members; D3 with bases | M7's planning |
| **U8 `const` and `mutable`; C++17 evaluation order; lambdas** | BRiCk only, which is [read]; its machine does not detect unsequenced writes | three small units: `const`, `mutable`, `const_cast`; the C++17 sequencing relation with the unsequenced check; lambdas as closure classes, and a quantifier lambda as a pure formula | the standard's clauses; [read] BRiCk `const.v`, `evaluation_order.v`, `wp_init_lambda` | D1 to D2 each | M7's planning |
| **U9 Virtual functions** | Ramananandro models the call through the generalized dynamic type, but: "We currently do not handle pure virtual functions, or unimplemented virtual functions"; dispatch requires exact argument types; covariant returns are future work; and there is **no proof rule** for a call (`internal/pending/formalizations/research/07`) | **semantics:** classes, overriders, the dynamic type during and after construction, dispatch, a pure virtual call as undefined, covariant returns. **Rule:** a call verified against the static type's contract; each overrider refines what it overrides (the refinement of U3, reused). **Theorem:** soundness | the thesis and POPL 2012 (papers); [read] CoreC++ (AFP, BSD), which has dispatch with covariant returns under multiple inheritance; [read] BRiCk's `dispatch.v` (one of its two AGPL files) | D2 for single inheritance; D3 with multiple and virtual inheritance | the milestone that builds dispatch (cerastes rejects it through M7) |

Later C++, when cerastes reaches it: exceptions (Norrish's report; [read] K), layout (Ramananandro, POPL 2011),
implicit object creation and aliasing (nothing formal found: D4).

### Behind cerastes: C features M4 already built

The oracle covers these first. A unit is written **on a trigger**: the oracle shows a disagreement, a record is
reopened, or M4.8 or S10 asks. Two are cheap enough to do without one (U13, and U10 for question 529).

| Unit | Hole | The unit | Sources | D | Trigger |
|---|---|---|---|---|---|
| **U10 Pointer comparison, difference, arithmetic** | covered by CH2O; the references disagree with each other more here than anywhere (report 02 §3) | cerastes's rules for `==`, `<`, difference, `p + i`, one-past-the-end, dangling values, beside CH2O's definitions 6.3.1 to 6.3.3 and Caesium's, with the test programs (R2) | [read] CH2O, Caesium; [read] CompCert `cmpu_bool`; [tool] Cerberus with the strict switches | D2 | M4.8 (question 529) |
| **U11 `const` objects** | CH2O does not cover `const` (its §11.2.1); CompCert has read-only globals only | the semantics of writing through a `const` object as undefined; cerastes's rule (held at `write / 2`, record 0078); the invariant that no reachable state holds `write` on a `const` cell | the standard; record 0078 | D2 | S15's remaining sessions, or M4.8 |
| **U12 The heap** | CH2O's allocation is typed; no reference C semantics treats a leak as an error | `malloc` as an untyped block given a typed view, `free`, `realloc`, size 0, failure, double free (L2); a definition of leak freedom and the rule that implies it (R9) | [read] VSTlib `spec_malloc`; Appel and Naumann, ISMM 2020; records 0047, 0050 | D2 for the allocator; D3 with leaks | the oracle; M4.8 |
| **U13 Arithmetic without wrapping** | every reference wraps unsigned arithmetic, and CompCert wraps signed too: no reference has cerastes's rule | the prelude bodies (`c_div`, `c_rem`, `c_shr`, the bitwise functions, the mask rewrites) equal the bit-vector operations at 32, 64 and 128 bits; the builder's promotion table equals the standard's; no wrapping is a sound strengthening (T2) | [dep] Lean's `BitVec` with `bv_decide` (section 7, the axiom policy); [read] Caesium for the stricter shift rules | D1 to D2 | none needed: finite and cheap |
| **U14 Sequencing** | CH2O covers C; nothing covers C++17 with the unsequenced check | every evaluation order C allows for an accepted expression gives the emitted order's result, and no failing check is hidden behind a call (R4) | [read] CH2O, which has the rule `{P1 * P2} e1 ⊙ e2 {Q1 * Q2}` of Krebbers, POPL 2014; [tool] Cerberus reports unsequenced races | D3 | the oracle; M7 (with U8) |
| **U15 Strings and `<string.h>`** | no complete mechanized `<string.h>` was found | a formal statement of each of the 17 `string.h` functions vlibc declares as trusted, compared with its contract (L1); the ghost length is C's `strlen` (from T6) | C23 clause 7; [read] VST `strlib`, ACSL by Example; [read] VerKer | D2 | a vlibc session; the oracle |
| **U16 The rest of M4** | covered by CH2O and Caesium | short lemmas, one per rule: the initialization flag; forward `goto` and `switch`; measures and termination; enumerations; a call through a pointer (R8) | [read] CH2O, Caesium | D1 to D2 each | only on a disagreement |
| **U17 The C23 delta** | every mechanized semantics found targets C11 or older | a ledger of what C23 changed for each rule: `realloc(p, 0)`, two's complement, `constexpr`, `nullptr`, `_BitInt`, attributes (R10) | the standards | D2 | M4.8 |

### The lanes

| Unit | Hole | The unit | Sources | D | Trigger |
|---|---|---|---|---|---|
| **U18 Floats and vlibm** | FloatLib has values, flags and correctly rounded functions, but "a value model, without C memory or errno mutation"; nothing links SMT-LIB floats to a prover's model outside Isabelle | **N1** the C float semantics cerastes fixes (`FLT_EVAL_METHOD`, contraction, rounding mode, `errno`, NaN, `long double`): D2. **N2** SMT-LIB FP against FloatLib, as a table and a TestFloat harness over Z3, FloatLib and the CPU: D1 to D2 (**N3** as a proof: D3). **N4** the generator that prints a Viper axiom and its Lean twin: D2. **N5** a statement twin per `vlibm_<name>`: D1 to D2. **N6** a proof per function: D2 for `sqrt`, `fabs` and the rounding functions, **D4** for a fast correctly rounded binary64 transcendental; where `vlibm` follows FloatLib's own algorithm, prove the C code refines the Lean function and inherit its theorem [inferred]. **N7** x87 `long double`: D2 if `lean-hardware-float` holds up against TestFloat's `extF80` | [dep] FloatLib; `lean-hardware-float` after a look; [read] the AFP's SMT-LIB model, VSTlib `spec_math.v`, Vermilion's design; the paper of Boldo, Jourdan, Leroy and Melquiond | by part | M8's floats; vlibm's start |
| **U19 Libraries** | nothing found for `strtol`, `printf` or `qsort` | **L3** `qsort`, `bsearch` (D2 to D3); **L4** the `strtol` family (D2); **L5** `<ctype.h>`, `<stdbit.h>` (D1, exhaustively testable); **L6** `printf` formats (D3); **L7** the C++ library classes vlibcpp and M5 need, `array` first (D3) | the standards; [dep] Mathlib's permutations and multisets; [read] brick-libcpp (its licence is unclear per file) | by part | when vlibc or vlibcpp adds the contracts |
| **U20 Assembly** | no model states the whole System V ABI; the asm template language has no semantics | **A1** a model per builtin and intrinsic, tested against the CPU (D1 per family). **A2** the ABI statement (D1 to D2; D3 with aggregates). **A3** the instruction table checked against sail-x86 (D2; D3 with SIMD). **A4** the GNU extended-asm template language (D3 for the fragment). **A5** the leakage model (D2; D3 for the encoding). **A6** the lifting into VIR preserves the model (D4) | [dep] `BitVec`; sail-x86 through Sail's Lean back end, `kraken`, the extended-asm interface semantics in `lean-verified-c-compiler` (all after a look); [read] s2n-bignum, Vale, Alive2 | by part | each MA row's planning |

A first float exercise: `cerastes_sqrt/real.h` has 21 trusted lemmas about reals, division, `sqrt` and ceiling;
proving them from Mathlib's reals is D1 to D2. One of them needs repair first [inferred, not run]: `real_ceiling`
returns `int`, and `real_ceiling_gt_lemma` gives `real_ceiling(a) > real_ceiling(b)` whenever `a - b >= 1`, for all
reals; with a bounded `int` that set of lemmas is inconsistent.

---

## 5. Parked: validating cerastes's own IR and encoder

The wide reading of "validate cerastes's behaviour". Not planned; kept because the components do not replace it:
a unit validates a rule, and the main unsound failure is an obligation the encoder never emits (report 01), which
only the oracle (on examples) or these items (in general) can see. Reports 01 and 04 have each in full.

| ID | What | D | Note |
|---|---|---|---|
| **T5** | the facts assumed in `f__wf` methods, proved to hold in every state the contract allows (records 0037 item 7, 0061 item 7, 0062 items 7 and 8, 0082 item 5) | D2 to D3 | **the first to un-park:** untagged, "checked by counterexample, not proof" (`standing.md:99`), and M4.5e3 is extending them now |
| **E3** | the soundness statement on paper, with every stated gap as a hypothesis | D1 to D2 | cheap; says what "verified" means |
| **E4** | the two conditions of "Sound State Encodings" (OOPSLA 2026) applied on paper to the memory encodings | D2 | the agent read only the paper's abstract and introduction |
| **E5** | a second solver: the corpus through Silicon with cvc5 | D1 to D2 | a check without a prover; whether it runs the emitted programs is not known |
| **T4** | rule P: pointer `==` in the contracts of bodiless functions, by polarity (0037 item 12) | D2 | corrected more than once (questions 662, 663) |
| **T6** | the eight ghost sequence functions are the usual list operations | D1 | |
| **R1** | an executable semantics of VIR's core (about half of its 44 expression and 23 statement kinds), run against compiled C | D3 | the hinge of everything below |
| **R3** | the block model simulates a concrete C memory | D3; D4 with unions, bytes and casts | no published proof for a permission-based encoding of C was found |
| **R5** | the meaning of contracts over a heap with permissions | D4 | "verified", formally |
| **R6** | separate units compose (linkage, escaped functions, `static` locals) | D2 on paper; D4 proved | M6's manifest needs the statement anyway |
| **R7** | ghost erasure | D3 | |
| **Z0** | a Viper core in Lean, written from the papers (the Isabelle one is MPL-2.0 and is not translated) | D3 | |
| **Z1** | semantics for the Viper features cerastes emits that have none mechanized: quantified permissions, `forperm`, predicates under symbolic execution, functions, wands | D2 to D4 | |
| **Z2** | the encoder theorem for a core subset | D3 | the only item that yields a theorem about cerastes |
| **Z3**, **Z4** | per-run certificates; the whole encoder | D4 | |

**Never ours:** Silicon's soundness as run (the verified symbolic execution that exists covers a tiny fragment and
is a model in Isabelle, not a proof about the Scala code), the termination plugin, Z3's answers, EDG's IL, the
user's compiler. The levers are K1, E5 and upstream reports.

---

## 6. What the references cover, and what they leave

| Area | In `plan.md`'s references | Found beyond them | Ours |
|---|---|---|---|
| C memory and pointers | CH2O (strictest written arbiter; stale: last push 2022-02) | CompCert's memory model; Cerberus (executable, maintained; C11) and its Lean port (a prototype); Caesium in RefinedC (active); seL4's parser with AutoCorres2; K (stale) | U10; R3 (parked) |
| C arithmetic | — | every semantics wraps unsigned; CompCert wraps signed too | U13 |
| Sequencing | CH2O | Krebbers POPL 2014; Cerberus and K report unsequenced races | U14 |
| `const`; untyped allocation; leaks | — (CH2O lists the first two as not covered) | VSTlib's allocator specification; no reference treats leaks | U11, U12 |
| C23 | — | no mechanized C23 semantics; no mechanization of TS 6010 (provenance) | U17 |
| C++ objects, construction, evaluation order | BRiCk; Ramananandro | BRiCk now has an operational model with an adequacy proof, ported from a Lean original that is not public; CoreC++ for multiple inheritance | U6 to U8 |
| The free store; temporaries | — (stated future work in Ramananandro's thesis) | BRiCk | U5, U6 |
| Virtual functions | Ramananandro (with the holes of `internal/pending/formalizations/research/07`) | CoreC++; BRiCk | U9 |
| Templates verified once | — | BRiCk has template syntax and no logic over it; Siek and Taha and Norrish model instantiation only | U2 |
| Concepts with contracts | — | nothing formal for C++20 concepts as standardized | U3 |
| Overload resolution, constant evaluation, C++26 contracts | — | K executes overload resolution; nothing for `constexpr` or P2900 | U1, U3, U4 |
| Viper's semantics | — (no soundness proof of any Viper front end's encoding was found) | Isabelle/HOL only: POPL 2025, PLDI 2024, `viper-roots`, the OOPSLA 2026 state encodings | Z0, Z1 (parked) |
| cerastes's IR and encoder | — | — | R1, R5, Z2 (parked) |
| IEEE arithmetic and `<math.h>` | FloatLib | Flocq and its tools (Rocq); the AFP entry with the only SMT-LIB model (Isabelle); `lean-hardware-float` for x87, MXCSR and FMA; VSTlib `spec_math.v` | U18 |
| The C and C++ libraries | — | VST strlib and allocator; ACSL by Example; VerKer; brick-libcpp | U15, U19 |
| x86-64 | `references.md` §12 (about 45 entries) | sail-x86 confirmed; s2n-bignum's model has leakage events and ABI register sets; `kraken` and `lean-verified-asm` in Lean | U20 |

---

## 7. Decisions still open

None blocks the first milestone. The owner, 2026-12-27: these three "can wait until the first component".

**1. The axiom policy.** FloatLib accepts only Lean's three standard axioms in library proofs and lists everything
else it trusts in a `TRUST.md`. `bv_decide`, the natural tool for U13 and U20, adds one for compiled checking
[from memory]. *Suggested:* the three axioms everywhere, `bv_decide`'s extra one only in named modules, and a
`TRUST.md` of our own from the first commit.

**2. The working rule for sources** (section 1): whether it is strict enough, given that agents will do much of
the writing; and whether other projects' test programs may be committed under a marked directory instead of
fetched.

**3. Whether anything of section 5 is un-parked.** My suggestion would be T5 and E3 only, when M4.8 is planned.

---

## 8. Sources, by class

Nothing has been downloaded. No source enters the repository's tree: dependencies are fetched by Lake, tools are
installed by the bootstrap script, and everything marked [read] is read where it is.

| Class | Source | For | Where |
|---|---|---|---|
| [tool] | Cerberus; the sanitizers; `ccomp -interp` | the oracle | https://github.com/rems-project/cerberus; https://github.com/AbsInt/CompCert |
| [tool], [read] | EDG: the stock `cpfe` with its C-generating back end; `doc/source/lower_il.rst`; `lib_src` | the oracle's second route for C++; U5 to U9 | cerastes's `third_party/edg` (built as `build/edg/bin/cpfe`) |
| [dep] | Mathlib | T3, U13, U19, the reals | https://github.com/leanprover-community/mathlib4 |
| [dep] | FloatLib | U18 | https://github.com/lean-dojo/FloatLib |
| [dep], after a look | `lean-hardware-float`; `kraken`, `lean-verified-asm`, `lean-c-frontend`, `lean-verified-c-compiler` | U18; U20 | https://github.com/kim-em |
| [dep], after a look | Sail and sail-x86 | U20 | https://github.com/rems-project/sail; https://github.com/shina-lab/sail-x86 |
| [read] | CH2O (Coq files and `tests/`) | the oracle's seeds; U10, U14, U16 | https://github.com/robbertkrebbers/ch2o |
| [read] | RefinedC (Caesium) | U10, U13, U16 | https://gitlab.mpi-sws.org/iris/refinedc |
| [read] | VST and VSTlib | U12, U15, U18 | https://github.com/PrincetonUniversity/VST |
| [read] | AFP: `CoreC++`, `IEEE_Floating_Point`, `Package_logic`, `Separation_Logic_Unbounded` | U9; U18; Z0, Z1 | https://www.isa-afp.org |
| [read] | K's C and C++ semantics | the oracle's seeds; U3 | https://github.com/kframework/c-semantics |
| [read] | s2n-bignum; Vale's specifications; Alive2 | U20 | https://github.com/awslabs/s2n-bignum; https://github.com/hacl-star/hacl-star (`vale/specs`) |
| [read] | ACSL by Example; Vermilion | U15; U18 | their repositories |
| [read] | BRiCk; Ramananandro's thesis, papers and archive | U5 to U9 | https://github.com/SkylabsAI/BRiCk; http://gallium.inria.fr/~tramanan/cpp/ |
| [read] | CompCert's sources | U10, U18 | https://github.com/AbsInt/CompCert |
| [read] | Dardinier's thesis artifact; `viper-roots`; the OOPSLA 2026 artifact | section 5, through the papers | Zenodo 17120271; https://github.com/viperproject/viper-roots; Zenodo 22228778 |
| [tool] | TestFloat; cvc5; the CPU | U18; E5; U20 | https://github.com/ucb-bar/berkeley-testfloat-3 |

Each report's catalogue has the full list with licences and dates.

---

## 9. What this research corrected or added in cerastes's notes

Applied on 2026-12-27, in the commit that added this note: `internal/notes/references.md` section 14 (thirteen
items on BRiCk, Ramananandro's thesis, CH2O, CompCert's licence, the assembly references, FloatLib, EDG's
lowering and Silicon's open reports), a note in each of `m5.md`, `m6-m7.md`, `m8.md`, `ma.md`, `m4.8.md` and
`s10.md`, an addendum to question 632, and `plan.md`'s section MF with three one-line notes.

---

## 10. Not confirmed

The plan does not depend on any of these, but the items that use them should check first.

- **Nothing was built:** not Cerberus on cerastes's C23-style tests (step 1's spike is exactly this), not FloatLib
  or its adapter, not Silicon with cvc5, not sail-x86's Lean output.
- **EDG's lowering was run once, on one 21-line probe.** Not tried: Cerberus or `ccomp` on lowered C, EDG's
  cfront-like ABI, a configuration without GNU extensions, EDG's own runtime library, any program that includes a
  system header. `lower_il.rst` was read in its headings and three sections only.
- **The Lean sources named "after a look" were not read beyond their READMEs:** `lean-hardware-float`, `kraken`,
  `lean-verified-asm`, `lean-c-frontend`, `lean-verified-c-compiler` (all created 2026-12-12), cerberus-lean,
  iris-lean. FloatLib's chapter on limitations and its sources were not read, only its README and `TRUST.md`.
- **Read only in part:** Ramananandro's thesis (its introduction, future-work sections and one rule, of 351
  pages); the OOPSLA 2026 state-encodings paper (abstract and introduction); the sail-x86 paper (two pages);
  cerastes's `encoding.md` §3 and §8 and the bodies of `encode.cpp`, `lower.cpp` and `check.cpp` (not read: report
  01's rule statements come from the records, about 25 of them by headings only).
- **From memory or search summaries:** the K, VST and seL4 columns of report 02's coverage matrix; Siek and Taha
  (never obtained); the Appel and Naumann allocator; CORE-MATH's licence and coverage; the extra axiom behind
  `bv_decide`; that Cerberus has an exhaustive mode.
- **The licence reading of section 1 is mine, not legal advice**, and so is the conclusion that dual licensing
  rules out ported material. A dependency's licence is checked at its pin (FloatLib's `third_party/` above all).
- **"Not found" is not "does not exist":** the searches were web searches, with no digital-library or
  citation-graph search. This matters most for U3 (concept contracts), `printf`, `strtol` and `qsort`.
- **The test counts are greps** (`// expect:` lines; `int main(` at the start of a line), not the harness's own
  selection.
- **Report 01's reading of `cerastes_sqrt`** (the ceiling lemma) was not run.
- **Difficulty ratings** are estimates by the agents and me.
