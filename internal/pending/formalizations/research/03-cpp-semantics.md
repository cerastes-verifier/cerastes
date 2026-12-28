# Formalizations of C++: what exists and what does not

Researched 2026-12-27. Every fact carries one of: **[read: source]** (read today), **[memory]** (training data, not
confirmed today), **[inferred]** (my reasoning). Nothing was built or run.

## 0. Summary

1. **No formal semantics was found for rows 2 and 4** (dependent form versus instantiation; concept requirements with
   contracts), and none with a logic for row 1. These must be written by the project. The smallest setting is in section 5.
2. **BRiCk now has an operational semantics with an adequacy proof** (`model/opsem/`, a CEK machine), not only axioms.
   This corrects `references.md` section 1 [read: BRiCk `8e71f2e`, `model/opsem/machine.v`, `adequacy.v`].
3. **BRiCk has a deep syntax for templates but no logic over it** [read: `syntax/core.v`, `syntax/templates.v`].
4. **Rows 6 to 10 and most of row 13 have strong prior art** (BRiCk; Ramananandro for construction and destruction).
5. **Norrish's HOL4 semantics (about 2007) has a template phase**, with no overload resolution and no `const`; its
   sources were not found.
6. **Suggestion [inferred]:** do not rest row 2 only on a proof about C++. The front end holds both the dependent form
   and every instantiation, so the correspondence can also be *checked per instantiation* (translation validation).

## 1. Sources read today, and what was not read

Read:
- BRiCk, shallow clone at `8e71f2e` (2026-12-27): file list, `syntax/{core,untemp,templates,translation_unit}.v` (parts),
  `model/opsem/{machine,adequacy,unsupported_sound}.v` (headers), `logic/expr.v` (parts), `LICENSE-BedRock`, SPDX lines.
- Ramananandro's pages http://gallium.inria.fr/~tramanan/cpp/ and `/construction/`; `construction.tbz2` (file list,
  README, two headers).
- Norrish report https://trustworthy.systems/publications/nicta_full_text/1203.pdf (contents, introduction, template
  section extracts, section 7).
- AFP entries https://www.isa-afp.org/entries/CoreC++.html and `/FeatherweightJava.html`.
- K: repository tree, `LICENSE` head, `README.md`, greps of `template.k` and `overloading.k`.
- `robobryce/cpp-lean`: README, file tree (names only).
- https://eel.is/c++draft/temp.res (the IFNDR clause); https://arxiv.org/abs/2212.13754 (abstract).
- `gh api` repository facts; web search result summaries (marked "search only" below).

**Not read:** the two POPL papers, the thesis PDF, the layout archive; the Wasserrab paper and theories; Siek and Taha
(the publisher refused: 503 and 403); Dos Reis and Stroustrup; Gregor et al.; the F_G paper; Featherweight Go; the
Prusti closure paper; the Gobra papers; any WG21 paper on contracts; most of K's `.k` files; BRiCk's `cpp2v` sources
beyond greps. All repositories other than BRiCk, K and cpp-lean were checked for licence and date only.

## 2. Catalogue

Status: C = confirmed today (primary source), P = partly (search summary or metadata only), M = from memory.

| Name | What it formalizes | Tool | Exec.? | Standard | Licence | URL | Activity | St. |
|---|---|---|---|---|---|---|---|---|
| BRiCk logic | C++ program logic (wp) over a Clang-derived AST; concurrency | Rocq + Iris | no | C++ (version flag, C++17 distinguished) | mostly BedRock (LGPL-2.1 + network addendum); 2 files AGPL-3.0-or-later; some MIT-0, BSD-3, Apache | https://github.com/SkylabsAI/BRiCk | pushed 2026-12-27, 120 stars | C |
| BRiCk `model/opsem` | CEK machine for the same AST; adequacy of the logic for an "incomplete" variant | Rocq | computes on concrete AST (stated in `machine.v`) | same | BedRock | in BRiCk; says it ports `SkylabsAI/brick-lean`, which returns 404 | 2026 | C |
| Ramananandro, Dos Reis, Leroy, construction and destruction (POPL 2012) | ctor/dtor order, subobjects, virtual bases, dynamic type, RAII | Coq 8.2pl1 | ? | none named | **none granted**: README says "Copyright (C) 2009-2011 ... WITH NO WARRANTY"; bundled CompCert files GPL v2+ / INRIA non-commercial | http://gallium.inria.fr/~tramanan/cpp/construction/ | dead (2012) | C |
| Same authors, object layout (POPL 2011) | multiple-inheritance layout, Itanium-based | Coq 8.2pl1 | ? | none named | no licence on the page | http://gallium.inria.fr/~tramanan/cpp/object-layout/ | dead | P |
| Ramananandro thesis (2012) | both, plus a verified compiler for a C++ subset | Coq | ? | none named | no licence on the page | http://gallium.inria.fr/~tramanan/cpp/ | dead | C (page) |
| CoreC++ (Wasserrab, Nipkow, Snelting, Tip; OOPSLA 2006) | multiple inheritance: calls, field access, two casts; type safety | Isabelle/HOL | ? (M: code generation) | none named | BSD | https://www.isa-afp.org/entries/CoreC++.html | maintained: release Isabelle2026, 2026-10-26 | C |
| Norrish, "A Formal Semantics for C++" (QinetiQ-funded report) | name resolution, then templates, then dynamics incl. exceptions, MI, virtual, lifetimes | HOL4 (2007-10-13 snapshot) | no (relations) | ISO edition of the time (M: C++98/03) | report: not stated; sources: not found | https://trustworthy.systems/publications/nicta_full_text/1203.pdf | dead; no sources found in the HOL4 repository | C (report) |
| K C semantics, C++ part (Hathhorn) | executable translation and execution semantics, incl. overloading, templates, classes, exceptions | K | yes | C++14 (M) | UIUC/NCSA | https://github.com/kframework/c-semantics | pushed 2022-02-01, 335 stars | C (tree) |
| Siek and Taha (ECOOP 2006, LNCS 4067) | template instantiation incl. specialization; type safety | Isabelle (search summary) | no | C++03 era | paper closed; proof scripts not found | DOI 10.1007/11785477_19 | - | P |
| Dos Reis and Stroustrup, "Specifying C++ concepts" (POPL 2006; N1886) | checking templates against C++0x-style concepts | pen and paper (M) | no | C++0x proposal | - | https://www.open-std.org/JTC1/sc22/wg21/docs/papers/2005/n1886.pdf | - | P |
| Gregor et al., "Concepts" (OOPSLA 2006) | language design and compiler (ConceptGCC) | not a formalization (M) | - | C++0x | - | https://www.cs.kent.edu/~jmaletic/cs69995-PC/papers/gregor-06.pdf | - | P |
| Siek and Lumsdaine, F_G (PLDI 2005) | System F with concepts, models, where clauses; translation to System F | pen and paper; Isabelle proof of type preservation (M) | no | none | - | not fetched | - | M |
| `cpp-lean` | restates each clause of the working draft, incl. `Overloading/`, `Concepts/`, `Ifndr/` | Lean 4 | partly (`#guard` checks) | draft, 2026-12 | **no licence (all rights reserved)** | https://github.com/robobryce/cpp-lean | created and last pushed 2026-12-18, 0 stars | C |
| `eDieSeL` (was eDSL) | Lean DSLs naming C++26; working part is x86-64 checking (search summary) | Lean 4 | ? | GNU C++26 (claimed) | Apache-2.0 | https://github.com/Irvinwop/eDSL | 2026-10-26, 2 stars | P |
| Tews et al. (VFiasco/Robin) | denotational semantics of a C++ subset | PVS | ? | C++98 (M) | ? | not fetched | dead (M) | P |
| VeriFast C++ (Mommen, Jacobs 2022) | tool rules: members, overloading, conversions, ctors/dtors, references, new/delete, MI, virtual; **no templates** | tool; no formal semantics claimed in the abstract | the tool | - | MIT (LICENSE.md head) | https://arxiv.org/abs/2212.13754 | repo pushed 2026-10-09 | C |
| VerCors | C++/SYCL support: no formalization found | tool | - | - | MPL-2.0 | https://github.com/utwente-fmt/vercors | 2026-12-27 | P |
| Cerberus | C, not C++; no C++ extension found | Lem | yes (M) | C11 | not classified by GitHub | https://github.com/rems-project/cerberus | 2026-12-14 | P |
| Featherweight Java (AFP) | classes, casts; no generics in this entry (M) | Isabelle/HOL | no | Java | BSD | https://www.isa-afp.org/entries/FeatherweightJava.html | release 2026-10-26 | C |
| Featherweight Go (OOPSLA 2020) | structural generics; monomorphisation as type-preserving bisimulation | **pen and paper**; artifact tests it | artifact | Go | artifact CC BY-NC-ND 4.0 (search summary) | https://arxiv.org/pdf/2005.11710 ; https://zenodo.org/records/4048298 | - | P |
| RefinedRust traits (OOPSLA 2026) | trait specifications supplied by impls; monomorphisation | Rocq | no | Rust | ? | https://iris-project.org/pdfs/2026-oopsla-refinedrust2.pdf | 2026 | P |
| a-mir-formality | Rust type and trait rules | PLT Redex / Rust model (M) | yes (M) | Rust | Apache-2.0 | https://github.com/rust-lang/a-mir-formality | 2026-12-22 | P |
| Chalk | trait solving as logic programs | Rust | yes | Rust | not classified | https://github.com/rust-lang/chalk | 2026-10-12 | P |
| Creusot; Verus | trait specifications with impl refinement (tools) | Why3; Z3 | tools | Rust | LGPL-2.1; MIT | github.com/creusot-rs/creusot ; verus-lang/verus | active | P |
| Prusti closures (OOPSLA 2021) | specification entailment for closures, first-order encoding | tool; soundness proof not confirmed | - | Rust | MPL-2.0 (references.md) | https://www.cs.ubc.ca/~alexsumm/papers/WolffBilyMathejaMuellerSummers21.pdf | - | P |
| Liskov and Wing; Leavens and Naumann | behavioural subtyping, specification refinement | pen and paper (M) | no | - | - | not fetched | - | M |
| Crane | Rocq-to-C++ extraction; **no C++ semantics** | Rocq plugin | - | - | LGPL-2.1 | https://github.com/bloomberg/crane | 2026-12-27 | C |
| MCQC | the same kind of extractor; no C++ semantics (M) | - | - | - | repository lookup under `trailofbits/mcqc` returned nothing | - | - | M |

No formalization found (searches listed in section 5): C++20 concepts as standardized; C++ argument-dependent lookup
on its own; `constexpr`/`consteval` evaluation; C++26 contracts (P2900); implicit object creation (P0593);
mechanized "Safe C++" lifetime models (not searched beyond `references.md` section 10).

## 3. BRiCk in detail

Paths are under `rocq-skylabs-brick/theories/lang/cpp/` [read: clone `8e71f2e`].

| Row | Where | State |
|---|---|---|
| 1 template verified once | syntax only: `syntax/core.v` (`Tparam`, `Ndependent`, `Eunresolved_*`, "meaning is deferred to template substitution"), `syntax/templates.v` (`Mtranslation_unit`), `syntax/{mcore,mtraverse,mtyped}.v`, `mparser/`; `syntax/untemp.v` turns template-free terms back and fails on the rest | **absent from the logic**: no file in `logic/` gives a rule for a dependent term |
| 2 correspondence | none | **absent** |
| 3 specializations, instances | `Minstance_table` in `templates.v`; `translation_unit.v` `instantiate` (template aliases) | bookkeeping only; instances are verified as ordinary code [inferred] |
| 4 concepts | `parser/expr.v` `Econcept_specialization (nm) (val : option bool)`; `cpp2v` `ModuleBuilder.cpp` `EvaluateRequiresClause` | a concept is a boolean computed by Clang; **no contracts on requirements** |
| 5 compile time | `Sif_consteval` in `syntax/core.v`; constants come from Clang [inferred] | no semantics of constant evaluation |
| 6 references, temporaries | `logic/expr.v` (temporaries threaded as `FreeTemps` to the end of the full expression, citing [class.temporary]), `logic/destroy.v`, `model/opsem/ref_sound.v` | present |
| 7 new/delete | `logic/new_delete.v`, `model/opsem/new_delete_sound.v` | present, incl. arrays |
| 8 classes | `logic/{initializers,destroy,call,func}.v`, `model/opsem/{ctor,init,mcall,class_call}_sound.v` | present |
| 9 evaluation order | `semantics/evaluation_order.v` (`order_of` by language version, `since_cpp17`) | present; the machine does **not** detect unsequenced side effects, e.g. `(x = 1) + (x = 2)` (`adequacy.v`) |
| 10 const | `logic/const.v` (`wp_make_const`) | present |
| 11 lambdas | `Elambda (name) (captures)`; `logic/expr.v` `wp_init_lambda`: initialisation of the closure class from an initializer list (one axiom) | present as closure classes; no quantifiers as lambdas |
| 12 contracts | no match for `P2900` or `contract_assert` | **absent** |
| 13 inheritance, virtual, dynamic type | `logic/{dispatch,dynamic_cast,typeid}.v`, `semantics/{dispatch,subtyping}.v`; virtual bases in `destroy.v` and the machine | present |
| 13 exceptions | "the AST has no `throw` and no `try`" (`machine.v`); two rules in `stmt.v` marked "unsound in the presence of exceptions" | **excluded** |
| 13 layout, representation | `logic/{layout,object_repr,vstruct_layout,raw}.v`, `semantics/ptrs.v`, `model/inductive_pointers*.v` | present, abstract |
| 13 concurrency | `logic/atomics.v` | present |
| 13 standard library | not checked | ? |

**Lifetime limit stated by the authors** (`adequacy.v`): a member call on an object after the end of its lifetime
(`s.~S(); s.f();`) is not detected, and BRiCk's rules accept it. Do not copy those rules for row 6 or 8 unchanged.

**Axiomatic part.** 375 lines begin with `Axiom`/`Axioms` in `logic/*.v` (my regex, attributes and indentation
allowed): `expr.v` 137, `pred.v` 61, `wp.v` 27, `atomics.v` 23, `stmt.v` 22, `builtins.v` 19, `operator.v` 12,
`expr_bitfield.v` 12. (`references.md` counted 333.)

**What the model adds.** `model/opsem/` (34 files, 16,920 lines) proves rules of the logic against the machine. Limits,
all stated in the files: adequacy is about the *incomplete* machine only; at a "gap" that machine loops, so the rule
holds vacuously; the arithmetic relations are trusted; the memory is abstract with no `StateInterp` instance; one
lemma (`end_provides_storage`) is admitted. 23 lines in `model/` match `Admitted|admit` (not examined). Whether it
compiles was not checked.

**Licences.** `LICENSE-BedRock` = LGPL-2.1 plus a network-use source-offer addendum. 435 `.v` files of the repository
mention it. SPDX lines in `.v/.cpp/.hpp`: 25 "LGPL-2.1 WITH BedRock Exception" (two wordings), 67 MIT-0, 23
BSD-3-Clause, 2 AGPL-3.0-or-later (`semantics/subtyping.v`, `semantics/dispatch.v`), 1 Apache-2.0, 1 Apache-2.0 WITH
LLVM-exception. **Nothing from the BedRock or AGPL files may be copied into the verifier.**

## 4. Coverage matrix

Y present, P partial, N excluded or absent, ? not checked. "K" and "cpp-lean" cells come mostly from file names, so
they say that a topic is addressed, not that it is right.

| Row | BRiCk | Ramananandro | CoreC++ | Norrish | K C++ | cpp-lean |
|---|---|---|---|---|---|---|
| 1 template verified once | N (syntax only) | N | N | N (instantiates first) | N (runs instances) | N |
| 2 dependent = instantiated | N | N | N | N | N | N (P: states IFNDR clauses) |
| 3 specializations, instances | P (tables) | N | N | P (instantiation, specialization order) | P (`template.k`) | ? |
| 4 concept contracts | N (boolean) | N | N | N (predates) | N (no concept file) | N (P: lists concepts) |
| 5 compile-time evaluation | N | N | N | N | P (`translation/constant.k`) | ? |
| 6 references, temporaries | Y | ? | ? | P (no const ref from rvalue) | P (`reference.k`) | P |
| 7 new/delete | Y | ? | P (`new`, M) | P (no delete, no placement new) | P (`new.k`) | P |
| 8 classes, ctor/dtor | Y | Y (order, arrays, virtual bases) | P (no ctor/dtor semantics, M) | Y | P | P |
| 9 evaluation order | Y | N (statement language) | ? | P (C model, M) | ? | ? |
| 10 const | Y | ? | ? | N (only UB on writing const memory) | ? | ? |
| 11 lambdas | P (closure class) | N | N | N (predates) | ? (no file by name) | ? |
| 12 contracts P2900 | N | N | N | N | N | ? |
| 13 inheritance, virtual | Y | Y | Y | Y (MI) | ? | ? |
| 13 exceptions | N | N (?) | N (?) | Y | P (`try.k`, `exception.k`) | P (`Exceptions/`) |
| 13 layout/ABI | P | Y (layout paper) | P (subobject model) | ? | P (`alignment.k`, `bitsize.k`) | ? |
| 13 overload resolution | N (Clang) | N | N | N (stated omission) | Y? (`overloading.k`, 1,116 lines, with TODOs) | P (`Overloading/`) |

## 5. Gaps, difficulty, dependencies

Scale: D1 days; D2 1 to 4 weeks; D3 1 to 3 months; D4 over 3 months or research-level.

**Verdict on the expectation that rows 1, 2, 4, 5 are mostly gaps: confirmed** for mechanized semantics with a logic.
Nuances: row 1's instantiation (not dependent verification) has Siek and Taha and Norrish; row 3 is partly covered;
overload resolution is executable in K. "Not found" means: web searches for template semantics and two-phase lookup,
C++20 concept formalization, overload resolution/ADL mechanization, constexpr semantics, P2900 formal semantics,
object lifetime/P0593, trait-refinement soundness, Lean 4 C++ semantics, plus the trees listed in section 1. No
digital-library or citation-graph search was made.

### 5.1 The calculus for rows 1, 2 and 4 (call it FCT) [inferred, design proposal]

Smallest language in which both claims can be stated:
- **Types** `τ`: integral types each with `(min, max, rank, signedness)`; `bool`; opaque class types `S` (no members);
  type variables `T`; symbolic `prom(τ)` and `common(τ, τ)`.
- **Program** `Δ`: an ordered list of declarations in namespaces: functions and operator functions (incl. hidden
  friends), function templates `template<C T>`, explicit specializations, concepts
  `C<T> = requires(params) { e -> R; ... } && atomic...`, each requirement with a contract `{P} {Q}`; each function
  with a contract.
- **Bodies**: locals, assignment, `if`, `while` with invariant, `return`, calls (qualified and unqualified), builtin and
  overloadable operators, value parameters and `const&`. Add the heap (one `ref` cell) only in a second version.
- **Judgments**:
  - `Δ; Γ ⊢ lookup(n, args) = D` (ordinary lookup at definition, plus ADL at the point of instantiation);
  - `Δ ⊢ select(D, argtypes, valuecats) = d, conversions` (viability, conversion ranks, then more-constrained; a partial
    function, ambiguity = rejected);
  - `Γ; C ⊢dep e ⇝ ê : τ` (elaboration of the dependent form; calls on `T` become *requirement calls* `req_j`);
  - `Δ_poi; Γσ ⊢ eσ ⇝ e'` (ordinary elaboration of the instantiation);
  - `⊢ {P} ê {Q}` (program logic with `min_T`, `max_T` universally quantified and `req_j` used only through its contract);
  - a small-step semantics of elaborated terms with a stuck state for undefined behaviour (signed overflow).

**Theorems.**
- **T1, correspondence.** If `eligible(t)` and `σ` satisfies the constraints, and `Δ_def ⊆ Δ_poi`, then
  `elab(Δ_poi, body σ) = (elab_dep(body))σ`, where the right side replaces each `req_j` by `select(Δ_poi, ...)` and
  evaluates `prom`/`common`.
- **T2, parametric soundness.** If `⊢ {P} elab_dep(body) {Q}` holds for all symbolic limits satisfying the stated side
  conditions (e.g. `min_T <= 0 <= max_T`), then every eligible `σ` satisfies those side conditions and the instantiation
  satisfies `{Pσ}{Qσ}`.
- **T3, refinement.** For each requirement use `j` with `d = select(Δ_poi, op_j, τσ)` and contract `{Pd}{Qd}`:
  `req_j.pre ⊢ Pd` and `req_j.pre(old) ∧ Qd ⊢ req_j.post`, composed with the argument and result conversions. Then T2
  with all obligations gives `{Pσ}{Qσ}`.
- Partial correctness first; T3 with recursion needs induction on execution steps (an overload may call the generic
  function again), and total correctness needs a measure across the `req` boundary.

Three points where the plan's wording needs care [inferred]:
1. `ovl.post ==> req.post` alone ("plug-in match") is sound but stricter than needed; the relaxed form assumes
   `req.pre` in the old state.
2. With permissions the obligation is a frame statement, not an implication:
   `req.pre ⊢ ovl.pre * F` and `F * ovl.post ⊢ req.post`. A boolean implication would lose or duplicate permissions.
3. The overload must be the one selected **at the use in the body**, not the one selected by the concept's
   requirement-expression: value category, `const`, conversions and the visible set can differ.

**The standard does not give T1 for free.** A program is ill-formed, **no diagnostic required**, if a construct in the
hypothetical instantiation is interpreted differently from an actual one [read: eel.is/c++draft/temp.res, (6.8)]. A
compiler may accept such a program, so the eligibility checker or a check per instantiation must refuse it.

**Making T1 checkable [inferred].** For each instantiation, compare the front end's instantiated IR with the
substitution of the dependent IR, and reject on any difference. Then T1 for full C++ is no longer assumed; what must be
proved is only that the comparison is sound (about D2), and the calculus proof of T1 becomes assurance for the design
of the eligibility rules.

### 5.2 Gap list, in the priority I would take them [inferred]

| Pri | Gap (row) | What to state | Nearest prior art | D | Why | Depends on |
|---|---|---|---|---|---|---|
| 1 | Refinement obligation (4) | T3, pen and paper with permissions | Liskov-Wing, Leavens-Naumann; Prusti per-impl check (references.md §11); RefinedRust traits; Creusot | D2 | known rule, new setting (selection, conversions) | contract semantics |
| 2 | Parametric soundness (1) | T2 for integral `T` and opaque `T` | parametric VC arguments; F_G translation; FG monomorphisation | D2 | substitution lemma on symbolic constants | side conditions on limits |
| 3 | Checked correspondence (2) | soundness of the per-instantiation IR comparison | translation validation | D2 | finite syntactic comparison modulo substitution and promotion | front-end IR |
| 4 | FCT definitions and tests (1, 2, 4) | section 5.1 as a written definition with examples and counterexamples | Siek-Taha; Norrish phases 1-2; Dos Reis-Stroustrup | D2 | design work, no proof | 1, 2 |
| 5 | Mechanized T1-T3 on FCT | in Lean or Rocq | none for concepts; AFP Featherweight Java for shape | D4 | no model of select + constraints + refinement to copy | 4 |
| 6 | Overload set and selection (2, 4) | `lookup`/`select` for the accepted fragment, tested against two compilers | K `overloading.k`; cpp-lean `Overloading/` (read only); [over.match] | D3 | large rule set; fragment keeps it bounded | accepted fragment |
| 7 | Concept satisfaction and subsumption (4) | normalization, atomic constraint identity, subsumption | [temp.constr]; no formal source found | D2 | small, well specified in the standard | none |
| 8 | Specializations, recursion, fallback (3) | which declaration an instance denotes; well-founded verification of mutually recursive instances | Siek-Taha; Norrish partial-specialization order | D2 | function templates have only explicit specialization | 2 |
| 9 | Trusted compile-time values (5) | which values are taken from the front end; that they match the verifier's arithmetic and UB model | C arithmetic semantics; differential tests | D1 (ledger and tests); D4 (a semantics of constexpr) | trust the compiler, test it | none |
| 10 | Contract semantics (12) | meaning of pre/post/`contract_assert` as specifications: parameters in post, `const`-ification, side effects, evaluation semantics | [basic.contract], P2900R14; no formal source found | D2 | prose rules; decisions more than proofs | none |
| 11 | References and lifetime (6) | dangling as stuck; lifetime extension | BRiCk `expr.v`, `destroy.v`; Ramananandro | D2 | prior art exists, mind BRiCk's stated limit | permission model |
| 12 | Evaluation order (9) | sequencing relation incl. unsequenced-write UB | BRiCk `evaluation_order.v`; [intro.execution], [expr] | D1-D2 | transcription; add the check BRiCk lacks | none |
| 13 | Construction and destruction (8) | member and subobject order, destructor obligations | Ramananandro; BRiCk `initializers.v`, `destroy.v` | D2 (members); D3 (bases, virtual) | existing definitions, different logic | layout of predicates |
| 14 | new/delete (7) | allocation permissions, matching forms, arrays | BRiCk `new_delete.v` | D1-D2 | transcribe | heap model |
| 15 | const (10) | permission of const objects, `mutable`, `const_cast` writes | BRiCk `const.v` | D1-D2 | transcribe | heap model |
| 16 | Lambdas, quantifiers (11) | closure as class; a quantifier lambda denotes a pure formula (purity, no captures mutated, triggers) | BRiCk `wp_init_lambda`; Prusti closures | D1 (closures as classes); D2 (quantifiers) | the quantifier meaning is the project's own | pure functions |
| 17 | Later features (13) | exceptions: Norrish 5.6, K, Nagini design; layout: Ramananandro; MI: CoreC++; lifetime/P0593: nothing formal found (D4) | as named | D3 each; D4 for P0593, aliasing | - | 13 |

## 6. Recommended reference per row

The source to state and test a rule against. Where no formal one exists, the standard wording is named.

| Row | Reference |
|---|---|
| 1 | FCT, to be written; [temp.res], [temp.dep] as the normative text |
| 2 | [temp.res] (incl. the IFNDR clause) and [temp.point], [temp.dep.res] |
| 3 | [temp.expl.spec], [temp.inst]; Siek and Taha for the model of instantiation |
| 4 | [temp.constr], [expr.prim.req], [over.match]; Leavens and Naumann for refinement |
| 5 | [expr.const], [meta]; two compilers as differential oracles |
| 6 | [dcl.init.ref], [class.temporary]; BRiCk `logic/expr.v` |
| 7 | [expr.new], [expr.delete]; BRiCk `logic/new_delete.v` |
| 8 | Ramananandro, POPL 2012 (the paper); BRiCk `initializers.v`, `destroy.v` |
| 9 | [intro.execution] and [expr]; BRiCk `semantics/evaluation_order.v` |
| 10 | [dcl.type.cv]; BRiCk `logic/const.v` |
| 11 | [expr.prim.lambda]; BRiCk for the closure class |
| 12 | [basic.contract], [stmt.contract.assert] with P2900R14 |
| 13 | CoreC++ (MI dispatch and casts); Ramananandro (dynamic type in ctor/dtor, layout); Norrish (exceptions) |

Bracketed section names are standard stable labels [memory], except [temp.res] and the contract labels [read].

**Licence rule for all of the above [inferred, not legal advice]:** AFP (BSD), K (NCSA), a-mir-formality and eDieSeL
(Apache-2.0) and VeriFast (MIT) are permissive; keep their notices. BRiCk (LGPL with addendum, AGPL), MPL-2.0 tools,
Creusot and Crane (LGPL-2.1) are read-only references. Ramananandro's archive and cpp-lean grant no licence: read and
cite only. The Featherweight Go artifact is no-derivatives.

## 7. To confirm by reading or building

1. Read Siek and Taha (obtain the paper and any Isabelle scripts, possibly from the authors): which lemmas carry over
   to FCT, and whether two-phase lookup is modelled at all.
2. Read Norrish sections 3 and 4 in full; ask the author for the `qinetiq-cpp` sources and their licence.
3. Build BRiCk and check `adequacy.v` compiles; list what the 23 `Admitted|admit` matches are; confirm which axioms of
   rows 6 to 10 are proved against the machine rather than vacuous (gap forms).
4. Run K's C++ part (unmaintained since 2022) on overload examples before relying on `overloading.k` as an oracle.
5. Read the POPL 2012 paper and test-build nothing from Coq 8.2: transcribe definitions from the paper.
6. Fetch F_G, Dos Reis-Stroustrup, the RefinedRust trait section and the VerusBelt scope: any of them may hold a
   mechanized "interface contract implies every implementation" theorem. None was confirmed.
7. Search digital libraries for 2020 to 2026 work on C++20 concepts, constexpr and P2900 before claiming novelty for
   row 4: web search found nothing, which does not prove there is nothing.
