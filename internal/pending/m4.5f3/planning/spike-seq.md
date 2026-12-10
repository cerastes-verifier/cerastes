# M4.5f3 planning spike: ghost sequences as Viper `Seq[Int]`, and whether the ports need lemmas (2026-12-10)

Run by the planning session on the pinned Silicon (`6b540aa4`) with cerastes's command line (`--exhaleMode=2`, one
verifier), one run at a time. The files compose `prelude.vpr` (the emitted fields and `Block` domain of
`scripts/testdata/predicates/pred_loop_popn.vpr`, the emitted predicate of `nodes(n) = n == NULL ||
(cerastes_owns_block(n) && nodes(n->next))` written through `define` macros, and the functions below) with a body
file. The kept files are in `spikes/seq/` (`prelude.vpr`, `prelude_w.vpr`, the two body files, `rev_ok.vpr`, `revw_ok.vpr`,
`sum_help.vpr`, `sumw.vpr`, `lemma_fn.vpr`); a spike agent's unrun drafts were not kept. [ran] unless marked.

```
function vals(p: Ref): Seq[Int]                     // a sequence-valued getter, in the emitted getter form
  requires acc(P_nodes__1(p), wildcard)
  decreases P_nodes__1(p)
{ unfolding acc(P_nodes__1(p), wildcard) in ((p == null) ? Seq[Int]() : (Seq(VAL(p)) ++ vals(NXT(p)))) }
function seqrev(s: Seq[Int]): Seq[Int] decreases |s| { (|s| == 0) ? Seq[Int]() : (seqrev(s[1..]) ++ Seq(s[0])) }
function seqsum(s: Seq[Int]): Int      decreases |s| { (|s| == 0) ? 0 : (s[0] + seqsum(s[1..])) }
```

| Item | File | Verdict | Time |
|---|---|---|---|
| the getter and both recursive functions, the termination plugin on | every file | accepted, no warning | |
| `reverse.c`'s loop: two instances, `invariant seqrev(old(vals(p))) == seqrev(vals(n)) ++ vals(m)`, `decreases P_nodes__1(n)`, `ensures vals(res) == seqrev(old(vals(p)))`, NO lemma | `rev_ok.vpr` | verifies | 4.0 s |
| the invariant with the operands swapped | `rev_wrong.vpr` | fails: invariant not preserved | |
| no value invariant | `rev_noinv.vpr` | fails: postcondition | |
| `pop`'s body (`requires |vals(n)| > 0`, `ensures r == old(vals(n))[0] && vals(res) == old(vals(n))[1..]`) | `sum_nohelp.vpr` | verifies | 4.3 s (file) |
| recursive `get_sum` (`ensures vals(n) == old(vals(n)) && r == seqsum(vals(n))`, measure `P_nodes__1(n)`) | same | verifies | |
| a loop that sums and disposes (`invariant r + seqsum(vals(n)) == seqsum(old(vals(p)))`) | same | verifies | |
| a client: two pushes, `get_sum`, two pops: `r1 == 20`, `r2 == 10`, `|vals(s)| == 0` | same | verify | |
| the client's `sum == 30` | same | FAILS without help (Silicon unrolls `seqsum` one step per application); with four written steps (`sum_help.vpr`) it verifies | |
| `s[2]` of a two-element sequence; `s[-1]` | same | errors: "Index 2 into s might exceed sequence length", "Index -1 into s might be negative" (`seq.index.length`, `seq.index.negative`) | |
| `s[..(-1)] == Seq()`, `s[5..] == Seq()`, `Seq(1) ++ Seq(2,3) == Seq(1,2) ++ Seq(3)`, `(a ++ b) ++ c == a ++ (b ++ c)`, `|a ++ b| == |a| + |b|`, `(a ++ b)[..|a|] == a` | same | all verify: slices CLAMP silently, equality is extensional, associativity needs no lemma | |
| an inductive fact as a recursive `Bool` function with a postcondition (`sum_append(a, b)`: `ensures seqsum(a ++ b) == seqsum(a) + seqsum(b)`, `decreases |a|`), with and without helper equalities in its body | `lemma_fn.vpr` | both verify; the wrong statement fails at its postcondition | 2.5 s |
| a prefix-form step `seqsum(xs ++ Seq(v)) == seqsum(xs) + v` | same | fails without the fact; an `assert sum_append(xs, Seq(v))` supplies it (a step for `seqsum(Seq(v)) == v` is needed too) | |

## What it means

- **No port needs a lemma.** `reverse.c`'s two lemmas (`append_nil`, `append_assoc`) follow from Viper's sequence
  axioms; `sum_full.c` has none; `push_all.c`'s four are about `lseg` permissions (the wand rule's subject).
- **A getter and `cerastes_old_value` cover the ports' contracts**, as they did for `stack.c`, `sum.c` and `popn.c`:
  a predicate's value parameter and VeriFast's `?x` binders have no consumer.
- **Concrete facts need written steps** (`main`'s `sum == 30`): the limit `pure_check_unfold_limit.c` already pins.
- **Well-definedness:** Silicon checks an index; it does not check a slice. cerastes must emit its own bound rows for
  take and drop (or define them as total), and the driver must map the two `seq.index` reasons.
- **An inductive fact needs no new construct:** a recursive `pure` function that returns `bool`, with the fact as its
  `ensures`, applied in a `check`.

## Added the same day: the wrapper prelude (the form the lint admits, question 575)

`prelude_w.vpr` puts every sequence operator in wrapper functions (`sq_empty`, `sq_one`, `sq_len`, `sq_at`, `sq_cat`,
`sq_drop`; each with an empty `decreases` line) and writes `vals`, `seqrev`, `seqsum`, the contracts and the invariants
with applications of those only.

| Item | File | Verdict | Time |
|---|---|---|---|
| `reverse.c`'s loop over the wrappers | `revw_ok.vpr` | verifies | 3.9 s |
| the swapped invariant | `revw_wrong.vpr` | fails: invariant not preserved | |
| the `sum_full.c` shape over the wrappers (push, pop, the recursive and the disposing sum, the client) | `sumw.vpr` | one error, the same as without wrappers: the client's `sum == 30` needs its written steps | 4.0 s |

These wrappers carried their bounds as `requires` (`sq_at`, `sq_drop`). **The plan's prelude is total instead** (record
0074 item 5, after the first cold read: every prelude function is total and the bound checks are explicit rows); spike
S60 (a) re-runs these files with the total prelude and with `sq_in`.
