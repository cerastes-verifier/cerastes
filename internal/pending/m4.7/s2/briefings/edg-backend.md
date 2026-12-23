# edg-backend (M4.7 session 2, Part A): the encoder

Read first: `$S/briefings/common.md`. Role `edg-backend`: report `$S/edg-backend-report-<k>.md`, state
`$S/edg-backend-state.md`, scratch `$S/edg-backend/`. **Machine share: 1 verifier run** (2 once `$S/base/steps.txt`
ends with `ALL`). Your files: `src/backend/*`, `src/driver/*`, `include/cerastes.h` (no change expected),
`internal/encoding.md`, `internal/il-inventory.md`. `src/vir/*` is the il-analyst's: what you need there goes to it by
`$S/edg-backend/NEEDS-VIR.md` and to me in your report.

Also read: `internal/pending/m4.7/planning/survey-calls.md` (sections 1, 2, 3), `survey-values.md` (sections 4 to 6);
the section "M4.7: function pointers" of `internal/il-inventory.md` (P94: the IL of the types, the callees, the
designators, and the readers of the call graph with the completion point); `internal/pending/m4.7/s1/record-open-points.md`;
the probes' readers `internal/pending/m4.7/s1/p94/` if you need more IL.

While the il-analyst writes the interface (`$S/INTERFACE-READY`, about 40 minutes), read and write what does not need
it: the type reader and the refusals.

1. **The type reader** (record item 1). `vtype`, `signature_vtype` and the locals' reader accept a pointer to a
   function type, `seq_shape` first (a `cerastes_seq(T)` with a marker is called "a pointer to a function" at
   `encode.cpp:7638`: fix that text by the same order; probe `internal/pending/m4.7/s1/orch/seqmark.c`). The chain is
   read node by node from the declaration's `declared_type` (pointer, typerefs, routine; qualifiers of the pointer
   itself allowed on a local or a parameter: question 722); a node you do not name is refused. In this part every type
   is a plain one, interned by the VIR types of its parameters and result after C's adjustment (two enumerations are two
   types; `char` and `signed char` as VIR has them); **a typedef that carries a `requires` or `ensures` cannot occur
   (the fork's flag is not set): if one does, refuse it.** `K p` as a parameter is `K *p`. Refused inside K: a function
   pointer as parameter or result, variadic, no prototype, a marker or `owning` in the parameter list once a pointer to
   the type is used (a function declared through such a typedef, `fn_t f;`, stays as it is: nine existing tests), a
   structure by value only if a function's signature cannot have it. Every declaration of a function gives one parameter
   (and the result: Part R) the same K, else `annotation_mismatch`.
2. **The value** (items 2 and 3): locals and parameters whose address is not taken; `&p`, a member, a global, a
   `static` local, an element, a result, a pointer to it are refused, each at its own reader with a text that names the
   form and "M4.7, not built yet". `==`, `!=`, `!p`, a condition, `?:` with **each arm compared one by one** (the front
   end types `?:` by its first arm), assignment, initialization, passing. K of an expression is its VIR value's
   `IntType`, never the IL's type; source and destination are compared at every site. Everything else of "Not built",
   "Values", is refused: ordering, arithmetic, `++`, subscript, casts, conversions to `bool`, integers, `void *`, `*p`
   outside a call.
3. **The designator** (item 4): `enk_routine`, `eok_address_of` over one, the folded `abk_routine` constant with its
   source tree `f` or `&f` (absent tree: refused; a static initializer's direct constant is Part C's), at exactly the
   listed sites, contracts, `check`s and invariants included. Its own signature against K's, by VIR types. The refused
   functions (`main`, `pure`, predicate, getter, lemma, spec functions, library, variadic, `noreturn`, one no direct
   call could name). A designator anywhere else stays refused. A declared-only function with a contract is an
   implementer. The conversion marks the function as converted (`fn_convert`) and makes the body or the contract be
   read as a direct call of it would.
4. **The call** (item 6): `e(args)` and `(*e)(args)`; one designator indirection only; the callee expression is the last
   argument, read by `expr()`; the arguments converted to K's parameter types as a prototyped call's are; the contexts a
   call is refused in (contracts, `pure`, predicates, lemmas: today's tags).
5. **The two synthesized functions, the completion point, the marked edges, the recursion refusal** (items 5 and 7):
   after the last body and before `add_static_local_atoms`; the edges of a caller through K to every implementer of K
   with a verified body, marked; the dispatcher's own implicit atoms, a set, by `add_static_local_atoms`' extra rows;
   the refusal `function_pointer_recursion` at the first conversion site in source order on the cycle, no
   `missing_decreases` beside it, before `settle_instance_measures`. **Design the second map and the extra rows so that
   Part X (item 8, next) only adds entries**: the escaped functions' atoms on `fnptr_ext_<k>` and on declared-only
   functions. Do not build item 8 now.
6. **Diagnostics** (`diagnostics.def`): the new tag; the texts. The kept messages at `encode.cpp:17036` (callers
   `:17218`, `:17276`, `:18120`, `:18380`) and `:43782`: what is a later part's keeps "M4.7", an object pointer given a
   function's address, a cast, goes to M8.
7. `internal/encoding.md`: a section for the dispatcher, the values and the calls, with the emitted text (short, in the
   file's style).

**Your own checks** while you work: Part A's pre-registered tests, `$W/tests/memory/fnptr_*.c` and
`$W/tests/memory/negative/fnptr_*.c` once the test-mutator has moved them into the tree (until then
`internal/pending/m4.7/s1/part-a-tests/`), through the regeneration hook for the rejected ones and single
`build/cerastes verify` runs for the others. An outcome that differs from a test's `expect:` line is reported with your
reading of the record (which one is wrong), never edited.

Hand back when the readers, the call, the dispatcher and the refusal work on the pre-registered tests (report 1); the
proofs follow as a second briefing.
