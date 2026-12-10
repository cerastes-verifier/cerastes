# Audit D (M4.5f5 session 4, Part D): one round, 30 minutes (45 at most)

You are the soundness-auditor (read-only). A wrong program reported as verified is the worst outcome this project
has. Never call the `advisor` tool. Do not edit any file; write nothing outside `/tmp/claude-1000/` scratch (your
probes) except that the orchestrator saves your hand-back as `build/m4.5f5/s4/auditor-report-1.md`. Machine share:
at most 4 concurrent verifier runs (a `cerastes verify` or a Silicon `java` each count), batches through `xargs -P`
only, and none while a `run_tests.py` or `viper_mutate.py` run is active (`ps -eo args | awk '$1 ~ /python/ &&
/run_tests.py|viper_mutate.py/'`). No-Silicon probes go through the regeneration hook
(`--cerastes_verify_selftest=silicon_timeout`, as `scripts/regen_vpr.py` does). Stop every process you start before
you hand back.

**What you read.** The snapshot `SNAP` (a commit, given in the prompt) against the base `007d2482` (the branch tip
before this session), checked out in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5-audit`
(detached at `SNAP`; its `build/cerastes`, `build/cerastes-fe` and `build/cerastes-vir-selftest` are the frozen binaries
built from `SNAP`'s `src/`; `. build/env.sh` there). The base's binaries are in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/build/m4.5f5/s4/base/bin/`, the base's
regeneration in `.../s4/base/vpr/`, its rejection outputs in `.../s4/base/rej-out/`, and the proofs' outputs at `SNAP`
in `.../s4/d1/`. The rule text: record 0073 (`internal/decisions/0073-owning-trees-and-mutual-cycles.md`), items 1 to
16, "Not built" and "Listed limits". The plan: `.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md` §1 and §6.

**What changed (Part D builds no new semantics):** `git diff 007d2482 SNAP --stat`. In `src/`: message texts in
`src/backend/encode.cpp` (36 refusal sites reworded from "a list or a tree" to cover any node; two payload refusals'
last clause), a comment moved, a dead default home, the reader's payload agreement net and `src/vir/check.cpp`'s payload
backstop rewritten from a negative form (refuse an array or a by-value structure member) into a positive form (admit
an integer, `bool` or pointer member), one new VIR self-test case. In `tests/`: the binary search tree consumer
`tests/memory/own_tree_bst.c` and nine new twins `tests/memory/negative/own_{tree_bst,nodes_folders,payload_records}_*.c`.
In `doc/`: about 14 new examples under `doc/modules/ROOT/examples/` (tests too), a new tutorial chapter
`pages/tutorial/trees.adoc`, and edits to `memory.adoc`, `annotations.adoc`, `verifying.adoc`, `error-messages.adoc`,
`tutorial/index.adoc`, `tutorial/lists.adoc`, `nav.adoc`. In `scripts/`: one lint message text and tightened test
fragments.

**Three attacks (report each: held / broken, with evidence):**
1. **The two guards are no weaker on any VIR kind.** For every kind of `vir::Type` (`src/vir/vir.h`) and every
   payload structure a program can declare, is there a program that the base refused (at the reader, at `check.cpp`'s
   backstop, or at the reader's agreement net) that `SNAP` accepts, or that `SNAP` lowers differently? The authors
   claim the forms differ only on `Void`, where the new form is stricter and unreachable. Try to break it (enumerations,
   `_Bool`, `char`, a pointer to a function, a pointer to an incomplete type, a typedef'd member, a bit-field, an
   anonymous structure or union member, C++ `enum class`, `bool` in C++).
2. **The text diff changes no control flow.** Read `git diff 007d2482 SNAP -- src/` line by line: is every change a
   string literal, a comment, the dead default, the two guard predicates or the new self-test case? Does the raw
   rejection-output comparison (`s4/d1/` against `s4/base/rej-out/`) show only the approved texts, and the
   regeneration (`s4/d1/` against `s4/base/vpr/`) every common Viper file and map byte-identical?
3. **The pages say what the tool does, and the tests test what they say.** (a) Every sentence of the new and changed
   page text that says a form is *supported* has a verifying example or test (name it), and every form the pages call
   *not supported* or a *false alarm* matches record 0073's "Not built" and "Listed limits" (and its home). Look for a
   page sentence that promises more than the tool does, above all one that would lead a user to believe a program is
   verified when it is not. (b) Each new twin and each `_error` example fails for the one cause its header names, at
   the line it names, and would stop failing if that cause were removed (spot-check at least four, one per consumer
   and one error example, with the frozen binary). (c) `tests/memory/own_tree_bst.c` is port.md (T) verbatim.

Lead with the verdict (blocking / should-fix / notes), mark each claim [R] (read or run, with file:line or the command)
or [I] (inferred).
