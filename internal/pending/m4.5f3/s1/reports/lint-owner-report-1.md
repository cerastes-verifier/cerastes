# lint-owner report 1 (M4.5f3 session 1, section 1: Step 0, read-only)

2026-12-10 17:57 UTC. No repository file edited, nothing committed. Scratch and probes: `build/m4.5f3/s1/lint-owner/`.
Marks: [R] read in code or output produced this session (file:line or the probe), [I] inferred.

## 0. Outcome

1. The lint's sequence surface is small and mostly fail-closed already: with `Seq[Int]` only the bracket gate, the 0059
   `forall` gate and the single-word type regexes stand in the way. An ordinary method with `Seq[Int]` formals and a
   result, a ghost local `var g: Seq[Int] := sq_empty()`, an assignment `g := sq_cat(g, sq_one(1))`, a lemma-shaped call
   `lemma_a__2(g, 1)`, a ghost local assigned in a `while` loop, and a `pf_` function with `Seq[Int]` formals and result all
   pass **every** rule once the bracket gate is opened and the prelude has no `forall` [R: `probe2.py`: 0 problems in
   each of those programs]. So a lemma's method, call, local and assignment need no new rule, as item 19 says; the
   only thing they need is that the *type* `Seq[Int]` passes the bracket gate.
2. **Five findings that item 19 does not say and the orchestrator must settle (Q1 to Q5 in section 6):**
   (Q1) the one-line function body `{ a ++ b }` of the planning spike's `prelude_w.vpr` is refused by the token check's
   one-thing-per-line gate (record 0067 item 17, AL1r), so the emitter's prelude must use the layout of
   `src/viper/prelude.cpp`'s `fn()` (`{`, the body on its own line, `}`) [R: probe, section 5.1];
   (Q2) `sq_in`'s `forall` is refused by the 0059 quantifier gate (`lint_viper.py:14959`) [R: probe]: the verified
   prelude block needs an exemption from the other rules, which item 19 does not name;
   (Q3) `lint_prelude_decreases` (`:15215`) refuses an empty `decreases` on a prelude function in a program with no
   `pf_`/`pg_` function [R: probe3], but item 11 prints the empty line on every `sq_` function always;
   (Q4) `sq_` names must be reserved to the block (no other declaration of them);
   (Q5) the element-range fact `sq_in(hva_..., lo, hi)` in a `__wf` method is a new **assumed** fact: a G rule that must
   be written, not a plumbing change.
3. The token table needs no Java or jar change: Silicon's own parse prints `Seq` as `kw`, and `|`, `++`, `..` as `sym`
   [R: `tokens_prelude_w.txt`]; the stock jar accepts them once the four entries are in the table (probe 5.1).
4. Cases that must keep failing are listed in section 3; one existing case, `test_lint_viper.py:20798`
   (`var z: Int := s[0]`), is exactly "an index written directly" and must stay refused with one hit whose text names
   "record 0067 item 15".
5. Part A needs lint rules SQ1 to SQ7 (section 4), each with a battery (section 4's lists); the getter, measure, entry
   value and predicate rows are Part B/P (session 2) and are listed in section 2.3 so nobody believes they were done.

## 1. What I read

The briefings; the plan §1, §2 (items 4, 11, 15 to 19), §3, §5 (Parts L, M); record 0067 items 1 and 17; backend.md §7
"The lint" (L1 to L7); `lint_viper.py` at the sites cited; `scripts/viper_tokens/allowed.txt`, the token tests;
`src/viper/prelude.cpp` (the emitter's `fn()` layout); the planning spike files
`internal/pending/m4.5f3/planning/spikes/seq/prelude_w.vpr` and `spike-seq.md`. `build/m4.5f3/s1/s60/prelude.vpr` does not
exist yet [R: `ls`]. Not run: the three lint test files (27,875 + 808 + 680 lines; I started no `run_tests.py`), both lint
commands on the corpus.

## 2. The inventory: what each case and rule asserts today, and what item 19 makes it assert

### 2.1 Token list (item 19: `Seq`, `|`, `++`, `..` become allowed)

| Where | Today | After item 19 |
|---|---|---|
| `scripts/viper_tokens/allowed.txt:1-76` (41 kw, 29 sym; header says "a new entry is a decision") | no `Seq`, `\|`, `++`, `..` | +`kw Seq`, +`sym \|`, +`sym ++`, +`sym ..` (sorted; header's counts and history line updated). `[` and `]` are already symbols (the `old[l]` and `forperm` brackets); `in`, `let` already keywords. |
| `scripts/test_viper_tokens.py:549-554` `test_the_shape_and_the_counts` | pins `(41, 29)` | pins `(42, 32)` (a count change, owned by item 19) |
| `:556` `test_what_must_never_be_allowed` | `package`, `apply`, `inhale`, ... never allowed | unchanged; I add `Set`, `Multiset` to it (they stay refused, plan §1 "sets and multisets: M8") |
| `:563` `test_every_entry_is_a_word_or_a_symbol_of_its_kind` | each kw matches `[A-Za-z_]\w*`, each sym has no alphanumeric | `Seq` and the three symbols satisfy it; unchanged |
| `:570` `test_a_bad_table_is_a_refusal` | a malformed table raises | unchanged |
| `:579-593` `test_the_corpus_of_the_table` (the test that fails for an entry nothing uses: `table - seen` must be empty, and `seen - table` too) | needs `CERASTES_TOKEN_CORPUS=build/vpr:build/vir-selftest` (the full check only; `check.sh` runs it after both directories are filled) | **fails after the table gains the four entries until a corpus file holds all four** (`Seq`, `\|`, `++`, `..`: any program that prints the prelude uses all four). It passes once `build/vpr` holds a regeneration with a sequence program, i.e. once tests/annotations/seq_*.c verify, before Commit 1 as the plan says. [I] The il-analyst's VIR self-test cases must also print the prelude, or `build/vir-selftest` alone cannot carry it: not needed while `build/vpr` carries it. |
| `:299-309` `test_a_keyword_that_is_not_allowed_is_refused`, `test_a_symbol_that_is_not_allowed_is_refused`, `test_the_allowed_symbols_are_fine` | use `assume`, `inhale`, `<==>`, `==>` | unchanged; I add twins: with the stock table the prelude file is refused for each of `Seq`, `\|`, `++`, `..` [R: probe 5.1 shows the refusals] |
| `:259-272` `test_symbols_that_the_longest_match_reads_differently_are_refused` | `::`/`==>` glue | unchanged; the new symbols add two glue hazards: `\|\|` against `\|` and `+ +` against `++`; both are pinned by twins (a token cut that differs from the leaves is refused already by item 17 (c); I only add the cases) |
| `scripts/viper_tokens/ViperTokens.java`, `token_check.py` | no `Seq`/`\|` special cases [R: grep: none] | **no change** [R: the stock jar prints `Seq` as `kw`, `\|` `++` `..` as `sym`; the check accepts `prelude_ext2.vpr` with the extended table and no other change]. The jar's hash is unchanged. |

### 2.2 The rules of `lint_viper.py` that Part A changes

| Site | Asserts today | Item 19 / Part A makes it assert |
|---|---|---|
| `lint_viper.py:359` `BRACKET_ALLOWED_RE`, `:4992-4993` `PRED_FORPERM_*`, `:16540-16552` the bracket gate (G, item 15 (a)) | refuses every `[` except `old[<label>]`, a forperm's `[r.f]` and the predicate leak row's `[P(x)]`; so `Seq[Int]`, `s[i]`, `s[i..j]`, `s[..n]`, `Seq[Bool]` are all one refusal per line | gains exactly **the type `Seq[Int]` in a declaration** (SQ2: three line shapes, section 4) and **the prelude block** (SQ3). Every other `[` stays refused. |
| `:16540` loop, the message `"... only old[<label>](e) and a forperm's [r.f] may bracket"` | the message names "record 0067 item 15" and is one hit per line | `test_lint_viper.py:20798` and the five cases at `:20795-20805` count `len(hits) == 1` on that rule text: the new gate must keep ONE hit per offending line, containing "record 0067 item 15" |
| `:14670-14962`, `:14959` the 0059 quantifier gate (`FORALL_RE` on a line not in an admitted shape: "`forall` outside the shapes of decision 0059") | refuses any `forall` outside the listed row shapes | **the prelude's `sq_in` holds a `forall`** [R: probe: 1 problem at the `sq_in` body line]. Not in item 19. Resolved by masking the verified block (Q2). |
| `:15131-15134` `prelude_function_name`, `:633` `BIT_FUNCTION_RE`, `PRELUDE_SIMPLE` `:15128` | a prelude function is `c_pow2`, `c_shr`, `c_div`, `c_rem`, `c_udiv`, `c_urem`, `c_{u}{and,or,xor}_{32,64,128}` or an xor-mask name | `sq_*` becomes a prelude family: `sq_empty`, `sq_one`, `sq_len`, `sq_at`, `sq_cat`, `sq_take`, `sq_drop`, `sq_in`, by name (the block rule SQ3 makes the names mean the verified text) |
| `:15137-15155` `lint_inert_functions` | a function that is neither prelude nor `pf_` applies only prelude functions | a `pg_` getter or an inert function applying `sq_cat(...)` is refused today ("applies `sq_cat`") because `sq_cat` is not `prelude_function_name`d [I: follows from the code: `name in functions and not prelude_function_name(name)`]; with the family added it is admitted. (A `pf_` function is exempt already.) |
| `:15178-15212` `lint_prelude_closure` | a prelude function applies only prelude functions, no cycle | now also reads `sq_*`; the fixed text applies none of the others, so it stays quiet [R: the closure of the eight is empty in the draft text] |
| `:15215-15230` `lint_prelude_decreases` | an empty `decreases` on a prelude function stands only in a program that holds a `pf_`/`pg_` function | **conflict:** with `sq_*` as prelude names, a sequence program with no `pf_`/`pg_` function (e.g. a lemma over sequences, a contract with `sq_len`) is refused at each of the eight lines [R: probe3: 7 problems; the eighth, `sq_in`, hit the `forall` gate instead]. Item 11 prints the empty line always. SQ5: exempt `sq_*` (their text is pinned by SQ3). |
| `:14996-15016` `pf_signature` (`([A-Za-z]+)` for every formal and the result) | a formal or result of type `Seq[Int]` makes the whole signature unparse: `((), "")` | reads `Seq[Int]` as a type: `(?:[A-Za-z]+\|Seq\[Int\])`; every `pf_`/`pg_` rule keyed on `params`/`ret` then sees the formal [R: `pf_infos` `:15059`, `pf_requires_problems` `:15244`, `lint_getters` `:7809`, `:7984`, `lint_wf_formals` `:8103`, `getter_table` `:5739`, `measure_application_problem` `:7121`, `lint_pg_applications` `:8252`, `getter_nested_wf` `:15557` all call it] |
| `:8076-8130` `lint_wf_formals`: `:8096`, `:8106` (`([A-Za-z]+)`), `:8097`/`:8128` (a ghost formal's type is `Int`, `Bool` or `Ref`) | the formals of a `__wf` method: a `Seq[Int]` formal does not parse and is "no formal or result of `f`" [R: probe3: `method f_a__1__wf(s: Seq[Int], ...)` refused at `:29`] | a `__wf` method's formals are the function's formals and `res` with the same types, `Seq[Int]` included; a **ghost** formal (`hv_..._pre`) stays `Int`/`Bool`/`Ref` only (a sequence is not read by a load: plan §1) |
| `:12556-12558` `GHOST_FUNCTION_RE` (result `Int|Bool|Ref`), `GHOST_PARAM_RE` (`Int|Block`), `HVA_PARAM_RE` (`Int|Bool|Ref`); `:13395-13412` `lint_ghost_domain` | a ghost domain function with a `Seq[Int]` parameter or result is "no other type" [R: probe3: refused] | `hva_` ghost functions (name `hva_<method>__<callee>_<pre\|post>`) may have `Seq[Int]` parameters and result, exactly when the callee's signature has them (SQ6); `hvq_`/`hv_` ghosts and `domain Block` stay as they are |
| `:13417-13431` `hva_function_problem` | the ghost signature equals the callee's `(types): ret` | unchanged text; with `pf_signature` fixed it compares `Seq[Int]` too |
| `:15585-15748` `hva_fact_problem`, (i) at `:15694-15712` (`if info.ret != "Int": return "a Bool result has no type range"`) | the type-range fact of an application is `lo <= app && app <= hi` of an `Int` callee, unguarded, equal to the callee's `// cerastes:result lo hi` tag | **new G rule** (Q5): for a `Seq[Int]` callee the fact (i) is exactly `sq_in(app, lo, hi)`, unguarded, `(lo, hi)` equal to the callee's result tag and a standard range; facts (ii) and (iii) for a sequence callee: (ii) the callee's memory-free `ensures` at the arguments is already generic text substitution, so it works unchanged [I]; (iii) the keep fact needs a callee with a memory atom: none for a sequence function without predicates [I] |
| `:7682-7693` `_getter_ensures_problem`, `:7696-7712` `_guarded_unit_problem`, `:7913` (default `"0"`/`"false"`), `:8292` (default `Int/Bool/Ref`), `:7122`/`:5318` (`ret != "Int"`), `:15750-15770` `hva_getter_fact_problem` | getters return `Int` or `Bool` only; a sequence getter is refused (its signature does not parse) | **Part B (session 2), not session 1.** Listed in 2.3. |
| `:1256` `FIELD_DECL_RE`, `:2585` `PERM_FORMAL_RE`, `:2630` `RESULT_PART_RE` (`.+?`: reads `Seq[Int]`), `:3411` `LOOP_GHOST_LOCAL_RE`, `:12069` `LOCAL_VAR_INIT_RE` | single-word types | **unchanged on purpose.** `FIELD_DECL_RE`: a field of sequence type does not match and is refused by the bracket gate (a sequence cannot reach memory). `PERM_FORMAL_RE`: irrelevant. `LOOP_GHOST_LOCAL_RE` matches `var g: Seq` (word boundary) and only types the `ev_`/`hs_`/`dup_`/`ad_`-named locals, so an ordinary ghost local is untouched [R: `:3436-3440`]. `LOCAL_VAR_INIT_RE` does not match `var g: Seq[Int] := e`, so a ghost local is never taken for a bound local: correct. |
| `:2589-2641` `method_header_text`, `method_formals`, `method_results`, `parenthesized_list` | read the header; `RESULT_PART_RE` takes any type text | fine for `Seq[Int]` (no comma inside the brackets) [R: probe3 passes a method with a `Seq[Int]` result] |
| `:379-381` `CLAUSE_END_RE`, `:398` `TOKEN_RE`, `:469` `declarations()` | tokens `[A-Za-z_$][\w$']*`, `\d+`, `::`, `:=`, any other char | read `{ s[i] }` triggers and `{ ... }` bodies correctly [R: the prelude with `forall ... { s[i] }` parsed; only the quantifier gate fired] |

The map ids: `KIND_IDS` (`:390-397`) needs nothing in Part A (Silicon's own `seq.index.*` never fires: the prelude is total, plan item 5).
It gains the second `decreases` id in Part M (item 20) only.

### 2.3 Not Part A: where the rows above wait for their part

Part B (session 2): `_getter_ensures_problem` (the getter `ensures sq_in(result, lo, hi)`), `_guarded_unit_problem`'s default
text `sq_empty()` (the guard `(x != null) ? X : d`: the then-branch of a sequence getter holds `sq_cat(sq_one(leaf),
pg(...))`, which is not the "whole then-branch" of one leaf or one application; the emitter must print per-unit guards
`sq_cat(sq_one((x != null) ? VAL : 0), (x != null) ? pg(NXT) : sq_empty())`, or the rule changes: ask the il-analyst
before Part B), `lint_pg_applications` `:8292` (`default` must read `sq_empty()`, not `\w+`), `measure_application_problem`
(`:7121`, `ret != "Int"`: `sq_len(pg(...))` is a measure item, not `G ? pg(args) : 0`), `_pred_value_clause_problem` `:5318`
(`sq_len(g(p->m))` against an integer in a value clause), `hva_getter_fact_problem` (`sq_in`), `old[l](pg(...))` of
sequence type (`:8326`, the entry-value rules), the pair row of item 10 (the predicate-loop rules `:7150` ff.).
Part M: `KIND_IDS`, F2's committed maps. Part L: "a shape the lint refuses is a finding, not a rule to add unread".

## 3. Cases that must keep failing (and the existing tests that say so)

| Case | Existing test | After item 19 |
|---|---|---|
| a bracket anywhere else: `[false, true]` (an inhale-exhale pair), in a clause, a loop invariant, an assert | `test_lint_viper.py:20775-20805` (`test_the_plain_clauses_are_refused` etc.), `:20807` | unchanged, one hit each |
| an index written directly: `var z: Int := s[0]` | `:20798` ("a sequence index") | unchanged: not a declaration, not the block |
| `old[]`, `old[l + 1](x)`, `forperm t: Ref [t]` | `:20800-20802` | unchanged |
| a bracket after the predicate leak row | `:22118` `test_the_bracket_gate_admits_the_row_and_nothing_else` | unchanged |
| a string/annotation/`/*`/`\r` hiding a bracket | `:20825-20840`, `test_viper_tokens.py:137-172` | unchanged |
| `Seq` of anything but `Int` (`Seq[Bool]`, `Seq[Ref]`, `Seq[Perm]`, `Seq[Seq[Int]]`, `Seq [Int]`, `Seq[ Int ]`) | none today (every bracket is refused) | new twins: refused by SQ2 |
| a slice written directly (`s[1..]`, `s[..n]`, `s[i := v]`), `\|s\|`, `a ++ b` outside the block | none | new twins (SQ4) |
| `Set`, `Multiset`, `package`, `apply` tokens | `test_viper_tokens.py:556` | unchanged (+`Set`, `Multiset`) |
| `inhale`/`assume`, `define`, `@`, `"` | `:299`, `:185-197` | unchanged |
| a second statement on a line, a brace glued to a statement | `:344-358`, `:428-455` | unchanged; the prelude layout of Q1 follows them |

Existing programs: no case outside the Flips changes verdict [I: the prelude is printed only for a program that uses a
sequence; no existing program has a `sq_` name or `Seq` token; `lint_viper.py` on the corpus must stay at 0 refused: run at the proof step].

## 4. The rules of Part A (positive identification, default deny), each with its battery

Design device (SQ3): **after the prelude block equals its fixed text, its lines are blanked in the `Source` the other rules read**
(`src.code[i] = ""`, after `declarations(src)` has been taken, so the declarations keep their names and lines). This exempts the
block from the bracket gate, the 0059 `forall` gate and the `|`/`++`/`..` rule without opening any of them to the rest of the
file, and a block that differs by one character is refused whole (never partly read). [I] The map's "an entry for a blank or
comment line" rule (`:16680-16686`) then refuses a map entry on a prelude line, which is wanted (the prelude has no row).

**SQ1 (G) The token table.** `allowed.txt` +4 entries; the count test (42, 32); the corpus test. *Battery (test_viper_tokens.py):*
the prelude+method file is refused for each of the four tokens when that one entry is removed from a copy of the table (four
twins, the table passed to `tc.check_files(..., allowed=)`); `Set`, `Multiset`, `package`, `apply`, `--*` still refused; the
count and sorted-and-unique test; the corpus test with a corpus that lacks `..` (a table entry nothing uses) fails.

**SQ2 (G) The bracket gate gains `Seq[Int]` in a declaration, exactly three line shapes.** After the old exemptions, remove the
text `Seq[Int]` (exact, `(?<![\w$'])Seq\[Int\](?![\w$'])`) only where it is the declared type of:
(D1) a formal or result of a `method`/`function` header line, `^\s*(method|function) NAME\(formals\)( returns \(results\))?(: T)?$` with every
formal and result `IDENT: (Int|Bool|Ref|Perm|Seq[Int])` and a function's result type; results `returns (r: Seq[Int])` only on a
`pf_`/`pg_` function or a `pf_`/`pg_` `__wf` method (a method that is not a `__wf` returns no sequence: plan §1, item 1's places);
(D2) a ghost local `^\s*var IDENT: Seq[Int] := <expr>$` (the initializer is required: item 15);
(D3) a ghost-domain function line (`GHOST_FUNCTION_RE`'s shape, extended) of an `hva_` function in a `domain-ok 0061` domain.
Anything left over with `[`, `]` or the word `Seq` is refused with the item-15 text. No other place: not a field, a
predicate formal (M8: a predicate's value parameter, 576), a quantifier binder, a `let`, an expression. *Battery (each a one-line mutant of a clean sequence program, each must give exactly one new hit at its line):*
`Seq[Bool]`, `Seq[Ref]`, `Seq[Perm]`, `Seq[Seq[Int]]`, `Seq [Int]`, `Seq[ Int ]`, `Seq[Int ]`, `SeqX[Int]`, `Seq[Int]x`, `seq[Int]`;
`field v_s: Seq[Int]`; `predicate P_a__1(p: Ref, s: Seq[Int])`; `forall s: Seq[Int] :: true`; `exists`-like `let`; `var s: Seq[Int]` (no initializer); `var s: Int := Seq[Int]()`; `assert |s| == 0`; `Seq[Int]()` in a
`requires`/`ensures`/`invariant`/`assert`/`decreases`/a body/a function body; `Seq(1)`; a `Seq[Int]` formal of a bodyless trusted method (its exact text rules also refuse it);
a `method m(...) returns (r: Seq[Int])` that is not a `__wf`; `s[0]`, `s[0..1]`, `s[..1]`, `s[1..]`, `s[0 := 1]`, `x in s`-free spellings in each clause kind; `old[l](s)[0]`; a bracket pair `[true, false]` next to a clean `Seq[Int]` on one line (the clean part must not hide the pair).
Twins that must stay clean: D1 with `Int`/`Bool`/`Ref`/`Perm` formals beside a `Seq[Int]` formal; D2 with each initializer shape the emitter writes (`sq_empty()`, `sq_cat(g, sq_one(x))`).

**SQ3 (G) The prelude block is the fixed text.** If any function named `sq_*` is declared, the file's top-level declarations from
the first to the last of them are exactly the eight (once each, in the fixed order), and their code lines (comments and
blank lines dropped) equal the lint's constant line for line. Positive identification of the text (not a reading of its
meaning). A `function`, `method`, `predicate`, `field` or domain function whose name starts `sq_` outside the block is
refused (names reserved: Q4); an application `sq_*(` with no block is refused ("the prelude block is absent"). The
constant lives in `lint_viper.py` and is compared in a test against the emitter's text on a regenerated program
(`build/vpr` or the self-test output, skipped when absent) so that the emitter and the lint cannot drift. *Battery:* for each
of the lines of the block: delete it; duplicate it; swap it with its neighbour; and a token-level edit of each line (`sq_at`'s
default `0` -> `1`, `0 <= i` -> `0 < i`, `i < |s|` -> `i <= |s|`; `sq_in`: `lo <= s[i]` -> `lo < s[i]`, `&&` -> `\|\|`,
`==>` -> `&&`, drop the trigger, bound `i` over another range, `Bool` result -> `Int`; `sq_take`/`sq_drop`: `..n` -> `..(n+1)`;
`sq_len`: `\|s\|` -> `\|s\| + 1`; `sq_cat`: `a ++ b` -> `b ++ a`; `sq_one`: `Seq(x)` -> `Seq(x, x)`); a function body of `true`; an added
`requires`/`ensures false`/`decreases s`/`axiom`; a missing `decreases` line; the one-line body layout (Q1); 7 of 8; 9 of 8;
a ninth `sq_evil`; two copies; the block split by another function between two of its functions; a `sq_len` defined as
`pf_`-shaped; a `// cerastes:inhale-ok`-tagged line inside; the block under a comment tag that claims it trusted.

**SQ4 (G) `|`, `++`, `..` and bare `Seq` outside the block.** After the block is blanked: a single `|` (not one of a `||` pair: remove `||`, then
`|` is refused), `++`, `..` and `\bSeq\b` outside the SQ2 declaration shapes is refused. *Battery:* each of `|s|`
(as a measure `decreases |s|`, a `requires`, an `assert`, a body), `a ++ b`, `s[1..]`, `a ++b`, `a+ +b` (the token check's
glue case), `x ||y`, `x |y`, `|||`, in each clause kind and in a function body; twins that must stay clean: every `||` the corpus has (the whole corpus
lint run proves it).

**SQ5 (G) The family.** `prelude_function_name` gains the eight names; `lint_prelude_decreases` exempts them (they always carry
the empty `decreases`, pinned by SQ3). *Battery:* a program with a block and no `pf_` function is clean (the case probe3
refused); the old rule's twin (`PreludeDecreasesTests`, `:9228`) stays refused for a `c_udiv` in a program without a `pf_`;
a `pg_` function and an inert function applying `sq_cat(...)` are admitted; an inert function applying a `pf_` function is
refused as today; a `c_` prelude function applying `sq_len` is admitted by the closure rule (`sq_` is a prelude function) and the encoder never writes it: no twin.

**SQ6 (G, the assumed facts) Signatures and `hva_` over `Seq[Int]`.** `pf_signature` and `lint_wf_formals` read
`Seq[Int]`; `GHOST_FUNCTION_RE`, `HVA_PARAM_RE`, `lint_ghost_domain` accept `Seq[Int]` for `hva_` ghost functions only,
matching the callee's signature; `hva_fact_problem` (i) for a `Seq[Int]` callee is exactly `sq_in(app, lo, hi)`,
unguarded, one application, `(lo, hi)` the callee's `// cerastes:result lo hi` tag and a standard C integer range
(`VIEW_STANDARD_RANGES`); an `Int` fact for a sequence callee and a sequence fact for an `Int` callee are refused.
*Battery (each a one-line mutant of a clean `pf_` + `__wf` fixture):* a wider range, a narrower one (a fact that is not
the tag is read as (ii) and fails there), lo and hi swapped, a non-standard range, the fact guarded (`G ==> sq_in(...)`),
`sq_in` of another sequence than the application, of a second application, of a different callee, the
application inside `sq_len(...)`, the fact in an `ensures`/`assert`/`invariant`, a missing tag, two facts; a `__wf` with an
added `Seq[Int]` ghost formal (`hv_..._pre: Seq[Int]`); a `__wf` whose `res` has the wrong type; a ghost function with a `Seq[Int]` parameter in
`domain Block` or in a domain without `domain-ok 0061`; an `hva_` function whose parameter list differs from the callee's by one `Seq[Int]` turned `Int`; an `hvq_` function over `Seq[Int]`.

**SQ7 (G) What a sequence may be declared on.** Covered by SQ2's shapes D1/D2/D3 (the result of a non-`__wf` method refused;
no field, predicate formal, binder, `Perm`-adjacent shape). Listed separately so the battery of SQ2 includes: a sequence
formal of `alloc_*`, `zero_arr_*`, `copy_arr_*` and a view method (their exact-text rules already refuse it; the twin pins that the new gate did not open them).

**What needs no new rule (ordinary shapes), with the twins that prove the old rules still bind them:** a lemma's method (a
bodied method with `Seq[Int]` formals and `requires`/`ensures`), its call (`CallStatement` alone on its line, map entry
`call.precondition`/`termination.failed`), a ghost local (`var g: Seq[Int] := ...`), its assignment, in a loop. [R: probe2: 0
problems.] Twins to add: a lemma call with its map entry dropped (refused by `check_lines`), a recursive lemma call whose
`decreases` is missing or is `_`/`*` (refused by `lint_termination_clauses`), a ghost local assigned a flag-shaped
`d_`-name (the flag rule `:16856` ff. still binds `d_<name> :=`), a ghost local named `d_x`, `ev_x__1`, `hs_x__1` (existing
reserved-prefix rules read such names: a **name collision**: a user's ghost local mangled to a reserved prefix gets a false
alarm exactly as an ordinary local does today [I]; ask the il-analyst for the ghost local's mangled prefix so it is distinct).

**Mutation tool.** Optional, after Commit 1 and with the regeneration holding sequence programs: a `seq-*` class family in
`scripts/lint_mutate.py` (it takes a clean `.vpr` that holds the block and mutates it in memory: each SQ2/SQ3/SQ4 mutant above
as a class; `test_lint_mutate.py` gets the cases that a blind lint leaves them all clean and the real one refuses them all),
which also feeds the Audit AL battery with mutants of real emitted programs, not only the hand fixtures.

## 5. Probes (all in `build/m4.5f3/s1/lint-owner/`; they patch the lint in memory, change no file)

5.1 `tokens_prelude_w.txt`: the stock jar's leaves of the spike's `prelude_w.vpr`: `Seq` kw, `[` `]` `|` `++` `..` sym. With
`allowed_ext.txt` (stock + the four) `tc.check_files` accepts `prelude_ext2.vpr` (the eight functions in the `fn()` layout),
refuses `prelude_ext.vpr` (the one-line layout `{ a ++ b }`) with "a line that holds tokens but starts no statement, clause
or member ... (record 0067 item 17)" at every body line, and refuses both with the stock table (`Seq`, `|` not in the
allow-list). One `java` run, finished.
5.2 `probe2.py` (bracket gate widened in memory): prelude without `sq_in`: 0 problems; with `sq_in`: the 0059 `forall` gate;
a method with a `Seq[Int]` formal, a ghost local, an assignment, an assert on `sq_len`: 0; a lemma method and its call with a
ghost local: 0; a `pf_` function with `Seq[Int]`, with and without a second `Int` formal and its range line: 0 (so the old rules read
`params` as empty for it: nothing keys on a formal's type that would then be skipped silently [R: the users of
`pf_signature` all fail closed on an empty list: `:13589`, `:15626` "takes 0 arguments", `:8292` `default == ""`]); a method with a `Seq[Int]`
result: 0; an ordinary method's `__wf` with a `Seq[Int]` formal: 1 ("no formal or result of ..." `:8097`); a ghost domain with a `Seq[Int]`
parameter: 2 (`HVA_PARAM_RE`, "no `__wf` uses it"); a ghost local assigned in a `while`: 0.
5.3 `probe3.py`: with `sq_*` as prelude names and no `pf_` function: 7 refusals by `lint_prelude_decreases`; with a `pf_` function: 0.

## 6. Questions and what I would do (none blocks me: I can start the token table and SQ1 now)

Q1. **Prelude layout.** The emitter's `fn()` (`src/viper/prelude.cpp:236`) prints `function <head>` / `  decreases` / `{` / `  <body>` / `}`.
The spike's text has the body on the `{ ... }` line, which the token check refuses (5.1). I would say so to the il-analyst:
print the eight functions with `fn()` (a body on its own line, `decreases` before `{`). If the one-line layout is wanted instead,
that is a change to record 0067 item 17's bare-brace rule: I would not make it (a decision, and the layout costs nothing).
Q2. **Exemption of the verified block from the other rules.** I would write item 19 as "the prelude block, once equal to its
fixed text, is exempt from every other rule" and mask it as in section 4. Alternative: no `forall` in `sq_in` (recursion over
`s`: the prelude has no recursion by `lint_prelude_closure`; I would not).
Q3. **`sq_*` carry the empty `decreases` line even in a program with no `pf_`/`pg_` function** (item 11): SQ5 exempts them from
`lint_prelude_decreases`. Confirm that is the intent (it is the text item 11 gives).
Q4. **Reserved names:** `sq_empty`, `sq_one`, `sq_len`, `sq_at`, `sq_cat`, `sq_take`, `sq_drop`, `sq_in` may be declared only by the block. Encoder
names carry `__<id>`, so none collides. Confirm no other name (a C function `sq_len` is `f_sq_len__<id>`).
Q5. **`sq_in(app, lo, hi)` as an assumed fact in `__wf` (item 4).** It is a G rule (an assumption), so it needs positive identification
against the callee's result tag (SQ6). The il-analyst must say where the element range of a `Seq[Int]` result lives in the
function's text: I assume the same `// cerastes:result <lo> <hi>` tag on the signature line and one `ensures sq_in(result, lo, hi)`
line (the implied `ensures`, proved by the body); a sequence *formal* carries `requires sq_in(s, lo, hi)`. If the il-analyst
chooses another place, tell me before the text is fixed.
Q6 (for Part B, a heads-up, not for now). The sequence getter's body: see 2.3 (one guarded unit per leaf and per application, or a rule change).
Q7. **The fixed text's home.** I propose the constant in `lint_viper.py` and a drift test against the emitter's output on the
regenerated corpus. If the il-analyst's emitter prints from `src/viper/prelude.cpp`, a test that extracts the raw string from
that file instead is an alternative that needs no regeneration; I would do the first (no parsing of C++ from a Python test).

## 7. State

`build/m4.5f3/s1/lint-owner-state.md` is current. Section 2 waits for record 0074 and the prelude text. Files I will edit then
(all mine): `scripts/lint_viper.py`, `scripts/viper_tokens/allowed.txt`, `scripts/test_lint_viper.py`, `scripts/test_viper_tokens.py`,
optionally `scripts/lint_mutate.py`, `scripts/test_lint_mutate.py`. Nothing run in the background; no process left.
