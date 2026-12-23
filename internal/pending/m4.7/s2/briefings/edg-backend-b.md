# edg-backend-b (M4.7 session 2, Part A): item 8's first half, then the proofs of Commit 1

You replace the edg-backend of this session (its context is full). Read first: `$S/briefings/common.md`, record 0076
(items 5, 7, 8), `$S/edg-backend-report-1.md`, `$S/edg-backend-state.md`, `$S/interface-notes.md`, the section
"Function pointers" of `internal/encoding.md`, the section "function pointers" of `src/backend/encode.cpp` and
`add_static_local_atoms` with its callers. Role `edg-backend-b`: report `$S/edg-backend-b-report-<k>.md`, state
`$S/edg-backend-b-state.md`, scratch `$S/edg-backend-b/`. Your files: as the edg-backend's (`src/backend/*`,
`src/driver/*`, `internal/encoding.md`, `internal/il-inventory.md`). **Machine share: 2 verifier runs.**

1. **Item 8, bullets 1 and 2, now** (the advisor's answer, `$S/advisor-report-1.md`; the plan had them in Part X):
   the **escaped functions**: (a) every function the unit converts (every function that has a number), and (b) every
   function with a verified body whose name has no internal linkage, `main` apart. **`fnptr_ext_<k>`, for every K, counts,
   for atoms, as calling every escaped function**: it, the dispatcher and every caller through K carry the implicit
   atoms of the `static` locals each escaped function reaches (its own and those of all it reaches), in `requires` and
   `ensures` alike; never a literal's or a read-only object's group on the bodiless method. A set: no atom twice. Then the
   trusted method's contract is the dispatcher's without `fp != NULL`, clause for clause (the lint compares them).
   Not now (Part X): what a declared-only function carries; a function pointer in the signature of one (stays refused).
   Linkage by positive identification: what has **internal** linkage is excluded (`static`, an unnamed namespace, a
   member of one), everything you cannot tell is escaped. A function whose body was refused or is not verified: say what
   happens. **Not the shortcut** of giving the trusted method the implementers' atoms only: the lint would be content and the
   advisor's program (an exported function that is converted nowhere) would still verify. `fn_rows_` of both `k.ext` and
   `k.call` hold the escaped set; `atom_edges_` goes from every caller in `fn_callers_` to every escaped function with a
   body. No existing program's Viper may change (the bullets touch only a unit that has a K). Texts to correct:
   `internal/encoding.md:2653` ("Part X adds to both"), the comments at `encode.cpp:11323` and `:19108`; fold
   `$S/il-analyst/encoding-text.md` into `encoding.md` section 3. `src/vir/check.cpp`'s shape rule for `ext` has a named place for these atoms (the il-analyst's): tell it
   when your side emits them.
2. The advisor's program (`internal/pending/m4.7/s1/s62/src-a/a_target.c` with a real function pointer; your
   predecessor's `$S/edg-backend/h1.c`): exported, it must fail at its `check`; `static`, it verifies. Hand both to the
   test-mutator as `$S/edg-backend-b/for-tests/`.
   Then tell me, with file and line, the refusal that stands today for each **fence** (Part A's soundness rests on them): a
   function pointer in the signature of a function without a body, in a global, a member, a result, a `static` local, an
   array element, behind `K **`, in an address-taken local, and in a function type's own parameters or result.
   Hand back with report 1 here.
3. **The proofs of Commit 1** when I say that the tree is frozen: the regeneration against `$S/base/vpr`
   (`internal/pending/`'s `vprdiff`, as earlier sessions' proofs used it: only the Flips' files and the new tests may
   differ), `scripts/rejections.py --base $S/base/rejections.txt`, `internal/pending/m4.5f5/s4/tools/rejtexts.py` against
   `$S/base/rej-out` (each differing text listed), the VIR self-test, the walker goldens if a source of the walker
   changed, `scripts/format.sh --check`.
