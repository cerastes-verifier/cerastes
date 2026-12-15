# edg-backend (a fresh instance, "edg-backend-l2"), M4.5f3 session 4: Part L's reader (lemmas), built

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; **your share: 1 verifier run**); your
predecessor's briefing `build/m4.5f3/s4/briefings/edg-backend-l.md`, its state `build/m4.5f3/s4/edg-backend-l-state.md`
and **its design note `build/m4.5f3/s4/edg-backend-l/l-reader.md` — your plan** (also
`build/m4.5f3/s4/edg-backend-l-report-1.md`; its probes under `build/m4.5f3/s4/edg-backend-l/probes/`); the VIR
design note by the il-analyst, `build/m4.5f3/s4/il-analyst/l-vir-form.md` (your contract: §2 what the reader hands
over: the lemma `Function` with `Function::lemma`, its body, `b_.ghost_call(b_.call(callee, args, loc), loc)` for each
call (`Stmt::Kind::GhostCall`), an `edges_` entry per lemma call); **record 0074 items 16 to 18 as amended today**
(item 16 "Settled before Part L's code (session 4)", (a) to (g): they win over both notes). Cautions: **never run
`scripts/format.sh`** (format your files with `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`); frozen binaries
read the LIVE `include/cerastes.h`.

**Your files:** `src/backend`, `src/driver`, `include/cerastes.h`, `internal/encoding.md`, `internal/il-inventory.md`
(the lemma's IL shapes, from your predecessor's §1). Reports `build/m4.5f3/s4/edg-backend-l2-report-<k>.md`, state
`build/m4.5f3/s4/edg-backend-l2-state.md`; scratch `build/m4.5f3/s4/edg-backend-l2/`.

**Gate:** another instance's round 7 of the preprocessor channel is in `src/backend/pp_scan.cpp`, `pp_scan.h` and the
preprocessor check of `src/backend/annotation_checks.cpp`, under a re-read before its commit. **You may edit
`src/backend/encode.cpp` and your other files (not `annotation_checks.cpp`, `pp_scan.*`) once the orchestrator says
round 7's frozen build and snapshot are cut; `annotation_checks.cpp` only after the orchestrator says round 7 is
committed.** No build in `build/cmake` until the orchestrator says round 7's runs have ended; until then
compile-check without linking (the commands of `build/m4.5f3/s4/gcc15/cmds.txt` for your files, `-o /dev/null`, with
both `/usr/bin/clang++-21` and `/usr/bin/g++-15`).

## Your predecessor's questions, answered (record 0074 item 16 (a) to (g))

- **Q1 yes: the lemma stays out of `is_spec_routine`**, on two conditions: (i) your report 1 tables **every call site
  of `is_spec_routine`** (and of `is_spec_function_name`, `il_query.cpp`) with what a lemma gets at each and why; (ii)
  the new `check_ghost_references` net (any `enk_routine` or address naming a spec-only routine that is not the callee
  of an accepted lemma call) is the net a real program reaches: the test-mutator writes a must-fail per position (a
  `requires`, an `ensures`, a loop invariant, a `decreases`, a `check`, a ghost initializer, a lemma's own contract, a
  sub-expression of a lemma body's statement): tell it the message and the line. It is a plan deviation (the plan said
  "`is_spec_routine` without the exemption in contracts"), recorded by the orchestrator.
- **Q2 yes:** `CERASTES_GHOST` inside a lemma is refused. **Q3 yes:** the name is unique over every routine and
  variable of the IL, implicit declarations included (your `pr/s01`, `pr/u01` become pins). **Q5:** every pointer
  argument a pointer variable or the null constant, exactly `instance_call_argument_ok`'s rule (`encode.cpp` near
  10794), mirrored in VIR's `check.cpp` (the il-analyst is told the same; its table of `instance_call_rules`' clauses
  will come to you through the orchestrator: a clause it keeps for lemma calls may need a reader check).
- **Q4:** `auto` locals accepted (struck from the owed list, record item 16 (e)); an `auto` parameter stays refused.
- **Your extra accepted forms:** an unbraced `if` arm in a lemma body: accepted, and **you wrap it in a `Block`** (C++
  has no compiler block there; VIR requires a `GhostCall` directly in a block). Refused (record item 16 (f)): a lemma
  inside `extern "C" { }`, a multi-declarator local declaration (`int a = 1, b = 2;`), an unnamed parameter.
- **Lemma locals** (item 16 (c)): one declarator, an initializer of the local's type (or converted to it with its
  `conversion` row), an integer, a sequence or a pointer; **a pointer local's initializer is a pointer variable, a
  pointer-typed member read or the null constant; `&x` and pointer arithmetic are refused (M8)**, decided now, not by
  the first run. Check Part G's `ghost_value` path takes pointer values in a lemma body (it was written for integer and
  sequence ghost locals) and give it exactly those three shapes.
- **R11** refuses a lemma over a node predicate cerastes writes (record 0073's list predicate, a `cerastes_owns_block`
  site), not over a user predicate (`nodes(n)`, `cell(c)`): user predicates are built (the test-mutator's positives use
  them).

## Task 2: build it, prove it

As your predecessor's note says (§2 and §3: R1 to R14, B1 to B10, the sweep's step 1 per-routine fate and step 2's
`ghost_routines_read_`), against the il-analyst's VIR. Every new refusal: its tag (`ghost` unless an existing reader
owns the form), its message, and the test-mutator's pin (their drafts are in `build/m4.5f3/s4/test-mutator-l/drafts/`,
file list `build/m4.5f3/s4/test-mutator-l/filelist.md`: read it, and send the orchestrator each message that differs
from a draft's pre-registered tag or line). Part E's pins `tests/annotations/negative/ghost_e_lemma.c` and
`ghost_e_lemma_call.c` are retired by the owner's decision Q-s4-2 (the test-mutator deletes them; not you). Proofs, on
a frozen build the orchestrator names: the walker listings (`internal/pending/m4.5f3/s3/tools/cmpwalk.py`) against
`build/m4.5f3/s4/base/walk/` (no existing program's listing changes), `scripts/rejections.py --base` against the
session's base and `internal/pending/m4.5f5/s4/tools/rejtexts.py` (the only changed rows: the two retired pins and new
`lemma_*` tests), `python3 scripts/run_tests.py --check-headers`, the format check, the GCC 15 compile of every file you
changed. Report 1 (early): the `is_spec_routine` table and every refusal's message; report 2: the build and the proofs.
