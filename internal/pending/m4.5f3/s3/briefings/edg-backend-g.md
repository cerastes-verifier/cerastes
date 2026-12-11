# edg-backend (a fresh instance), M4.5f3 session 3: Part G, the reader of ghost locals (record 0074 items 13, 15, 17, 18)

Read first: `build/m4.5f3/s3/briefings/common.md` (rules for every agent; it wins over anything older);
`build/m4.5f3/s3/edg-backend-state.md` and `build/m4.5f3/s3/edg-backend-report-2.md` (your Part E predecessor in this
session: the pin is `f6ef17b29e`, the `ghost` registration, the interim sweep `refuse_ghost_code` in
`src/backend/annotation_checks.cpp`); its cautions hold: **never run `scripts/format.sh`** (format your files with
`. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`), and frozen binaries read the LIVE `include/cerastes.h`.

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`. **Machine share: 1
verifier run.** Role name `edg-backend`: reports `build/m4.5f3/s3/edg-backend-g-report-<k>.md` (k = 1, 2, ...), state
`build/m4.5f3/s3/edg-backend-g-state.md` (new; start it now). Build only through `flock build/m4.5f3/build.lock cmake
--build build/cmake`.

**Ordering (Part E is under audit, its Commit 4 not yet cut):** start in `src/backend/encode.cpp` and the other files
Part E did not touch. **Do not edit `src/backend/annotation_checks.cpp`, `diagnostics.def`, `register_attributes.cpp`
or `include/cerastes.h` until the orchestrator says Commit 4 is cut** (an audit fix to Part E may still land there).

**Read:** record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 1 to 6 (the sequence surface)
and **13 to 18 closely** (items 15 and 18 list what Part G owes, each with a must-fail test); the plan's §1 and §5 ("Part
G"); **the il-analyst's design note `build/m4.5f3/s3/il-analyst/g-vir-form.md` — your contract** (§2 what the reader
hands over: `Function::new_ghost_local`, `Builder::ghost_decl` / `ghost_assign`, the expression built as
`annotation_statement` builds a `check`'s, `encode.cpp:28413-28455`; §6 item 17; §7 the one site of yours,
`list_derefs_stmt`; §8 item 4, the refusals VIR cannot see); `internal/pending/m4.5f3/planning/cold-read-2.md`
should-fix 4 and 6; `internal/pending/m4.5f3/planning/backend.md` §4 and §7 (traps A1, A2, S3);
`internal/upstream/attribute-registration.md` §5.15 (what EDG itself refuses in a ghost argument: you do not repeat
those, but every IL shape you accept is identified positively); the test-mutator's draft list
`build/m4.5f3/s3/test-mutator/g/filelist.md` (74 files with their pre-registered tags and lines: the forms you must
read and refuse). The il-analyst builds VIR, `check.cpp` and the lowering beside you (`src/vir`, `src/viper`); questions
to it go through the orchestrator or your report.

**Build (positive identification throughout; each refusal with its tag and a test the test-mutator has drafted or
will write: tell the orchestrator every new refusal's message and tag):**
1. **The reader.** A spec-only variable (EDG's `variable_is_spec_only`) declared by a `stmk_decl` that stands directly
   in a block of a verified function's body (loops' bodies included), of an integer type (not `bool`, not an
   enumeration: narrower than item 15's "integer", home M8, a deviation the orchestrator records) or a
   `cerastes_seq(T)`, unqualified, automatic, with an initializer → `new_ghost_local` and `ghost_decl` with the
   initializer read as a `check`'s expression (annotation mode, positions inside the macro's argument). A marked
   expression statement (`attributes_are_spec_only`) whose expression is exactly a simple assignment `g = e` to a ghost
   local of this function → `ghost_assign`, `e` read the same way. A ghost local named in a later `check`, ghost
   initializer or assignment, or loop invariant → a `Local` of the ghost `Var`. Anything else spec-only in a body (a
   compound or chained assignment, `++`, a call — a lemma call stays Part L's —, a ghost local in a `for` init or
   condition, an attribute on the ghost declaration, a `throw` in the expression, a ghost local of any other type) is
   refused with `ghost` (or the existing reader's tag where an existing reader owns the form, e.g.
   `annotation_side_effect`, `spec_call_in_code`, `sequence`), with a message that names the rule.
2. **Item 17:** a getter application in a `check`, a ghost initializer or a ghost assignment, over an instance held
   there: lift the reader's refusal ("a call of the getter ... in a `check` (... M8, record 0070 item 8)") for exactly
   those places; the held row is the il-analyst's (its note §6, step G6). The pin
   `tests/memory/negative/pred_seq_reject_check_getter.c` flips with it (the orchestrator is settling that flip; do
   not edit tests).
3. **`list_derefs_stmt`** (`encode.cpp` about 28168): the two ghost kinds get `Check`'s arm (the note §7).
4. **After Commit 4 is cut, `annotation_checks.cpp`** (cold-read-2 should-fix 4; record 0074 item 18): (a) spec-only
   statements are annotation code: the `spec_call_in_code` exemption for a `pure` or getter application in ghost code,
   and the annotation-mode side-effect scan (`annotation_side_effect`) over ghost initializers and assigned values (a
   real call, `malloc`, `++`/`--`, an assignment inside the value, refused); (b) **the sweep both ways**, replacing
   Part E's `refuse_ghost_code`: every spec-only routine, variable and marked statement is one the reader accepted,
   else `ghost` (a lemma and a lemma call still name Part L; a ghost variable at file or namespace scope still names
   M8); and **any reference in the IL to a spec-only routine or variable** (an expression node, a new/delete routine,
   an attribute's argument) from a statement that is not marked, not a ghost local's declaration and not inside a
   spec-only routine or a registered attribute's argument, is refused (`ghost`); so is ghost code inside a `constexpr`
   or `consteval` function or a lambda, whatever EDG accepts; (c) the variable-use collection (`enk_variable`) as a
   backstop behind the fork's name check. The reverse sweep has no program that reaches it through EDG today: say so
   and say how you tested it.
5. **Item 15's jump:** a real `goto` or `switch` that jumps past a ghost local's initializer is refused (the note's G8:
   `goto_problems` counts a `GhostDecl` as a skipped declaration; make sure the reader hands VIR what it needs).
6. `internal/encoding.md`: the Part G section.
7. **Proofs** (on a frozen build the orchestrator names, cut once your and the il-analyst's parts are in): `vprdiff`
   against `build/m4.5f3/s3/base/vpr` (**no existing program's Viper or map changes**: Part G has no Flips; the new
   tests are "added"), the walker corpus with `build/m4.5f3/s3/edg-backend/cmpwalk.py` against `base/walk`,
   `rejections.py --base` and `rejtexts.py` against `base/rej-out` (only the pins Part G lifts change:
   `ghost_e_local_macro.c`, `ghost_e_local_raw.c`, `ghost_e_assign.c`, and `pred_seq_reject_check_getter.c` once the
   orchestrator settles it), `run_tests.py --check-headers`, your files' format. Any other difference is a STOP.

Hand back with `edg-backend-g-report-1.md` when items 1 to 3 build and the first test files read (the orchestrator
then says when to do item 4), and write your state file as you go.
