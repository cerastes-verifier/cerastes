# External references for cerastes: Vermilion, FloatLib, BRiCk, Krebbers' thesis (CH2O), (section 7) DiVincenzo's thesis, and (section 8) fold and unfold synthesis and magic wands, and (section 9) Rocq and C++: Crane, OxCaml's Lean back end, Ramananandro's thesis, and (section 10) Safe C, and (section 11) Viper's front ends for C++ features: Prusti, Gobra, Nagini, and (section 12) x86-64 assembly and intrinsics (the lane MA), and (section 13) three assessments as they stood in `plan.md`, and (section 14) corrections and additions from the formalizations research of 2026-12-27

**2026-12-27: section 14 corrects sections 1, 4, 6, 9 and 12 in places and adds to them; read it with them.**

Researched 2026-12-04. Sources:
- the blog post, via WebFetch;
- shallow clones of the three repositories, each in its own directory under the scratchpad;
- the pinned Silicon in `third_party/silicon`;
- the thesis PDF, extracted with `pdftotext` (section 6 below);
- CH2O's `LICENSE` file on GitHub.

**[read]** means read from a source. **[inferred]** means my own judgement. Every page loaded (sections 1 to 6;
section 7, added 2026-12-06, says which pages it read).

## 1. Facts

| | Vermilion (blog + repo) | FloatLib | BRiCk |
|---|---|---|---|
| What | **[read]** An experimental Lean 4 back end for Verus (Rust). It branches at Verus's SST, "before the SMT-specific encoding". A Rust adapter writes a versioned S-expression IR, and Lean turns it into readable theorems, one per VC. The `vrml` tactic ladder (`grind`, `omega`, `bv_decide`, `nlinarith`, and cvc5 with proof reconstruction) closes most of them. Failed ones go to editable "proof twins" written by hand or by an AI agent. | **[read]** A Lean 4 library for verified floating-point arithmetic: executable formats refined against real-valued specifications, plus the tactics `float_decide`, `roundoff` and `interval`. | **[read]** "A program logic for verifying concurrent C++ in Rocq". It is an Iris separation logic. `cpp2v` turns Clang ASTs into Rocq terms. |
| Maturity | **[read]** A research prototype ("first built in a few days", "rough edges"). 25 commits on main, 72 stars; last commit 2026-11-04. About 5.6k lines of Lean and 11k of Rust (my count). Case studies: merge sort (31 of 40 obligations automatic), binary search, dalek-lite field arithmetic (partly). Out of scope: ghost memory (`PointsTo`, raw pointers), statics, concurrency, floats ("frontier features"). Measured slowdown against Z3: median 4.2× on five examples, about 16× over 180 cases. | **[read]** Version "4.3" (2026-12-02). 43 commits, 100 stars, no GitHub releases; about 1,935 Lean files and 418k lines (my count). Paper: arXiv 2609.19352. All 127.7M Berkeley TestFloat level-1 vectors match on values and flags, but the campaigns exclude binary80. Axiom audit: only `propext`, `Classical.choice` and `Quot.sound`; no `sorry`. Codex helped with proofs. | **[read]** Industrial and active: 7,423 commits, 114 stars, last commit 2026-12-03. About 606 `.v` files and 120k lines. The C++ semantics is **axiomatic**: 333 `Axiom` declarations in `logic/*.v` (`wp_operand_new`, `wp_operand_delete`, …). |
| License | **[read]** `Apache-2.0`, without the LLVM exception. | **[read]** `MIT`. `third_party/` has its own licenses. | **[read]** Mostly `LicenseRef-BedRock`: **LGPL-2.1 plus a network addendum** in the AGPL style (409 of 606 `.v` files carry it). `semantics/subtyping.v` and `semantics/dispatch.v` are **`AGPL-3.0-or-later`**. cpp2v's Clang-derived files also carry `Apache-2.0 WITH LLVM-exception`. A few files are MIT-0, BSD-3-Clause or Apache-2.0. |
| Toolchain | **[read]** Lean `v4.33.0` with Mathlib (by elan and Lake), Rust (rustup), a Verus fork (`ilyasergey/verus`), and a C toolchain. | **[read]** Lean `v4.36.0` with Mathlib (`lake exe cache get`). | **[read]** Rocq, Iris, stdpp, Flocq, Elpi and Equations, with dune ≥ 3.26, built through the `SkylabsAI/workspace` meta-repo. The exact Rocq version is pinned there; I did not read it. cpp2v needs LLVM 20 to 23. |

### FloatLib's floating-point semantics [read]

- **Formats.** IEEE 754-2019 binary16, 32, 64 and 128, bfloat16, decimal32, 64 and 128 (BID and DPD), posits, FP8/6/4, and fixed point after TR 18037.
- **Values and rounding.** Subnormals, signed zeros, infinities, NaNs and the status flags are modelled, **with flags returned as data**. All five rounding directions are covered.
- **Basic operations.** `+ - * /`, `fma`, `sqrt`, conversions, comparisons and `roundToIntegral` are proved correctly rounded, with the flags.
- **Elementary functions.** `ExecFloat.Binary.CorrectlyRounded` has the 30 functions IEEE 754 clause 9.2 recommends, plus `pow`: `exp`, `log`, `expm1`, `logp1`, `exp2`, `log10`, `sinPi`, `atan2`, `hypot`, `rootn` and the rest. Each is proved to be "the real function rounded once", in every direction, for finite inputs in the theorem's domain.
- **Gaps.** At infinities, NaNs and outside the domains, the results are definitions without theorems. The fast `Configured.Transcendentals` kernels, `sin` and `cos` among them, have no proved bound. `is754version2019` is still `false`.
- **Error analysis.** `roundoff` generates forward and backward error-bound theorems for programs written over Lean's `Float` and `Float32` through their Binary64 and Binary32 models. Rump's summation bound and the Jeannerod–Rump dot-product bound are proved.
- **No C semantics.** FloatLib names its operations after C23 Annex F, Table F.2, but does not model C itself. On errno, one file says: "a value model, without C memory or errno mutation".

### What the pinned Viper already has [read, `third_party/silicon/silver/.../BackendTypeFactories.scala`]

`FloatFactory(mant, exp, roundingMode)` maps a Viper domain to the SMT-LIB sort `(_ FloatingPoint e m)`, with `fp.add`, `fp.mul` and the rest under one of RNE, RNA, RTP, RTN or RTZ. Silicon has a test for it (`SiliconBackendTypeTest.scala`).

**[inferred]** So the plan's statement "Z3 cannot perform real analysis" needs one qualification. Z3 can decide IEEE arithmetic bit-precisely, and cerastes's toolchain already exposes that. What Z3 lacks:
- transcendental functions;
- scalable proofs that mix floats with reals, such as an error bound `|fl(e) − e| ≤ k·u·Σ|…|`, because multiplication and division are bit-blasted.

Those two gaps are exactly where FloatLib is strong.

## 2. What each could do for cerastes [inferred unless marked]

**Multi-modal floating point (M8, then the milestone that builds floats).** I see three routes from Viper and SMT to Lean.

| Route | How | Verdict |
|---|---|---|
| **A. Whole obligations to Lean** (Vermilion's way) | A second VC generator branches at VIR, as Vermilion does at SST before AIR, and prints Lean theorems. | Too costly as a main path. Most of cerastes's obligations are heap and permission obligations, and Vermilion itself excludes ghost memory. It would fit only pure obligations, such as a `pure` function's float postcondition. |
| **B. Trusted facts backed by Lean** (recommended) | Viper and Silicon do all the program reasoning, with floats as `FloatFactory` backend types. Each fact Z3 cannot prove is emitted as a tagged trusted axiom or bodiless lemma (invariant 4). Examples: a `vlibm_exp` contract, an error-bound lemma, an `interval` fact about a polynomial. One generator prints both the Viper statement and its Lean twin over FloatLib's `Binary64`, and the twin is proved once per library build, not per call. | This replaces VeriFast-style lemmas with kernel-checked Lean proofs. Two things become trusted: the twin's correspondence, and the claim that SMT-LIB FP equals FloatLib's IEEE model on the fragment used. Both models claim IEEE 754, and FloatLib's side is validated by TestFloat. |
| **C. Checks per call** | `float_decide` proves closed goals by kernel computation, at 72 to 141 µs per binary64 operation [read]. | Only for constant arguments, for example a `static_assert` over float constants (the M4.4b2 style). A minor add-on to B. |

**On vlibm.** FloatLib's correctly-rounded theorems are about **FloatLib's own Lean algorithms**, not about any C code. They can serve vlibm in three ways:
- as the **specification** of a `vlibm_<name>` contract ("`r == round(exp(x))`", stated over `roundReal fmt mode`);
- as the **mathematical lemmas** inside a vlibm proof: polynomial and argument-reduction bounds through `interval`, Sterbenz's lemma, and error propagation through `roundoff`;
- not as a proof of a C implementation. That still needs cerastes to verify the C code, with B supplying the math.

The plan's wording "use its Lean proofs directly … for implementation" should be read as "for the specification and the math".

**On M7 (BRiCk).** It is a detailed, test-backed account of the C++ object model:
- `initializers.v`, `destroy.v` (construction and destruction order), `new_delete.v`, `ptrs.v` (provenance), `layout.v`, `object_repr.v`, `const.v`, `arr.v`, `evaluation_order.v`, and `dispatch.v` / `dynamic_cast.v`;
- its `tests/`, such as `constructor_l2r.v` and `base_derived_offsets.v`.

It is good reference material for M7's records, and `const.v` is also relevant to M4.6's `const` objects. It cannot be reused as code:
- cpp2v is Clang-based and cerastes uses EDG;
- the semantics are Rocq axioms, so carrying them over means re-stating them as Viper axioms, each with a record and a lint tag.

**On Vermilion.** No code to reuse: it is Rust and Lean bound to Verus. Its design is a good template for route A or B:
- a versioned, fail-closed boundary IR;
- proof twins keyed by obligation hash;
- an SMT fallback that reconstructs proofs, so Lean's kernel stays the judge;
- `docs/trust.md`'s ledger of trusted assumptions;
- a differential gate against the original verifier.

## 3. Anything to decide during M4? **Nothing now.**

What keeps a second back end possible is already true:
- **VIR** is front-end-agnostic, and every node carries a `SrcLoc` (`src/vir/vir.h`). The Viper-specific parts (integer semantics, permissions) live in `lower.cpp` and `lowered.h`, which corresponds to Vermilion's branch point.
- **The position map's** payload (`MapEntry`: category, file, line, column, message, note) is back-end-neutral. Only its key, the `.vpr` line, is Viper's, and a Lean back end would write its own map.

Two notes for later sessions, not decisions:
- **M4.5f3's lemma design.** Keep a lemma's statement separable from its proof, so that a later "proved externally" kind fits route B.
- **M8.** VIR values are only `Int` and `Bool` today; adding float types is M8's or later work.

CH2O (section 6) adds no new decision. It informs one question that is already open: 529.

## 4. Risks

| Risk | Detail |
|---|---|
| License | **BRiCk is not compatible for reuse.** LGPL-2.1 with a network addendum, and AGPL-3.0 on two files, do not mix with Apache-2.0 WITH LLVM-exception. Treat it as **ideas only**, like VerCors. The plan's line "it has a compatible license" does not match what I read (my reading, not legal advice). FloatLib (MIT) and Vermilion (Apache-2.0) are fine, and FloatLib would be a separate Lake dependency, not code copied in. |
| Toolchain | A Lean pin (elan, Lean, Mathlib's multi-GB cache) is a fourth pinned stack beside EDG, the JDK and Z3 (record 0001). Vermilion (4.33) and FloatLib (4.36) already disagree on the Lean version, and Mathlib moves monthly. BRiCk needs opam, Rocq, Iris and LLVM 23. |
| Maturity | Vermilion is a prototype (its trust document records a false green in an earlier runner). FloatLib is young (43 commits) but heavily validated. BRiCk is mature. |
| C semantics against IEEE | **[inferred]** Each needs a rule in M8's record:<br>• **`FLT_EVAL_METHOD`:** 0 on x86-64 SSE and arm64, so require 0.<br>• **Contraction:** clang fuses `a*b+c` within a statement by default, and GCC does so in GNU modes. Model both results, or require `FP_CONTRACT OFF`.<br>• **Rounding mode:** with `FENV_ACCESS` off, only round-to-nearest-even is sound.<br>• **errno:** glibc's `math_errhandling` includes `MATH_ERRNO`. errno must be a ghost global in vlibm contracts; FloatLib has no errno.<br>• **Sticky flags:** FloatLib returns flags per operation, while C's flags are sticky in `fenv`.<br>• **`long double`:** binary80 on x86-64 Linux, which FloatLib does not list or test; binary128 on aarch64 Linux; binary64 on Apple arm64.<br>• **NaN payloads:** SMT-LIB has a single NaN, which matters for bit casts.<br>• **`-ffast-math`, FTZ and DAZ:** reject.<br>• **Correct rounding:** glibc's `<math.h>` is not correctly rounded, so a correctly-rounded contract binds only vlibm's own implementations. |

## 5. First spikes

- **Floating-point bridge (at M8's planning or its float session, about 8 hours).**
  1. Hand-write three `.vpr` files on `FloatFactory(53, 11, RNE)`: a two-double midpoint, a three-term sum with an error bound (does Silicon accept `fp.to_real` and a `Real` sort?), and a bodiless `vlibm_sqrt` contract. Time them on the pinned Silicon and Z3.
  2. In a scratch Lake project that requires FloatLib, prove the Lean twins: `roundoff` for the sum, and FloatLib's correctly-rounded `sqrt` theorem for the contract.
  3. Write the correspondence table between SMT-LIB fp and FloatLib's `Binary64`, with its gaps (NaN payloads, flags, binary80).

  Output: the measurements and a decision table for route B.
- **Vermilion:** no build. At most 2 hours reading `DESIGN.md`, `docs/vcgen.md` and `docs/trust.md`, and only if route A or a Lean twin generator is planned.
- **BRiCk:** 4 to 6 hours of reading at M7's planning, after the owner rules on the license. Map M7's construct list (references, `new`/`delete`, constructors and destructors, members) onto BRiCk's axioms and tests. No build.

## 6. Krebbers, "The C standard formalized in Coq" (PhD thesis, Radboud, 2015)

**What it is [read].** The PDF loaded (227 pages, dated 2015-12-23). Its subject is **CH2O**, a formal semantics of *sequential* C11 in Coq. It comes in three versions, operational, executable and axiomatic (a separation logic), and the thesis proves they correspond. The memory model chapter (ch. 5) uses:
- a **forest of typed trees**, one per object, with permission-annotated bits at the leaves;
- **symbolic bits**: `E` for indeterminate bits, and pointer fragments;
- **pointers as paths**, `(o : τ, r⃗, i)` = object identifier, then a path through arrays, structs and unions, then a byte offset.

Doubtful cases are made undefined "so as to ensure that CH2O is safe with respect to existing compilers" (§1.5).

Not covered (§11.2.1): floating point, bit-fields, untyped `malloc` (CH2O's `alloc_τ` is typed), `const`, `restrict`, `volatile`, variadic functions, pointer-to-integer casts (undefined, §2.6.2), and concurrency.

**Licenses [read].** The thesis text is CC BY-SA 4.0. The Coq development (`github.com/robbertkrebbers/ch2o`; 91 stars, last push 2022-02-09) is under a **BSD license** whose text is BSD-3-Clause. The exceptions are four parser and printing files taken from CompCert, which are GPL-2.0, and CIL's parser files, which are BSD. The semantics proper is therefore compatible with Apache-2.0 WITH LLVM-exception, given attribution [inferred]. In practice it is a reference to state and test against, not code to import. I did not check the Coq version it builds with.

| cerastes topic | CH2O's semantics [read] | Against cerastes today [inferred] | Bears on |
|---|---|---|---|
| **Pointer ordering, "one object"** | Def. 6.3.1: `<` and `<=` are defined iff both addresses have the same **object identifier**, meaning the whole variable or allocation (the root of the tree). They are then compared by bit offset, so member order counts: `s1.a <= s1.b` is OK, `s1.a <= s2.a` is undefined. `==` across different objects requires both pointers to be strict (not one-past); one-past against another object is undefined, as in §2.5.8 with GCC's DR 260 behaviour. Dangling operands are undefined, even for `==`. | 0028 item 3's rule for `==` is the same in substance (it reports one-past across blocks). The difference is that cerastes's "one object" is a **block**: one member, or one array. In code, `&s.x < &s.y` is reported where CH2O defines it, a fail-closed completeness gap (0028 item 16). In annotations, `!(&s.x < &s.y)` holds, which CH2O contradicts. | **Question 529 (M4.8).** CH2O is the precise reading behind the owner's alternative. Adopting it in full needs a ghost "enclosing object and layout offset" for member blocks. The cheaper alternative, leaving the statement undecided across blocks of one enclosing object, never contradicts CH2O. To check: does cerastes report `==` on a freed pointer? (I did not look.) |
| **Pointer difference and `p + i`** | Def. 6.3.2: subtraction requires the **same array object** (equal frozen paths), which is stricter than comparison: `s.a - s.b` is undefined. Def. 6.3.3: `p + j` must stay within the array subobject, `0 ≤ i + j·size ≤ n·size`. | This matches record 0065 items 3 and 4, where the block is the array, and the member-array bounds. | M4.5e2 (as built). Usable as an independent check-list. |
| **Unions, effective types** | The tree records the active variant. Pointers to union variants carry a "punning allowed" mark (`•`), which is removed ("frozen") when the pointer is stored or passed. That is GCC's reading: punning only through the union lvalue. Theorem 5.7.2 proves strict aliasing (type-based alias analysis is sound). | Unions are not supported (deferred beyond M4). cerastes's typed cells are already a high-level model of the same kind. | **M8** (unions): the best available design to adapt. An active-variant ghost field per union block, plus a rule that an access through a stored or passed pointer to an inactive variant is an error. |
| **Character-type access** | `τ >∗ unsigned char` and `void` only, so `(short*)(void*)&x` is undefined (§5.2, §6.3.4). Byte addresses, byte-wise copies including padding, and `byte b⃗` values holding pointer fragments are defined. | Rejected; the plan lists "character-type aliasing" among M7's rejections. M4.6 adds `char` buffers, but not byte views of other objects. | **M8 / M7.** A bit-level model is heavy for SMT. Use CH2O as the definition of what is defined, not as an encoding. |
| **Unsequenced side effects** | Dynamic: a store **locks** the object until the next sequence point, and any access to a locked object is undefined. Every evaluation order must be free of undefined behaviour, so `x + (x = 1)` is undefined. Calls are sequence points: `assign(&x,3) + assign(&x,4)` is defined and nondeterministic. Logic (§8.4): `{P1 * P2} e1 ⊙ e2 {Q1 * Q2}`, i.e. the operands need disjoint permissions. | This is the permission reading cerastes's `unsequenced` checks (0020, 0039) implement in Viper, and a semantics to state their soundness argument against. **C only:** CH2O does not cover C++17's sequencing changes, which matters because `.c` tests also run as C++20 (BRiCk's `evaluation_order.v` covers C++). | Soundness argument (`internal/soundness/`); **M7** for C++. |
| **Uninitialized, indeterminate values** | `E` bits and `indet τ` values. Reading an uninitialized `int` and branching on an indeterminate value are undefined. `unsigned char` may read and store indeterminate bytes, but any other use (even `+ 0`) is undefined (§2.6.1, after DR 260 and DR 451). Padding is always indeterminate. | It agrees with cerastes's `uninitialized` errors at the read (0019, P4222). What CH2O defines and cerastes may refuse: copying a structure whose members are partly indeterminate (struct values are never trap representations) and byte copies. Fail closed if refused. | **M4.8** check items; **M8** (byte copies). |

**Spike (3 to 4 hours, read-only, any time before M4.8).** Port the roughly 15 example programs of chapter 2 and §6.3 as new C23 tests, with outcomes taken from CH2O's verdicts. Examples: one-past `==`, free-then-malloc `p == q`, `s1.a <= s1.b`, `s.a - s.b`, `(x=3)+(x=4)`, the `assign` pair, punning through a pointer. Run cerastes on them and tabulate agreement. Every disagreement is either a known fail-closed gap (pin it) or a finding for S10 or M4.8. This also gives S10's pointer evaluation an external oracle.

## 7. DiVincenzo, "Gradual Verification of Recursive Heap Data Structures" (PhD thesis, CMU-S3D-23-109, 2023)

Given by the owner on 2026-12-06, during the planning of M4.5f2, as a reference for recursive heap data structures
(`https://jennalwise.github.io/assets/pdf/jenna_divincenzo_doctoral_dissertation.pdf`; 143 pages). **Not every page
was loaded:** read with `pdftotext` were the contents, pages 23 to 33 (§1.3 to §1.6: the challenges of recursive
structures, the burden of auxiliary specifications, the related work on static verification), pages 80 to 82 and 87
to 88 (§4.1, §4.2, §4.6) and pages 105 to 109 (§5.3.3, §5.3.4); the rest (chapter 2's formal system, chapter 3's
symbolic execution, the evaluation's numbers, chapters 6 and 7) was only searched for keywords.

**What it is [read].** Gradual C0: a gradual verifier (static where the specification is precise, run-time checks
where it is not) for C0, a safe subset of C, built on a modified Viper and Silicon ("Gradual Viper"). Its logic is
implicit dynamic frames with recursive abstract predicates, which is cerastes's logic too.

| Topic | The thesis [read] | For cerastes [inferred] |
|---|---|---|
| **Recursive predicates** | Statically isorecursive: "programmers can specify folds and unfolds ... just as they would with mainstream static verifiers" (§1.3.2); only its run-time checker treats a predicate as its unfolding | Record 0069's and M4.5f2's written `fold`/`unfold` are the mainstream choice |
| **A list predicate** | `acyclicSeg(s, e) = s == e ? true : acc(s->val) && acc(s->next) && acyclicSeg(s->next, e)`; `acyclic(n) = acyclicSeg(n, NULL)` (§1.4): guarded by its end test, a conditional | M4.5f2's guard `p == NULL \|\| (…)` is the same idea; the `?:` spelling is M8 |
| **A traversal that keeps its list** | Fig. 1.2: `insertLast` needs a SEGMENT predicate with two pointer parameters, a loop invariant of three parts (`acyclicSeg(list, y) && acc(y->next) && acc(y->val) && acyclicSeg(y->next, NULL)`) and an inductive lemma `mergeLemma` written as a recursive function of `unfold` and `fold`: 27 lines of auxiliary specification for 18 lines of code and wanted specification | M4.5f2's loops only consume a list or call (its ports need no more); segments and lemmas are M4.5f3's (`push_all.c`'s `lseg`), and this figure is the shape to expect |
| **Loops over a list** | Invariants hold an instance over the walking pointer (`tokenListSeg(tok, NULL)`, Fig. 5.8), with `unfold`, the step, then folds in the body | Record 0070 item 10 (an instance over a local the loop assigns) |
| **`unfolding` in a contract** | `foo(x) * unfolding foo(x) in x.f >= 2` is a self-framed formula | The direct form of record 0069 item 9 |
| **Values in predicates** | Value parameters carry bounds (`sortedSeg(list, curr, curr->val)`, §4.1); its benchmarks specify the BST and AVL properties statically (§4.2) | M4.5f3's planning (value parameters); M8 (value clauses over members) |
| **Inferring folds** | "several tools (Smallfoot, jStar, and Chalice) use heuristics to infer fold and unfold statements" (§1.6.2); "Static verifiers cannot reliably unroll recursive predicates" (§1.4.1); a verifier that infers them may reject well-behaved code (§1.3.2) | Input for M4.5f4 (recursive owning fields: written or inserted folds) |
| **The annotation burden** | Table 4.1: the linked list's complete specification has 17 folds and 10 unfolds; the AVL tree's 25 and 14 | What a tutorial chapter should say honestly |

**Not found in the pages read:** pure functions over predicates with a termination argument (cerastes's getters), a
termination measure over a predicate instance, Silicon limits or options specific to recursive predicates. Its
loop-termination case study (chapter 5) argues progress through a token list, not a measure.

**License [not checked].** A thesis text; no code was taken or looked at.

## Recommendation for the plan

- **FloatLib:** belongs to M8's floating-point entry and to vlibm's `<math.h>`, and later to the milestone that builds floats, through **route B**: Viper backend floats in Z3, with trusted facts proved once in Lean.
- **Vermilion:** design reference only, for the same milestone. Not a component.
- **BRiCk:** reference for **M7**'s records (and M4.6's `const`), **ideas only**. Its license is LGPL-2.1 with a network addendum and AGPL on two files, so the plan's note that it "has a compatible license" should be corrected.
- **Krebbers / CH2O:** the reference semantics for cerastes's C memory model, and the one of the five that bears on M4:
  - its rule for "one object" answers **question 529** (M4.8): `<` is defined across members of one complete object and ordered by layout;
  - its union and effective-type design is **M8**'s starting point for unions and character access;
  - its lock and separation-logic treatment of sequence points is the semantics for cerastes's `unsequenced` soundness argument (C only; C++ sequencing is M7's);
  - its Coq development is BSD-licensed (CompCert's parser files GPL-2.0).

  Recommended: the example-port spike above, as input to S10 and M4.8.
- **The current M4 plan does not change.** Two notes:
  - for M4.5f3's planning: keep a lemma's statement separable from its proof;
  - for question 529 and M4.8: cite CH2O Def. 6.3.1 when the owner decides.
- **DiVincenzo's thesis (section 7):** ideas only; it confirms M4.5f2's design choices where they meet and is an
  input for M4.5f3 (segments and lemmas) and M4.5f4 (inferred folds).

## 8. Fold and unfold synthesis, magic wands, buffers of unknown length (given by the owner, 2026-12-08; surveyed the same day)

Given by the owner after the advisor meeting (`internal/questions.md`, "The advisor meeting", items 1, 7 and 10) and
surveyed the same day by four read-only readers, plus a reading of cerastes's own side. The full reports, their
sources and versions are in `internal/pending/m4.5f3/planning/` (`README.md`, `abduction.md`, `fusion.md`,
`frontends.md`, `verifast.md`, `cerastes-side.md`). **Nothing was built or run.** Every claim about how a tool
behaves comes from its paper and its source. [read] and [inferred] are as above.

**The references.**
- N. Klose and P. Müller, "Abductive Inference of Separation Logic Specifications with Isorecursive User-Defined
  Predicates and Magic Wands", OOPSLA 2026 (PACMPL 10, Art. 356), DOI 10.1145/3839488. Authors' copy:
  https://pm.inf.ethz.ch/publications/KloseMueller26.pdf. Artifact: Zenodo 10.5281/zenodo.21293386, deposited
  under CC BY 4.0; the tree inside it is MPL-2.0 (Viper's own licence, with Apache-2.0 and EPL-2.0 exceptions in
  ViperServer). It is a fork of Viper 2026.2 (JDK 11, Z3 4.8.7).
- J. Lee, N. Klose, S. Lee, P. Müller and H. Oh, "Fusion: A Fold and Unfold Annotation Synthesis Tool for
  Viper-Based Verification", SPLASH 2026 Companion, DOI 10.1145/3837729.3840481. Artifact: Zenodo
  10.5281/zenodo.20955382 v1.0.1, deposited under CC BY 4.0. Inside it, Gobra and its Viper tools are MPL-2.0;
  Fusion's own code has no licence header and no LICENSE file.
- The Viper tutorial: https://viper.ethz.ch/tutorial/magic-wands.html and `magic-wands-package.html`.

**Who places `fold`, `unfold` and the wand operations.**

| Tool | Who places them | Same Viper every run? | Cost at verify time | What it fails on |
|---|---|---|---|---|
| VeriFast (not Viper) | Rules, consulted only when a consume finds no chunk: transitive auto-open and auto-close of *precise* predicates along paths fixed by their inputs; the empty (null) case closes itself; `lemma_auto` rules. No search, no options | yes [inferred] | a lookup per missing chunk | Non-precise predicates. A child that the body binds as an output, so a list goes one node deep, as cerastes's does (inferred from how its rule table removes duplicate edges; not tested). Segments go through written lemmas. No wands |
| Prusti | An analysis over Rust ownership types (the Place Capability Graph) emits them. Wands for borrows and pledges | yes [inferred] | a compile-time analysis | Loans across a loop boundary are "Not supported yet". No loop that walks a list and keeps it was found |
| Gobra, Nagini, VerCors | The user writes them. Nagini folds lock invariants itself. Gobra and VerCors have wands the user writes; Nagini has none | — | — | — |
| Klose & Müller | Abduction inside Silicon's symbolic execution: a fixed, ordered rule set (unfold; fold, recursive, with a null case; apply; package, whose script is itself abduced). It is driven by failures; loop invariants come from a fixpoint of abstraction rules; the result is re-verified with inference off | by rule order, but it reads Silicon's heap in iteration order [inferred] | 0.5 to 2.7 s per method on its benchmarks (paper Fig. 9) | Single-argument predicates only (no `lseg`); no fractions, quantified permissions or `goto`; no measures or functional facts (paper App. A's `remove` needs two written facts). Infers 84% of the annotations overall |
| Fusion | A search with the verifier in the loop: a graph of the predicates, breadth-first paths to depth 3, each candidate checked by a full Gobra run, only at the first missing-access error | no: it depends on the prover and on timeouts | 1 to 20 verifier runs per site, about 50 s each (17.6 h for its benchmark) | The paper reports 93 of 149 functions solved; the shipped logs show 92 (91 within 20 minutes), the README 91; 57 failed in the logs. No wands, `unfolding` or invariants; Gobra source only as shipped |
| cerastes (records 0071, 0073) | Fixed encoder rules keyed on owning fields: an inserted guarded `unfold` before a dereference; a fold on demand one node deep at a hand-over; a written `CERASTES_FOLD` deeper | yes (golden tests compare it byte for byte) | none | deeper than one node without a written fold |

**What it means for cerastes** [inferred from the reports]
1. **Folds** (item 1; the running M4.5f5).
   - No front end surveyed (VeriFast, Prusti, Gobra, Nagini, VerCors) places folds by a search; only the two research
     tools do, Fusion around the verifier and Klose & Müller inside it. The automatic front ends (Prusti, VeriFast)
     use rules or an analysis keyed on types, as cerastes does, and VeriFast appears to stop at one node of a list,
     as cerastes does (not tested).
   - Fusion's search cannot stand under byte-for-byte golden tests and costs up to 20 verifier runs per site: at
     most an offline helper.
   - Klose & Müller's fold rule (goal-driven, recursive, with a null case) is the model for a deeper fold on demand.
     As a rule, cerastes could make it exact, since it knows the null guard and the predicate graph (Fusion's graph
     drops both).
   - **Checked against record 0073** (items 8 and 9, as committed on the branch `m4.5f5` at `678cfbe8`): folds on
     demand stay one node deep by rule, written forms go deeper, and an `unfold` is inserted for any node variable.
     Nothing found calls for a change. The survey offers one option: a deeper fold on demand modelled on Klose &
     Müller's recursive fold rule. The owner gave it a row of its own, S13, after M4.5f3 (`internal/notes/s13.md`).
2. **Loops that walk a structure and keep it** (item 7).
   - The tutorial does make the comparison: prefixes "tend to lead to auxiliary predicate definitions (e.g. an lseg
     predicate for list segments), which in turn necessitate additional lemmas or ghost methods", and wands are "a
     powerful alternative mechanism". The comparison is qualitative; the tutorial states no cost.
   - The wand shape has working precedents for lists and trees in Gobra, VerCors, the tutorial and Klose & Müller
     (paper Fig. 3, a tree). The invariant is `P(cur) && (P(cur) --* P(x))`. Before the loop comes a `package` with
     an empty footprint. Each iteration does `unfold P(cur)`, the step, then `package P(cur) --* P(x) { fold
     P(cur0); apply P(cur0) --* P(x) }`. After the loop comes one `apply`.
   - A fixed shape like this could plausibly be an encoder rule; no tool emits it by rule today (Klose & Müller infer
     it).
   - VeriFast pays the same with `lseg` and lemmas: `push_all.c` makes about one `open` and one lemma call per
     iteration, plus a conversion at each end.
   - Caveats:
     - VerCors's tree-wand examples run with `--moreJoins=2`.
     - Silicon's history has repeated wand fixes ("long-standing unsoundness and incompleteness related to packaging
       magic wands", Silicon#757, fixed before the pin).
     - Silicon has turned off parallel branches inside a `package` after crashes.
3. **Buffers of unknown length** (item 10).
   - **No tool surveyed uses a magic wand for a contiguous buffer, and none has a zero-terminated string in Viper**
     (from reading and grep over shallow clones: an absence found, not proved).
   - VerCors (C) and Gobra (slices) use quantified permissions over `[0, n)` with a length term. Nagini holds one
     permission to a whole sequence. Prusti uses an index predicate per element.
   - cerastes's own precedent is the same: its range atoms (`owns_range`, records 0060 and 0065) are quantified
     permissions over a block's slots, `forall k: Int :: { loc(B, k) } lo <= k && k < hi ==> acc(loc(B, k).f)`
     (`internal/encoding.md`, "Ranges in contracts" and the marked range rows).
   - Silver's pinned tests hold wands whose sides are quantified permissions (`wands/new_syntax/QPPredicates.vpr`,
     over sets of references) and quantified wands, one per element (`wands/new_syntax/QPWands.vpr`,
     `quasihavoc/havoc_qp8.vpr`). None describes a contiguous buffer or a string. So a wand such as "the rest of the
     buffer --* the whole buffer" can be written [inferred], but the buffer itself would still be a range of
     quantified permissions, and its unknown length still needs a notion of where the terminator is [inferred].
   - VeriFast, outside Viper, uses a recursive per-character predicate `string(s; cs)` holding a ghost list of the
     contents, with `lemma_auto` split and join rules.
   - The owner, told on 2026-12-08: "If wands for strings of unknown length don't work then we can follow what
     other viper front ends do. If it does offer benefits we should pursue that route." M4.5f3's planning spikes a
     wand over a `char` buffer first; the fallback is quantified permissions over a range with a length notion.
4. **cerastes's own side** (`cerastes-side.md`).
   - Wands are new to every record, rule and lint rule.
   - The leak rows must see inside a wand: either a `forperm` row per wand shape (Silver accepts one), or a rule
     that applies every wand before each end and back edge. Without one, a wand that is never applied hides a leak.
   - The termination plugin records nested facts only at an `unfold`, and a `package` leaves the outer instance
     untouched. So the usual wand traversal should keep its instance measure, unlike D5's refold [inferred]. Stock
     Gobra has the precedent: a wand loop with `decreases tmp.Mem()`
     (`src/test/resources/regressions/features/wands/ghost-list.gobra:39-60`, in the Gobra the Fusion artifact
     bundles). cerastes's emitted form is untested.

**Spikes for M4.5f3's planning.** Run each in the pinned Silicon, in cerastes's emitted form, with
`--exhaleMode=2`:
- `cerastes-side.md` items (a) to (f): a kept list walk with an instance measure; the same with a write into each node
  (D5); a wand never applied, against the leak rows; an `unfold` inside a `package` script under an instance measure;
  two lists held while one is walked; a zero-terminated `char` buffer.
- Fig. 3's tree walk over cerastes's null-guarded predicates with several fields, with and without `--moreJoins`.

**Not read:** Prusti's `pcg` crate, the ECOOP'15 wand paper, the tutorial's chapters on quantified permissions, and
any inferred output of Klose & Müller (none is bundled: `repro_out/` is made by a run).

## 9. Rocq and C++: Crane, OxCaml's Lean back end, Ramananandro's thesis (given by the owner, 2026-12-17; read the same day)

The owner, 2026-12-17: "Pursuing the Rocq add in may be worthwhile since we already have existing Rocq references"
(BRiCk, section 1; CH2O, section 6), with three new references. **Sources:**
- Crane's extended abstract (the PDF, extracted with `pdftotext`; three pages);
- the GitHub API for `bloomberg/crane` and for `oxcaml/oxcaml` pull request 8765, and that pull request's page;
- the thesis's three HTML pages under http://gallium.inria.fr/~tramanan/cpp (the `normalesup.org/~ramanana/cpp`
  links redirect there).

**Not read:** Crane's sources, the thesis PDF, the Coq archives, the two POPL papers and the pull request's diff.
Nothing was built or run. [read] and [inferred] are as above.

**Crane [read].**
- M. Z. Weaver and J. Korkut (Bloomberg), "Crane Lowers Rocq Safely into C++", extended abstract, RocqPL '26
  (17 January 2026, Rennes): https://bloomberg.github.io/crane/papers/crane-rocqpl26.pdf.
- Repository https://github.com/bloomberg/crane: **LGPL-2.1** (the GitHub API), 184 stars, created 2025-11-22, last
  push 2026-12-17.
- What it does: it extracts Rocq programs to "idiomatic, functional, memory- and thread-safe C++" in Bloomberg's BDE
  style.
  - A small macro language maps Rocq types and constructors to C++ ones; its example maps `option` to `std::optional`
    and a match on it to an `if`.
  - Effects are interaction trees by default, or monads the user defines.
  - Its concurrency primitives compile to software transactional memory.
  - It builds on MCQC (Ioannidis et al., NFM 2019), which uses smart pointers, variants and lambdas.
- **The extractor is not verified, by choice:** "rather than prioritizing a fully verified extractor". Its assurance is
  to come from differential random testing against other extractors, and from "static analysis tools for memory and
  thread safety".
- The related work it cites for verified C++: CBMC, model checking of C++ (Monteiro et al., 2022) and BRiCk.

**OxCaml pull request 8765 [read].**
- "OxCaml backend for Lean", by `mshinwell`, opened 2026-12-16 and open (not merged) on 2026-12-17; 122 commits,
  197 files, +32,479/−15.
- What it does: `ocamlopt` compiles Lean source into OxCaml compilation units.
  - Lean exports its LCNF code, after lambda lifting and before reference counting are inserted, and the pull request
    translates LCNF to Flambda 2.
  - Lean's runtime, which is C++ in Lean itself, is rewritten in OxCaml: Lean values live under OxCaml's garbage
    collector, and Lean's tasks run on OxCaml domains.
- **It has no proof, verification or Rocq content.** Lean appears in it only as a programming language. It is the Lean
  counterpart of Crane: a prover's programs carried into a production language.

**Ramananandro's thesis [read, from the HTML pages only].**
- T. Ramananandro, "Mechanized Formal Semantics and Verified Compilation for C++ Objects". It is a PhD thesis,
  defended on 10 January 2012 at the École normale supérieure, from INRIA Paris-Rocquencourt's Gallium team.
  - Advisor: Xavier Leroy. Gabriel Dos Reis was on the jury.
  - PDF: http://gallium.inria.fr/~tramanan/cpp/thesis/thesis.pdf.
- What it proves, in Coq:
  - **Object layout** for multiple inheritance, with embedded structures and empty-base optimizations (chapters 3 to
    6; POPL 2011, DOI 10.1145/1925844.1926395). It states sufficient layout conditions and proves them sound for field
    access and polymorphic operations. Its layout algorithm is based on the Itanium ABI.
  - **Construction and destruction** (chapters 9 and 10; POPL 2012, DOI 10.1145/2103621.2103718). It covers the order
    of subobjects, RAII, and virtual dispatch during construction through a generalized dynamic type.
  - **A verified compiler** from a subset of C++ to a three-address language, in CompCert's framework.
- The layout and construction developments need Coq 8.2pl1; the compiler development's page was not read. No licence
  is stated, and no C++ standard version is named.

**What each could do for cerastes [inferred].**
- **Ramananandro's thesis: M7's reference semantics** for constructor and destructor order, subobjects and the dynamic
  type during construction, beside BRiCk's `initializers.v` and `destroy.v` (section 2). It is citable from papers, so a
  record can argue against it.
  - **Ideas only.** Developments written for Coq 8.2pl1 would need a port to build on a current Rocq [inferred], and no
    licence is stated.
  - M7 as planned rejects virtual dispatch, so the dynamic-type part waits for the milestone that builds dispatch.
- **Crane as a client of cerastes.** Crane's open gap is an unverified extractor, which it means to check with static
  analysis for memory safety. cerastes does that for C++, with proofs in place of a static analysis.
  - Its output could be an evaluation target (M9) or a differential corpus: verifying that the extracted C++ is
    memory-safe and free of undefined behaviour.
  - It needs what no milestone lists yet: library models of `std::optional`, `std::variant`, `std::shared_ptr` and
    lambdas, on top of M5's templates and M7's classes.
  - Its software transactional memory is concurrency, rejected through M7 and an entry of M8's inventory.
  - Crane's LGPL-2.1 does not matter for running it as an outside tool that makes test inputs (my reading, not legal
    advice). Its code is not copied.
- **Crane as a bridge.** A theorem proved in Rocq about the source function could become a cerastes contract on the
  extracted C++. cerastes would then check the extractor once per program: translation validation through contracts.
  This is a research direction; nothing from M4 to M7 prepares it.
- **A Rocq add-in: three readings.** Which form the owner means is for a planning session to settle (M7's, or M8's for
  route B).
  1. **Rocq semantics as the reference** for records: BRiCk, CH2O and Ramananandro. No toolchain is needed. This is
     what sections 2 and 6 already recommend.
  2. **Rocq as the back end for trusted facts:** section 2's route B, with Rocq in place of Lean. A fact Z3 cannot
     prove becomes a tagged axiom with a Rocq twin.
     - Cost: a Rocq pin (opam, Rocq, perhaps Flocq for floats) as a fourth stack, where route B already weighs a Lean
       pin.
     - Two proof assistants are one too many. This choice belongs to the planning of M8's floats: FloatLib is Lean,
       and Flocq is Rocq's floating-point library.
  3. **Crane with cerastes,** as above.

  **The owner, 2026-12-17 (question 632):** reading 1 now. Reading 2 "could be worth pursuing once we've reached the
  point of needing to handle floating point semantics", so it is weighed against Lean when M8's floats are planned
  (`internal/notes/m8.md`). Reading 3 was not chosen; it stays a candidate for M9's evaluation. Nothing in M4.6
  changes.

## 10. Safe C and Safe C++ (given by the owner, 2026-12-24; read the same day)

The owner, 2026-12-24: "an additional reference that has a compatible license in case we can learn anything from it":
https://github.com/safe-c-project/safe-c and https://safe-c-project.github.io/. **Sources:** a shallow clone at `d63276dbc`
(2026-12-24, `safe-c-v0.5.28`): its README, licence files, `safe-c-lean/README.md` and `OWNERSHIP.md`, a few test programs;
and the site's home, trust model, evidence, comparison and annotations pages. **Not read:** the checker's sources (an LLVM fork), the Lean files
themselves, the ports. Nothing was built or run. [read] and [inferred] are as above; counts of programs are text matches.

**What it is [read].** A checker built on Clang that accepts a subset of ISO C and C++ and refuses the rest: a borrow checker,
ownership and null checks at compile time, bounds proved or else trapped at run time. In alpha, by one main author (Chad
Smith). It has no functional contracts: it shows the absence of memory errors, not what a function computes. Its results
(CVEs, NIST Juliet, ports) are the project's own claims.

**Licence [read]: compatible.** Apache-2.0 WITH LLVM-exception, the same as cerastes's, so its own files may be ported with their
notice. **Exceptions to check file by file:** the ported libraries under `safe-c-notes/ports/`, `clang/utils/safe-cxx/ports/`
and `safe-c-std/programs/` keep their authors' licences (MIT and BSD-3-Clause among them), and the Juliet and Magma cases
derive from other projects.

**What could serve cerastes [inferred].**
1. **Adversarial C programs, the best of it.** `clang/utils/safe-c/holes/` has 605 `.c` files, kept as regression tests from the
   rounds that attacked the checker; many are memory errors it once accepted. 477 name no thread, atomic, floating type or
   union. They are candidates for must-fail tests and an input for **S10**; `cve/` (30 files) and `everyday/` (35, for false
   alarms) beside them. Each needs work: 406 use Safe C's annotations, 254 `printf` or other variadic calls (M8), and cerastes
   needs contracts. Confirm the error in each before it becomes a test: some files are controls that are correct.
2. **The method:** blind attack rounds by agents who do not see the rules' authors' reasoning, judged, with every hole kept as a
   test. A model for S10, whose method is not designed.
3. **The Lean models** (`safe-c-lean/`, Lean 4.36.0, no Mathlib, no `sorry` by its README): ownership with `free`, `realloc`,
   scopes and borrows, and for each rule a program that goes wrong without it. The second half is invariant 2's idea, proved.
   To read when `internal/soundness/` is written (M5). It models the rules, not the compiler, and leaks are allowed there; cerastes
   reports them.
4. **Annotations to compare,** never to copy as syntax (specs stay C++ expressions): `_Until_next_call` (a result valid until
   the next call: the `static` cache of question 194), `_Owned_by(f)` (a block that a named function frees: vlibc's
   allocators), `_Tagged_by` (a union with its tag: M8), `__counted_by(n)` beside `owns_range(p, n)`.
5. **C++ cases for M6 and M7:** `clang/utils/safe-cxx/p4415/`, the test cases of P4415R0 (C++ Profiles) with the project's results.
6. **M9's evaluation:** a tool to compare with on the same programs, beside VeriFast.

**What it does not change.** Nothing in M4's plan. Its answer to pointer arithmetic, `new` and mutable globals is to refuse them,
where cerastes verifies the C forms; a bound it cannot prove becomes a run-time trap, which cerastes does not have.

## 11. Viper's front ends for C++ features: Prusti, Gobra, Nagini (given by the owner, 2026-12-24; read the same day)

The owner, 2026-12-24: "We should also look at the other Viper front ends like gobra, nagini and prusti. They have have similar
features (especially rust) that we are going to implement in the future. Rather than reinventing all of the implementations we
could borrow from them. This can be in addition to the Rocq formulations of C++ features". Section 8 surveyed the same tools for
folds, wands and buffers only. **Sources:** shallow clones of `viperproject/prusti-dev` `682edd0` (2026-11-27), `viperproject/gobra` `baa53cc`
(2026-12-17), `marcoeilers/nagini` `55d7213` (2026-12-23): licences, user and developer guides, the encoders' comments and parts of their
code. Nothing was built or run; no encoding below was checked for soundness. [read] and [inferred] are as above.

**The division of work [inferred].** The Rocq and Coq references say what C++ means (Ramananandro: construction and destruction;
BRiCk: C++ semantics; CH2O: C). These front ends say how such a feature is put into Viper so that Silicon proves it. A record for a
C++ feature cites one of each.

**Licence [read]: MPL-2.0, all three; VerCors's rule stands: designs, not code.** MPL is copyleft by file, so a copied or translated
file would stay MPL inside cerastes [inferred, not legal advice]; and the code is Rust, Scala and Python, so little could be copied anyway.
- **Free to reuse:** Gobra's `src/test/resources` is in the public domain (CC0, its LICENSE): Go programs with contracts, among them 37 files on
  interfaces, 24 on closures and 23 on channels. Candidates for must-verify and must-fail pairs once rewritten in C++.
- Prusti's LICENSE names public-domain test directories that mostly no longer exist; `prusti-tests/` is not among them. Ideas only.
- An MPL file or prelude taken as it stands needs the owner's word and a record of its own.

**What to read, by milestone.** Paths: P = `prusti-encoder/src/encoders/`, U = Prusti's `docs/user-guide/src/verify/`, G = Gobra's
`src/main/scala/viper/gobra/translator/encodings/`, N = `src/nagini_translation/`.

| For | cerastes plans | What exists [read] | Read first |
|---|---|---|---|
| **M5c, M5e** a template verified once | an opaque `T` as an empty Viper domain; per-instance methods | Prusti encodes a generic function once: a generic value is one ADT, `s_Param`, with a pair of casts for each concrete type, and the type arguments are passed as values. Nagini passes type variables with bounds in a type domain | P `ty/generics/{params,param_typ,casters}.rs`; N `resources/pytype.sil` |
| **M6** the obligation of an instantiation | a method that checks `req.pre ==> ovl.pre` and `ovl.post ==> req.post` | **the same obligation, in all three.** Prusti: a method per trait implementation, "each impl fn weakens the trait fn's precondition and strengthens its postcondition". Nagini: a method with the overridden contract that calls the overriding one. Gobra: an implementation proof the user may write (one call, with folds around it), inferred in simple cases | P `ty/generics/trait_impls.rs`; N `translators/program.py`, `create_override_check`; G `interfaces/`; Gobra's `docs/tutorial.md`, "Interfaces" |
| **M6** syntax and constraints | step 1's three options | `#[refine_trait_spec]` on an implementation; `#[refine_spec(where T: A, [..])]`, a stronger contract where the type meets more bounds (compare constrained overloads) | U `impl_block_specs.md`, `type_cond_spec.md` |
| **M6** the contract manifest | contracts for functions with no body in the unit | `#[extern_spec]`: a contract written apart from the function, always marked trusted | U `external.md` |
| **M7** references | references encoded as pointers | a function that returns a reference into its argument (`v[i]`, `at`): Prusti's pledge says what the owner looks like once the reference ends (`after_expiry`, `before_expiry`), encoded as a magic wand by rule. After **S14**, the same tool as cerastes's | U `pledge.md`; P `impure/{fn_wand,wand}.rs` |
| **M7** classes | members, constructors, inheritance later | Nagini: classes with inheritance, constructor calls and the override check. Gobra: a structure's fields as separate locations | N `translators/{call,method,program}.py`; G `structs/` |
| **M7** destructors | contracts on destructors | **little:** Prusti's encoding of `Drop` releases the permission and calls nothing at that point. The order and meaning come from Ramananandro and the standard | P `mir_impure.rs`, `TerminatorKind::Drop` |
| **M7, M8** lambdas | `forall` from lambdas; function objects later | Gobra: closures with named specifications and `implements`, beside cerastes's contract types (record 0076). Prusti's guide says its closures are not supported yet | G `closures/` |
| **M8** exceptions | rejected | Nagini: declared exceptions with a postcondition each; `try`, `else` and `finally` as labels and jumps | N `translators/{method,statement}.py`, `translate_stmt_Try` |
| **M8** floating point | route B (section 3): Viper's back-end floats | Nagini ships three models to choose from: uninterpreted, reals, and IEEE binary32 through the back end's float type: a working case of route B. Gobra: uninterpreted functions | N `resources/float*.sil` |
| **M8** unions with a tag | rejected | Prusti's encoding of enumerations: a discriminant and an implication per variant | Prusti's `docs/dev-guide/src/encoding/types-heap.md` |
| **M8** concurrency | rejected | Nagini: locks with levels, and obligations (must release, must terminate). Gobra: channels, mutexes | N `translators/obligation/`, `resources/lock.sil`; G `channels/` |

**What must not come along [inferred].**
1. **Their axioms.** Nagini's preludes hold about 46 lines that name an axiom, and Gobra's shared structures rest on injectivity axioms. Here each one needs its own record
   and lint tag (invariant 4), as for VerCors.
2. **What they trust.** Prusti assumes, without a proof, that an implementation in another crate meets its trait's contract. In cerastes an
   overload whose contract is not known is refused (invariant 3).
3. **What the language gives them.** Rust's borrow checker has already excluded aliasing and dangling references before Prusti starts;
   Go and Python have a garbage collector. C++ has neither: an encoding that leans on them is unsound here until the missing
   obligation is added. The record of a borrowed design says which guarantee of the source language it used.

**When.** At the planning of M5, M6 and M7, one reader per feature, with the table's files; nothing now. M4's plan does not change;
S14 may read P `impure/wand.rs` beside section 8.

## 12. x86-64 assembly and intrinsics: the references of the lane MA (2026-12-26)

For `plan.md`'s MA and `internal/notes/ma.md`. **How this was made:** the planner's list, checked and extended by
a search agent (Sonnet; web search and page fetches on 2026-12-26; nothing was cloned, built or run). The status
column is the agent's: CONFIRMED means it found the source, CORRECTED that the planner's description was wrong, and
what it could not confirm is said in the row. The planner read none of the papers for this section; a row's
planning reads what it rests on. Licences are for ideas and for reuse as the row's planning decides; none was read
in full. Rows: A1 and A5 intrinsics, A2 opaque asm, A3 verified inline asm, A4 and A7 standalone assembly, A6
constant-time.

### Verifying assembly, and assembly beside C (A3, A4, A7)

| Reference | Where | Artifact, licence | What it gives | Status |
|---|---|---|---|---|
| Bond, Hawblitzel, Kapritsos, Leino, Lorch, Parno, Rane, Setty, Thompson, "Vale: Verifying High-Performance Cryptographic Assembly Code", USENIX Security 2017 | https://www.usenix.org/conference/usenixsecurity17/technical-sessions/presentation/bond | `project-everest/vale`, Apache-2.0 | an assembly language with Hoare proofs through Dafny (later F*), and a verified leakage analyser; A3, A4, A6 | CONFIRMED |
| Fromherz, Giannarakis, Hawblitzel, Parno, Rastogi, Swamy, "A Verified, Efficient Embedding of a Verifiable Assembly Language", POPL 2019 | https://doi.org/10.1145/3290376 | in `hacl-star/hacl-star` (`vale/`), Apache-2.0 | an x64 subset in F* with a verified condition generator and the interop of Low* and assembly; AES-GCM; A3, A4, the C to assembly bridge | CONFIRMED |
| Protzenko, Parno, Fromherz, Hawblitzel, Polubelova, Bhargavan and others, "EverCrypt: A Fast, Verified, Cross-Platform Cryptographic Provider", IEEE S&P 2020 | https://www.microsoft.com/en-us/research/uploads/prod/2019/10/evercrypt.pdf | `hacl-star/hacl-star`, Apache-2.0 | one interface over verified C and Vale assembly; CPUID guards; a specified call from C into assembly; A4 | CONFIRMED |
| Zinzindohoué, Bhargavan, Protzenko, Beurdouche, "HACL*: A Verified Modern Cryptographic Library", CCS 2017 | https://eprint.iacr.org/2017/536 | the same repository | verified C from F*, no assembly of its own; background | CONFIRMED (the address from memory) |
| s2n-bignum (AWS; John Harrison and others) | https://github.com/awslabs/s2n-bignum | Apache-2.0 OR ISC OR MIT-0, some parts differ | HOL Light proofs over the bytes of the object code, x86-64 and AArch64, callable from C; A4. Its README: constant time by design, not machine-checked for the whole library | CONFIRMED (the artifact); no paper on its method was found |
| Polyakov, Tsai, Wang, Yang, "Verifying Arithmetic Assembly Programs in Cryptographic Primitives", CONCUR 2018 | https://doi.org/10.4230/LIPIcs.CONCUR.2018.4 | `fmlab-iis/cryptoline`, MIT | OpenSSL's x86-64 arithmetic assembly verified from execution traces, so for the traced sizes only: `ecp_nistz256_*` and `bn_mul_mont` for 2 and 4 limbs; A4 | CONFIRMED |
| Fu, Liu, Shi, Tsai, Wang, Yang, "Signed Cryptographic Program Verification with Typed CryptoLine", CCS 2019 | https://doi.org/10.1145/3319535.3354199 | `cryptoline`, `gcc2cryptoline`, MIT | signed, typed CryptoLine; verifies C through GCC's GIMPLE; the method for A3 and A4 | CORRECTED: C, not assembly |
| Chen, Hsu, Lin, Schwabe, Tsai, Wang, Yang, Yang, "Verifying Curve25519 Software", CCS 2014 | https://www.cryptojedi.org/papers/verify25519-20140824.pdf | not checked | an annotated qhasm ladder step for AMD64, SMT and Coq; A4 | CORRECTED: qhasm code, not OpenSSL |
| Liu, Shi, Tsai, Wang, Yang, "Verifying Arithmetic in Cryptographic C Programs", ASE 2019 | https://doi.org/10.1109/ASE.2019.00058 | `cryptoline`, MIT | OpenSSL's P-224, P-256, P-521 and X25519 C code through LLVM IR; found a bug | CORRECTED: C, not assembly |
| Boston, Breese, Dodds, Dodds, Huffman, Petcher, Stefanescu, "Verified Cryptographic Code for Everybody", CAV 2021 | https://doi.org/10.1007/978-3-030-81685-8_31 | `awslabs/aws-lc-verification`, Apache-2.0; SAW and macaw, BSD-3-Clause | LLVM proofs composed with x86 proofs (`llvm_verify_x86`) over one memory model: AES-256-GCM, SHA-384; A4, A7, the bridge. Stated limits: bounded input lengths, assumed inductive hypotheses | CONFIRMED |
| Lim, Nagarakatte, "Automatic Equivalence Checking for Assembly Implementations of Cryptography Libraries" (CASM-Verify), CGO 2019 | https://people.cs.rutgers.edu/~sn349/papers/casm-verify-cgo-2019.pdf | a Zenodo artifact, licence not checked | SMT equivalence of OpenSSL assembly with a reference: SHA-256 and ChaCha20 (x86-64, SSE), AES-128; fixed-size blocks; A7 | CONFIRMED |
| Lai, Liu, Shi, Tsai, Wang, Yang, "Automatic Verification of Cryptographic Block Function Implementations with Logical Equivalence Checking" (CryptoLEC), ESORICS 2024 | https://doi.org/10.1007/978-3-031-70903-6_19 | not found | more than two dozen OpenSSL and XKCP assembly versions of ChaCha20, SHA-256, SHA-3 (AVX2 and AVX-512VL among them); says that bit-level routines defeat plain SMT; A7 | CONFIRMED |
| Bosamiya, Gibson, Li, Parno, Hawblitzel, "Verified Transformations and Hoare Logic: Beautiful Proofs for Ugly Assembly Language", VSTTE 2020 | https://doi.org/10.1007/978-3-030-63618-0_7 | in the Vale and HACL* code | verify clean code, then prove OpenSSL's reordered AES-GCM equivalent to it; A7's proof effort | CONFIRMED |
| mlkem-native and mldsa-native (PQ Code Package) | https://github.com/pq-code-package/mlkem-native | per file Apache-2.0 OR ISC OR MIT | production C under CBMC contracts, and all of its x86-64 and AArch64 assembly proved in HOL Light (correctness, memory safety, constant time): the closest model of A4's split between a C contract and an assembly proof | CONFIRMED |
| Maus, Moskal, Schulte, "Vx86: x86 Assembler Simulated in C Powered by Automated Theorem Proving", AMAST 2008 | https://microsoft.com/en-us/research/wp-content/uploads/2008/01/Vx86Amast2008.pdf | none found | annotated assembly translated to C that simulates the processor, verified by VCC (Hyper-V): the shape of A3's lifting | CONFIRMED |
| Schmaltz, Shadrin, "Integrated Semantics of Intermediate-Language C and Macro-Assembler for Pervasive Formal Verification of Operating Systems and Hypervisors from VerisoftXT", VSTTE 2012 | https://doi.org/10.1007/978-3-642-27705-4_3 | none | why C proofs and assembly proofs may be mixed through a calling convention; A4's record | CONFIRMED |
| Yang, Hawblitzel, "Safe to the Last Instruction: Automated Verification of a Type-Safe Operating System", PLDI 2010 | https://doi.org/10.1145/1806596.1806610 | licence not checked | x86 assembly verified with Boogie and Z3 (type and memory safety); A4 | CONFIRMED |
| Hawblitzel, Howell, Lorch, Narayan, Parno, Zhang, Zill, "Ironclad Apps: End-to-End Security via Automated Full-System Verification", OSDI 2014 | https://www.usenix.org/conference/osdi14/technical-sessions/presentation/hawblitzel | licence not checked | Dafny to verified BoogieX86 assembly; A4 | CONFIRMED |
| Zhou, Gibson, Cai, Winchell, Parno, "Galápagos: Developing Verified Low-Level Cryptography on Heterogeneous Hardware", CCS 2023 | https://doi.org/10.1145/3576915.3616603 | `secure-foundations/veri-titan`, MIT (the repository is the agent's inference) | a verified lifting from byte-level memory to a structured heap and stack, in Dafny; the memory model of A3 and A4 | CONFIRMED |
| Sammler, Spies, Song, D'Osualdo, Krebbers, Garg, Dreyer, "DimSum: A Decentralized Approach to Multi-language Semantics and Verification", POPL 2023 | https://pub.ista.ac.at/~msammler/paper/dimsum.pdf | a Coq development, licence not checked | links a C-like language with block memory to assembly with concrete addresses, without a shared memory model; A4's bridge | CONFIRMED |
| Song, Cho, Kim, Kim, Kang, Hur, "CompCertM: CompCert with C-Assembly Linking and Lightweight Modular Verification", POPL 2020 | https://sf.snu.ac.kr/publications/compcertm.pdf | a Coq development, licence not checked | C-level specifications for assembly that keeps the C calling convention; A4 | CONFIRMED (authors from memory) |
| Sewell, Myreen, Klein, "Translation Validation for a Verified OS Kernel", PLDI 2013 | https://doi.org/10.1145/2491956.2462183 | `seL4/l4v`, licences per file | a binary checked against C semantics with SMT; another route to A4 | CONFIRMED |
| Myreen, Slind, Gordon, "Machine-Code Verification for Multiple Architectures: An Application of Decompilation into Logic", FMCAD 2008 | https://doi.org/10.1109/FMCAD.2008.ECP.24 | in HOL4 | decompilation into logic for ARM, PowerPC and x86; A4 | CORRECTED: the author order |
| Verbeek, Bockenek, Fu, Ravindran, "Formally Verified Lifting of C-Compiled x86-64 Binaries", PLDI 2022 | https://doi.org/10.1145/3519939.3523702 | `ssrg-vt/FoxDec`, Apache-2.0 | a checked lifting; return-address integrity and calling-convention adherence; A4's ABI checks | CONFIRMED |
| Sammler, Hammond, Lepigre, Campbell, Pichon-Pharabod, Dreyer, Garg, Sewell, "Islaris: Verification of Machine Code Against Authoritative ISA Semantics", PLDI 2022 | https://doi.org/10.1145/3519939.3523434 | `rems-project/islaris`, BSD-2-Clause | separation logic over Sail models, C with inline asm among its examples; a design for A3 and A4 | CONFIRMED; Armv8-A and RISC-V, not x86 |
| Almeida, Barbosa, Barthe, Blot, Grégoire, Laporte, Oliveira, Pacheco, Schmidt, Strub, "Jasmin: High-Assurance and High-Speed Cryptography", CCS 2017; Almeida and others, "The Last Mile: High-Assurance and High-Speed Cryptographic Implementations", IEEE S&P 2020 | https://doi.org/10.1145/3133956.3134078, https://arxiv.org/abs/1904.04606 | `jasmin-lang/jasmin`, MIT | a low-level language with a Coq-verified compiler to assembly: write anew instead of verifying what exists; A4, A6 | CONFIRMED |
| Almeida and others, "Formally Verifying Kyber, Episode V", CRYPTO 2024 | https://eprint.iacr.org/2024/843 | `formosa-crypto/formosa-libjade`, licence not detected | AVX2 ML-KEM in Jasmin and EasyCrypt; A7 | CONFIRMED (the author list differs between sources) |
| Erbsen, Philipoom, Gross, Sloan, Chlipala, "Simple High-Level Code for Cryptographic Arithmetic: With Proofs, Without Compromises", IEEE S&P 2019 | https://dspace.mit.edu/bitstream/handle/1721.1/131080/fiat-crypto.pdf | `mit-plv/fiat-crypto`, MIT OR Apache-2.0 OR BSD-1-Clause | verified field arithmetic, synthesized; a source of specifications | CONFIRMED |
| Kuepper, Erbsen, Gross, Conoly, Sun, Tian, Wu, Chlipala, Chuengsatiansup, Genkin, Wagner, Yarom, "CryptOpt: Verified Compilation with Randomized Program Search for Cryptographic Primitives", PLDI 2023 | https://0xade1a1de.github.io/CryptOpt | `0xADE1A1DE/CryptOpt`, Apache-2.0 | x86-64 assembly checked against Fiat's IR by a verified equivalence checker; A4 | CONFIRMED (authors from memory) |

### Inline asm inside C (A2, A3)

| Reference | Where | Artifact, licence | What it gives | Status |
|---|---|---|---|---|
| Frama-C, the option `-asm-contracts` | https://www.frama-c.com/download/frama-c-user-manual.pdf | Frama-C, LGPL-2.1 | `assigns` clauses generated for extended asm: the written set is the outputs and the memory reachable through pointer or array operands; a `memory` clobber only gives a warning ("Assuming no side effects beyond those mentioned in operands"); basic asm is ignored. **Not sound: A2 does not copy it** | CORRECTED: not from the register clobbers. The kernel source read was a snapshot of 2019; how WP treats the statement is not confirmed |
| Recoules, Bardin, Bonichon, Mounier, Potet, "Get Rid of Inline Assembly through Verification-Oriented Lifting" (TInA), ASE 2019 | https://arxiv.org/abs/1903.06407 | not found | GNU inline asm lifted to C for existing verifiers, with a validation of the lifting; GMP and ffmpeg; A3 | CONFIRMED |
| Recoules, Bardin, Bonichon, Lemerre, Mounier, Potet, "Interface Compliance of Inline Assembly: Automatically Check, Patch and Refine" (RUSTInA), ICSE 2021 | https://arxiv.org/abs/2102.07485 | not found | checks that the operand and clobber lists say what the template does; 2,640 chunks from Debian; why A2 is trusted and A3 checks every allowed allocation | CONFIRMED (the full author list not) |
| Rigger, Marr, Kell, Leopoldseder, Mössenböck, "An Analysis of x86-64 Inline Assembly in C Programs", VEE 2018 | https://kar.kent.ac.uk/66147/ | a data set, not checked | which instructions real inline asm uses: the order of A1's and A3's tables | CONFIRMED |

### Instruction semantics and decoders (the trusted table of A3 and A4)

| Reference | Where | Artifact, licence | What it gives | Status |
|---|---|---|---|---|
| Dasgupta, Park, Kasampalis, Adve, Roşu, "A Complete Formal Semantics of x86-64 User-Level Instruction Set Architecture", PLDI 2019 | https://doi.org/10.1145/3314221.3314601 | `kframework/X86-64-semantics`, UIUC/NCSA; last commit 2020 | 3,155 instruction variants of Haswell, tested; an oracle to compare the table with | CONFIRMED |
| Goel, Hunt, Kaufmann, "Engineering a Formal, Executable x86 ISA Simulator for Software Verification" (x86isa), 2017 | https://doi.org/10.1007/978-3-319-48628-4_8 | `acl2/acl2`, `books/projects/x86isa`; BSD-3-Clause expected, not checked | an executable ACL2 model, co-simulated with hardware | CONFIRMED |
| The Sail x86 model translated from x86isa | https://github.com/rems-project/sail-x86-from-acl2 | BSD-2-Clause; the generated model BSD-3-Clause with the ACL2 model's licence | a machine-readable model | CONFIRMED |
| Ueyama, Shinagawa, "sail-x86: Formalizing x86-64 for Full-System Execution and Machine-Code Verification", a preprint of late 2026 | https://arxiv.org/abs/2611.40606 | `shina-lab/sail-x86`, MIT | a newer Sail model with AES-NI, AVX2 and AVX-512, tested on hardware; reported to have checked rewrites of OpenSSL's perlasm output | found by the agent; a preprint, not peer reviewed; its counts are from a search summary: **read it before A4's plan cites it** |
| Heule, Schkufza, Sharma, Aiken, "Stratified Synthesis: Automatically Learning the x86-64 Instruction Set", PLDI 2016 | https://doi.org/10.1145/2908080.2908121 | `StanfordPL/strata`, Apache-2.0 | learned semantics of about 1,620 variants; an oracle | CONFIRMED |
| Intel XED; Capstone | https://github.com/intelxed/xed, https://github.com/capstone-engine/capstone | Apache-2.0; BSD-3-Clause (some parts under LLVM's licence) | a decoder for A4's object-code input | CONFIRMED |

### Constant-time (A6)

| Reference | Where | Artifact, licence | What it gives | Status |
|---|---|---|---|---|
| Almeida, Barbosa, Barthe, Dupressoir, Emmi, "Verifying Constant-Time Implementations" (ct-verif), USENIX Security 2016 | https://www.usenix.org/conference/usenixsecurity16/technical-sessions/presentation/almeida | `imdea-software/verifying-constant-time`, no licence detected | the reduction to a product program, through SMACK and Boogie on LLVM: fits an intermediate verification language | CONFIRMED |
| Daniel, Bardin, Rezk, "Binsec/Rel: Efficient Relational Symbolic Execution for Constant-Time at Binary-Level", IEEE S&P 2020 | https://arxiv.org/abs/1912.08788 | `binsec/Rel`, LGPL-2.1 | constant-time checking of binaries; shows that compilers introduce violations (the planner's reading: a proof on C does not carry to compiled code) | CONFIRMED |
| Mazzucato, Mohamed, Lee, Barrett, Grundy, Harrison, Pasareanu, "Relational Hoare Logic for Realistically Modelled Machine Code", CAV 2025 | https://arxiv.org/abs/2505.14348 | on s2n-bignum | constant-time, and the equivalence of optimized and simple code, on machine code | CONFIRMED |

### Models of SIMD intrinsics (A5)

| Reference | Where | Artifact, licence | What it gives | Status |
|---|---|---|---|---|
| Polubelova, Bhargavan, Protzenko, Beurdouche, Fromherz, Kulatova, Zanella-Béguelin, "HACL×N: Verified Generic SIMD Crypto", CCS 2020 | https://eprint.iacr.org/2020/572 | `hacl-star`, Apache-2.0 | F* models of vector intrinsics for AVX, AVX2, AVX-512 and NEON | CONFIRMED |
| Cryspen's libcrux and hax, `core-models` | https://github.com/celabshq/libcrux | Apache-2.0 | executable models of intrinsics tested against hardware, beside trusted F* axioms; reports of wrong AVX2 specifications: testing the contracts is a requirement | CONFIRMED that the models exist; the test coverage is known from a pull request's description only |
| Liu, Mada, Regehr, "Minotaur: A SIMD-Oriented Synthesizing Superoptimizer" | https://arxiv.org/abs/2306.00229 | `AliveToolkit/alive2`, MIT | SMT semantics of 165 x86 integer vector intrinsics; no crypto instructions | CONFIRMED (authors and venue partly from memory) |

### How other deductive verifiers treat inline assembly (A2's policy)

- **VeriFast:** no support found (`asm` only in the C++ keyword list of `src/frontend/parser.ml`); the tool was
  not run, so its diagnostic is not confirmed.
- **CompCert:** needs `-finline-asm`; treated as volatile and as clobbering memory and flags; its meaning is an
  uninterpreted parameter with axioms (https://compcert.org/man/manual006.html). **VST:** no rule found.
- **VCC:** assembly through Vx86, on Schmaltz and Shadrin's semantics; inline blocks not confirmed.
- **Kani:** "Kani does not support assembly code for now". **Verus:** hardware intrinsics "Not supported"; the usual
  way out is a trusted `external_body` function, which is A2's shape. **Prusti, Creusot:** not confirmed. **Dafny:**
  no assembly construct (from memory); Vale and Galápagos model assembly as data inside it.
- **No verifier built on Viper for assembly, machine code or inline asm was found** (the search was not exhaustive).

### OpenSSL code that Vale took over (the agent's quotations)

"We have also ported the 64-bit non-SIMD code for Poly1305 from OpenSSL to Vale" and "we ported all of OpenSSL's
Perl and assembly code for SHA-256 on ARMv7 to Vale" (the Vale paper); for AES-GCM, "rather than invent our own
optimizations, we port OpenSSL's implementation (written in over 1100 lines of Perl and C preprocessor scripts) to
Vale" (the EverCrypt paper).

## 13. Three assessments as they stood in `plan.md` (moved by the planning of MA, 2026-12-26)

`plan.md` was at its size limit; its three longest assessment notes were shortened there and stand here verbatim
(`git show 6be6ba957d:plan.md` has them in place). The full assessments are sections 1 to 5 and 9.

Under **Reference: BRiCk**:

*Assessed 2026-12-04 (`internal/notes/references.md`): its license is NOT compatible (the "BedRock Open-Source
License", LGPL-2.1 with an AGPL-style network clause; two files AGPL-3.0-or-later), and its C++ semantics is mostly
axioms; ideas only, for M7's records, like VerCors. The owner, 2026-12-04: ideas only.*

Under **References: Rocq and C++**:

*Assessed 2026-12-17 (`internal/notes/references.md` section 9): Ramananandro's Coq semantics of construction and
destruction is a reference for M7 beside BRiCk (ideas only: Coq 8.2pl1, no stated licence). Crane (LGPL-2.1) is an
unverified extractor that names static analysis for memory safety as its check, so its C++ is a candidate client and
corpus from M7 on, with M9's evaluation as the first slot. The OxCaml pull request is Lean's counterpart and has no
direct use. Of the three readings of a Rocq add-in, the owner (question 632): Rocq semantics as the reference for records now;
Rocq in place of Lean for the facts Z3 cannot prove, worth pursuing when floating point is planned (M8).*

Under **Reference for Floating Point: Vermillion**:

*Assessed 2026-12-04 (`internal/notes/references.md`): FloatLib (MIT) fits M8 and vlibm as "Viper first, Lean for
the facts Z3 cannot prove", each such fact a tagged trusted axiom with a Lean twin; Vermilion (Apache-2.0) is a
design template; nothing in M4 changes to keep a Lean back end possible.*

## 14. Corrections and additions from the formalizations research (2026-12-27)

From the research that opened the lane MF (`internal/notes/formalizations.md`; the reports with their sources and
what they did not read: `internal/pending/formalizations/`). **Nothing was built; one probe was run** (item 13).
[read] and [inferred] are as above; each item names the section it corrects.

1. **BRiCk is no longer only axiomatic** (section 1) [read: a shallow clone at `8e71f2e`].
   `rocq-skylabs-brick/theories/lang/cpp/model/opsem/` holds a CEK machine and an adequacy proof for an
   "incomplete" variant: 34 files, about 16,900 lines. Its `machine.v` says it is "a port to Rocq of the operational
   semantics of `SkyLabsAI/brick-lean`", a Lean original that is not public. Its limits are stated in its files: at
   an unmodelled form the machine loops, so the rule holds vacuously; the memory is abstract; one lemma is admitted.
   `Axiom` lines in `logic/` are 375 by regex (section 1 has 333). Its licence is as section 1 says.
2. **Two limits of BRiCk for M7** (section 2), both stated by its authors in `adequacy.v` [read]: its rules accept
   a member call on an object after the end of its lifetime (`s.~S(); s.f();`), and its machine does not detect
   unsequenced side effects. Do not follow it there.
3. **Ramananandro's thesis, read in the PDF** (section 9 read only its web pages) [read: the introduction, §8.4,
   §12.4, §13.2 and the virtual call rule of chapter 9, of 351 pages]. It models virtual calls through the
   generalized dynamic type. Its stated holes:
   - "We currently do not handle pure virtual functions, or unimplemented virtual functions";
   - dispatch requires exactly matching argument types, and covariant returns are future work (§8.4.1.2);
   - **no free store**: "Our κ++ language only features objects with a lifetime controlled by statement blocks"
     (§12.4.1.1), so no `new` and no `delete`;
   - **no temporaries**: its languages are 3-address (§12.4.1.2);
   - no exceptions; "templates are out of the scope of our work"; no concurrency.

   And it has **no program logic**: no rule for verifying a call, a constructor or a destructor. M7 builds the free
   store and temporaries, so the thesis is the reference for construction order and the dynamic type, not for them.
4. **Its Coq archive grants no licence** (section 9 says "no licence is stated") [read: `construction.tbz2`]: the
   README has a copyright and no-warranty line only, and the archive bundles CompCert files.
5. **CH2O is stale** (section 6) [read]: last push 2022-02-09, README "known to compile with Coq 8.13.2 or higher".
   Whether it builds on a current Rocq is not known. VeriFast's per-run certificates (Wils and Jacobs, 2023) target
   its semantics.
6. **CompCert's licence is file by file** (section 12 names its assembly model and calling convention) [read: its
   `LICENSE`]: the INRIA Non-Commercial licence, with `lib/`, `common/` and twelve files of `cfrontend/` also under
   LGPL-2.1+. `Cexec.v`, the interpreter, `x86/Asm.v` and `x86/Conventions1.v` are **not** in the LGPL list. Use
   for research is granted (article 2), with a citation in publications that use its results (article 6); the
   owner, 2026-12-27: its interpreter may be run as a test oracle.
7. **"No mechanized inline asm"** (section 12) needs one correction [read]: `kim-em/lean-verified-c-compiler`
   (Apache-2.0, Lean 4, created 2026-12-12) has a semantics of the *interface* of GNU extended asm (operands,
   clobbers, `"memory"`, under a trusted contract), not of the template text.
8. **sail-x86 exists as section 12 hoped** [read: its repository, two pages of the preprint]: MIT, arXiv
   2611.40606 v2, 4,043 of 4,218 instructions claimed, tested on hardware. Its floating point runs on the host
   FPU, so it is no model of floating point. s2n-bignum's HOL Light model also carries an event trace usable as a
   leakage model, and System V register predicates.
9. **FloatLib has moved** since section 1's reading [read: its README and `TRUST.md`]: Lean v4.37.0 (was v4.36.0),
   51 commits (was 43), created 2026-09-14, two contributors. It ships an adapter to `kim-em/lean-hardware-float`
   (Apache-2.0, created 2026-12-12), a Lean model of SSE, FMA3 and MXCSR and of "the x87 80-bit format with its
   control word": section 4's "`long double`: binary80 ... which FloatLib does not list or test" is still true of
   FloatLib itself.
10. **Flocq against FloatLib** (sections 2 and 9, route B) [read: Flocq as CompCert bundles it]: Flocq's IEEE
    layer has `+ - * /`, `sqrt`, `fma` and the rounding operations in five modes, with **no exception flags and no
    elementary functions**; FloatLib has both. `internal/pending/formalizations/research/06-rocq-or-lean.md`.
11. **Question 632's open half is settled** (section 9): the owner, 2026-12-27, after that comparison: Lean 4 with
    FloatLib for the facts Z3 cannot prove. Reading (1), the Rocq semantics as the references that records argue
    against, stands.
12. **Silicon has six open unsoundness reports in features cerastes emits** (section 8 names #757, fixed before
    the pin) [read: the issues, open on 2026-12-27; not reproduced]: #1045 (a function's postcondition can prove
    itself), #1046 (`wildcard` assumed below infinitely many amounts), #1039 (snapshot maps in functions), #1016 (a
    guarded function call inside a wand), #656 and #573 (wands). Whether an emitted shape reaches one is the lane's
    first step (F0); a hit is a file in `internal/cerastes_bugs/`.
13. **EDG's own lowering of C++ to C** is a route no section names [read and run: one probe,
    `internal/pending/formalizations/research/08-edg-lowering-probe.md`]. The stock build (`build/edg/bin/cpfe
    --gen_c_file_name`) turns a C++ program into C that gcc compiles; `doc/source/lower_il.rst` in the EDG tree
    (3,917 lines) describes each rewriting (virtual function tables, constructor and destructor code, temporaries,
    `new` and `delete`, exceptions). It checks EDG's reading of a program against g++ and clang, and it is a
    written operational account for M7. **It erases what is undefined in C++:** in the probe, reading a destroyed
    temporary through a reference is a `stack-use-after-scope` under g++ with AddressSanitizer and runs clean as
    lowered C. Decision 0002 turns lowering off for cerastes's own front end; this uses the stock `cpfe` beside it.

**Where nothing exists** [searched on the web only; an absence found, not proved]: a mechanized semantics of
templates verified once, of the correspondence between a dependent form and its instantiations, of C++20 concepts
(with or without contracts), of constant evaluation, of C++26 contracts, of C23, of TS 6010 (provenance); a
reference C semantics that treats a leak as an error; a mechanized semantics of Viper outside Isabelle/HOL, or of
quantified permissions, `forperm`, the termination plugin and `goto` anywhere; a complete mechanized `<string.h>`.

