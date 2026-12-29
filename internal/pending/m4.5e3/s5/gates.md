# A1 in the encoder (edg-backend, phase A; HEAD 155d4237e9; reading + front-end probes in S/edg-backend/probes/, frozen m3, no prover)

## 1. Where the new acceptance stands (`Encoder::forall_site_read`, the argument loop's last test)
The argument is already built by `expr(use)` with `cx_.forall == nullptr`: the site's mode reads it exactly as outside a quantifier (same
element/member/global rules, `reject_marked_read`, index rules, volatile and side-effect rules). `++cx_.no_read` stays: it switches off only
applications, `p ± i`/`&p[e]` values and counts' own forms (6 sites, grep `no_read`); it gates no read. So nothing has to be switched on.
The single test `mentions_old || reads_heap || index_reads_memory` becomes (same tag, position `written->position`), in this order:
1. `mentions_old(x)`: refused, text "an argument of a quantifier that names `cerastes_old` (...: M8, decision 0082 item 8)".
2. not (`reads_heap(*x) || index_reads_memory(x)`): as today (no text, map or Viper change for any program that is accepted today).
3. reading, `pm.type.is_ptr()`: "a pointer argument of a quantifier that reads memory (`p->q`, `*pp`: only an argument that is no pointer may
   read it: M8, decision 0082 item 8)". (A member array `s->items` is no read: `MemberAddr`, the F2 branch, untouched.)
4. reading, not `member_argument_position()` (the predicate of item 6 and 7: `ordinary_contract()` -- lemma, trusted, bodiless in; `pure`,
   predicate, value clause, function-pointer TYPE out -- or `check_statement`, or a loop invariant that is no `keeps` and no `do..while(0)`, in no
   `pure` function): "... reads memory in the contract of a `pure` function, ... (M8, decision 0082 item 8)".
5. reading, `memory_argument_ok(x)` (default deny, a positive list): `Const Local Formal Result Unary Binary Cond Convert ToBool BoolToInt ReportAt
   Field Deref MemberAddr ElemAddr AddrOf GlobalAddr Null PtrDiff`; else (atom, `Apply`, instance, sequence, `StrLen`, write, `ElemValue`, a
   quantifier) refused. Needed: today `cerastes_owns(*n)` as a `bool` argument reaches the reads test (probe atom_arg), so dropping
   `reads_heap` alone would pass an atom.
6. reading, `reads_read_only(x)`: any `Deref` whose address chain (`MemberAddr`/`ElemAddr`/`Field`/`Convert`/`ReportAt`) starts at a `GlobalAddr`
   with `global->read_only` (all `const` objects of static storage, `static` locals included): question 1971's text. A named constant folded to its
   value is no `Deref` (probes: `const`/`static const` scalar, C++ `constexpr` member stay accepted); `static const struct P.x`, `K[0]`, `constexpr K[1]`
   read a block: refused. A `const` AUTOMATIC object is not of static storage: accepted.
Accepted by 1-6 (all reach today's test in the probes): `s->top`, `*n`, `a[0]`, `s->t.n`, `g`, `gs.n`, `r->top` in an ensures, `s->top - 1 + a[0]`, `c ? s->top : 0`, `s != NULL && s->top > 0` (C++), `char`,
`bool`, enum members (the promotion is `peel_one_generated_cast`'s; `char` member to an `int` parameter stays the type mismatch), a `const`
structure through a pointer, a local struct whose address is taken. A by-value parameter's `v.top` is accepted today (no read).
No non-scalar parameter can exist (`read_forall_function`: a struct by value and a reference are refused): no rule needed beyond `is_ptr`.

## 2. The refusals that already stand (nothing to add)
application (`application`, `no_read` text, unchanged); getter call: same; quantifier in the argument ("in a position other than a conjunct");
`cerastes_old` in a `requires` (its own rule) and `ensures` (1); `cerastes_strlen` not alone (`strlen_count_ok`); side effect and `volatile`
(`annotation_side_effect`); bit-field, `_Atomic` (declaration); `p - q`, `p + i`, `&p[e]` (`no_read`); index that reads memory `a[*n]` (contract
text "an index that reads memory"; loop: decision 0060 item 11); `decreases`, `do..while(0)` invariant: no quantifier at all; `KEEPS`: none;
application argument for a parameter the callee's quantified clause names: unchanged (0062 item 7).

## 3. `E` uses a memory-reading parameter as an index or under `cerastes_old`
After `forall_body_ok` (before `forall_loop_body_ok`, so a `check` gives this text and not question 259's): for each reading argument k, walk the
built body: `ForallArg` with `arg_index == k` below an `ElemAddr`'s `b` (any depth) or below an `Old` -> refused at argument k's position: "an argument
of a quantifier that reads memory for a parameter its function uses in an index or under `cerastes_old` (M8, decision 0082 item 8)".
`a[m]`, `p[m].x`, `a[b[m]]`, `cerastes_old(m)` come here; `a[i + m]` is stopped earlier by the form rule of 0061 item 6 ("another form"),
`*(a + m)` by the pure-body rule. A pin should use `a[m]`.

## 4. Messages
`count_text` stays (changing it moves map texts of applications that read memory today). Only for a reading argument of a quantifier a new
`argument_text`: `Deref` -> its `c_text`, else `vir::place_text(address)`; address-taken `Local` -> name; `+ - *` and implicit `Convert` recurse;
else `count_text`; so `forall(nonneg, s->items, s->top)`. `spell_formals` already covers the argument.
The stale text at the member-array refusal in `E` (encode.cpp ~2627, "`p->a` as the argument ... M4.5e1e2"): re-worded ("pass the array as the
argument; a member is not named inside the function: M8, decision 0082 item 1"); no test prints it.

## 5. Flips and raw texts
Rejection corpus files that print today's text: forall_reject_argument_reads_memory, _cell_by_name (F-4: become accepted), forall_reject_old_argument
(text 1), forall_reject_base_loaded (text 3), const_stat_struct_reject_quantifier (text 6). All tags and lines unchanged.
forall_reject_base_loaded is in the plan's §3 "Stay, text only" list and in common.md (added 21:06Z): settled.

## 6. Against il-analyst-v's a1-check.md
Same: order (old, pointer, site, list, read-only), position set, default-deny list, the walk for index/old, application unchanged.
Differences, small: (a) `ElemValue`: in neither list (his says so; mine too); (b) `memory` is `reads_heap || reads_cell` there,
`reads_heap || index_reads_memory` here: both count a cell read by name; (c) his walk refuses any body kind outside the whitelist, mine relies on
`forall_body_ok` (default deny already, run first); (d) his texts keep "today's old wording"; mine split it (plan: "text split for what stays") --
if the orchestrator wants base_loaded and old_argument byte-identical, 1 and 3 keep today's sentence and only 4-6 are new.

## 7. Question 1987 (owner, (a); replaces what section 1 said of `*s->q`)
A read through a pointer that is itself read from memory (`*s->q`, `s->hdr->len`, `*s->np`, `pp[0]->n`, `**pp`, a global pointer's `gp->n`, a pointer variable whose address is taken) is refused,
`unsupported_annotation` at the argument, after the read-only test: the address of every `Deref` in the argument is, by positive identification, a `Formal`, `Result`, `AddrOf`, `GlobalAddr`, a `Local`
that is not address-taken, or `MemberAddr`/`ElemAddr`/`ReportAt` steps (or `?:` arms) over such (edg-backend-2).
