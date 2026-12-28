# Lint rules to add for Parts F3 and F2 (lint-owner, phase 1; 2026-12-28)

Base: `scripts/lint_viper.py` at abeeeb3ef8. Probes: `S/lint-owner/probe/` (`p1.c` contract single reads, `p2.c` loops/checks, `p3.c` applications; emitted by the frozen o2
binary of session 3 with the `silicon_timeout` hook). Text shapes marked **[text]** wait for il-analyst-l's lowering or T-S's fixtures: the rule is written to the printed form, never wider.

## 0. Identification: the two new block terms (used by every rule below)
- **Global block** `GB_g()`: `GB_g__n` declared `unique function GB_g__n(): Block` in the file.
- **Member block** `member(C, k)`: `C` = a `Ref` formal, a `Ref` local (`v_`, `ga_`), `loc(GB_g(), 0)`, or `loc(member(C', k'), 0)` (recursive); binder-free; `k` a literal. It is a member ARRAY only where the
  method states `len(member(C,k)) == N` (formal, global) or a local's allocation does; N is that fact's literal. Root = the variable or global at the bottom; **root path** = the `k`s, outermost first.
- A block's text is compared whole: `p->a`, `p->b`, `q->a`, `p->t.a`, `gs.a`, `s.a` are six different roots.

## (a) Trigger terms, body reads, antecedent, field rule
- `parse_trigger_term` admits besides today's forms: `loc(M, q<j>)` (M member block), `loc(GB_g(), q<j>)`, and a leaf receiver over `loc(GB_g(), q<j>)` (`loc(member(loc(GB_g(), q), m), 0)`, nested).
  `TriggerTerm.root` = the block text (`GB_g__n()` or `member(..)`), so `trigger_product_problem` keeps two blocks apart. Where the form may stand: `GB_g()` forms in `requires`/`ensures`/rows of a call
  and return (contracts have no local; a loop and a `check` write `ga_g`, admitted today); member blocks in contracts, loops, `check`s. No `pf_` function (refused there).
- Body reads: the term at `.v_T`/`.d_T` (today's rule). Binder-free receivers gain `loc(GB_g(), E)` and `loc(M, E)` (`E` free of every binder): a quantifier reads `a[r]` through a block argument.
  Today `loc(GB_g(), 0)` is admitted only as a call's actual.
- **Antecedent's index over a block that counts from 0:** `E` = `q0`, `(q0 - c)` or `(q0 + c)` [text], with no `offset_of`; over a pointer root it stays `(q0 - offset_of(X))`. Each the other way round is refused.
  Ties: class j over a pointer root `qj == offset_of(Xj) + E[+c]`; over a block root `qj == E[+c]` [text]. `quantifier_antecedent_problem` and `quantifier_tie_problem` take the root's kind from the term.
- **`lint_root_fields`:** a root is also a triggered block: `GB_g()` (its direct elements: `loc(GB_g(), e)` and `loc(block_of(ga), e)` with `ga := loc(GB_g(), 0)`), `M` (direct: `loc(M, e)` and
  `loc(block_of(t), e)` with `t := loc(M, 0)`). One cell field per root per method.
- **Count:** in a read chain over a block, a bound guard before `R.f` (`!((q < 0) || (X <= q)) ? R.f : d`) has `X` = `len(M)`/`len(GB_g())` or that block's N; a site test over a block has `0` and N of that
  site's block. A narrowed count reads the dummy for a held element (a wrong program verifies): a rule, not a limit. [text]

## (b) Ghost names `hvq_<m>__<root>{_r<k>}{_m<k>}_<pre|post>`; facts
- `parse_ghost_key`: `<root>` a `Ref` formal or a declared `GB_..__n`; it ends `__<n>`, so steps are read from the right; `GhostKey` gains `rpath`. Built: `_r` with no `_m` (a member array of scalars), `_m`
  with no `_r` (a leaf); both = refused. A root path needs `len(member(..))` facts for each step's block.
- Type and (a): from the atom rows over the ghost's block (new `method_block_atoms`: `forall k :: {loc(B,k)} 0<=k && k<N ==> acc(loc(B,k).v_T[, amt])`, under the clause's guard); no atom: refused.
  Global struct array leaf: type from `program_start`'s witness + leaf table.
- Framing slot (`_framing_slot`): `loc(<the block of the ghost's root and root path>, q)`; over a global struct array `loc(GB_g(), q)`.
- (b) tie: ghost over a block root: slot is `e` (heap-free over the formals), never `offset_of(..) + e`; the scalar ghost is an element read's `hv_e<n>` with the same leaf steps (none for `_r`), one state.
  `hv_<n>` (a formal's own place) tied to a member-array ghost: refused.
- (c) only two formal roots, **both root paths empty** (and neither a global).
- (d) only by the atoms item 5 names: member root: a cell atom's array-part rows over exactly that block, `requires` with `amt` and an `ensures` partner (field, amount, N, guards),
  `0 <= s && s < N`; global: `reads(g)`'s rows over `GB_g()`, same interval; `gs.a`: rows over `member(loc(GB_gs(),0),k)`; global struct leaf: leaf rows over `GB_g()`. N = the atom's own count. A
  `reads_range` atom gives a member or global root nothing. (d) also asks equal `rpath` and `path` (today it compares root and path only: `p` and `p->a` would pass).

## (c) Framing rows and the bound row
- **f__wf** (the only place where a framing row is what rejects an unframed read): a quantifier over a ghost of a block root (with or without a leaf): each disjunct is exactly the printed test of
  `loc(B, q)` against an atom of the method, of the clause kind of the ghost's state, under its guard, of the class's cell field: a range (block and interval), one cell (block and offset), an array
  part or `GB_g()` rows (block, `0 <= off`, `off < N` over `loc(B', 0)`) [text]. Else `false`, or binder-free place tests. Today formal-range scalar rows are not judged; they stay unjudged (V-0).
- **Loops:** quantifiers over a member block: each framing disjunct is the test of the slot against a permission row of THIS loop (array part via `t := loc(M,0)`, range, cell), same field [text]; the
  `ite` chain in the `invariant` line has no disjunct that the framing row lacks and lacks none (a narrower chain is the dummy of a held element).
- **Bound row** (loop and `check`): consequent exactly `!((q < 0) || (len(M) <= q))` (or the constant N [text]); for each `invariant` line and `check` group that reads `loc(M, q)` there is one, asked over what
  its flag row is asked over. A dropped one turns `out-of-bounds` into `permission` (Viper still refuses the read): asked anyway, record item 6 names the row.
- **`check`:** the `wildcard` row's receiver is `loc(M, q)`; flag rows as today.

## (d) Applications
- `hva_fact_problem` (iii): already refuses a non-identifier pointer argument (`re.fullmatch(IDENT, arg)`); add a twin with `loc(M,0)` and `loc(GB_g(),0)` so that it stays. (i), (ii) are textual over any
  heap-free argument: unchanged. `_callee_quantifier` refuses a block argument (item 10, unless the fixtures show it built).
- 0062 item 7 rows at an application (method lines: framing `permission`, pure lines, values): no rule judges the guard `G` today (placement only, `lint_pf_applications`); the `__wf` framing row of
  an application over a block is Silicon's to fail. No new rule; battery measures it. Loops: the bound line `obligation` over a member block = `len(M)` or N.

## (e) Global array of structures in a contract
Leaf classes: trigger `loc(member(loc(GB_g(), q), m), 0)`, ghosts `hvq_<m>__GB_g__n_m<k>_<state>`, table and type by `program_start`'s witness; `_leaf_uses`, `root_struct_type`, `lint_struct_leaves`,
`lint_wf_witness`, `_leaf_row_is_call_or_return` (the root's argument is `loc(GB_g(), 0)`), `leaf_framing_row_problem` (slot `loc(GB_g(), q)`; the `garray` test form or the range form over
`loc(GB_g(),0)` with `0 <= q < N`: exactly one of the two, whichever is printed [text]).

## (f) Mutants for the battery, each with two reads in one clause, in both orders
| mutant | changes what Silicon proves? | refused by / limit and carrier |
|---|---|---|
| member block for formal slot (`loc(block_of(p),q)` for `loc(M,q)`), and back | yes | index-kind rule, ghost slot rule |
| `p->a` for `q->a`, member 0 for member 1, `g` for `h`, in ONE place (term, read, site or ghost) | yes | trigger term = read; ghost block = framing slot |
| the same in EVERY place of one clause | yes | **limit** (item 11 "same wrong root/leaf everywhere"): carrier: a must-fail with two member arrays (one bad), and two globals. Test writers' |
| step dropped from / added to a ghost's name (`_r0`) | yes | parser, framing slot |
| two structures' member arrays under one ghost | yes | ghost = one block: framing slot |
| count widened (bound guard, site test, (d) interval, `len`) | yes | (c) count rule, (d) |
| count narrowed by one (value guard, site test) | yes | count rule |
| fact (c) added for member/global roots; (d) from a range atom or without amount; tie to `hv_<n>`; tie between states | yes | (b), (c), (d) |
| tie at another index, or another member's element scalar (`p[1].a[0]` vs `p->a[0]`) | yes | **limit** (listed: tie's root and index): carrier: notes' `p[1].a[0]` must-fail; second for `p->a`/`p->b` |
| slot shifted in trigger/read (`q0 + 1`) | yes | address rule |
| a set crossed or dropped in a product (two member arrays: two binders) | yes | `trigger_product_problem` |
| bound row dropped | category only | presence (c) |
| framing row dropped (f__wf, loop) | yes in f__wf | limit (listed: rows present) with `viper_mutate.py assert-dropped`; no carrier for a block root yet: test writers' |
| flag row dropped | yes (`uninitialized`) | loops and `check`s: scalar rows have no presence rule today; member blocks only (phase 2 measures), else listed |

## Also
- `lint_mutate.py`: `fq-leaf-old` changes every copy of the clause (Audit OL); new classes `fq-block-*`.
- **Older false refusal found, in my file, F2 meets it:** `method_len_facts` reads `len(..)` to 3 levels of parentheses, so a nested member of a global structure (`gs.t.a`) is refused for a plain read
  under `owns(gs)` (`probe/p1.c` `three`: 6 lines; program accepted by the tool; no corpus file). Fix in phase 2: balanced parentheses.
- **Older, seen, not investigated:** one invariant conjunct holding a quantifier and an application (`p2.vpr:178`), and a contract's application with a quantified callee line (`p3.vpr:90`), are refused by
  `app_guard_quantifier_problem`. A test of F2/F3 that writes either turns the lint stage red: phase 2 checks them first.
