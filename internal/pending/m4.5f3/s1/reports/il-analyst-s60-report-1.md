# il-analyst-s60 report 1: S60 (a) and (e) (2026-12-10, 18:30 UTC)

**Outcome: (a) all verify, the loop in 5.0 s (measure `cerastes_seq_len(g)`) to 7.0 s (measure the instance), so items 4, 5, 11 stand as written, with ONE change to the prelude text: `sq_in` must quantify over `x in s`, not over an index (below). (e) accepted -> items 8 and 11. Fact (i)'s argument holds for a sequence-valued `pf_`/`pg_` application with one substitution (below). (b), (c), (d) not run yet.**

Claims are [R] (output I produced, command below) or [I] (inferred). Silicon: pin `6b540aa4` from the main checkout, `java -Xss128m -jar silicon.jar --z3Exe <z3 4.16.0> --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1 [--exhaleMode=2 when the file has a `predicate`]` (src/driver/silicon.cpp:73-95 minus the provers count), via `s60/tools/sil.sh`. Wall times include the JVM; other agents' work ran at the same time (load average 2 to 5 at each run, printed by sil.sh; no EDG build seen in `ps`).

## 1. The canonical prelude: `build/m4.5f3/s1/s60/prelude.vpr` (layout of `src/viper/prelude.cpp` `fn()`: `function <head>`, `  decreases`, `{`, `  <body>`, `}`, no blank line between functions)

```
function sq_empty(): Seq[Int]
  decreases
{
  Seq[Int]()
}
function sq_one(x: Int): Seq[Int]
  decreases
{
  Seq(x)
}
function sq_len(s: Seq[Int]): Int
  decreases
{
  |s|
}
function sq_at(s: Seq[Int], i: Int): Int
  decreases
{
  (((0 <= i) && (i < |s|)) ? s[i] : 0)
}
function sq_cat(s: Seq[Int], t: Seq[Int]): Seq[Int]
  decreases
{
  (s ++ t)
}
function sq_take(s: Seq[Int], n: Int): Seq[Int]
  decreases
{
  s[..n]
}
function sq_drop(s: Seq[Int], n: Int): Seq[Int]
  decreases
{
  s[n..]
}
function sq_in(s: Seq[Int], lo: Int, hi: Int): Bool
  decreases
{
  forall x: Int :: { x in s } (x in s) ==> ((lo <= x) && (x <= hi))
}
```
- [R] Totality: `fixtures/s60_a_prelude_total.vpr` verifies (`sq_at(s, -1) == 0`, `sq_at(s, |s|) == 0`, take/drop with n < 0 and n > |s| clamp, `sq_in` of the empty sequence and of a concatenation); its twin `s60_a_prelude_total_fail.vpr` (`sq_at(s, -1) == 1`) fails at L46 (`assert`).
- **[R] IMPORTANT, the one change to the planning's text: `sq_in` over an index (`forall i: Int :: { s[i] } (0 <= i && i < |s|) ==> lo <= s[i] && s[i] <= hi`, my first draft) makes `reverse.c`'s loop with a `decreases` NOT TERMINATE the verification:** `a_reverse_inst.vpr` / `a_reverse_len.vpr` with that form timed out at 300 s and 100 s (`rc=124`); the same file with the loop's `decreases` removed verifies in 3.9 s (then only "Method might not terminate"), so the blow-up is in the termination check; replacing `sq_in`'s body by `lo <= hi` makes the planning's `revw` file verify in 4.0 s (`neg/revw_sqin_true.vpr`). Z3's quantifier-instance profile on the logged query (`smt/z3out.txt`) shows a matching loop among `Seq_append_index1` (360000 instances), `Seq_contains_trigger` (320000) and the `sq_in` quantifier (300000). **With the body over `x in s` (Viper's own contains, as above) the same files verify and nothing else changes** (`var/revw_sqin_cont.vpr` 3.8 s; the full loop below). The form is equivalent to the index form under Silicon's Seq axioms ([R]: seq_sum's bound needs the element range and is proved from `sq_in(s)`, `s60_a_prelude_fns.vpr`; its twin `s60_a_sum_no_requires_fail.vpr` fails; the other direction, a sequence built from cells and `sq_one`/`sq_cat`/`sq_drop` is proved `sq_in` in the getter, `seq_reverse` and `seq_of_range`). The lint's token list (item 19) needs `in` (already a token for `unfolding ... in`; the lint did not flag it) and `x`-quantifier over an Int with the trigger `{ x in s }`.
- A second, smaller matter for the lint-owner [R]: the existing lint, run on my fixtures, reports (a) `[`, `Seq`, `|` (expected: item 19), (b) a `pg_` or `pf_` function may apply only prelude functions or `pf_` names (0062 item 12): `pg_node_values__0` applies `sq_*` (item 19 must name them), (c) a getter `ensures` is a comparison of `result` with an integer constant (0070 item 8): the implied `ensures sq_in(result, ...)` of a sequence getter is a new shape, (d) the getter's default in `(G ? pg(args) : d)` is of the result type: `sq_empty()` is the default for a sequence (the lint reads `` "" ``), (e) a ghost domain holds `Int|Block` parameters and `Int` results (decision 0061 item 11): `hva_` of type `Seq[Int]`, (f) item 10's loop rows: the pair row `(a != b) || (a == null)`, the counted row `perm(P(b)) >= ((a == b) ? (2 * write) : write)` and the leak row `forperm x: Ref [P_nodes__1(x)] :: (x == n) || (x == m)` are new shapes (it reported "a predicate name outside the shapes", "a leak row stands after `label l_end`" for them). All from `lint_viper.py` on `s60/lint/` (no map, so the map-related lines are noise). I fixed the one thing it says about my text that is the encoder's layout rule: a self-application in a function's body begins a line of its own (0062 item 12), and the range function's pure lines go in the order `p != null`, WF, `0 <= n`, `offset + n <= len`.

## 2. Spike (a): the table

| Item | File (`s60/fixtures/` unless noted) | Verdict | Time (wall, load) |
|---|---|---|---|
| prelude + getter `node_values` + `seq_reverse` + `seq_sum` + `seq_of_range(a, n)`, implied `requires`/`ensures` `sq_in` | `s60_a_prelude_fns.vpr` | verifies, the recursion terminates | 3.0 s (2.7) |
| twin: getter claims `sq_in(result, 0, INT_MAX)` | `s60_a_getter_range_fail.vpr` | postcondition @ L90 | 3.1 s |
| twin: `seq_reverse` without the implied requires | `s60_a_reverse_no_requires_fail.vpr` | postcondition @ L108 | 3.1 s |
| twin: `seq_of_range` element + 1 | `s60_a_range_elem_fail.vpr` | postcondition @ L135 | 3.1 s |
| twin: `seq_sum` without the implied requires (its bound needs it) | `s60_a_sum_no_requires_fail.vpr` | postcondition @ L119 (twice, two conjuncts of one line) | 3.1 s |
| `reverse.c`'s loop: `stack_reverse`, `unfold stack(s)`, two instances in the loop, item 10's pair row and counted row at entry and back edge, no fold inserted, invariant `seq_reverse(old(stack_values(s))) == seq_concat(seq_reverse(node_values(n)), node_values(m))`, measure the instance `P_nodes__1(n)`, ensures `stack_values(s) == seq_reverse(old(stack_values(s)))`, the emitted row shapes of `pred_loop_popn.vpr`; no lemma | `s60_a_reverse_loop.vpr` | verifies | **6.9 to 7.1 s** (3 runs, load 4.4 to 5.5; 6.9 s at load 3.2) |
| the same, measure `cerastes_seq_len(node_values(n))` (item 9) | `s60_a_reverse_loop_len.vpr` | verifies | **4.7 to 5.1 s** (3 runs) |
| twin: operands of `++` swapped in the invariant | `s60_a_reverse_loop_swapped_fail.vpr` | invariant-preserved @ L191 | 9.2 s |
| twin: value invariant dropped | `s60_a_reverse_loop_no_invariant_fail.vpr` | assert (the `ensures`) @ L264 | 6.0 s |
| `__wf` methods of `r == seq_sum(node_values(n))` and `stack_values(s) == seq_reverse(old(stack_values(s)))`: `hva_` ghosts of type `Seq[Int]`, fact (i) as `requires sq_in(ghost, lo, hi)`, `seq_sum`'s result in the `long long` range and fact (ii) `sq_in(arg) ==> bound`; rows `sq_in(arg)` at each application of `seq_sum` / `seq_reverse` | `s60_a_wf.vpr` | verifies | 3.1 s |
| twin: fact (i) of the getter application left out | `s60_a_wf_no_fact_sum_fail.vpr` | assert @ L157 (the `sq_in` row at `seq_sum`'s application) | 3.1 s |
| twin: fact (i) of the entry-value ghost left out | `s60_a_wf_no_fact_reverse_fail.vpr` | assert @ L177 | 3.1 s |
| non-vacuity: an extra row the facts do not imply (`sq_len(ghost) == 0`) | `s60_a_wf_not_vacuous_fail.vpr` | assert @ L159 | 3.1 s |

- The loop's "twice 4 s (8 s)" budget: [R] both measures are inside it. For scale: the same loop file with the value invariant removed and no `ensures` equation (`a_rev_rows.vpr`, rows only) took 5.7 s (load 2.0), and the real emitted `scripts/testdata/predicates/pred_loop_popn.vpr` (13 methods, counts) 11.8 s (load 5 to 7). The planning's hand-written loop took 4.2 s. So sequences add about 1 s to the loop; the rows are most of its time. The twins (a failing proof) are slower (9.2 s) and not subject to the budget.
- [R] The outcome row asked for "all verify, the loop within 8 s -> items 4, 5, 11 as written": that holds, **but only with the contains form of `sq_in`**; "slower or unproved -> `sq_in` only on results and an element read gets a row" was tried first by accident ([R] `neg/a_rev_v3_nosqin.vpr`: `seq_reverse` without any `sq_in`, the getter's `ensures sq_in` kept, still timed out at 100 s with the index form), i.e. dropping the implied `requires` would not have helped; the quantifier's form was the cause. I did NOT need that fallback.
- The `__wf` of the contract of `node_sum` writes, per sequence-valued application, a ghost `hva_<m>__<g>_<pre|post>` whose parameters may now be `Seq[Int]` (nested application: `hva_..._pf_seq_sum__3_post(hva_..._pg_node_values__0_post(p_n))`); both were accepted ([R] `s60_a_wf.vpr`).
- [R] Not done in (a), by design or time: the definition-check `__wf` methods `pg_node_values__0__wf` and `pf_seq_*__wf` (the rows of the body: `sq_at`'s 0 <= i < len, `sq_drop`'s n <= len, the `long long` additions of `seq_sum`) are NOT in these fixtures (the Viper functions themselves, with their ensures and termination, are); (b) writes `seq_sum`'s. The range function is checked as a Viper function (its implied ensures from the cells' range clause), and a `__wf` with an application of it is not written.

## 3. Reading of fact (i) (for Audit A)

`src/vir/lower.cpp`: `wf_application_facts` at 33504; fact (i) is written at 33519 to 33522: `if (g.ret.is_int() && g.ret.int_type != nullptr && !g.ret.int_type->is_enum) { facts.push_back(range_check(app, *g.ret.int_type)); }`, for every application in `wf_apps_` (the getter's included: the `is_getter(g)` skip at 33532 comes after it and skips only fact (ii)); the keep facts are `wf_keep_facts` (33440 onwards); fact (ii) skips a callee whose `requires` holds an `Apply` (33526), a getter (33532), and an `ensures` that reads memory or holds a quantifier (33559 `reads_heap(*c.expr) || has_forall(c.expr)`).
- **Does 0062 item 8's argument for (i) hold word for word? No: one phrase changes, the rest holds.** The item says: "the definition check of `g` (item 9) shows that no operation of its body leaves its type, so the value is one of its result type wherever the application is defined, and the fact is satisfiable everywhere". For an integer result the proof is the `__wf` rows of the body (the range of each operation). For a sequence result there is no operation that "leaves its type": the element range is proved by **Silicon's own check of the Viper function's implied `ensures sq_in(result, lo, hi)`** (item 9's second bullet: "Silicon's own check of the Viper function is the proof of its `ensures`"), by induction on the measure (a recursive call's `ensures` is the induction hypothesis; termination is checked: item 10), under the function's `requires` (the implied `requires sq_in` of the sequence parameters and the written ones: V). Then "the value is one of its result type wherever the application is defined" holds with "defined" = V holds, "satisfiable everywhere" holds (the empty sequence satisfies `sq_in` for any bounds: [R] `s60_a_prelude_total.vpr`, `sq_in(sq_empty(), 1, 0)`), and an application outside V gets its row (the callee's `requires` row) in `__wf`, which reports it; the fact is unguarded on purpose, as for integers. [R] Evidence that the proof is real: the twins above (getter, `seq_reverse`, `seq_of_range`, `seq_sum` each fail their postcondition when the premise is dropped or the body is wrong) and `s60_a_wf_*`: with the fact the row holds, without it the row fails, an extra false row fails.
- **For a getter:** the integer getter's fact (i) rests on `pg_<name>__wf` assuming each leaf's type range ("the atom is unmarked: every flag set, every value in range", 0069 item 8) and its rows. For a sequence getter the same cell facts are used by Silicon inside the function: [R] `s60_a_prelude_fns.vpr` proves `ensures sq_in(result, INT_MIN, INT_MAX)` of `pg_node_values__0` from the unfolded predicate (`DVAL(p) ==> range(VAL(p))` and `DVAL(p)` are in the unfolded body; the recursive call's ensures); `s60_a_getter_range_fail.vpr` shows it is checked. **Caveat [I]:** the proof needs the unfolding to be in scope where the postcondition is checked: Silicon kept the facts of the `unfolding` (they are pure path conditions); it worked for the nested case `pg_stack_values__1` over `pg_node_values__0`. A getter over a predicate with a *guard* the cell facts are under (`p != null ==> ...`) works because the body's own `p == null` branch gives `sq_empty()`.
- What a sequence adds that integers did not have: fact (i) for an **entry-value ghost** `hva_..._pre` of a sequence-valued getter ([R] `s60_a_wf.vpr` writes it for `stack_values`), and for a ghost whose argument is a ghost (`seq_sum(node_values(n))`); the row at the outer application needs the inner ghost's fact: this is the `wf_probe.c` false alarm the plan named, and the fact removes it ([R] the twins).
- **[I] A gap to look at in Audit A:** the `ensures` that fact (ii) would also assume for a sequence-callee whose WRITTEN ensures holds `sq_len`/`sq_in` is not a quantifier in VIR but is one in Viper; `has_forall` at 33559 reads VIR. If the implied `sq_in` is a VIR node of its own, it needs its own line in the skip list or its own fact (it is item 4's fact (i), not a fact (ii)); if the encoder writes both, nothing changes (the same clause twice). My `__wf` writes `seq_sum`'s written bound as fact (ii) under `sq_in(arg)`, and it verifies.

## 4. Spike (e)

| Item | File | Verdict |
|---|---|---|
| `hva_` ghost function of type `Seq[Int]` (domain function, parameter `Ref` or `Seq[Int]`, result `Seq[Int]`) in a `__wf` method | `s60_a_wf.vpr` | accepted |
| `old(<Seq[Int]-valued getter application>)` in a loop invariant (the method-entry state), in `s60_a_reverse_loop.vpr` and `_len` | | accepted, verified |
| `old[lh_0](<Seq[Int]-valued getter application>)` at a loop label in a loop invariant, and an `hva_` ghost of type `Seq[Int]` in a loop invariant | `s60_e_old_label.vpr` | verifies (3.3 s) |
| twin: `old[lh_0](...) == sq_empty()` | `s60_e_old_label_fail.vpr` | invariant-entry @ L162 |

Outcome -> items 8 and 11. One note [R]: a loop invariant naming `old(stack_values(p_s))` while `stack(s)` is unfolded in the loop (reverse.c's shape, cold read S2) is accepted by Silicon (the function is evaluated in the old state, where the instance is held): the reader's record 0070 item 11 question is separate.

## 5. Fixture list for the test-mutator (all in `build/m4.5f3/s1/s60/fixtures/`, each with its `// expect:` line(s) and a description comment; each ran on Silicon and gave exactly its expect line; the line numbers count the header)

Verify: `s60_a_prelude_fns`, `s60_a_prelude_total`, `s60_a_reverse_loop`, `s60_a_reverse_loop_len`, `s60_a_wf`, `s60_e_old_label`. Fail: `s60_a_getter_range_fail`, `s60_a_reverse_no_requires_fail`, `s60_a_range_elem_fail`, `s60_a_sum_no_requires_fail`, `s60_a_reverse_loop_swapped_fail`, `s60_a_reverse_loop_no_invariant_fail`, `s60_a_wf_no_fact_sum_fail`, `s60_a_wf_no_fact_reverse_fail`, `s60_a_wf_not_vacuous_fail`, `s60_e_old_label_fail`, `s60_a_prelude_total_fail`. (17 files, 6 verify and 11 fail.) Their `.out` files sit beside them (delete before committing). They are NOT lint-clean (no map, and the lint's item 19 is not built), and the harness's `run_tests.py` was not run on them (one runner at a time: the orchestrator's call); the error kinds in the `expect` lines (`postcondition`, `assert`, `invariant-preserved`, `invariant-entry`, all `:assertion.false`) follow `tests/viper-smoke/fail_kinds.vpr`'s vocabulary and are my reading of Silicon's messages, not a harness run. Sources and the macro-expander: `s60/src/*.vsrc`, `s60/tools/expand.py`.

## 6. Questions and findings for the orchestrator
1. **Record 0074 item 11 text: `sq_in`'s body** (above) and the lint token `in`. Fail closed either way (the index form is not unsound, it does not terminate in the prover).
2. The reader's record 0070 item 11 amendment (cold read S2) is untouched by this spike: the Viper accepts the shape.
3. Next: (b), (c), (d). I have used about a third of my context; no replacement needed yet.
