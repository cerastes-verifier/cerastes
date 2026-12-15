# test-mutator (M4.5f3 session 6): Part X's tests, the C++ class `cerastes::seq<T>` (record 0074 item 12)

Read first: `build/m4.5f3/s6/briefings/common.md` (the rules for every agent; they bind you). Then the plan
`.claude/plans/m4-5f3-lemmas-and-ghost-sequences.md` §1 and §6 (Part X); record 0074
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`) items 1 to 6, 8, 12 (with its session-6 revision (a) to
(e)), 15 to 17; P92's report (`build/m4.5f3/s6/il-analyst-p92-report-2.md`: the IL table, the lookalikes, which uses
are refused) and P92b's (`build/m4.5f3/s6/il-analyst-p92b-report-1.md`: the final header V1, `back()`/`last(n)` in
Task 3, with the C programs in `build/m4.5f3/s6/p92b/t3/` and their outcomes); the edg-backend's Part X design
(`build/m4.5f3/s6/edg-backend-x-report-1.md`, when it lands: each refusal's tag and text for your pins). **The
header:** until the edg-backend installs the class in `include/cerastes.h` (the orchestrator tells you), use P92b's
`build/m4.5f3/s6/p92b/final/cerastes.formatted.h` for native compiles of your drafts (a scratch include directory of
your own, never `include/`). **`back()` and `last(n)`** (item 12 (d)): their failing cases report the C composition's
`conversion` row (the length in a subtraction, without a stated upper bound) or `overflow` row (the unsigned
subtraction, an empty sequence or `n > size()`), never `out-of-bounds`: write their twins so (one error each, as
P92b's `back_b`/`back_d` styles), and their positives with `1 <= s.size()` (resp. `n <= s.size()`) and `s.size() <
1000000` stated;
`tests/README.md` (the header grammar). **Start now:** write and natively compile the files (pre-registered); no
`run_tests.py` run until the orchestrator names the frozen reader build. **Your files:** `tests/` and the doc examples (`doc/modules/ROOT/examples/`,
only when the orchestrator asks). **Machine share:** 5 concurrent verifier runs. Report
`build/m4.5f3/s6/test-mutator-x-report-<k>.md`; state `build/m4.5f3/s6/test-mutator-x-state.md`; scratch
`build/m4.5f3/s6/test-mutator-x/`.

## What to write (about 35 new `.cpp` files, `// mode: c++20`; pre-registered from record 0074 item 12 before any run)

`tests/annotations/seq_class_*.cpp` (and their twins and pins in `tests/annotations/negative/`), `tests/memory/
pred_seq_class_*.cpp` (twins in `tests/memory/negative/`):
1. **Each member and operator** of item 12 with a must-verify use and a twin that fails **its own row at its line**:
   `seq()`, the element constructor (with `char`, `long long`, `unsigned` elements and a `conversion` row's twin out of
   `T`'s range), `size()` (item 6: exact as a comparison operand, a measure, an index or count; a `conversion` row
   elsewhere, with its twin), `empty()`, `s[i]` (twin: index past the end / negative), `front()` and `back()` (twin:
   on a sequence that may be empty), `first(n)` (twin `n > size()`), `last(n)` (its row `n <= size()` is the subtraction's `overflow` row, item 12 (d); twin),
   `subseq(i, j)` (the three rows `0 <= i`, `i <= j`, `j <= size()`, one twin each), `+`, `==`, `!=` (twins: a wrong
   equality), the conversions from `cerastes_seq(T)` and `c_seq()` (a mixed-spelling file: one `pure` function in each
   spelling, applied to the other's values; a twin), `b ? s : t`.
2. **The places** of item 3 with the class: a `pure` function's parameter and result, its body and contract, a
   recursive one with `CERASTES_DECREASES(s.size())` (twin: a measure that does not descend), a function's `requires`
   and `ensures` (the result name of class type), a loop invariant, a `check`.
3. **Over predicates** (`tests/memory/pred_seq_class_*.cpp`): `reverse.c`'s functions with the class (the getters
   `node_values`/`stack_values` returning `cerastes::seq<int>`, `seq_reverse`, `stack_reverse`'s loop with two
   instances, `cerastes_old_value` of a class-valued getter application, as P92 found it reads), `nodes_get_sum` with
   `s.size()` as the measure; a twin each.
4. **Ghost code with the class:** a ghost local of class type and a ghost assignment `g = g + s;` in a loop named in
   its invariant (twin); a lemma with a `cerastes::seq<int>` parameter and its call `CERASTES_GHOST(lem(s.first(1)));`
   (twin: a precondition failing at the call).
5. **Pins** (each `rejected <tag> @ L<n>` or a front-end error, as the edg-backend's design and P92 say): a user's own
   `seq` class template (another namespace; a namespace `cerastes` the user reopens), an explicit and a partial
   specialization, a member given a body by the user, `cerastes::seq<bool>`, `cerastes::seq<int*>`, a null constant
   (`f(NULL)`, `f(nullptr)`, `f(0)`, `s == nullptr`), a class value in code (an ordinary local, a member, a global), a
   pointer or reference to it, a class derived from it, and every other use P92 lists as refused. Each pin's header
   names its home (M7 for other class uses, M8 for other sequence forms; the edg-backend's report says which).
6. **The twin proof (the plan's §6):** for these ten C tests of Parts A and B write a `.cpp` file with the class that
   gives **the same verdicts and errors at the same lines** (write it line for line: each C line replaced by its C++
   counterpart, so that the line numbers agree; name them `<name>_class.cpp` beside the original):
   `tests/annotations/seq_sum.c`, `seq_reverse.c`, `seq_take_drop_cat.c`, `seq_equal.c`,
   `tests/annotations/negative/seq_at_empty.c`, `seq_drop_past_len.c`, `seq_of_out_of_range.c`,
   `tests/memory/pred_seq_stack_reverse.c`, `pred_seq_nodes_get_sum.c`,
   `tests/memory/negative/pred_seq_stack_reverse_not_reversed.c`. Their `expect:` lines are the originals'.
7. A `native-ok` line on every file that compiles natively (the harness checks it with g++ and clang++).

Every header: the `expect:` lines, `// mode: c++20`, `// twin:` where it has one, a `// Pins:` line naming record 0074
item 12 and what it shows, and `// Pre-registered from record 0074 (Part X), before any run: ...`. A new test's
`expect:` line may be corrected after its first run only with the reason in its header (question 160), each listed in
your report. **Run** (one `run_tests.py` runner; ask the orchestrator for the slot, `-j 5`): only on the frozen
binary the orchestrator names (`build/m4.5f3/s6/frozen/x<k>/`); then `python3 scripts/run_tests.py --check-headers`.
Report: the files (one line each: what it pins, its expectation), the run's counts, every correction with its reason,
anything that looked wrong in the verifier's behaviour (a finding, quoted).
