# A1 in the checker (il-analyst-v, phase A; HEAD 155d4237e9; by reading, plus probes/ where said)

## 1. Acceptance in `forall_node` (check.cpp 8702; today's gate at 8792-8804)
The argument is already walked by `expr(*x, ctx)` with `cur_forall_ == nullptr`, so **every node rule of the site applies to its reads as to a clause's own**: contract
roots and `static` locals (Deref/ElemAddr cases), "an element read ... whose index reads memory", the loop's `p[e].x` carried rule, `mark_contract_place`. Per-clause
walkers also see it: `marked_reads` walks `Forall` args with `fq == nullptr` (7589-7597: `*p`, `p->x`, `p[0]` of a marked `p` count); `ro_walk` walks them with `cx.quant`,
so a read-only BLOCK there is already refused (14398, record 0075 item 11). Framing and order after the atom are Silicon's (lowering's rows). Nothing of this changes.
- `in_count_` (set for a contract's non-pointer argument) only refuses pointer difference, ordering and `p + i` / `&p[e]` values (`new_form_rules`): **keep**.
- `str_count_root` acts only where a `StrLen` stands: **keep**. A `StrLen` is of a formal (`str_len_node`), so it never makes an argument "memory-reading".
New gate, replacing the one test:
1. `mentions_old(x)` first: refused (today's `old` wording; F-4's text-only pin).
2. `memory := reads_heap(*x) || reads_cell(x)`. Not memory: as today.
3. memory and `x->type.is_ptr()`: "a POINTER argument of a quantifier that reads memory (`p->q`) ... M8".
4. memory and not `memory_count_site(ctx)`: refused "... only in the `requires` and `ensures` of a function, a loop invariant and a `check`". The site:
   `fn_ && !fn_->pure && !fn_->predicate && !fn_->fn_dispatch && !fn_->fn_ext && (Requires || Ensures || (Annot && ((in_invariant_ && !in_keeps_) || in_check_)))`.
   Lemmas, trusted and bodiless functions are in. Out: `CERASTES_KEEPS` and a function-pointer TYPE's contract (both no consumer; item 7 session 4 reads "ordinary" so).
5. memory: `memory_count(*x)`, one walker, **default deny**. Allowed kinds: `Const Local Formal Result Unary Binary Cond Convert ToBool BoolToInt ReportAt Field Deref
   MemberAddr ElemAddr AddrOf GlobalAddr Null` (the last four as parts of an address or of pointer operands; what the site refuses of them stays refused by `expr`).
   Everything else refused by name: `Apply` (an application, a getter's call), `Call`, `Forall`, `Old`/`OldValue`, `StrLen`, `PtrDiff`, atoms, instances, `unfolding`,
   sequences, writes, `Comma`, `Aggregate`. `PtrDiff` is out because the encoder refuses `q - p` as any trailing argument already, in code too (question 515;
   probes/ptrdiff.out, frozen m3). A `GlobalAddr` of a `read_only` global anywhere in it: its own text, question 1971 (`ro_walk` errs beside it).
   `s->next == NULL` as a `bool` argument is accepted where the site accepts it: item 8's "reads the site's mode accepts" covers it, no new rule.
"A read below an atom" needs no test of its own: an `Atom` is not in the list.
`apply` (15266-15281, a memory-reading argument for a parameter the callee's quantified clause names): **unchanged**; `collect_quantified_formals` already lists count formals.

## 2. The backstop: the body's uses of a memory-reading argument
`M = {k : args[k] memory}`. If `M` is not empty, one walk of `e.a` with flags `index`, `old`, after `forall_shape`:
`ForallArg(k)`, `k in M`, with this quantifier's `bound_id`: refused if `index` ("... a trailing argument that reads memory is used as an index") or `old`
("... under `cerastes_old`"). `ElemAddr`: `a` with the flags, `b` with `index = true` (any depth: second index, `&a[n]`, `p + n` in a comparison). `Old`: `old = true`
(so `cerastes_old(n)`, `cerastes_old(a[n])`). Kinds: the body whitelist's (10142-10172: Const Unary Binary Cond Convert ToBool BoolToInt Old Deref ElemAddr Bound
ForallArg Null MemberAddr); **any other kind: refused**. `a[n]` is `Unindexed` to `bound_read`, `a[i + n]` `BadIndex` (already refused): both are caught by `index`.
Why it matters: `fq_resolve` (lower.cpp 17457) puts the argument's NODE in place of `ForallArg` in place keys, so an index would form a place over a heap read.
`cerastes_old(a[i])` under a guard `i < n` stays accepted: `n` is outside the `old`.

## 3. Several read classes: is `i < n` with `n = s->top` "a guard that reads memory"?
**No, in both gates, and it should stay no.** `forall_multi_class` (8621) and the encoder's `forall_multi_class_why` (34202) ask `vir::reads_heap` of the body's nodes;
`ForallArg` is no read (vir.cpp 2534-2558). `forall_first_class` and `forall_widened_read` look at class reads only. So nothing to build in the checker, and the user is
told nothing new: E reads no memory there, the parameter is one value. (A read written in E, `b[0] > 0`, stays refused: forall_reject_multi_class_memory_guard.c.)
For il-analyst-l:
- `f__wf`'s row filter (lower.cpp 18006-18025) sends an UNTAGGED obligation that holds an `hvq_` application at a non-binder to no view (dropped, single class too).
  A binder-free read is a method parameter there, not an application (probes/drop2.vpr `hv_e0_pre` for `a[0]`; wf_scalar.vpr `hv_0_m1_pre` for `s->top`), so it is
  not reached, provided the count's value is that parameter. Please keep it so; case 17 watches it.
- A `check`'s `reach_parts` (18515) drops a guard conjunct that reads the heap: the bound local of record item 8 is what keeps `i < n`.
- If a multi-class row over a heap-read count does not verify in a mode (T-S), then refuse by name in both gates; not before.

## 4. `selftest_cases115.inc` (`fqc_*`), expected before any code. `S {int items[4]; int top;}`, `nn(i,a,n)`: `0 <= i < n` implies `a[i] >= 0`. V = verifies
| # | case (V, and its twin) | twin fails as |
|---|---|---|
| 1 | requires `reads(*p)`, `0<=p->top<=4`, `forall(nn,p->items,p->top)`; claim `items[0]>=0` under `top>0` V; claim `items[top]>=0` | `check` |
| 2 | caller sets elements and `top`, calls 1's function V; one element below `top` is -1 | `precondition` |
| 3 | `push`: writes `items[top]=v>=0`, `top++`, ensures over `p->top` (post-state) V; writes -1 | `postcondition` |
| 4 | `pop`: `top--`, ensures V; STALE: `top++` without a write, the clause that held at entry | `postcondition` |
| 5 | invariant over `p->top`, the body decrements it V; the body increments it without a write | `invariant-preserved` |
| 6 | the same invariant false at entry | `invariant-entry` |
| 7 | `check` over `s.top` of a local V; an element -1 | `check` |
| 8 | `*n` in requires with `reads(*n)`, `*n<=len` V; without the atom | `permission` |
| 9 | `check` of `forall(nn,a,*n)` with `reads(*n)` V; without | `permission` |
| 10 | global scalar `g` in a `check` under `owns(g)`, `g==0` V; `g` unknown (F-4's second program) | `check` |
| 11 | `check`: an address-taken local as the count, initialized V; uninitialized | `uninitialized` |
| 12 | `check`: `s->top`, `s` a parameter's copy V; `s` null | `null-dereference` |
| 13 | `check`: `m[k]` of a local array as the count, `k` in bounds V; past the bound | `out-of-bounds` |
| 14 | `check`: count read from memory is 4 over `int[4]` V; is 5 | `out-of-bounds` |
| 15 | two counts: fact over `p->top`, claim over `p->top` V; claim over `q->top` | `check` |
| 16 | two classes `a[i]<=a[i+1]` over `p->items, p->top` V (contract, `check`); claim the reverse order | `check` |
| 17 | E `a[i] <= n + 1`-shaped arithmetic on the count, `top<=4` V; `a[i] <= n + INT_MAX` | `overflow` |
| 18 | argument `p->top + 1` with `top<=3` V; `top` unbounded | `overflow` |
| 19 | a `bool` member as a guard argument `!on \|\| ...` V; claim without `on` | `check` |
| F-4 | `fq_rej_argument_reads_memory` (cases31): `reads_range(a,n)`, `forall(.., a, a[0])` with `1<=n` added before V; as written | `permission` |

Refusals (`rc`, checker text), each with its memory-free or accepted neighbour among the V cases: `fqc_rej_pointer_argument` (`p->q` for a pointer parameter);
`_application` (`sq(p->top)`); `_getter`; `_old_argument`; `_quantifier_argument` (position text); `_read_only` (a `const` global scalar); `_keeps`;
`_pure_contract`; `_pure_body`; `_predicate`; `_function_type` (if the Kit builds one, else a test file); `_index_unindexed` (`a[n]`); `_index_bad` (`a[i+n]`);
`_index_address` (`q == &a[n]`); `_old_param` (`cerastes_old(n)` in an ensures); `_old_element` (`cerastes_old(a[n])`); `_callee_clause` (existing 0062 text, unchanged).
**Only the checker stops** (no encoder builds them): `_argument_write` (a `StoreE` in a `check`'s argument, default deny) and `_argument_atom` (`owns(*p)` as a `bool`
argument beside a read).
Not in the self-test (test files, mutators): the marked parameter read in an argument (the existing marked text).

## 5. Against S/edg-backend/gates.md (read 21:05Z)
Same order (old, not memory, pointer, site, kind list, read-only), same site set (their `member_argument_position` = my 4: lemma, trusted, bodiless in; pure, predicate,
function type, `keeps`, `do..while(0)` out), same index/`old` walk, application unchanged. `memory` is one set both ways (`index_reads_memory` adds the address-taken local).
- Their kind list has `PtrDiff`, mine does not; their `no_read` refuses it first, so no user sees a difference.
- Their read-only test follows each `Deref`'s address chain, mine refuses the `GlobalAddr` anywhere: any other use of such an address is `ro_walk`'s refusal today.
- Their walk relies on `forall_body_ok` for unknown body kinds; mine denies them itself (the checker does not trust the encoder).
- **For the orchestrator** (their §5): the plan's "Stay, text only" list names `forall_reject_base_loaded.c`, common.md's list does not. It only concerns the encoder's
  text; the checker changes no raw text a test prints.
