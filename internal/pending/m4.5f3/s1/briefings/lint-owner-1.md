# lint-owner, M4.5f3 session 1: Step 0 (the lint cases item 19 changes), then item 19's sequence rules

You are a test-mutator instance that owns the Viper lint. Read first: `build/m4.5f3/s1/briefings/common.md` (rules
for every agent), then the plan `.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §1, §2 (item 11 the prelude and
the VIR/Viper forms; **item 19 the lint**; item 20 the map row, later), §3 (Part A, the lint-owner's line, Audit AL);
record 0067 items 1 and 17 (`internal/decisions/0067-viper-lint-row-rules-frozen.md`: the G and R families, the
freeze, the token-level check and `scripts/viper_tokens/allowed.txt`, "a new entry is a decision"); the lint's G rules
for pure functions, getters and `hva_` ghosts in records 0062 item 12, 0069 item 12 and 0070 item 13;
`internal/pending/m4.5f3/planning/backend.md` §7, "The lint" (L1 to L7: the token whitelist, the bracket gate, the
one-`Ref` predicate shapes, `KIND_IDS`, the single-word type regexes, the function families, the grammar).

**Your files:** `scripts/lint_viper.py`, `scripts/viper_tokens/` (including `allowed.txt`, `token_check.py`,
`ViperTokens.java`), `scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`, `scripts/test_viper_tokens.py`,
`scripts/lint_mutate.py`, their testdata (`scripts/testdata/`, the committed maps included); scratch under
`build/m4.5f3/s1/lint-owner/`. **Machine share: 1 verifier run** (the lint's token check starts one `java`: that is
your one). Role name for report and state files: `lint-owner`.

## 1. Step 0 (now; read-only)

List every lint case (in the three test files and the testdata) and every rule of `lint_viper.py` that asserts
something record 0074 item 19 changes: the token list (`Seq`, `|`, `++`, `..` become allowed; the test that fails for
an entry nothing uses), the bracket gate (it refuses every `[` but `old[label]`, a `forperm`'s `[r.f]` and the
predicate forperm row: it gains exactly the type `Seq[Int]` in a declaration and the prelude block compared with its
fixed text), the function families (`sq_*` becomes a prelude family; `pf_`, `pg_`, `hva_` rules take `Seq[Int]`
formals and results), the type regexes that read one word, and what a lemma's method and call, a ghost local and its
assignment will look like (an ordinary method's, call's, local's, assignment's: list what already accepts them and
what would not). For each: file:line, what it asserts today, what item 19 makes it assert. Also: which of today's
cases must keep failing (a bracket anywhere else, `Seq` of anything but `Int`, a slice or index written directly,
`|s|`, `++` outside the prelude). Report as `lint-owner-report-1.md`, with your plan of rules for Part A: each rule
as positive identification (default deny), each with its mutation battery (the mutants that must be refused).

## 2. Item 19's sequence rules (after the orchestrator files record 0074 and sends the prelude's text)

The prelude's fixed text comes from the second il-analyst's spike S60 (`build/m4.5f3/s1/s60/prelude.vpr`, final when
the orchestrator says so); the il-analyst's emitter prints exactly that text. Build the rules, their tests and
batteries; the token corpus test (`scripts/test_viper_tokens.py`) passes on a regeneration that holds the new tokens
before Commit 1. **No lint change ends a session unread:** Audit AL (the auditor) attacks your rules with hand-written
Viper that holds a bracket, an operator or a `Seq` use the encoder never writes.
