# Part C2, the VIR side (il-analyst-c2d): record 0075 item 11 (b), read-only global blocks (`const` arrays: global and `static` local)

Status: design, written before any code (no edit under `src/`, `include/`, `scripts/`, `tests/`; nothing built). [R] = read in code or output I produced this session (file:line, or the
fixture and its `runs.log` line); [I] = inferred, not run. Line numbers are of the worktree's uncommitted C1 tree (`frozen/c1`'s sources) and drift.
Paths below: `W` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, `S5` = `$W/build/m4.6/s5`, `FX` = `$S5/il-analyst-c2d/fx` (generator `FX/gen_c2.py`, `FX/xf_str.py`,
`FX/xf_mix.py`; fixtures `FX/out/*.vpr` with their `.out`; times `FX/runs.log`; the tool's own output for mutable-array programs, which the fixtures start from, `S5/il-analyst-c2d/p/*.vpr`).

**Evidence method.** Every Viper text below is either the tool's own output for a *mutable* global array of the same shape (`p/*.vpr`: program_start's rows, the code read rows, the contract read chain,
`f__wf`, the loop shapes, the string call), or that text with the share changed to `write / 2` and the group added where the design adds it (`xf_str.py`, `xf_mix.py`: derived mechanically from the tool's
output, so the call rows are the real ones), or hand-emitted in the same style (`gen_c2.py`). 29 fixtures run through Silicon (`FX/out/*.vpr`) at the worktree's pins, two at a time, under `setsid timeout`; each positive
verifies, each twin fails at the row it should (section 6). They are not the tool's output for a `const` array (the encoder cannot print it yet): the lines marked **NEW** are the text the lowering must print.

## 0. Outcome, and what differs from the record / the encoder design

C2's VIR is buildable as record 0075 items 9 and 11 say. It is C1's machinery with a **block kind**: a read-only global is a `GB_` block held at `write / 2` from `program_start`, and every holder
carries the same rows (the rows of `program_start`, byte for byte: the two quantified permissions, the flags, one value row per listed element, the quantifier of a zero rest, the liveness cell) in its
`requires`, its `ensures` and the loops it carries, with **no ghost amount, no `Perm` formal, no atom**. What is new beyond C1 (each justified where it stands):

1. **`Global::read_only`** and 13 `check_program` rules K1 to K13 (section 1). The positive list of where `GlobalAddr(K)` may stand is the one soundness-bearing rule (K2); every store, atom and
   escape is refused by it (the destination of a store is not a read), K3 to K5 are its explicit backstops.
2. **Holders generalized** (section 1.4): one fixed point over call nodes, two extractors (literals, read-only globals). `literal_holders` keeps its signature (C1's callers do not change). A function that
   **names K in its contract** is a holder, a function with no body that does is refused (K8).
3. **No `__wf` group** (this differs from the encoder design's N5; it also differs from a `requires` atom). `f__wf` reads a contract's heap cells as *ghost values* (`hv_e0_pre`, `hv_e0_post`), never
   cells, so it needs no permission [R: `p/pc.vpr`, `f_get__0__wf` of a mutable array: the global facts, the amounts, the ghost values' ranges, no `acc` row; the fixture `ro_contract_ok.vpr`'s `__wf` is the same shape
   with the framing disjunct of a read-only block and verifies]. What `f__wf` needs is the **framing disjunct** of the read (the index is inside `K`) and the pre/post tie of the two ghost values (sections 2.8, 3 item 11).
4. **A new framing disjunct in `contract_read`** (the shared contract-read machinery, a hot path): a read whose place is a cell of a read-only block the function holds is framed by `0 <= index < N` alone
   (the group the method holds supplies the permission). Programs without a read-only global take no new branch (their Viper is byte-identical). Audit C2 should read this change first.
5. **A mapped failing row at a call** whose callee holds K and receives a pointer rooted at K for a range or string site (section 2.10, 3 item 13): the lend needs the share the group needs
   [R: `ro_ptr_to_holder_fail.vpr`: Silicon's own precondition fails at the call], and an unmapped Silicon failure is an `internal` error. The row is the user-visible fail closed.
6. **`main`'s loops** carry every read-only group (as every literal's): C1's `held_literals(main)` rule, generalized. `main` does not make a read-only global an `ArrayPlace` (section 3 item 8).
7. **Refused in annotations (M8, each pinned):** `old(K[i])`, K in a quantifier body or an argument of a `pure` function or `cerastes_forall`, K in a function's `decreases`, K in `main`'s contract,
   K in a pure function / predicate / lemma. Allowed in annotations: an element read `K[e]` in `requires`, `ensures`, a loop invariant or measure and a `check` (the briefing's scope).

Decisions for the orchestrator (all fail closed either way; defaults stated, none blocks the build):
- **D1 contract reads of K** (item 4 above): built by default (the briefing's scope: "a read of `K[i]` in an invariant or contract is the same read as code's"). Fallback if the audit wants the shared path
  untouched: refuse a read of K in `requires`/`ensures` (M8), 8 lines in check.cpp (K2 minus (1a) in `Ctx::Requires/Ensures`) and lowering items 10 and 11 vanish; invariants (item 9) and `check` stay.
- **D2 the lend/hold conflict** (item 5): refused with a mapped row (built by default). The alternative that makes it work (a holder's group at a smaller share) does not: I measured the accounting, a
  holder that passes everything it holds cannot also lend (section 2.10). Not built; M8.
- **D3 a size limit on one table**: none in VIR (as C1's). Measured (section 6, quiet machine): 8 / 64 / 256 elements, three holders: 3.6 / 5.8 / 24.8 s. A timeout is fail closed. The
  encoder may refuse above 1024 elements; I do not ask for it.
- **D4 main's loops carry every read-only group** (uniform with C1): a program with several large tables and several loops in `main` pays for all of them in each loop. An optimization (carry only the blocks
  the loop's statements name or reach through its callees' holders) is sound (Viper frames what the invariant does not mention) but adds a second set to the lint. Not built; build it only if a test needs it.
- **D5 pointer locals tied to K** are accepted (K2 (c)), because the encoder design assumes item 6 (iv)'s tie (`const char *p = K; strlen(p)`) works as for a mutable array. Sound without a rule of its own (2.10);
  say if you prefer the record's narrower text ("a read range or a string parameter" only): K2 (c) is then removed and the encoder drops the tie.

## 1. The VIR additions

### 1.1 `Global::read_only` (vir.h, `struct Global`)

```cpp
// Record 0075 item 11 (b) (M4.6 Part C2): a `const` array of integers or characters with an initializer, global or `static` local, is a READ-ONLY BLOCK: a `GB_` block like any array global's (unique, its
// facts the global facts), whose cells, flags and liveness `program_start` hands the program at `write / 2` (never more), and which every function that names it, in its body or its annotations, or calls
// one that does, holds as an implicit read GROUP (rows of program_start, no ghost amount, no atom).  The encoder sets it exactly once, after the gate; plain data.  check_program (K1 to K13) refuses
// anything that is not a 1-D array of Int cells with known values, and every use that could write it or let its address leave the positions of K2.
bool read_only {false};
```
`Program` gains `bool has_read_only() const` (any global with the flag). Nothing else of `Global` changes (`owner` stays: a `static` local's messages and K2's "named only by its function").

### 1.2 What `check_program` refuses (K1 to K13; messages name "record 0075 item 11 (M4.6)" and are not user diagnostics: the encoder reports first)

Rule | Where (check.cpp) | Refused
---|---|---
**K1 the block** | `global()` / `global_array()` (`:828`, `:993`) | `read_only` on anything that is not exactly: `type.is_array()`, one dimension, `element` an `Int` type that is **not** an enumeration and not `bool` (`!is_enum`, `is_int`), `count >= 1`, `elems.size() <= count`, every `elems[i].kind == Value` with `value` in the element's range and `init`/`target` as for any array, `rest == Zero`, `leaves.empty()`, `init == nullptr && target == nullptr`, `!owning && !ref_to_uninit`. (`Unknown` or `Addr` leaves, a pointer or struct element, a row, `rest == Unknown`: refused: the group states values; an unknown value has no row.)
**K2 positions** | `expr()`, the `GlobalAddr` case (`:6424`), by a set `ro_ok_` the parent fills before it descends (as `array_addr_ok_`/`ok_globals_` do) | A `GlobalAddr` of a read-only global may stand **only** as: (a) the base of an `ElemAddr` (form `Subscript` or `Add`) that is the operand of a `Deref` (**a read**: code, `check`, `Assert`, a loop condition, a loop invariant or measure, `requires`, `ensures`) or (b) that `ElemAddr`, or the bare `GlobalAddr`, as a **call argument** (`Call::args[j]`, `StrArg::root`) or (c) as the **initial or assigned value of a pointer `Local`** (`Decl`, `Assign`; not address-taken, not stored to memory). Anywhere else (a `Store`/`StoreE`/`AssignE` destination or value, `Return`, a `Field`, a `MemberAddr` base, a comparison, `Old`, a quantifier body, a global's initializer, a `Cond` arm, an `Atom`): error "the address of a read-only block outside a read, a call argument or a pointer local's value".
**K3 no write** | the statement cases `Stmt::Kind::Store` (`:5901`), `ArrayZero` (`:5970`), `ArrayCopy` and the expression cases `StoreE` (`:7051`), `AssignE` (`:7048`) of `stmt()`/`expr()`: the destination walk | a destination whose address root, peeling `ReportAt`, `ElemAddr`, `MemberAddr`, is `GlobalAddr(read-only)` (K2 already refuses the node under a `Store`; this is the named backstop and also catches the compound-assignment shape whose `Deref` is a read and whose shared address is the write's: `K[i] += 1`, `K[i]++`).
**K4 no atom** | the `Atom` case (`:6840` region) | an `Atom` of any kind (`Owns`, `Reads`, `Live`, `OwnsBlock`, `OwnsRange`, `ReadsRange`, string atoms) whose place root is `GlobalAddr(read-only)`, written or implicit (`implicit_atom`). The group is the only way a function holds K.
**K5 no owner at a call** | `string_call_rules`/call rules (`:8969`) | a `Call` argument whose root (peeling `ReportAt`, `ElemAddr`) is `GlobalAddr(read-only)` for a callee parameter that has `Owns`, `OwnsRange`, `OwnsBlock` or an owned-string atom. (A callee that reads, or has no atom, is allowed; a pointer *local* tied to K is not seen here: its call fails at the callee's marked `perm == write` row, a mapped `permission`.)
**K6 holders hold only in code** | after `literal_holder_rules()` (`:8885`): one rule for both kinds | a `pure` function, a predicate, a lemma: no `GlobalAddr(read-only)` anywhere (body, contract, `pure_body`), and no call of a function in `read_only_holders` (C1's L4 text extended: "names or reaches a string literal or a read-only block").
**K7 annotations that stay M8** | the `Old` case, the quantifier case, `Function::decreases_` | `GlobalAddr(read-only)` under an `Old`, inside a quantifier's body (`cur_forall_ != nullptr`) or an argument of an `Apply`, in a function's `decreases_` clause.
**K8 bodyless** | with K6 | a function with no body (`body == nullptr`, not `pure`) whose `requires_`/`ensures_` name a read-only block: its trusted contract would read cells it holds nothing of.
**K9 the entry's contract** | `entry()` | `requires_`/`ensures_` of `main` naming a read-only block (main holds the blocks from `program_start`, not in its contract: a read in its `ensures` would be unframed in Viper's well-formedness check).
**K10 predicate loops** | beside C1's rule at `:9829` | a loop whose invariant holds an instance or that holds `fold`/`unfold`, in a function in `read_only_holders` (the loop would carry the group beside the instance: record 0070 item 11; `main` is already refused when a global exists).
**K11 `static` local named elsewhere** | existing (`:6437`, `:6599`) | unchanged: a read-only `static` local is named only by its owner's body and never in a contract (no atom exists to bring its name in scope there).
**K12 initializer targets** | `global_value`/`global_array` | a `GlobalLeaf::target` or `Global::target` that is a read-only global (a pointer global initialized with `&K`: the pointer would be read back from memory, no holder knows what it points to).
**K13 ids and types** | `read_only` globals are listed in `Program::globals()` in declaration order like all globals (`id == index`); the `Deref`'s type equals the element (the type system already says so). | nothing new beyond K1.

Message texts (all `unsupported`-class, for the self-test's `must_contain`): K1 "a read-only block that is not a one-dimensional array of integers or characters with known values (record 0075 item 11)"; K2 "the address of a read-only block outside a read, a call argument or a pointer local's value (record 0075 item 11: M8)"; K3 "a write to a read-only block (record 0075 item 11)"; K4 "a permission atom on a read-only block, which a function holds implicitly (record 0075 item 9)"; K5 "a read-only block passed where the callee owns it (record 0075 item 11)"; K6 "... names or reaches a string literal or a read-only block (record 0075 item 9: M8)"; K7 "a read-only block under `old`, in a quantifier, a `pure` application or a `decreases` (record 0075 item 11: M8)"; K8, K9 "the contract of ... names a read-only block (record 0075 item 9: M8)"; K10 as C1's with "or a read-only block".

### 1.3 Self-test of the data (K1) is `Raw`-testable (`ru`): a read-only global of unknown values reaching lowering reports "a read-only global without known values reached program_start (record 0075 item 11)" (the lowering's own guard, section 3 item 1).

### 1.4 The holders

```cpp
// vir.h/vir.cpp (new): what each function holds, ascending ids.  literals: C1's set; globals: the ids of the read-only globals.
struct Held { std::vector<int> literals; std::vector<int> globals; };
std::map<const Function*, Held> held_blocks(const Program& p);
// literal_holders(p) stays (C1's callers): the `literals` part of held_blocks.  read_only_holders(p): the `globals` part.
```
`named(f)` = the ids of `LiteralAddr` nodes (as C1) and of `GlobalAddr(g)` nodes with `g->read_only` **anywhere in `f`**: the body (`literals_in_stmt`'s walk, which already visits loop invariants and measures, `Check`
and ghost statements, and `StrArg::root`) **and `f.requires_`, `f.ensures_` (the contract clauses; `decreases_` is refused by K7)**, dead code included. `holders(f)` = `named(f)` union `holders(c)` for every `Call` node of the
body (`calls_in_stmt`), the least fixed point (recursion and mutual recursion need nothing more [R: `ro_static_rec_ok.vpr`]); a function with no body, a `pure` function, a predicate and a lemma hold nothing; **the entry
holds every read-only global and every literal** (the groups come from `program_start`), also one it never names. One fixed point serves both kinds (a private `holder_closure(p, named_fn)`; the two public
functions are thin): no encoder edge exists to be missed. Calls inside a contract do not exist (a contract holds no `Call`; `Apply` of a `pure` function is refused to name K by K6/K7).

## 2. The exact emitted Viper

Notation (the fixtures' `Blk`): block `GB_K__<id>` (`GB_<name>__<id>`; a `static` local `GB_<function>__<name>__<id>`), `N` its count, `F` the cell field suffix (`int`, `schar`, ...), `c_i` the listed values,
`n` = the number listed, `ga_K__<id>` the bound local every method of a unit with an array global already assigns (`ga_K := loc(GB_K(), 0)`: unchanged, [R] `p/pa.vpr`).

### 2.1 The declaration and the facts
`unique function GB_K__0(): Block` in `domain Block`: **unchanged** (it is a global). The global facts row `len(GB_K__0()) == N && lvloc(GB_K__0()) == loc(GB_K__0(), (-2))` is in `global_fact_clauses()` for every global: **unchanged**, first in
every method but `main` and `program_start`'s first `ensures`. No literal-style facts row exists for K (a `GB_` block is `unique`: C1's facts for `LIT_k` exist because it is an unconstrained `Ref`).

### 2.2 The group (one text everywhere), each row its own `requires`/`ensures`/`invariant` line, in this order
(`FX/gen_c2.py` `Blk.group()`; a `write / 2` is `low::perm_div(low::write_perm(), 2)`; a negative value prints `(-2)`)
```
forall k: Int :: { loc(GB_K__0(), k) } ((0 <= k) && (k < N)) ==> acc(loc(GB_K__0(), k).v_F, write / 2)            [NEW: the share]
forall k: Int :: { loc(GB_K__0(), k) } ((0 <= k) && (k < N)) ==> acc(loc(GB_K__0(), k).d_F, write / 2)            [NEW: the share]
forall k: Int :: { loc(GB_K__0(), k) } ((0 <= k) && (k < N)) ==> loc(GB_K__0(), k).d_F
loc(GB_K__0(), 0).v_F == c_0                                                                                    (one row per listed element, i = 0 .. n-1)
  ...
forall k: Int :: { loc(GB_K__0(), k) } ((n <= k) && (k < N)) ==> (loc(GB_K__0(), k).v_F == 0)                    (only when n < N: the zero rest, 0063 item 9)
acc(lvloc(GB_K__0()).lv, write / 2)                                                                             [NEW: the share]
```
These are exactly `array_start_rows`' rows for a known array global (`lower.cpp:2351`; [R] `p/pa.vpr`: `ensures forall ... acc(loc(GB_g__0(), k).v_schar)`, the three rows, the value rows, the rest quantifier, `acc(lvloc(GB_g__0()).lv)`),
with the share on the two permission rows and the liveness row. There is **no** type-range row (the values are exact) and no `WF`. A string initializer lists the terminator (the shape `char s[8] = "hello"` lists six
values and a rest quantifier over `[6, 8)`; [R] `p/rs.vpr` and `xf_str.py`'s program_start), which gives `str_fz` its ground zero term (record 0075 item 6 (iii)).

### 2.3 `program_start`
Unchanged except for K's rows: in declaration order among the other globals' rows (`array_global_start_rows` called with the share), the three rows at `write / 2`. A head comment gains the tag
`// cerastes:read-only-global GB_K__0` (one per read-only global, declaration order; `m.tags`, as `cerastes:owning-global`), and the trusted reason text gains "a read-only block holds its values at write / 2" in a
unit that has one. Excerpt [R: `FX/out/ro_table_ok.vpr:32-46`]: `ensures (len(GB_T__0()) == 8) && (lvloc(GB_T__0()) == loc(GB_T__0(), (-2)))`, then the nine rows above with `N = 8`. No new map entry: the rows carry the two internal checks with
the existing "the trusted contract of program_start for `` `K` ``" text (`what` = the global's `c_name`).
**Vacuity** (Audit C): `assert false` right after `program_start()` in `main` fails [R: `ro_table_vacuity_fail.vpr`: one error at the `assert false`], also with two literals beside K [R: `ro_alias_lit2_vacuity_fail.vpr`].

### 2.4 A holder (`f` with `held_blocks(f).globals` non-empty, the entry excepted)
`requires`: the global facts (existing, first), the prologue rows (parameters' ranges, string ghost bounds, amount rows, `WF`: existing), **then the groups of the read-only globals (id order), then the groups of C1's literals (id order)**, then the user's clauses and
atoms. `ensures`: the result's range row (existing), **the same groups in the same order**, then the user's `ensures`. Each a `clause_checks(row, f.loc, is_ensures, f.c_name)` (the existing internal metas). `__wf` gets none (section 0 item 3).
Excerpt [R: `FX/out/ro_table_ok.vpr:48-75`, `lookup`]: the facts row, `((-2147483648) <= p_i__0) && (p_i__0 <= 2147483647)`, the nine group rows, the user's `requires`; `ensures`: the result range, the nine rows, the user's.
The order is `program_start`'s (globals, then literals) everywhere: one helper `held_group_rows(f)` builds it for `requires`, `ensures` and loops; the lint pins it (section 4). C1's literal-only programs print what they printed.
**Calls** need no row of their own: the caller holds the groups (its set contains the callee's: the closure), Silicon's call precondition never fails except for the case of 2.10 [R: `ro_table_ok.vpr`: `main` calls `lookup` in a loop, `sum` once].
A `noreturn` function: the same. A recursive function: the same, the call exhales and re-inhales the group [R: `ro_static_rec_ok.vpr`, 8.8 s].

### 2.5 Loops
A loop of a holder (or of `main`: every read-only global and every literal) that touches memory by the existing test (`stmt_touches`: it includes the loop's invariants and measure) or leaves by a `return`/outward jump carries the
groups of everything the function holds **as `invariant` lines after the automatic range invariants of its assigned locals (and the array/range places' rows, if any) and before the user's invariants**, the same text as 2.2. A loop that does
not touch memory carries none (Viper frames the permission around it). A loop that must carry them and does not fails at its first read [R: `ro_table_loop_nogroup_fail.vpr`: one error, `perm(loc(block_of(ga_T__0), ...).v_int) > none`; `ro_mix_loop_nogroup_fail.vpr`]: fail closed.
`expr_touches` (`lower.cpp:23821`) takes `!held_blocks(callee).empty()` in place of C1's `!held_literals(callee).empty()`, so a loop that only calls a holder carries them.
Excerpts [R: `ro_table_ok.vpr`'s `sum` loop and `main`'s loop; `ro_mix_mutable_ok.vpr`: `main`'s loop with a mutable `g`'s array place (its `kl_` rows and `old[lh]` rows) and K's nine rows side by side, verifies in 6.3 s].
**No `old[lh]` value rows and no `kl_` snapshot for a group** (K's values are rows, never changed), as C1's.

### 2.6 A code read (unchanged rows) [R: `p/pa.vpr`, `ro_table_ok.vpr`]
`K[i]` is `Deref(ElemAddr(GlobalAddr K, i, Subscript))`: `assert !(((offset_of(ga) + i) < 0) || (len(block_of(ga)) <= (offset_of(ga) + i)))` (`out-of-bounds`), `assert perm(loc(block_of(ga), offset_of(ga) + i).v_F) > none`
(`permission`: held in every holder, never fails), `assert loc(...).d_F` (`uninitialized`: the flags row), then the value. All existing rows and texts ("reads `K[i]`, whose index may be outside `K`"); a unit with no read-only global prints
exactly what it printed.

### 2.7 A loop invariant or measure that reads K [R: `ro_contract_ok.vpr`'s `main`; the shape is `p/pc.vpr`'s `T[0] == 3`]
`inv_elem` (`lower.cpp:6461`): `bool carried {ag == nullptr}` then `carried = carried || (*inv_arrays_)[i].global == ag` over the loop's array places. **One new disjunct: `|| ag->read_only`** (the loop carries the group as its own `invariant` lines
before the user's, so the read needs no framing chain, only the bound: `ite(in bounds, K[e], 0)` with the `out-of-bounds` and `uninitialized` obligation clauses, exactly the "named read" of 0063 item 10). A read of K in an invariant of a function that
does not hold it cannot exist (naming it makes it a holder). Verified: main's loop with `T[0] == 3` among the invariants [R: `ro_contract_ok.vpr`, 10.5 s loaded].

### 2.8 A contract read and `f__wf` [R: `p/pc.vpr` is the tool's text for a mutable array; `ro_contract_ok.vpr` the K form]
In `requires`/`ensures` (modes Method, Ret, Call) the read `K[e]` is the chain over the framing disjuncts of `contract_read` (`lower.cpp:14528`): with no atom site, today's `ds` would be empty (`any = false`: the `__wf` row fails "without owning it").
**NEW: after the sites loop and the `owns_block` loop (`:14815`, before `bool trivial`), for each read-only global `ro` of a matching cell field in `held_blocks(*cf_).globals` whose read's cell can be in it:**
`ds.push_back(leaf_meets(p, global_ref(ro.id), low::int_lit(N), E(), {}))` (the array-part branch's own call, `:14787`, without a guard: `g` null = true). Emitted [R: the same shape in `p/pc.vpr`, `f_get__0` and `ro_contract_ok.vpr`]:
```
requires ((((block_of(loc(GB_T__0(), 0 + p_i__0)) == GB_T__0()) && (0 <= offset_of(loc(GB_T__0(), 0 + p_i__0)))) && (offset_of(loc(GB_T__0(), 0 + p_i__0)) < 4)) ? loc(GB_T__0(), 0 + p_i__0).v_int : 0) > 0
ensures res == (<the same chain>)
```
(after the group rows: the permission is in the method's own `requires` conjuncts above it, which is what Viper's well-formedness of a contract reads). In `f__wf` (mode Wf) the read is the ghost value and the row is `prior && guard ==> framing`
[R: the two `assert` rows of `f_get__0__wf` in `ro_contract_ok.vpr`, verified], the framing being that disjunct alone: when **every** disjunct of a read is a read-only block's the row's category is `out-of-bounds` and its text
"the contract of `f` reads `K[i]`, whose index may be outside `K`" (existing phrasing of code's row; the `permission` text "without owning it" would be wrong for a block nobody owns). **NEW tie** in `f__wf`'s `requires` (`facts_`, `lower.cpp:35451`, the
`is_elem_key(kr)` loop): for an element read of a read-only block that has both a pre and a post ghost, `(in K) ==> hv_post == hv_pre` (the row `reads` atoms get; K is never written) [R: in `ro_contract_ok.vpr`'s `__wf`, `requires ... ==> (hv_e0_post == hv_e0_pre)`,
verified]. Omitting it only loses completeness (a clause mixing `requires K[i]` and `ensures K[i] + 1` could not be shown to fit): include it.
Wrong claims fail at the user's clause: `ensures r == K[i] + 1` [R: `ro_contract_wrongens_fail.vpr`, one error at the body's assert].

### 2.9 A string or range argument rooted at K
Unchanged call machinery. `StrRoot::Array` over `GlobalAddr(K)` (no new root: the lowering's Array branch, `lower.cpp:17652`, already takes `root.kind == GlobalAddr && type.is_array()`; the encoder design agrees): the
marked wildcard read row of `[offset_of(t), end)` (`permission`), `t__0 := str_fz_<F>(block_of(t), offset_of(t), end) - offset_of(t)` with its `application.precondition` (`out-of-bounds`, "the buffer passed as a string is not shown to hold a terminator"), the
bound row, the range rows, **the lend `perm(...)/ (N+1)`** of what the holder holds: with `write / 2` held, `write / 4` for one site (`/ 2`), the callee's `ensures` returns it. A range parameter (`sum(K, 4)`, `sum(&K[1], 2)`) is
the same code (`site_array` false: the callee's atom is on a parameter). Verified end to end [R: `ro_strlen_ok.vpr`: `main -> h -> my_strlen(K)` with `h` a holder, a six-listed string and a rest quantifier,
`ensures res == 5`; twins `ro_strlen_wrongens_fail` (two errors: h's `ensures` and main's check) and `ro_strlen_wrongcheck_fail` (one)]; two sites rooted at one K in one call (`cmp2(K, K, 4)`: divisors `/ 3`) and three (`/ 4`) verify [R: `ro_two_sites_ok.vpr`, `ro_three_sites_ok.vpr`]
because the existing lend divides by the number of overlapping sites plus one.
A `const char K[]` with no zero cell cannot exist (the string initializer lists the terminator; a braced list `{'a','b'}` of a `const char[2]` has none: `str_fz`'s precondition fails at the call, `out-of-bounds`, as for a mutable array).

### 2.10 A pointer into K handed to a function that also holds K: the mapped failing row (NEW)
**The conflict.** A callee that holds K needs the whole group `write / 2` in its `requires`; the caller holds `write / 2` and lends a site `perm / (N+1)` of the same cells: the caller cannot give both [R: `ro_ptr_to_holder_fail.vpr` (`my_strlen` made a
holder of K, called from `h(K)`): `The precondition of method f_my_strlen__0 might not hold. There might be insufficient permission to access loc(block_of(t__1), k).v_schar` plus a loop-entry error inside the callee, 2 errors]. Silicon's failure is the call's own
precondition (`internal`), which the driver reports as a tool error (exit 3 class). Making a holder's share smaller than `program_start`'s does not help [I: the caller that passes everything it holds has nothing to lend, for any share]. So:
**for each call of a callee `c` with `c ∈ holders_of(K)` (or K itself held by `c`'s closure) and each call argument whose root, peeling `ReportAt` and `ElemAddr`, is `GlobalAddr(K)` (a `StrArg::root` of kind `Array`, or a range/atom site's argument)**: `obl(full, nullptr, adep, low::bool_lit(false), {}, meta("permission", e.loc,
"passes `K` to `c` as a range or a string, but `c` (or a function it calls) reads `K` itself: cerastes cannot lend and hold one read-only array in a call (record 0075 item 11: M8)"), &pre.ex)` printed as `assert false` with that one map entry.
Not caught (and still fail closed, as an `internal` precondition failure): the same through a pointer *local* tied to K, which the lowering does not see. The lint must admit this `assert false` (section 4, RO6).

### 2.11 Map ids and texts (all of them)
| row | id | category | text |
|---|---|---|---|
| program_start's group rows | `not.wellformed`, `postcondition.violated` | internal | "internal check: well-formedness of / Silicon's own check of the trusted contract of program_start for `K`" (existing) |
| a holder's `requires`/`ensures` group rows, a loop's group invariants | the existing clause / `auto_invariant` ids | internal | existing |
| the call's group exhale | `call.precondition` | internal | "internal check: Silicon's own check of the call of `f`" (existing) |
| a code read of K | existing | out-of-bounds / permission / uninitialized | existing |
| a `__wf` framing row that only K frames | the `obl` id of Wf rows | **out-of-bounds** | NEW "the contract of `f` reads `K[i]`, whose index may be outside `K`" |
| the lend/hold row (2.10) | `assert false` + its own entry | permission | NEW (text above) |
No other new id or text. A store into K is refused by K3 before lowering; the lowering prints no store text for it (an attacker-built Viper's row is the existing store row, `permission`, which fails [R: `ro_table_write_fail.vpr`: one error at `assert !(perm(t__0.v_int) != write || ...)`]).

## 3. The lowering changes (`src/vir/lower.cpp`, `lowered.*`, `prelude.*`: none of the last two)
1. **`program_start_method`** (`:1900`): `array_global_start_rows` takes an optional share (`E share`, null = full, passed through `array_start_rows`/`agg_...` unused for read-only elements which are scalars): `quant(0, acc(slot, "v_"+sfx, share))`, the `d_` row, and `acc(lvloc(blk), "lv", share)`; set when `g.read_only`
   (`low::perm_div(low::write_perm(), 2)`). Guard: a read-only global whose type or values are not K1's reports `internal_error(g.loc, "a read-only global without known values reached program_start (record 0075 item 11)")` (`ru` case). Add the tag and the reason text (2.3).
2. **One group builder**: `read_only_group_rows(const Global&)` = call `array_start_rows` into a scratch `low::LMethod` with a clause lambda that keeps only `.expr`, return the exprs (so program_start's rows and every holder's rows are the same code, hence byte-identical).
3. **`held_group_rows(f)`** = the read-only groups of `held_blocks(f).globals` (id order), then `literal_group_rows_of(held_literals(f))`; replaces the three C1 call sites that take literal groups (`function()` `requires` `:32715`, `ensures` `:32760`, `loop()` `:28479`). `held_blocks(*fn_.f)` computed once in `run()` next to `lit_holders_` (`:925`), under `prog_.has_read_only() || prog_.has_literals()`.
4. **`expr_touches`** (`:23821`) and the loop-carry test (`:28479`): "holds anything" = literals or globals.
5. **`has_start()`**: unchanged (a read-only global is a global).
6. **Facts**: nothing (the global facts cover K).
7. **`function()` `requires`**: the groups go after the prologue rows and before the user's clauses, as C1's (`:32715` block); `ensures` after the result row (`:32760`). `__wf` (`wf_method`, `:35780`): no group.
8. **Loop places of `main`** (`:27205`, the `for (const Global& g : prog_.globals())` that makes each array global an `ArrayPlace`): `if (g.read_only) { continue; }` first. Also skip K in `atom_keys` (`:25088`: arrays are already skipped there) and in the entry's `split_candidates` loop (`:21940`: nothing can load K's address; harmless if left). **A read-only global never becomes an `ArrayPlace`, a `Place`, a `RangePlace`** (they carry full-share `kl_` and `old[lh]` rows: wrong for `write / 2`).
9. **`inv_elem`** (`:6461`): `|| ag->read_only` in `carried` (2.7).
10. **`contract_read`** (`:14528`): the framing disjunct (2.8) after `:14815`; the all-read-only-disjuncts case selects the `out-of-bounds` meta at both Wf `obl` sites (`:14894` fq form, `:14925` plain form).
11. **`wf_method` ties** (`:35451` loop): the `(in K) ==> post == pre` row for an elem key whose base is `GlobalAddr(read-only)`.
12. **Messages**: `store` texts unchanged (K3 refuses the shape first).
13. **The call** (`:17770` sites loop, where `site_arg(*x.site, e)` is known; and `str_block` for `StrArg`): the 2.10 row. `ro_root(arg)` = peel `ReportAt`/`ElemAddr`/`Subscript`/`Add` to `GlobalAddr` with `read_only`; `held_blocks(callee)` contains its id.
Size: about 230 lines lowering (the largest items: 2, 10, 13), 80 vir (`Held`, the shared closure, the contract walk), 260 check (K1 to K13 with the set plumbing), 900 selftest, lint (section 4) by the lint-owner. **Order**: vir.h/.cpp (field, `Held`) -> check.cpp -> lowering 1 to 9 (the verification fixtures A, C, D, E and the strlen derivation run on these) -> 10, 11 (contract reads: the separable part, D1) -> 13.

## 4. The lint rows the lint-owner must pin (`scripts/lint_viper.py`; record 0067, item 18)
Every rule is positive identification and a mutation family; the model is C1's R1 to R5 with the block kind "read-only global". The tag is the *claim* the lint checks the rows against (it cannot know the C source: trusted as a global's initial value is).
- **RO1 the tag.** `// cerastes:read-only-global GB_<name>` lines in `program_start`'s head, each naming a declared `unique function GB_...(): Block` of an **array** global (its rows have `N` > 0, known values), once, in declaration order. A tag on any other block, a duplicate, a tag with unknown-value rows: error. **A `write / 2` (any share but `write` or none) on the cell rows of an untagged `GB_` block, anywhere: error.**
- **RO2 `program_start`.** For a tagged block the rows of today's known-array grammar (`_lint_globals_rows` array rows), with: the two permission rows and the liveness row each `write / 2` **literally** (`write / 2`, not `write / 3`, not a ghost amount); the value rows `loc(GB_K(), i).v_F == <literal of the cell type>` for `i = 0 .. n-1` in order, each once, `n <= N`; the zero-rest quantifier `(n <= k) && (k < N)` iff `n < N` (a zero of the field); **no** range row, no `WF`, no unknown form; exactly one group per tagged block (two groups = a full write permission: `main` could write: error). Untagged blocks keep today's full-share grammar.
- **RO3 holders.** In a method with a body that is neither the entry, `program_start` nor a `__wf` method: the group of a tagged block appears **iff** the method holds it, the holder set being the least fixed point over the file's call statements of {tagged blocks named in the method's text outside group rows (`GB_K`, `ga_K`) and in its contract} (the same closure the lowering computes). The rows are **byte for byte** program_start's rows of that block, in the `requires` after the method's prologue rows and before every user clause, in the `ensures` after the result-range row and before every user clause, **once each**, the globals' groups before the literals' (`program_start`'s order); a loop's invariants carry a whole group of a held block or none, only blocks the method holds, after the automatic invariants and before the user's, **never an `old[...]` or `kl_` form for it**. `__wf`, the entry, `program_start` and bodyless methods: none in their contract (the entry may be called by nobody and has no `requires`).
- **RO4 no other assumption.** No `inhale`/`assume`; no `acc(..GB_K..)` row in a place that is not RO2/RO3's (in particular no `owns`-style row with a ghost amount `amt_k` on a tagged block: the amount grammar's `amt` rows over `GB_` receivers are refused for a tagged block); no bodyless method but `program_start` has a row naming `GB_K`'s cells.
- **RO5 code.** A tagged block's cells in a method body are read only (`loc(block_of(ga_K), offset_of(ga_K) + <idx>).v_F` as an operand, `assert perm(..) > none`, the flag assert): no heap-write line `X.v_F := e` / `X.d_F := e` whose receiver is `loc(block_of(ga_K), ...)`, `loc(GB_K(), ...)` or a temporary assigned from one (the lint's array-place receiver tracking, `ga_` locals); `ga_K := loc(GB_K(), 0)` is the only assignment to a `ga_` local of a tagged block (existing rule for array globals).
- **RO6 the lend/hold row.** The `assert false` line of 2.10 carries exactly one map entry with category `permission` and that text, stands alone in a block of a call whose callee's holder set contains the block named by the call's argument chain, and no other `assert false` (outside the `assert false` after a `goto l_end`) is admitted; **no other line may carry that id** (the B4 pattern for `application.precondition`).
- **RO7 the string ghost over K.** The existing case-(iii) rules (the marked wildcard row, `str_fz_F` with the same `end`, B4's entry) apply unchanged to a call whose bound pointer comes from `ga_K`; the lend divisor rows (`perm(...) / (N + 1)`) are already pinned (lint docstring line 139): no change.
Mutation battery (each a mutant the lint must refuse): a second group in `program_start`; a share `write / 3`, `write` or `write / 4` on a tagged block; the zero-rest quantifier dropped / its bound wrong; a value row with a different constant than program_start's (in a holder); a missing value row; a group row reordered; a holder's group in `ensures` only; a group twice; a group in a method that holds nothing (a function that neither names nor calls); a callee's group missing in its caller; a group in `f__wf`; a group in the entry's contract; an `old[lh]` form of a group in a loop; a loop carrying a block the method does not hold; a store `loc(block_of(ga_K), ...).v_int := 0` in a body; an untagged block at `write / 2`; a tag on a mutable global; a tag on a block with an unknown-value row; a second `assert false` with the lend id.

## 5. `check.cpp` backstops and the self-test cases (new `src/viper/selftest_cases69.inc`, after `selftest_cases68.inc`; `lc` = lowering + Silicon, `rc` = check_program refusal, `ru` = Raw)
Existing cases and their Viper/maps are untouched (every addition is under `has_read_only()`: the whole existing suite is the evidence, as for C1).

**Lowering (`lc`; each a must-verify and its must-fail twin):** `ro_table` (lookup at a variable index, a summing loop in a holder, `main`'s loop calling the holder, `K[2]` direct; = `ro_table_ok`) / `ro_table_wrongval` (`check(K[2] == 5)`);
`ro_loop_call` (a loop whose only memory is a call of a holder) / (mutation evidence: groups dropped, the section 6 fixture); `ro_chain` (main -> f -> g, g names K, f holds by edge) / `ro_chain_wrong` (a wrong `ensures` in g);
`ro_static_rec` (`static const` in a recursive function) / `_wrongens` (one error per `return`); `ro_contract_read` (`requires K[i] > 0`, `ensures r == K[i]`, `main`'s loop and an invariant `K[0] == 3`) / `_wrongens`, `ro_contract_oob` (no bound in `requires`: the `__wf` `out-of-bounds` row);
`ro_inv_read` (an invariant `K[j] > 0`) / `_wrong`; `ro_strlen_array` (`StrRoot::Array`, offsets 0 and 2, in a holder, the terminator) / `_wrong` and `ro_strlen_nozero` (`out-of-bounds`, `application.precondition`);
`ro_range_arg` (`sum(K, n)`, `sum(&K[1], 2)`) / `_count_past` (count `N+1`: `range_shape`, `out-of-bounds`); `ro_two_sites` (`cmp2(K, K, n)`, then three) ; `ro_two_blocks` (two read-only blocks, both read in one function) / `_wrong`;
`ro_mix_mutable` (a mutable `g` array place and K in `main`'s loop; = `ro_mix_mutable_ok`) / `_wrongcheck`; `ro_lit_mix` (K and a literal, `L = 1` and `L = 2`) / `ro_lit_write` (a store through a literal pointer: `permission`), `ro_start_vacuity` (`assert false` after `program_start`);
`ro_zero_rest` (`int K[8] = {1, 2}`, a read at 5 is 0) / `_wrong`; `ro_char_high` (`unsigned char` 200 and a negative `char` through `schar`'s signed reading; a string with a byte >= 128) / `_wrong`; `ro_no_main` (a unit with K and no entry: `program_start` is emitted, a holder verifies);
`ro_lend_conflict` (callee holds K and gets `K` for a string site: the 2.10 row, `permission`, one error).
**Rejections (`rc`, `Where::Check`):** `rorej_k1_bool`, `_k1_enum`, `_k1_pointer_elem`, `_k1_struct_elem`, `_k1_row` (2-D), `_k1_unknown_value`, `_k1_rest_unknown`, `_k1_addr_leaf`, `_k1_owning`, `_k1_value_out_of_range`, `_k1_zero_count`;
`rorej_k2_return`, `_k2_store_value` (`*pp = K`), `_k2_global_init`, `_k2_compare` (`K == p`), `_k2_cond_arm`, `_k2_field`, `_k2_in_atom`, `_k2_elem_sub_form` (`K - 1`), `_k2_bare_deref` (`*K`);
`rorej_k3_store`, `_k3_compound` (`K[i] += 1` shape), `_k3_postinc`, `_k3_array_zero`, `_k3_array_copy`; `rorej_k4_owns`, `_k4_reads`, `_k4_ownsrange`, `_k4_implicit`;
`rorej_k5_owns_param`, `_k5_ownsrange_param`, `_k5_owned_string`; `rorej_k6_pure`, `_k6_predicate`, `_k6_lemma`, `_k6_pure_calls_holder`, `_k6_lemma_calls_holder`; `rorej_k7_old`, `_k7_quantifier`, `_k7_apply_arg`, `_k7_decreases`;
`rorej_k8_bodyless`, `rorej_k9_main_ensures`, `_k9_main_requires`; `rorej_k10_predicate_loop`; `rorej_k11_static_other_function`, `_k11_static_in_contract`; `rorej_k12_ptr_global_target`.
**Raw (`ru`):** `roraw_unknown_value` (K1 violated, lowered: the guard of item 1), `roraw_lend_missing_root` is not needed (2.10 is a plain row).
Mutation evidence for the loop carry (no Raw case can show it: the lowering owns the carry): the hand fixtures `ro_table_loop_nogroup_fail`, `ro_mix_loop_nogroup_fail` (section 6): the same mutation in the lowering (carry nothing) makes `lc ro_table` fail.

## 6. Silicon evidence (worktree pins; at most two at a time; `setsid timeout`; `FX/runs.log`)
The first pass ran while other agents loaded the machine (load average 12 to 30); I re-ran the positives once the load fell (2 to 5): **the "quiet" column is the one to use** [R: `runs.log`, the entries at 00:15 to 00:17 UTC]. (`c1_ok`, the C1 calibration fixture,
took 47 s at load 29, 16 s at load 10 to 12, 12.4 to 15 s at load 2 to 4, against 10.8 s in `part-c-vir.md` 6.1: it is noisy, do not scale by it.)

| fixture | what | verdict | loaded (load) | quiet (load 2 to 5) |
|---|---|---|---|---|
| `ro_table_ok` | 8-int table; `lookup(i)`, `sum` (a loop), `main` (a loop calling `lookup`; `check(K[2]==4)`; `sum() <= 72`): 3 holders | verified | 15.6 s (29), 10.3 s (12) | **3.6 s** |
| `ro_table_64_ok`, `ro_table_256_ok` | the same over 64 / 256 values | verified | 25 s / 75 s (29); 13.2 s / 35.6 s (10) | **5.8 s / 24.8 s** |
| `ro_table_wrongval_fail`, `_vacuity_fail`, `_write_fail`, `_loop_nogroup_fail` | `check(K[2]==5)`; `assert false` after `program_start`; a store `t.v_int := 0` through `loc(block_of(ga), ..)` (the emitted store rows); the sum loop without the group | 1 error each: the check; the `assert false`; `assert !(perm(t__0.v_int) != write || ...)`; `perm(loc(block_of(ga_T__0), ...).v_int) > none` | 12 to 16 s (29) | |
| `ro_contract_ok`, `_wrongens_fail` | `requires 0<=i<4 && T[i]>0`, `ensures r == T[i]`, its `__wf` with the framing disjunct and the tie, `main`'s loop with `T[0] == 3` among the invariants | verified; 1 error at `assert res == (...) + 1` | 13.8 s (29) | **3.5 s** |
| `ro_static_rec_ok`, `_wrongens_fail` | `static const int T[4]` in a recursive `f` (`ensures r == 10 * (n + 1)`, `decreases n`), main calls `f(3)` | verified; 2 errors (one per `return`) | 12.7 s (29) | **3.2 s** |
| `ro_strlen_ok`, `_wrongens_fail`, `_wrongcheck_fail` | derived from the tool's output: `static char g[8] = "hello"` read-only, `h` holds it and calls `my_strlen(g)` (case (iii): `str_fz`, the lend at `/ 2`), `ensures res == 5`; `main` checks 5 | verified; 2 errors (h's `ensures`, main's check); 1 error | 19 s (29), 11 s (12) | **4.2 s** |
| `ro_strlen_local_ok` (+ `_wrongens_fail`, `_wrongcheck_fail`) | the same through a pointer local `const char *p = g; my_strlen(p)` (K2 (c), item 6 (iv)'s tie: `StrRoot::Array`, root `GlobalAddr`) | verified; 2 errors; 1 error | | **4.1 s** |
| `ro_mix_mutable_ok`, `_wrongcheck_fail`, `_loop_nogroup_fail` | derived from the tool's output: a mutable `g` (array place, `kl_`, `old[lh]`) and read-only `T` in `main`'s loop; `check(s <= 16 && T[2] == 4)` | verified; 1 error; 1 error | 6.3 s (12) | **3.9 s** |
| `ro_alias_lit_ok`, `_write_fail`, `_vacuity_fail` | K at `write / 2` and one literal (`L = 1`, `write / 2`): reads of both; a store through the literal pointer; `assert false` after `program_start` | verified; 1 error (the store's permission row); 1 error (the `assert false`) | 10.4 s (29) | **3.3 s** |
| `ro_alias_lit2_ok`, `_write_fail`, `_vacuity_fail` | K and two overlapping literals (`write / 3` each) | verified; 1; 1 | 12.4 to 14.7 s (25) | |
| `ro_two_sites_ok`, `ro_three_sites_ok` | derived from the tool's output for `cmp2(G, G, 4)` / `cmp3(G, G, G, 4)` with `G` at `write / 2`: the lends are `/ 3` and `/ 4` | verified | 4.5 s; 7.3 s | **4.4 s** |
| `ro_ptr_to_holder_fail` | `my_strlen` made a holder of K and called with K as a string: the lend/hold conflict | 2 errors: the call's precondition (insufficient permission to access `loc(block_of(t__1), k).v_schar`) and the loop-entry in the callee | 13.7 s (25) | |

Per holder the cost is the group's rows: about 0.02 s per listed element (the 256-element table, three holders, 25 s against 5.8 s at 64 and 3.6 s at 8). A table of 1,000 elements would be about 100 s [I: linear extrapolation]; a timeout is fail closed.

## 7. Soundness: why no read-only block is ever written, owned, or counted twice
- **No write verifies.** Every cell of K is held at `write / 2` at most: `program_start` creates the share once (RO2: exactly one group), every holder takes the group in its `requires` and returns the same group in its `ensures` (RO3: byte for byte), a call exhales and re-inhales it, a loop's invariant restates it; the lend takes `perm / (N+1)` of what the caller holds and gets it back; nothing inhales a permission to K anywhere else (invariant 4; RO4). A store's row `perm(v) == write && perm(d) == write` is therefore unprovable in every model [R: `ro_table_write_fail.vpr`].
- **Aliasing.** Two read-only blocks are two `unique` `Block` constants: distinct. A literal's block is an unconstrained `Block` term. If Silicon were to take one literal's block to be K's, the sum at a cell is `write / 2 + write / (L + 1)`: for `L = 1` exactly `write` (allowed, still not provably `write` at any receiver whose equality with both is unknown), for `L >= 2` more than `write` in that model, which Silicon turns into the distinctness of K and the literal (true of C: a named object is not a string literal). `program_start` stays satisfiable [R: `ro_alias_lit_vacuity_fail.vpr`, `ro_alias_lit2_vacuity_fail.vpr`: `assert false` fails]. A heap block (`alloc`, full permission) or a mutable global (`write`) cannot be K's block (the sum exceeds `write`: Silicon deduces it; fixture `ro_mix_mutable_ok.vpr` holds both).
- **An `owns` atom on K does not exist** (K4), and a callee that owns what is passed (`owns_range`, a pointer parameter's `owns`) fails at the caller's marked `perm == write` row, a mapped `permission` [I: the call's atom rows, `lower.cpp:18010`: `add(x.g, bin(owns ? Eq : Gt, value_perm(c.recv, c.type), owns ? write : none), m)`], K5 refuses the visible shapes first.
- **Escapes.** K's address stands only where K2 lists (reads, call arguments, a pointer local). A pointer local tied to K (K2 (c)) can be passed, compared, stored and returned like any pointer; it grants no permission (the group does, and only in a holder), and a read through a pointer returned or loaded from memory fails the liveness/permission row because Silicon cannot show it equals `loc(GB_K, i)` [R: C1's deviation 7, the same mechanism: `lit_return_read`]. It cannot be written through (no permission).
- **A holder edge.** A function that reads K without the group is impossible: `held_blocks` is computed from the VIR over every node, annotation and call, dead code included (a missed edge cannot exist; a missed group is Silicon's `permission`/internal failure, never a proof). The entry holds all.
- **Vacuity.** `program_start`'s group is satisfiable (K's `len`, `lvloc` facts and the values constrain only `GB_K`; shares sum to `write / 2 (+ literals)`) and no second copy can appear (RO2).
- **A `static const` local in a recursive function.** `Global::owner` only names it in messages; the group is exhaled and returned at each recursive call [R: `ro_static_rec_ok.vpr`; the twin's wrong `ensures` fails at each `return`].
- **Values.** One source for `program_start`'s rows, every holder's group and (encoder rule E) a folded read: `Global::elems`. K1 requires `rest == Zero` and Value leaves in range.

## 8. What the encoder must build (agreed against `part-c2-encoder.md` section 8)
N1 `Global::read_only` (agreed). N2 the backstops: K1 to K13 (superset of the encoder's list). N3 holders over body, contract and loop clauses (agreed; plus: the entry holds all; K7/K8/K9 refuse the places a holder cannot be made). N4 the group at `write / 2`, no ghost amount (agreed).
**N5 `__wf`: not needed, differs from the encoder design** (section 0 item 3: the framing disjunct and the tie, no group). N6 `StrRoot::Array` over `GlobalAddr(K)` (agreed, no new root). N7 the lint (section 4). N8 the store message: not needed (K3 refuses; the lowering has no store text for K).
The encoder's positions (its section 5.1) against K2: a read `K[e]` (`Deref(ElemAddr(GlobalAddr, e, Subscript))`) in code, `check`, loop invariants/measures and `requires`/`ensures` (accepted); the decay as a call argument for a read range or a string (accepted); a pointer local's initializer (accepted, K2 (c), D5);
`old`, a quantifier, a `pure` argument, `owns`/`reads` (refused here: K7, K4); `&K` as a pointer global's initializer (K12); `return K` and `K == p` (K2: refused). Rule E leaves no node: a function that reads only folded constants holds nothing.
A `const bool` or enumeration array: refused (K1; the encoder D1 default). `constexpr` C++ arrays: no VIR difference.

## 9. Not built (each refused at its C line, pinned, home in brackets)
A written atom on K [S15, item 11]; `&K` and a pointer to K stored in memory or returned [M8: no holder reads it back]; K in a quantifier, a `pure` application, `old`, a function `decreases` [M8]; K in a `pure` function, a predicate, a lemma, a bodyless contract, `main`'s contract [M8, item 9];
K and a callee that both holds K and receives it (2.10) [M8]; a read-only 2-D array, an array of structures or pointers, `bool` and enumeration elements [S15]; an element type wider than the model's integers [as 0059 item 2];
a loop that carries only the blocks it reaches (D4) [optimization, not a refusal]; a size limit (D3) [none].
