# Audit P (M4.5f5 session 3): payloads — one full round, 60 minutes

You are the soundness-auditor (read-only; never edit, write or commit; never call the `advisor` tool). Hand your
report back as text; the orchestrator saves it as `build/m4.5f5/s3/auditor-report-<n>.md`.

**Context.** cerastes is a C/C++ verifier (EDG front end -> VIR -> Viper/Silicon -> Z3). A wrong program reported as
"verified" is the worst outcome. Record 0073 (in AUDIT_WT: `internal/decisions/0073-*.md`; read items 1, 2, 4, 7, 8,
12, 16 and the facts rows S59 (p), (c)) makes a node's owning member whose pointee is not a node a **payload**: one
integer object (`bool`, an enumeration, `char` included) or a structure that is not a node, has no owning or marked
member and that a block site can cover today (an array member of scalars included: its cells are covered). The node's
predicate gets `p.m != null ==>` the payload's block clause (token and liveness at `write`, offset 0, its cells); both
folds check the payload's block rows (whole allocation, offset 0, liveness, every cell has a value) and a sibling row
between payloads of one pointee type; a payload's token inside an instance is accounted for by that instance's leak row
alone, an open node's payload is a top-level token. A site over a node with a payload stays refused (M4.8). The
consumer: (E) entries that each own a record (`internal/pending/m4.5f5/planning/port.md` in the main worktree);
the hand-written Viper the design was checked on: `tests/viper-smoke/memory/s59_p_*.vpr`.

**Scope.** `git -C AUDIT_WT diff BASE SNAP -- src tests doc internal` (named in your prompt). The agents' reports (read,
do not trust): `build/m4.5f5/s3/partp-api.md`, `edg-backend2-report-*.md`, `il-analyst2-report-*.md`,
`test-mutator2-report-*.md` in the main worktree.

**Questions:**
1. **The payload's liveness and token cannot be held twice or dropped:** two nodes sharing one payload block (by store,
   by a fold of a node whose payload another instance holds, through a loop, through a call that returns one); a
   payload freed while its node is folded; a payload handed to a callee while its node keeps it; a node freed with its
   payload; two payloads of one node sharing a block (the sibling row), of one type and of two types.
2. **A fold cannot hide an unwritten cell:** a payload allocated and never written (integer, structure, an array of
   scalars partly written); a written fold and a fold on demand at a call, a return, a loop's entry and back edge.
3. **The token inside an instance against every leak row:** the end of a function, a loop's back edge, a return inside
   a branch, `main`; an open node's payload as a top-level token; a list whose nodes each own a payload, disposed in a
   loop (the consumer's `entries_dispose`) and by recursion.
4. **The refusals:** a site over a node with a payload (every position: `requires`, `ensures` over the result, a loop
   invariant, guarded); each refused pointee (a structure with an owning or marked member, a pointer to pointer, a
   `char` string: `malloc(n * sizeof(char))` stays refused at the allocation, M4.6); a payload on a mutual-cycle node.
5. **The four retired self-test cases** (each replaced by a positive and a twin, the owner's rule for the row): the
   replacements pin what the old cases pinned where the refusal stays.
6. **Vacuity:** `CERASTES_CHECK(0)` after each contract and invariant of the new positives, each payload null and not.
7. **No other program changes:** the edg-backend's proofs; spot-check list, tree and mutual-cycle programs byte for byte.

**Running things:** the frozen binaries in AUDIT_WT/build (`. AUDIT_WT/build/env.sh`); probes in your own scratch
directory; **no-Silicon probes: the regeneration hook (`--cerastes_verify_selftest=silicon_timeout`, as
`scripts/regen_vpr.py`); `CERASTES_JAVA=/bin/false` is ignored by the driver**; at most 4 verifier runs at once
(`pgrep -c java` first; never above 12 in all), none while a `run_tests.py` or `viper_mutate.py` runs. Output: verdict
first, numbered issues (blocking: a wrong program can verify / should fix / note) with file:line, what you reproduced
and did not run. Stop every process you start.
