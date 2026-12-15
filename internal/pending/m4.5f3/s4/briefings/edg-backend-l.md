# edg-backend (a fresh instance, "edg-backend-l"), M4.5f3 session 4: Part L, the reader of lemmas (record 0074 items 16 to 18)

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; they bind you); your Part G predecessor's
state and reports `internal/pending/m4.5f3/s3/state/edg-backend-g-state.md`,
`internal/pending/m4.5f3/s3/reports/edg-backend-g-report-1.md` and `-2.md` (the ghost-local reader, the sweep both ways
in `src/backend/annotation_checks.cpp`, `sweep_unread_ghost_code`, the refusals that name Part L today:
`annotation_checks.cpp` near 3770 and 3780, `encode.cpp` near 28665 to 28682). Cautions: **never run
`scripts/format.sh`** (format your files with `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`); frozen binaries
read the LIVE `include/cerastes.h`.

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, `internal/encoding.md`, `internal/il-inventory.md`
(the lemma's IL shapes). **Machine share: 1 verifier run.** Reports `build/m4.5f3/s4/edg-backend-l-report-<k>.md`;
state `build/m4.5f3/s4/edg-backend-l-state.md` (start it now); scratch `build/m4.5f3/s4/edg-backend-l/`.

**Ordering:** another edg-backend instance is changing `src/backend/pp_scan.cpp`, `pp_scan.h` and the preprocessor
check in `annotation_checks.cpp` for round 7 of the preprocessor channel, with a proof that needs a tree holding only
its diff. **Do not edit any file under `src/` or `include/` until the orchestrator says round 7 is committed.** Do not
build in `build/cmake` until then either (probe with the binaries in `build/` as they are: they are the session's
baseline until round 7's build replaces them; `build/m4.5f3/s4/frozen/base/` holds a copy).

**Read:** record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 13 to 18 closely (item 16
lists what Part L owes, with the list "Owed by Part L (Audit F, session 2), each with a must-fail test"; item 14 what
the fork already refuses in spec-only code, items (i) to (xii); item 18 the sweep both ways); the plan's §1 and §5
("Part L"); `internal/pending/m4.5f3/planning/backend.md` §4, §5 ("What would distinguish a lemma call",
"Termination": `edges_`, `require_measures_in_cycles`, `check_cycles`) and §7 (traps A1, A2, S3);
`internal/pending/m4.5f3/planning/cold-read-2.md` should-fix 4 (last paragraph: a lemma call is allowed only as a ghost
call statement or a lemma body's statement; `is_spec_routine` would otherwise exempt it in contracts, invariants and
`check`s) and 5 (lemma cycles); `internal/notes/m4.5f3.md`, "From session 3", the Part L bullet (placement has one net,
`ghost_home`, in step 1 of the sweep; a lemma's body statements need their own placement rule; the reverse sweep
`check_ghost_references` is reached by no program EDG accepts; a lemma's ghost locals are skipped by Part E's sweep);
`internal/upstream/attribute-registration.md` §5.15 (what EDG refuses itself).

## Task 1 (now, no edits): the IL of lemmas and the reader's design

Probe with `scripts/cerastes-fe.sh --c++20 --il_display` and `--c23` (and `--cerastes_walk`) on small lemma programs in
your scratch directory: a lemma over integers, over sequences, over a predicate instance (`requires nodes(n) ensures
nodes(n)` with an `unfold`, a local, a recursive call, a `fold`), a self-recursive lemma with `CERASTES_DECREASES`, a
lemma calling an earlier lemma, a lemma call `CERASTES_GHOST(f(x));` in a function body and in a loop. Then write
`build/m4.5f3/s4/edg-backend-l/l-reader.md` (hand it back as report 1):
1. **The IL shapes**, each with its `il_display` evidence: the spec-only routine (how it is marked; its scope; its
   contract attributes; its body's statements and their marks), the lemma call (the marked expression statement, the
   call node, its arguments), a lemma's local declarations. What `--cerastes_walk` prints.
2. **The reader** you will build: where the lemma is read (as a function with a body, every expression in annotation
   mode), its body's statement rules (item 16: `if`/`else`, blocks, locals with an initializer never assigned again,
   `fold`, `unfold`, `check`, calls of itself and of earlier lemmas, `return;`; refused: a write to memory, a parameter
   or a local, any other call, a loop, `goto`, `switch`, and every form of item 16's owed list), the call (only as a
   ghost statement directly in a block of an ordinary function's body, or as a lemma body's statement; each argument
   an annotation expression of the parameter's type; a pointer argument a pointer variable), the call-graph edges of
   lemma calls (`edges_`: a self-call needs `CERASTES_DECREASES`, else `missing_decreases`; a call of a later lemma is
   impossible in C/C++ without a prototype, and a prototype is not a lemma: say what EDG and the reader do with one),
   `is_spec_routine` and the `spec_call_in_code` exemption (a lemma call in a contract, an invariant or a `check` is
   refused; in a lemma body and as the ghost statement it is accepted), the sweep both ways (a lemma and its call are
   now accepted where read; every other spec-only routine still refused; the reverse sweep keeps refusing a reference
   to a lemma from real code), the placement rule for a lemma body's statements, a loop that holds a lemma call whose
   contract holds an instance (a predicate loop, 0070 item 11: who decides it, you or VIR).
3. **Every new refusal** with its tag (`ghost`, or the existing reader's where one owns the form) and message, one per
   line, so the test-mutator's drafts can pre-register them; and the forms you would accept that item 16 does not name
   (each refused, home M8, a deviation to report).
Then stop and hand back. Task 2 (build it, against the il-analyst's VIR note `build/m4.5f3/s4/il-analyst/l-vir-form.md`,
which is being written now) comes when the orchestrator says.
