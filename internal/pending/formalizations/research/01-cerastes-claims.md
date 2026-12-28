# 01 — What cerastes claims and what it trusts (the demand side)

Inventory taken read-only on 2026-12-27 from `/home/matt/Documents/cerastes/cerastes` at `fceea164a0` (`main`). Paths
below are relative to that repository unless they start with `/`. "0061 item 7" means `internal/decisions/0061-*.md`,
item 7.

Marks: **[R]** read in the source named; **[H]** only the record's title and item headings were read, so the rule is
the heading's; **[I]** inferred by me. Nothing was built or run.

**The shape of the result, first.**

1. No document I read states the claim as a whole ("if Silicon accepts the emitted file, then every execution of the C
   program from a state satisfying `requires` has no undefined behaviour, ends, and satisfies `ensures`"), and none gives
   VIR a dynamic semantics. The pieces are about 80 records, each with its own informal "why it is sound". [I, from the
   files listed in A]
2. The explicitly tagged trusted base is small and well policed: four axioms, one class of tagged `inhale`, a closed
   set of bodiless methods. The larger exposure is untagged: a check that the encoder does not emit, a fact assumed in
   an `f__wf` method, or an EDG IL reading, none of which Silicon can notice.
3. Much of the most complicated machinery (loop invariants, folds, magic wands, leak rows' supporting ghosts) is
   checked by Silicon, so a mistake there usually refuses a right program. It should rank low for soundness work.

---

## A. Sources read and not read

**Read, whole or the parts that hold the rules:** `plan.md` §0, M4's goal, MA, M5.0, M5, M6, M7, M8, M9;
`internal/encoding.md` §1, §2, §4, §5, §6 (long lines cut at about 1,000 characters) and its headings; records 0010,
0013, 0020, 0033 to 0036 in full; 0022 items 1 to 5; 0028 items 1 to 19 and most amendments; 0011 items 5, 6, 11; 0037
item 12 (most); 0038 items 3 and 4; 0039 items 3 and 4; 0047 items 1 to 6; 0061 items 1 to 7 (d); 0062 items 1 to 8
and 11; 0065 items 2 to 7 (parts); 0067 item 1; 0069 items 1 to 10; 0070 items 1 to 11; 0074 items 11, 16, 18 (parts);
0075 items 8, 9, 12 to 15 (parts); 0076 items 1 to 8 (long bullets cut); 0077 items 2 to 11; 0078 items 1 to 5 (parts);
0081 items 1 to 6; 0082 items 1 to 11 (parts); `src/viper/prelude.h`, `prelude.cpp` lines 60 to 330; the tag and
declaration sites of `src/viper/emit.cpp` and `src/vir/lower.cpp`; the enumerations of `src/vir/vir.h` and
`lowered.h`; `include/cerastes.h` by grep; the first 90 lines and all tag rules of `scripts/lint_viper.py`;
`internal/notes/ma.md` §3; parts of `m5.md`, `m5b.md`, `m6-m7.md`, `standing.md`; header comments of the validation
scripts; the libraries' `CLAUDE.md`/`README.md`; `/home/matt/Documents/cerastes/cerastes_sqrt/` `spec.h`, `real.h`,
`math.h`, `Makefile`, the first 60 lines of `fp_exact.hpp`.

**Headings only [H]:** 0012, 0014, 0015, 0017, 0018, 0019, 0021, 0023 to 0027, 0029, 0032, 0040 to 0046, 0052, 0054 to
0056, 0058 to 0060, 0063, 0064, 0071, 0073.

**Titles only:** 0001 to 0009, 0016, 0030, 0031, 0048 to 0051, 0053, 0057, 0066, 0068, 0072 (toolchain, CI, docs,
style, names). No files exist for 0079 and 0080 (reserved for MA A1 and A2).

**Not read:** `internal/encoding.md` §3 and §8 (the lowering and encoder as built, about 700 KB); the bodies of
`encode.cpp`, `lower.cpp`, `check.cpp`; `internal/il-inventory.md` (1.66 MB of probe evidence); `internal/questions.md`;
`internal/notes/m8.md` beyond headings and the word "unsound"; the audits under `internal/pending/`. `build/vpr` held
only 42 `.vpr` files (a partial run), so I give no corpus-wide feature counts.

---

## B. The pipeline's trusted components, in order

| # | Component | What cerastes assumes | What checks it today |
|---|---|---|---|
| 1 | **Preprocessing: one program, two readings** | The program EDG reads with annotations is the program another compiler builds without them (0074 item 18, 0011 item 4) | A source scan, macro-event reader and a comparison of the two token readings (`src/backend/pp_scan.cpp`, `pp_events.cpp`, `src/driver/two_readings.cpp`). `internal/handoff.md:178` says "unsound in principle, no known case" [R] |
| 2 | **EDG parse and IL** | The IL is the standard's typed program: conversions explicit, target sizes right, folded constants keep their written expression (0010 items 2, 6, 12) | Probe programs recorded in `internal/il-inventory.md` (96 distinct P-numbers by grep); a prologue guard comparing EDG's folded value with cerastes's own reading, exit 3 on disagreement (0017 items 4 and 5; encoding.md §5); EDG's own suites; EDG bugs filed in `internal/edg_bugs/` |
| 3 | **Attribute handling in the EDG fork** | Annotations land on the entity the user wrote them on, and never change real code | Goldens in `tests/il`; `scripts/walker_oracle.py` compares the walker listing with `--il_display` (annotations only, not the encoder's reading) |
| 4 | **IL to VIR** (`src/backend/encode.cpp`, 54,823 lines) | Every accepted construct is translated with its C meaning; every other one is refused | Allow-lists; tests; mutation; audits. encoding.md §1: "The soundness auditor reviews those two files hardest" |
| 5 | **VIR builder and checks** (`vir.cpp` 6,985 lines, `check.cpp` 16,065) | The builder computes promotions for compound assignment and `++` (0010 item 6); `check_program` refuses ill-typed VIR | VIR self-test; `check.cpp` is a backstop, so its faults matter only when the encoder is also wrong |
| 6 | **VIR to lowered VIR** (`lower.cpp`, 41,495 lines) | Emits an obligation for every undefined or refused behaviour, places it on every path that reaches it, and gives values C's result | Must-fail twins; `mutate.py`; `viper_mutate.py`; internal order checks for sequencing (0039 item 4) |
| 7 | **Printing** (`emit.cpp`, `prelude.cpp`) | "Text only, no semantics" (encoding.md §1). One exception: `emit.cpp:551` composes the tagged `inhale` | The lint; printer refusals (0081 item 1) |
| 8 | **Position map** | Each failing row maps to the right C line and category; an unmapped error is exit 3 | Fails closed. The driver's and harness's classifiers are compared on recorded outputs. A wrong entry misleads, it does not prove |
| 9 | **The Viper lint** (32,605 lines) | Rejects untagged trust, wrong trusted texts, malformed ghost facts | Its own self-tests and `lint_mutate.py`. **It runs in `check.sh`, not on a user's program** (0081 item 1, 0082 item 11) |
| 10 | **Viper's definition** (Silver) | Method calls, quantified permissions, functions, predicates, wands mean what Viper's semantics says | Nothing in cerastes; hand-written fixtures in `tests/viper-smoke` (1,321 files) pin behaviour on examples |
| 11 | **Silicon** `v.26.08-release`, with `--exhaleMode=2` when the program declares a predicate (`src/driver/silicon.cpp:82-90`) | A "verified" verdict is right; one warning about dead branches in `pf_` functions is harmless (0062 item 11, argued from Silicon's source) | `cerastes --selftest` must-fail runs; vacuity fixtures; no second Viper back end is used, in what I read |
| 12 | **Termination plugin** | `decreases` clauses prove termination, and pure functions are well defined | Must-fail runs; `termination_*.vpr`; the lint requires a clause everywhere |
| 13 | **Z3 4.16.0** | `unsat` is right | Pinned by hash (0001). No proof checking |
| 14 | **Library contracts** (vlibc) and other units | See D.3 | Tag, reserved names and shape (`vlibc_contracts.py`); golden list `tests/vlibc/trusted_contracts.txt`; six string bodies are themselves verified (0075 item 15) |
| 15 | **The compiler and link step** | The user's compiler implements the same C; the linked definitions are the ones verified | Not checked. `run_contracts.py` executes some verified tests under g++ 16 |

---

## C. Semantic areas

Exposure: **U** = if the rule were wrong, a wrong program could verify. **FC** = a mistake would refuse a right program
or give exit 3. "U(omit)" = unsound if a needed check is omitted. Viper features are named only where notable.

### C.1 Scalars and control (built)

| Area | Records | Rule claimed | Viper features | Trusted | Exposure | A formal statement would say |
|---|---|---|---|---|---|---|
| Integer values and ranges | 0010, 0012 | Values are mathematical integers in the type's range; sizes from EDG's target | `Int`, range `requires`/`ensures` | EDG's target sizes | U | Each VIR integer type denotes the target's C type |
| Overflow, no wrapping | 0010, 0022 | Any result outside the computed type is an error, unsigned too. Stricter than C | `assert` | none | U(omit) | If the obligation holds, C's result (modular or not) equals the mathematical one |
| Conversions and promotions | 0010 items 5, 6; 0022 | Every conversion must be exact. Promotions come from the IL, except compound assignment, `++` and shift-assignment, computed by the builder | `assert` | EDG's explicit conversion nodes | U | The builder's computation type equals the standard's, for every operand type pair |
| Division, remainder, shifts | 0010 items 7, 8; 0012 | Truncating division; zero divisor and `MIN / -1` are errors; signed `<<` follows C23; `>>` is arithmetic | Bodied functions `c_div`, `c_rem`, `c_udiv`, `c_urem`, `c_shr`, `c_pow2` | The bodies are the definition | U | Each prelude body equals the C operation on in-range operands |
| Bitwise and masks | 0023, 0026, 0027 | Two's complement; constant masks become `%`, `\`, or `c_xor_mask` forms | Nested `let`, range `ensures` proved by Silicon | The bodies and mask rewrites | U | The bodies and each rewrite equal the bit-vector operation, at 32, 64 and 128 bits |
| Enumerations | 0018, 0022 item 5 | An enumeration value lies in its value range; conversion into it is checked | ranges | Other units return in-range values [H] | U | Value-range invariant is preserved by every accepted operation |
| Named and folded constants | 0010 item 12, 0017, 0024 | EDG's folded value is used, and the written expression is checked in each method's prologue | prologue `assert` | EDG keeps the written expression | U if an expression is lost silently | The folded value equals the evaluation of the written expression |
| Uninitialized locals | 0019, 0042 | A read needs a flag set only by a write | `Bool` flag or field `d_T` | none | U(omit) | The flag implies the object has a determinate value |
| Sequencing of side effects | 0020, 0021, 0025, 0026 | C's rules in both languages; unsequenced conflicts are refused; calls must form a dependency chain | snapshots, branches | The placement argument (E1 to E6) | **U**: "a set computed too large (the unsound direction) is invisible to the fail-closed" checks (0026 item 4) | Every C evaluation order of an accepted expression has the emitted order's result, and no failing check is hidden behind a call |
| Structured control, forward `goto` | 0014, 0015 | Jumps are forward and outward; `switch` is a dispatch of jumps | `goto`, `label` | Silicon's handling of jumps | U | The lowered control graph simulates C's |
| Non-returning functions, `assert` | 0015 | `[[noreturn]]` functions never return; `assert` is an obligation | `ensures false` style contract [H] | The library's non-return | U | Code after such a call is unreachable |
| Total correctness | 0013, 0021 item 4 | Every loop and recursive cycle has a lexicographic measure; otherwise refused | `decreases` | Bodiless functions end (`decreases _`). **A cycle through another unit is not detected** (stated) | U | The emitted measure relation is well founded and covers every cycle |

### C.2 Memory (built)

| Area | Records | Rule claimed | Viper features | Trusted | Exposure | A formal statement would say |
|---|---|---|---|---|---|---|
| Pointers and blocks | 0028 items 1, 2; 0032 | A pointer is null or (block, offset); each object is a block; `==` in code is identity plus a check of the one-past-the-end case | Domain `Block`, `Ref`, fields | Four axioms (D.1) | **U** | The abstract model simulates a concrete C memory model for every accepted operation |
| Effective types | 0028 item 1 | One field per C object type; different fields never alias; a slot has permission in one value field at a time | fields `v_T`, `d_T` | Trusted methods keep the invariant | U | Accesses the model allows are allowed by 6.5p7, and vice versa where accepted |
| Members and inner arrays are blocks | 0028 item 16; 0043, 0044, 0063, 0064 | Arithmetic is bounded by the sub-object; a first member and its structure are different blocks, so `void *` is restricted | `member(r, k)` | `member_inv`, `member_lv` | **U**, guarded by the `void *` and cast restrictions | No accepted program can observe that the model separates equal addresses |
| Liveness | 0028 item 3a, 0032 | Every use of a pointer value needs the block alive; scope exit and `free` need the whole liveness cell | ghost field `lv`, `perm(...)`, `exhale` | `member_lv` | U(omit) | Positive permission to `lvloc(b)` implies the C object's lifetime has not ended |
| Pointer arithmetic and ordering | 0065, 0059 | Inside `[0, len]`; ordering and difference need one block | `assert` | none | U(omit) | Offsets correspond to element positions in one array object |
| Contract pointer equality ("rule P") | 0037 item 12 | In contracts `==` is identity. For bodiless functions only occurrences where the model's reading and C's agree in the needed direction are accepted, by polarity | plain equality | The polarity argument | **U**: earlier forms let a caller prove a false fact (questions 662, 663) | C's truth of an accepted trusted contract implies the model's truth of it, and the mirror for `requires` |
| Ownership atoms and amounts | 0028 items 7, 8; 0037, 0040, 0045, 0060 | `owns` is write, `reads` a caller-chosen fraction; frames follow from permissions | `Perm` ghost arguments, fractional `acc`, `perm` | none new | FC mostly; U in the infeasible direction (contracts that give more than `write`) | Emitted contracts are satisfiable exactly when some C state satisfies them |
| Ranges | 0060, 0063, 0064 | Quantified permission over absolute slots | Quantified permissions | none new | FC mostly | Range permission equals the iterated permission of its elements |
| Least share over a range | 0081 | The least permission over a non-empty range exists and may be named | **The only `inhale`**, `perm` under a quantifier | The existence proof (item 1 (a) to (d)) | U if the formula had no model | A finite non-empty family of permissions has an attained minimum |
| Loops' automatic invariants | 0038, 0041, 0045, 0056 | The loop carries what it holds; a place keeps its value if no write in the loop can reach it | invariants, snapshots, empty case splits | none | **FC**: every automatic conjunct is asserted, a failure is exit 3 | Low priority |
| Object sequencing and calls | 0039 | Unsequenced accesses to possibly equal places need inequality; calls beside accesses likewise | `assert` | Placement sets | **U** | As for scalar sequencing, over places |
| Globals and `static` locals | 0041, 0076 item 8 | `main` starts with initial values by linkage; a `static` local travels as an implicit `owns` | `unique` constants, `program_start` | `program_start`; the reach of foreign code | **U**: several past forms let a wrong `check` verify | The implicit footprint covers every function a foreign unit can reach |
| Heap | 0047, 0065 items 16 to 21 | `malloc` becomes a typed view of a fresh block; `free` consumes token, liveness and cells | field `tok`, bodiless views | Views from vlibc's tags; null is all bits zero for `calloc` | U | A view's postcondition holds of C's allocation under the memory model |
| Leaks | 0047 item 7, 0069 item 7, 0070 item 7, 0077 item 6 | No token is held at a function's end unless returned | `forperm` over tokens, predicates, wands | none | U for the leak claim only: "no verdict about undefined behaviour depends on it" (0047) | Every allocation is top-level, in a held instance, in a held wand, or returned |
| Owning fields, closures | 0029, 0052, 0054 to 0056, 0058 | `owning` members add their block to the contract | ghosts `held_*` | none new [H] | U if a closure drops a written clause (question 727, fixed) | The closure of a contract is the contract the user wrote, unfolded |
| `const` objects | 0078, 0075 items 8 to 11 | A `const` object is held at `write / 2`, a literal at `write / (L + 1)`; no path has `write` | `exhale`, bodied `fz_arr_T` | "Sound only if every `const` object of an accepted program is below `write`" (item 3) | **U** | No reachable state holds `write` on a `const` cell |

### C.3 Specification language (built)

| Area | Records | Rule claimed | Viper features | Trusted | Exposure | A formal statement would say |
|---|---|---|---|---|---|---|
| Contract well-formedness (`f__wf`) | 0037 item 7, 0061 item 7, 0062 item 8, 0082 | Each contract obligation is checked in a heap-free method whose `requires` states facts about ghost stand-ins for heap reads | Axiom-free ghost domains `hvq_*`, `hva_*` | **The facts: untagged assumptions** (D.4) | **U**: a false fact makes the whole check vacuous | Each assumed fact holds in every entry and exit state the contract allows |
| Defaulted applications | 0062 item 7 | In a contract an application is `(G ? pf(args) : default)`; the rows assert `G` | `? :` | `G` and the rows come from one helper | U if they diverge | Where the rows hold, the emitted clause equals the written one |
| Quantifiers | 0061, 0082 | `cerastes_forall(f, ...)` ranges over the bound variable's type; bound by absolute slot | `forall`, multi-pattern triggers | none | FC for triggers; U for a wrong range or slot shift | The slot form is equivalent to the index form |
| Pure functions | 0062 | One `return` expression; reads what `reads` atoms name; only self-recursion | `function`, `wildcard`, `decreases` | Viper's definitional axioms | U if termination or the cycle check failed | The application denotes the C expression's value |
| Predicates, getters, recursion | 0069 to 0071, 0073 | Least fixed point; `fold` and `unfold` explicit or inserted | `predicate`, `fold`, `unfold`, `unfolding` | Silicon's treatment | FC for placement; U for instances that give more than `write` (0069 item 4) | Emitted units are never infeasible |
| Kept walks | 0077 | A loop keeps the passed part of a list as a wand | `package`, `apply`, `--*`, `old[lhs]`, `forperm` over wands | Silicon's wand support | FC in cerastes; rests on Silicon | Lowest priority inside cerastes |
| Ghost sequences | 0074 items 1 to 12 | Finite sequences with range facts | `Seq[Int]`, eight bodied functions | Silicon's sequence axioms | U | The eight functions are the usual list operations |
| Ghost code and lemmas | 0074 items 13 to 18 | Erasing ghost code does not change the program; lemmas end and write nothing | methods with bodies | EDG's marking and the back end's sweep | **U**: audits found several channels | Erasure theorem: real executions with and without ghost code coincide |
| Strings | 0075 items 3 to 7 | `cerastes_string(s)` gives a ghost length to the first zero | `str_fz_T` with `exists`, proved by Silicon | none new | U | The ghost length is C's `strlen` |
| Function pointers | 0076 | A pointer is a number; a dispatcher checks each implementer; unknown targets go to a trusted method | `Int`, two methods per type | `fnptr_ext_<k>`; the escaped-function set | **U** | A call through a pointer refines the type's contract for local and foreign targets |
| Separate units | 0011 item 6, 0076 item 8 | Every declared function meets its contract | bodiless methods | Other units; no manifest until M6 | **U**, stated on the user pages | Units verified separately compose when they agree on contracts and entities |

### C.4 Planned and deferred

| Area | Where | Rule intended | What will be trusted | Exposure | A formal statement would say |
|---|---|---|---|---|---|
| Generic template, opaque `T` | M5c | Verified once over an empty domain; instances limited to integers and `bool` | Parametricity argument (`m5.md:169`) | U | Validity over every non-empty sort covers each instance |
| Integral `T` | M5d | Bounds as ghost arguments with linear constraints; every operation checked as signed | Constraints true of every builtin type (self-test planned) | U | Generic obligations imply each instance's obligations |
| Prototype against instance | M5f, `internal/soundness/prototype-correspondence.md` (does not exist yet) | The prototype parse agrees with every real instance's parse | The lemma itself | **U** | For each accepted construct, instantiating then encoding equals encoding then instantiating |
| Requirement contracts | M6 | Requirement calls use the requirement's contract; each instance proves `req.pre ⇒ ovl.pre` and `ovl.post ⇒ req.post` | Matching of a body expression to its requirement; the selected overload from the IL | **U** in the matching | Refinement of contracts plus correctness of the matching |
| References, `new`, classes | M7 | References as pointers; constructors and destructors with contracts | To be set. The owner chose Rocq semantics as the reference (question 632), "no Rocq toolchain" (`m6-m7.md`) | U | Object lifetime and subobject construction order |
| Compile-time code | M7 | Use the compiled result | EDG's constant evaluator | U | The evaluator agrees with the standard |
| Intrinsics | MA A1, A5 | Contracts per builtin | Each contract, run against the CPU | U | Contract equals the instruction's semantics |
| Opaque `asm` | MA A2 | The user's contract | The whole block | U | None possible without A3 |
| Verified `asm` | MA A3, A4, A7 | Template lifted to VIR; assembly meets the C contract through the ABI | Instruction table, template reading, operand rules, decoder, ABI statement, link | U | Instruction semantics; ABI refinement between C and machine states |
| Constant time | MA A6 | Branches, addresses and variable-time operands do not depend on secrets | Leakage model; for C, that the compiler keeps it | U | Two-run noninterference over the leakage trace |
| Floats, unions, `void *` and address model, character aliasing, concurrency | M8 | Refused today | nothing | FC now | IEEE 754 model; byte-level memory; a weak-memory model |

---

## D. The complete trusted list

### D.1 Axioms

Exactly four user axioms are emitted, in one domain (`domain Block`, tag `domain-ok 0028`), all in
`src/viper/prelude.cpp` [R]. The lint pins their text.

| Axiom | Line | Record | Says |
|---|---|---|---|
| `loc_inv` | 216 | 0033 | `loc(b, i)` determines `b` and `i` |
| `loc_nonnull` | 218 | 0034 | `loc(b, i) != null` |
| `member_inv` | 220 | 0035 | `member(r, k)` determines `r` and `k` |
| `member_lv` | 222 | 0036 | A member's liveness cell is its parent's |

The records give a model on paper: `Ref` as the free algebra `null | loc(Block, Int)`, `Block` as allocated blocks or
`member(Ref, Int)`. Consistency was tested by `assert false` runs over all 16 subsets. The model as written leaves
`block_of(null)` and `parent_of` of an allocated block unspecified; a mechanized version must pick values, which looks
harmless [I].

**Assumptions in the same domain that are not axioms** [R]: `unique function GB_<g>()` (globals are pairwise distinct
blocks, by Viper's `unique`); `LIT_<k>(): Ref` and `ARGV_LIVE(b)` (unconstrained; only `program_start` states facts
about them).

### D.2 Tagged `inhale`

One class: `// cerastes:inhale-ok the least share over a range (record 0081 item 1)`, printed by `emit.cpp:551`. The
lint fixes the text (`LEAST_TAG`, `lint_viper.py:28853`). I found no emitted `assume`.

### D.3 Bodiless methods (`cerastes:trusted-contract`, each with `decreases _`)

| Family | Built at | Record |
|---|---|---|
| `alloc_<t>` (scalar cell) | `lower.cpp:1209` | 0032 item 4 |
| `alloc_arr_*`, `zero_arr_*` (structures, rows, matrices, scalars) | `lower.cpp:1314, 1346, 1458, 1479, 1563, 1596, 1794, 1810` | 0059 item 3; 0064 item 6 |
| `alloc_struct_*` | `lower.cpp:1857` | 0043 item 4, 0063 item 6 |
| `copy_arr_*` | `lower.cpp:1757` | 0063 item 13 |
| `program_start` | `lower.cpp:2008` | 0041 item 4; 0075 items 8, 17 |
| Typed views of allocation and `free` | `encode.cpp:39703` | 0047 items 2, 4, 6; 0065 item 16 |
| vlibc routines (33 tagged declarations: 16 in `stdlib.h`, 17 in `string.h`) | `encode.cpp:10887` | 0046, 0047, 0050, 0075 item 14 |
| A user's declaration without a body; a system function the user redeclares with a contract | `encode.cpp:10892` | 0011 item 6 |
| `fnptr_ext_<k>` | `encode.cpp:32384` | 0076 item 5 |

Planned: views for A1's builtins and A2's `asm` statements.

### D.4 Assumed without an `inhale`: the facts of `f__wf`

These are `requires` of a generated method that nothing calls, so nothing discharges them. The lint pins their shapes
(0067 item 1 lists them under rules that guard "what Silicon assumes"), but they carry no trust tag, and `standing.md`
says of them: "Trusted reasoning checked by counterexample, not proof". [R]

- **Scalar ghosts** (0037 item 7): equal places have equal values; a `reads` place keeps its value.
- **Quantified reads** (0061 item 7): (a) the type's range; (b) the scalar tie; (c) two parameters on one block agree;
  (d) a returned `reads` range keeps its values, under both guards. An unguarded (d) lets a wrong contract pass; the
  fixture is kept as evidence.
- **Applications** (0062 item 8): (i) the result's range; (ii) the callee's `ensures` under its value `requires`; (iii)
  the keep fact.
- **Structure leaves** (0082 item 5): one ghost per leaf and state. One ghost for two leaves lets a wrong contract
  verify (`a2_wf_shared_unsound_evidence.vpr`).
- **Getters** (0069 item 8, 0070 item 8): the predicate body's pure lines, ranges and value clauses, under its guard.

The ghost domains themselves (`domain-ok 0061`, `emit.cpp:741`) hold no axiom.

### D.5 Other admitted forms

`wildcard` amounts, only in `pf_`/`pg_`/`pgw_` preconditions and one marked row (0062 item 12); `unfolding acc(P, wildcard)` in getters; one accepted Silicon warning (0062
item 11). `cerastes:result`, `struct-types`, `type-clause`, `owning-global` and `read-only-global` are descriptive tags
the lint checks rows against; they assume nothing.

### D.6 Gaps the project already states (exclusions for any theorem)

Not new findings; a formal claim has to exclude or close them. [R at the lines given]

- A recursion cycle through another unit (0013 item 5).
- A `static` local handed out to another file (question 726, fix planned in M6; `m6-m7.md:13`, `handoff.md:167`).
- A contradictory contract on a bodiless function: everything after its call verifies (`handoff.md:204`).
- One function typedef spelled differently in two files (`m8.md:924`).
- Channels between preprocessor readings: configuration macros off the list, pasted `__LINE__`, `#pragma once` copies, a
  file rewritten during a run (`m8.md:767, 798, 1062`; `handoff.md:178, 183`).
- Constants whose written expression EDG dropped (`handoff.md:162`); three C++ library types with another size in
  libstdc++ (`handoff.md:163`).

`internal/notes/m4.8-triage.md:22` says nothing in that backlog is known to be unsound for code.

---

## E. VIR

**Size** (counted from the enumerations) [R]: 7 types, **44 expression kinds**, **23 statement kinds**, 4 unary and 18
binary operators, 6 atom kinds. The lowered form has 26 expression kinds, 17 statement kinds, 13 binary operators and 5
types.

**Where its meaning is written.** Typing rules are in encoding.md §2 and `check.cpp`. The dynamic meaning is only in
prose spread over the records, and in `lower.cpp`, which "gives it integer semantics" (`vir.h:8`). There is no single
semantics, on paper or executable, in what I read.

**Are the two steps separable? Yes, with three cautions.** [I]

- *VIR to Viper* is self-contained: VIR has no EDG dependency, is typed, immutable and checked, and its self-test builds
  programs directly. A VIR semantics is therefore the natural hinge. The lowered form is close to a subset of Viper, so
  a theorem may be easier in two steps (VIR to lowered, lowered to Viper).
- *IL to VIR* can be stated only relative to a semantics of EDG's IL, which does not exist, or to C itself. A practical
  substitute is differential: evaluate VIR and compare with compiled C.
- *Cautions.* (1) VIR is not neutral about specifications: atoms, instances, `Forall`, `StrLen` and give-backs are VIR
  nodes, so its semantics needs a heap with permissions. (2) Some C rules are decided in the encoder and never reach VIR
  (rule P, shape rejections, escape sets, the closure of owning fields). (3) Sequencing is decided in VIR
  (`sequence_problems`) and in lowering, so VIR expressions need an evaluation-order-nondeterministic semantics.

**Suggested first cut:** scalars, control, calls and address-taken locals. That covers about half the node kinds and the
rules most other work rests on. [I]

---

## F. What validation exists, and what it cannot show

Source files per area under `tests/` (`.c`, `.cpp`, `.vpr`, headers): memory 9,365; scalar 2,088; viper-smoke 1,321; annotations 1,073; vlibc
329; run_contracts 100; il 66; long 48; differential 6; edg-smoke 5. By grep, 5,447 C/C++ files carry an
`expect: error` line and 3,408 an `expect: verified` line.

| Mechanism | What it shows | What it cannot show |
|---|---|---|
| `run_tests.py` with `expect:` lines and must-fail twins (invariant 2) | Each rule accepts one right program and reports one wrong one at its line | That the rule covers all programs. The expectation is written by the rule's author |
| `mutate.py` (C mutants) | The tests notice small changes in program or contract | Anything about a rule no test exercises, or about missing obligations |
| `viper_mutate.py` (dropped or weakened rows) | Each emitted row matters to some twin | Rows that were never emitted |
| `lint_viper.py`, `lint_mutate.py` | Trusted texts and fact shapes are the approved ones | That the approved text is true. It does not run for users |
| `run_contracts.py` (g++ 16, levels 1 and 2, `--sweep`) | Contracts hold on the runs executed; the opt-in changes no behaviour | Undefined behaviour the run does not show, other inputs, ownership atoms |
| `object_identity.py`, `vprdiff.py` | A refactor changed nothing | Whether the starting point was right |
| Goldens, `walker_oracle.py` | Annotation listings agree with EDG's own dump | The encoder's reading of ordinary code |
| Prologue guards on folded constants | EDG and cerastes agree on each constant in the user's program | Only constants |
| Vacuity fixtures (`assert false`) | The four axioms and trusted methods were not contradictory on those files | Consistency in general |
| Audits | Several unsound forms were found and closed | Completeness: `m5b.md` item 6 notes each of three audit rounds found another way in |
| `internal/differential.md` against VeriFast | Planned for G2; the six originals are in `tests/differential/verifast`, skipped by the harness | Not built. Agreement of two tools is not soundness |

**The common gap.** All of these compare cerastes with its author's expectations. None compares the verified claim with
an independent semantics of C. An executable VIR or C oracle that looks for a program cerastes verifies and that then
misbehaves would be a new kind of evidence. [I]

---

## G. The libraries

| Library | What it is | Verified or trusted today | Formal model needed |
|---|---|---|---|
| **vlibc** | C library with contract headers and implementations | The 33 shim contracts are trusted. The six string bodies are verified by cerastes (0075 item 15). `abs`, `strncpy` and their kin have bodies; I did not read cerastes's half (`vlibc-more.md`). The allocator core is trusted until cerastes can verify it, and its page glue "for good" | C23 clause 7 for `<string.h>` and `<stdlib.h>`; an allocator specification (fresh, disjoint, aligned blocks); thread safety needs a concurrency model; a trusted statement of `mmap` |
| **vlibm** | Planned `<math.h>`; only licence files and `CLAUDE.md` exist | Nothing | Reals, IEEE 754 formats and rounding, correct rounding or error bounds per function |
| **vlibcpp** | Header-only C++20 library: `array`, concepts, type traits | Contracts are type-checked only; `cerastes verify` refuses templates | `[array]`, `[concepts]`, `[type.traits]` wording; value-category and lifetime semantics; the M5 and M6 lemmas first |
| **cerastes_sqrt** | A port of VeriFast's Newton `sqrt` (float, double, long double) | Nothing: `make check` only type-checks annotations with stub builtins ("no verifier"). It uses an older vocabulary (`verifier::`, `trusted`, `terminates`) | The 21 trusted lemmas about reals, division, `sqrt` and ceiling proved from a real-number library; a rounding model |

Two points on `cerastes_sqrt` that matter before it is reused:

- Its model assumes every floating operation is exact and finite and says so: "UNSOUND BY DESIGN" (`fp_exact.hpp`).
- `real_ceiling` returns `int`, and `real_ceiling_gt_lemma` says `a - b >= 1` gives `ceiling(a) > ceiling(b)` for all
  reals. If `int` results are bounded, as cerastes bounds them, 2^32 steps contradict the bound, so the lemma set would
  be inconsistent. It needs a mathematical integer result or a range condition. [I, not run]

---

## H. Ranking

Ordered by soundness exposure and by how much later work rests on the item.

| # | Formal statement or proof | Why here |
|---|---|---|
| 1 | **A VIR semantics (scalar, control, calls, then memory) with the overall soundness statement, in executable form** | Every other item needs it to be stated. Omitted obligations are the main unsound failure, and no present check sees a row that was never emitted |
| 2 | **The C memory model against the block model**: a simulation covering equality, one-past-the-end, first members, effective types, lifetime | All of M4's memory work, and M7 and MA A4 later, rest on it. The model is knowingly not C's address model |
| 3 | **The facts assumed in `f__wf`, and the guarded-default form of applications** | Assumed, untagged, argued only on paper; two kept fixtures show how a small slip verifies a wrong contract. M4.5e3 is extending it now |
| 4 | **Sequencing and placement** (0020, 0021, 0026, 0039) | Pure encoder reasoning that Silicon cannot check; one direction is documented as invisible to the internal checks |
| 5 | **Separate units: linking, escaped functions, `static` locals, trusted declarations** | The area with the most past wrong `check`s, and known open gaps. M6's manifest needs the statement anyway |
| 6 | **Integer operations**: promotions, conversions, division, shifts, the bitwise bodies and mask rewrites | Everything uses them. Finite and cheap, so good value early, although already heavily tested |
| 7 | **Consistency and truth of the trusted Viper**: four axioms, `alloc_*`, `zero_arr_*`, `copy_arr_*`, `program_start`, typed views | An inconsistency would make everything verify. Small: a paper model exists to be mechanized |
| 8 | **Prototype correspondence** (M5f), with the parametricity and integral-`T` arguments | M5's whole claim. Best stated before M5a fixes the eligibility list |
| 9 | **Rule P**: contract comparisons in bodiless functions | A small self-contained logical theorem over a rule already corrected more than once |
| 10 | **Ghost erasure** (0074 item 18) | Unsound if wrong, and audits kept finding channels. The IL half is provable; the preprocessor half is better served by comparing the two readings |
| 11 | **Matching and refinement of requirement contracts** (M6) | The matching of body expression to requirement is new, and unsound if wrong. The refinement half is standard |
| 12 | **vlibc's contracts against C23** | Trusted by every program that calls them; few and simple |
| 13 | **`const` objects stay below `write`** (0078) | One invariant that lets several refusals go. Naturally a lemma of item 2 |
| 14 | **The instruction table and ABI statement** (MA A3, A4) | High exposure but not built; published semantics may cover it |
| 15 | **The least-share lemma** (0081) | The only `inhale`. Already proved on paper and small, so last by exposure, not by difficulty |

**Deliberately low:** loop automatic invariants, fold and unfold placement, kept walks and trigger choices. Silicon
checks them, so errors there fail closed. **Outside cerastes:** the soundness of Silicon, its termination plugin, wands
and Z3. Every result rests on them, but the lever is external work or a second back end, not a cerastes lemma.
