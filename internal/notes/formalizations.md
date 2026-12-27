# MF — Formalizations and the executable oracle

The code, execution plan and agent definitions live in the sibling
[formalizations repository](https://github.com/cerastes-verifier/formalizations).
Its plan is `.codex/plans/mf-f1-oracle.md`. The
[research archive](../pending/formalizations/README.md) indexes the eight original reports and the EDG lowering
probe. The [reference updates](references.md) are in section 14.

## Decisions and first milestone

The owner approved Lean 4, original sources under BSL-1.0 or Apache-2.0 WITH LLVM-exception, an oracle first,
and component proofs driven by cerastes milestones. Read or cite external sources, write original definitions,
and keep dependency licenses and externally fetched corpora separate from the published tree. Lean, Mathlib and
FloatLib are the approved proof dependencies. Use CompCert's interpreter as an external research tool and cite it
when publishing results obtained with it. Toolchain pins and setup belong to formalizations.

- **F0 (K1).** Assess Silicon reports #1045, #1046, #1039, #1016, #656 and #573 against the pinned verifier.
  Compare the published reproductions and controls with shapes that cerastes emits.
- **F1 (E2, K2).** Compare the expectations for the 714 C and 67 C++ verified tests with a `main` against independent
  C interpreters and native runs with sanitizers. Compare native C++ with EDG-lowered C. Confirm disagreements
  using matching cerastes builds. Generated drivers for other tests are future work.
- **T1 and T3.** Model the prelude axioms and contract satisfiability (records 0033–0036), and prove the attained
  minimum for permission families (record 0081 item 1).
- File confirmed defects under [cerastes bugs](../cerastes_bugs/README.md). Notify the owner immediately of wrong
  verification. Cerastes remediation belongs to Claude's sessions.

The [research archive](../pending/formalizations/README.md) retains coverage surveys, source and licensing
classifications, and the distinctions between observations and unverified claims. Cerastes question 632 keeps the
Rocq developments as references and uses Lean with FloatLib for proof work.

## Component units and triggers

Each unit defines the feature's executable semantics, states cerastes's verification rule, proves that rule under
the stated model, and supplies examples for the oracle and compilers. The trigger is when to plan the unit. D1 is
days, D2 is one to four weeks, D3 is one to three months, and D4 is longer or research-level.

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

## Parked work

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

## Decisions still open

The owner deferred these until the first component.

1. The standing Lean axiom policy, including whether named modules may use the compiled-checking trust
   associated with `bv_decide`. Keep the theorem dependencies and the trust inventory explicit.
2. Whether the rules for authors and source provenance need tightening, and whether to allow marked,
   separately licensed external test programs in the tree instead of fetching them.
3. Whether to reopen any parked work. The research proposes T5 and E3 for M4.8 planning.
