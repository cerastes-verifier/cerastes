#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Lint the Viper that `cerastes verify` emits (invariant 4; internal/encoding.md
section 6, decision 0012).

    python3 scripts/lint_viper.py [path ...]

A path is a directory (every `*.vpr` under it, and its `MANIFEST`) or a `.vpr`
file.  The default is `build/vpr`, where scripts/run_tests.py puts the
`--keep-vpr` output of the verify tests.  Each `<file>.vpr` is read with its
position map `<file>.vpr.map` (encoding.md section 5).  The lint fails (exit
status 1) on:

* `inhale` or `assume` without `// cerastes:inhale-ok <reason>` on its line
  (a reason is required);
* a bodyless `method` without `// cerastes:trusted-contract <reason>` on its
  `method` line or in the comment lines right above it (decision 0012 item 1:
  the contracts of functions defined in other units);
* any `domain` but `domain Block` preceded directly by `// cerastes:domain-ok 0028`, any `axiom` but the four of
  `BLOCK_AXIOMS` inside it (`loc_inv` 0033, `loc_nonnull` 0034, `member_inv` 0035, `member_lv` 0036: each once, with
  its exact text, whitespace-normalized, and `// cerastes:axiom-ok <its record>` directly above; the comment lines
  right above; the record has a file internal/decisions/NNNN-*.md: decision 0028 item 2, 0032 item 11), any method named `alloc_<t>`
  that is not the trusted allocation of decision 0032 item 4 (bodyless, exactly its header, two `ensures` lines and `decreases _`,
  as the emitter prints them), any bodyless
  top-level `function` (the prelude has bodies only, decision 0012 item 11; the functions inside the `Block`
  domain are not top-level), and Viper's `new(...)` anywhere (its results would not satisfy `WF`);
* an `assert`, `requires`, `ensures` or `invariant` line, or a call of a method
  declared in the file, with no entry in the position map for its `.vpr` line
  (every check is on its own line and has an entry, decision 0012 item 13).  The one exception
  (decision 0012 item 11 as amended for 0023, owner 2026-10-24): the range postcondition of a bitwise
  prelude function, `function c_[u]<and|or|xor>_<32|64|128>(a: Int, b: Int): Int` with exactly one
  header line `ensures <lo> <= result && result <= <hi>` (`(-2^(N-1)) ... 2^(N-1)-1` signed, `0 ...
  2^N-1` unsigned; Silicon proves it once per function, it is never assumed), which needs no map
  entry.  Any other `ensures`, a `requires` or a `decreases` in a prelude function, and an `ensures`
  of another shape in a bitwise one, still need an entry (so they are reported);
* a position map that is not in the format of encoding.md section 5, a map entry
  for a line that is not there (past the end, blank or a comment), the same
  Viper error id twice for one line, or a missing map;
* termination clauses (decision 0013 item 5): a method or `while` without a
  `decreases` clause, `decreases _` anywhere but on a bodyless method with the
  trusted-contract tag, `decreases *` (it assumes termination: invariant 4) and a
  conditional `decreases <measure> if <condition>`;
* jumps (decision 0014 item 9): a backward `goto` (a `goto L` whose `label L` is earlier in the
  same method: a cycle that Silicon does not check for termination), a `label` that carries
  `invariant` clauses (an unchecked loop) and a label defined twice in one method.  A forward
  `goto` and a label without invariants (`goto l_end` ... `label l_end`) are fine; and (decision 0015)
  a forward `goto` into a block: the `label` must sit in a block (a `{ ... }`: the method body, a
  `while` body, an `if` or `else` branch) that also encloses the `goto`, so a jump goes outward or
  stays in its block, never into a loop (which would skip the invariant check on entry) or a branch
  (which would skip its condition);
* the marked closure's flag rows and the row of `cerastes::not_invalidating` (decision 0058 items 2 and 4): a kept-flag row
  `((old(L != null) && old(E.d_T)) ==> E.d_T)` for a pointer `E` read through a load stands in a clause that also holds
  `E == old(E)`, and in a return assertion that is one atomic `assert !(!(CLAUSE))`; and the row that a map message says is
  the `not_invalidating` one (`... does not return it, but ... is cerastes::not_invalidating`) is an `assert ANT ==> (GP ==> GE)`
  of a `__wf` method, the converse of an earlier row `ANT' ==> (GE ==> GP)` whose antecedent it holds;
* the flags of locals without an initializer (decision 0019 item 5; `held_<v> := ...` and `tv_<v> := ...` lines of an owning local, decision 0052 item 3, may stand between a write and its flag: only a write sets a flag, and a
  declaration, a block entry or a switch dispatch resets it): in a method, every `d_<name> := true` must
  directly follow (the previous line that is neither blank nor a comment) an assignment `<name> := ...` of
  the variable it flags, so a flag cannot be set without the write; every `d_<name> := false` (a reset) must
  directly precede `<name> := <dummy>`, an integer literal or `true`/`false` (the emitter writes the flag
  first, then the value: `d_v := false` and then `v := 0`), so a variable cannot be reset to a value that
  is then taken for a determinate one; and a flag is assigned nothing but `true` and `false`.  The
  snapshot of a loop (`ds_<name> := d_<name>`) and the reads of a flag are not assignments to it.  A dummy
  may also be `null` (the dummy of a `Ref` local).  The flag of an address-taken cell is a field (decision 0032
  item 11): `<recv>.d_<t> := true` standing alone on its line and directly after `<recv>.v_<t> := ...` (the
  same receiver and `<t>`), nothing else is assigned to a field flag (the allocation gives `false`);
* a `%` (Viper's modulo: the Euclidean remainder, never C's `%`) or a `\\` (Viper's floor division, never C's `/`)
  that is not Viper's exact mask or bit-function form (decision 0026 item 7: `a & (2^k-1)` is `a % 2^k`,
  `a & ~(2^k-1)` is `2^k * (a \\ 2^k)`): outside the bodies of the prelude functions that use the operator (`%`:
  `c_rem`, `c_urem`; `\\`: `c_div`, `c_udiv`, `c_shr`; by name), the divisor of every `%` and `\\` must be a plain
  decimal literal that is a power of two, 1 or more (`x % 256`, `16 * (x \\ 16)`).  The lint checks the form of the
  divisor only: that no C `%` or `/` is emitted as Viper's is guaranteed by `low::mod_pow2` and `low::div_pow2`
  (src/vir/lowered.cpp) being the only constructors of them, not by this rule (a C `/ 16` emitted as `\\ 16` would
  pass it); a `%` or `\\` whose divisor the rule cannot read as such a literal is reported too;
* the ghost amounts of the memory model (decision 0037 items 6 and 14): every `Perm` formal of a method has exactly one
  `requires none < a && a < write` (parentheses and spaces ignored) and no other clause of the method mentions `a`
  before it (a clause that reads the amount before its bounds is not well-formed for Silicon, and an amount without
  the bounds could be `write` or `none`); `wildcard` (an amount Silicon chooses, which is an unchecked assumption) is
  refused anywhere.  The case split `if (<condition>) { }` is plain Viper and needs no rule;
* the ghost amount results of a method (decision 0052 item 5: the output amount of a partnerless `ensures` atom): a result of type
  `Perm` has exactly one `ensures none < o && o <= write` (parentheses and spaces ignored) and no clause of the method mentions
  it before that line (the postcondition that keeps the amount positive and at most `write` whatever the body, or a trusted
  contract, says); a call's `Perm` target (`t, o := f(...)`) is allowed only where `f` is a method of the file whose result at
  that position is such a `Perm` (otherwise the rule of the next paragraph flags it);
* the ghost amounts of loops (decision 0038 item 9, amending 0037 item 14): a `Perm` **local** (`var k: Perm`; the
  snapshots `kv := perm(x.v_int)` that a loop's invariant uses as the amount of an `acc`) is assigned only `perm(...)`,
  `none`, `write` or a conditional `c ? a : b` of those (never `wildcard`, never arithmetic, never another variable:
  the snapshot is what the method holds), and is never assigned inside a loop whose invariant mentions it (a
  havocked amount could exceed `write` and make the body vacuous); `acc(x.f, k)` with such an amount is allowed in
  an invariant, `perm(...)` in an invariant is refused (Viper refuses it; the snapshot is the way);
* a heap block's array part as a loop place (decision 0064 item 15, Part D): its first slot is bound to a local X and its permissions are snapshotted at
  the loop's entry in two `Perm` locals that the method assigns ONCE, `perm(X.v_t)` and `perm(X.d_t)` (`amount_snapshots`); under the part's guard
  `g ==> ` (required) the permission conjunct is `forall k :: { loc(block_of(X), k) } offset_of(X) <= k && k < offset_of(X) + N ==> acc(loc(block_of(X),
  k).f, K)` with K the snapshot of X and that same field f, the flag conjunct carries the antecedent `Kd > none`, the range conjunct `Kv > none && Kd > none`
  and the value conjunct `Kv > none` (and `Kv < write` where a write can reach the field), each K the snapshot of the same X and the field the row reads;
  the entry and back-edge marked rows at those amounts are `assert`s of the same range rows (a snapshot of another base, another field or a quantifier that
  does not run from X's own offset is refused).  A conjunct without the antecedents is the older shape (a range place of a local array) and stays clean.
  Not checked: that N is the array's length, that the liveness invariant's amount is the snapshot of its own cell (the value-less liveness place of a
  structure with no cell is the older shape), that the guard names the pointer the part was bound under;
* the heap's free token (decision 0047 items 6, 7 and 10): `field tok: Bool` is declared exactly in a program that uses it (a heap
  program, which has a view call or a block site: a file that declares it and never uses it, uses it undeclared or declares it
  with another type is a problem); `tok` appears only as `<slot>.tok` where the slot is `loc(block_of(...), -1)` (the token's slot
  of 0028 item 6), and only in a `requires`, `ensures`, `invariant` or `assert` line (the conjunction of a view or a block site, an
  explicit row, a loop place's invariant or its back-edge row) or inside the `perm(...)` of a snapshot `kt := perm(...)` (a loop
  place's amount); never in an `exhale`, an assignment to `<slot>.tok`, a condition, a `var`, a `fold` or any other statement
  (a token is created only by a view's or a function's postcondition and consumed only by a call whose `requires` has the block
  site: nothing in the body may make or take one); `forperm` appears only as the statement `assert forperm t: Ref [t.tok] :: <E>`
  (one binder, the field `tok`, no `tok` in `<E>`) whose position-map entries are all category `leak`: the one assertion that
  reads every token the method holds (the rest of the heap rule is not checked here: the exemption `<E>` is the encoder's);
* the owner ghosts of an owning local (decision 0052 item 3): `tv_<v> := (<x> != null) ? loc(block_of(<x>), -1).tok : tv_<v>` is the
  one assignment that reads a token outside a `perm(...)` snapshot (the same ghost on both sides, the same pointer in the guard and
  the slot); `held_<v> := ... perm(loc(block_of(<o>), -1).tok) > none` reads it inside `perm(...)`, and the ending rows
  `if (!(<row>)) { assert false }` read no token;
* the allocator ghost of an owning loop variable in a vlibc heap program (decision 0052 item 3, loops): a `tve_<...>` is assigned only
  `(<x> != null) ? tv_<y> : true` and never inside a loop whose invariant mentions it; the entry and back-edge rows of an owner
  (`if (!(<row>)) { assert false }`, which read the token under `perm(...)` and compare it with `tve_...`) and its invariants (`held_v
  == (v != null)`, `(v != null) ==> (acc(<slot>.tok) && <slot>.tok == tve_...)`) need no rule of their own: they are the ending rows
  and the conjuncts the token rules above already read;
* the typed views of the allocation functions (decision 0047 items 2, 4 and 7): a bodyless method whose trusted-contract tag is
  vlibc's `malloc`, `calloc` or `free` with `typed view:` in its reason is the trusted view of one allocation type, and its text is
  pinned as `alloc_<t>`'s is, built from the type's leaves: `method f_<routine>__<n>() returns (res: Ref)` (`(p_ptr__0: Ref)` for
  `free`), exactly two clauses and `decreases _`; the first clause the well-formedness of the pointer (and, for a structure, its member
  lengths under `offset_of < len`), the second `!(res == null) ==>` the block part (the pointer, its well-formedness, offset 0, the
  token `acc(loc(block_of(res), -1).tok) && ...tok`, the liveness equation and cell, `len == 1` with the structure's member blocks and
  slot facts in the grammar of decision 0043 item 8, then for each leaf, in member order, its value and flag permissions and the facts
  `owns` states under the flag: an integer's range of its field's type, a pointer's well-formedness (with the pointee's member blocks),
  nothing for a `bool`) and, for `calloc` only, the flags and then the values 0, `false` or `null` of every leaf, and for no view a
  clause more or fewer: a view with an extra clause would be an unchecked assumption;
* where a `forall` may stand (decision 0059 items 7 and 8, decision 0060 item 16; every quantifier is `forall k: Int :: { loc(block_of(X), k) }
  lo <= k && k < hi ==> ROW` with X a variable, and X, lo, hi and any amount reading no heap): a marked row (an unguarded `assert` of
  `acc(loc(block_of(X), k).f[, amount])` whose map entry carries `assert.failed[insufficient.permission]`, and no other row's does), the range
  `exhale`, item 8's four loop conjuncts (the permission with no amount or the method's own `Perm` formal, the flags kept, the type's range,
  the values kept), alone or under a guard `g ==> `, a range atom's rows in a `method`'s `requires` and `ensures` (range `offset_of(X) <= k &&
  k < offset_of(X) + n`; `acc(F.f)` or `acc(F.f, a)` with `a` a `Perm` formal of the method, the flag `F.d_t`, the standard range of an integer
  type or WF of a pointer element, `F.d_t ==> range`, and in an `ensures` `old(F.d_t) ==> F.d_t`; a guard is a plain condition) and the pure
  `assert` rows of the same four non-permission shapes (a guard there reads no heap); `old[label]` only in the loop conjuncts, for a label that
  an earlier `label` of the method defines.  A `Perm` local may be assigned the amount of a range atom's call row divided by a decimal
  literal of 2 or more: `perm(lvloc(block_of(B)).lv) / N`, with the guard `(g ? ... : write)` and, for `reads_range`, the minimum over the
  first slot `loc(block_of(B), offset_of(B))`, whose nested-conditional minimum may also hold the method's own `Perm` formals (decision 0060 item 6, audit
  round 2 S5);
* arrays in structures and in static storage (decision 0063 item 15, M4.5e1e1): where a line has no Viper local, a quantified row is `forall k: Int ::
  { loc(B, k) } 0 <= k && k < N ==> ROW` with B a block TERM, `GB_<g>()` of a declared array global or `member(<chain>, k)` over decision 0043 item 13's
  canonical chain rooted at a formal, a result, `r` or `loc(GB_<g>(), 0)`, the bounds literals and N the count the facts state (`len(GB_g()) == N` of
  `program_start`, a `len(member(...)) == N` of the method's own clauses); in a method's `requires` and `ensures` the rows are a range atom's (see
  above, with `0 <= k && k < N`), in `alloc_struct_<n>_<tag>` an array member is `len(member(X, k)) == N` and its three quantifiers (value permission,
  flag permission, `!flag`), and `program_start` holds an array global's row group (the two permissions and the flags over `[0, N)`, one conjunct per listed
  element then the zero rest or an unknown value's range, `acc(lvloc(GB_g()).lv)`) with the facts `len(GB_g()) == N` the same in `program_start`, every
  method's first `requires` and the views'; `struct_lens`' `len(member(...)) == N` of an unknown pointer's row equals the allocation's count;
  `copy_arr_<t>` is pinned by its clause set (source flags kept by its `ensures`) with `alloc_*` and `zero_arr_<t>`; all three are exempt from the global facts, and
  `copy_arr_<t>` from the ghost-amount bounds, by the clause set and not by the name;
* ranges over structures (decision 0064 items 6, 7 and 17, M4.5e1e2 Part C1): in a method's `requires` and `ensures` (and the pure `assert` rows of a call) a
  range atom over a pointer to structures is, per element `k` of `offset_of(X) <= k && k < offset_of(X) + n`, the length facts `forall k :: { loc(block_of(X), k) }
  ... ==> len(member(<chain>, j)) == 1` for each member block of the element (a chain rooted at the slot, a nested structure's own members inside its block, no
  block twice, the slot facts of decision 0043 item 4 exactly or none) and, per LEAF path, the rows of a scalar range atom with the leaf receiver `loc(member(
  <chain>, j), 0)` as trigger and cell (`acc` of the value and of the flag with an amount that is a `Perm` formal, the flag, the type's range, the flag implication, in
  an `ensures` `old(flag) ==> flag`); a leaf row needs the length-facts row of its range in the same clause kind and that row must state the member block of the leaf
  and of every nested structure above it (a permission over a member block of unknown length is not an atom).  A method with `v := alloc_arr_<E>(N)` of an
  aggregate element exhales at every exit exactly what the allocation gave: each run of `exhale forall` rows over `block_of(v)` is the allocation's set of (receiver,
  field) rows over `0 <= k && k < N`, directly preceded (a `perm(lvloc(block_of(v)).lv) == write` assert may stand between) by a run of marked `assert`s of the same
  set, and each `exhale acc(lvloc(block_of(v)).lv)` stands directly after the whole run of its exhales (a method's missing-return `assert false` hides nothing), a method that allocates and has no exit at all and no `assert false` is refused (the loops' back-edge rows are other runs).
  The amount a call row divides for a `reads_range` over structures is `n > 0 ? <minimum> : <liveness>` where the minimum (nested conditionals) takes both the value and the
  flag permission of each leaf cell of the range's first slot (`loc(member(<slot>, j), 0)`, nested for a nested leaf), the liveness cell and the method's own `Perm` formals, nothing else
  (decision 0064 item 7, Amounts: `_struct_range_minimum_ok`)
* arrays of structures in storage (decision 0064 items 3, 9 and 17, M4.5e1e2 Part C2): `program_start`'s group of an array global of structures is the length facts over the
  slots, then per leaf of the element its three rows with the leaf receiver `loc(member(<chain>, j), 0)` as trigger, the listed values element by element (leaves in
  declaration order), per leaf the quantifier of the rest (where the list ends) or of an unknown value's range, last `acc(lvloc(GB_g()).lv)` (`aggregate_global_group`; a
  structure global's array member of structures has the same group over `member(loc(GB_g(), 0), k)` without the liveness row); `alloc_struct_<n>_<tag>` of a structure
  whose member is such an array states `len(member(X, k)) == N`, the length facts of the slots, then the three rows per leaf (`aggregate_member_rows`); in a method's
  `requires` and `ensures` the same rows over a block term, each leaf row tied to a length-facts row of the same range and clause kind that states its member blocks
  (`parse_block_leaf_row`, `block_row_problem`, `lint_block_length_facts`)
* the user quantifiers of decision 0061 item 11 (M4.5e1c; `cerastes_forall`): `forall q0: Int[, q1: Int ...] :: { loc(block_of(X), q0)[, ...] } body`, the
  binders named `q<j>`, ONE trigger set holding one term per binder with X a variable, an antecedent that holds the type's range of the bound
  variable (`lo_T <= (q0 - offset_of(X)) && (q0 - offset_of(X)) <= hi_T`), a body with no `acc`, `perm`, `forperm`, `inhale` or `forall` and no
  computed `loc` over a binder (`loc(B, q0 + 1)`: T1's form); a clause of its own (under at most a guard `g ==> `) of a method's `requires`,
  `ensures`, `invariant` or `assert`; the one permission it may hold is item 10's marked row, an unguarded `assert forall q0 :: { loc(block_of(X),
  q0) } reach ==> acc(loc(block_of(X), q0).f, wildcard)` (reach heap-free) whose map entry carries `assert.failed[insufficient.permission]`:
  `wildcard` stands nowhere else.  In a `<f>__wf` method (variant M of item 7) the heap does not exist: a read under a binder is a ghost function
  `hvq_<method>__<formal>_pre|post` (result `Int`, `Bool` or `Ref`) of ONE domain per method tagged `// cerastes:domain-ok 0061` (bodiless `function f(a:
  Int|Block, ...): Int|Bool|Ref` and nothing else: no axiom, no body, no contract; used by that `__wf` method alone); its `requires` that mention
  a ghost function are exactly item 7's four assumed facts, each checked against the atoms of the method `f` the `__wf` belongs to (audit round 1,
  B2): (a) the type range of one application, the element type's (an integer type's bounds, a pointer's well-formedness, none for `Bool`; the
  ghost's result type is that type's Viper type), one trigger set; (b) the scalar tie `G(offset_of(p)[ + e]) == hv_<id>_<state>` of a formal ghost of
  the function's own state, `e` an expression over the method's formals; (c) two parameters on one block, `block_of(p) == block_of(q) ==> forall s ::
  { Gp(s) } { Gq(s) } Gp(s) == Gq(s)`, only between formals of the same cell field; (d) a reads place keeps its value, tied to a `reads_range(p, n)`
  `requires` atom with an `ensures` partner of the same field, amount and count: `forall s :: { post(s) } { pre(s) } offset_of(p) <= s && s <
  offset_of(p) + n ==> post(s) == pre(s)` under EXACTLY the conjunction of the two atoms' guards (none if neither has one), and for `reads(*p)` the
  ground form `post(offset_of(p)) == pre(offset_of(p))` under the same guards; one trigger set per application a fact relates.  Its quantified
  `assert` rows are `[PRIOR ==> ] (forall q<j> :: { G(q<j>), ... } ...)` over ghost applications with no heap read and no computed application, the
  prior's quantifiers conjuncts of their own (a guard `g ==> ` allowed) and none inside a body; the binders of the facts and of the prior's clauses
  are `s`, `s0`, ... (the ghost functions are named after their method and the Viper formal, `hvq_<method>__<formal>_<state>`: Viper names are program-wide);
* the Viper functions of the `pure` functions of decision 0062 item 12 (M4.5e1d): a top-level `function` whose name starts `pf_` is `pf_<name>__<id>`
  (the pattern is `PF_NAME`, one line), bodied, with exactly one `decreases` line (a measure, or empty for a function that does not apply itself;
  `_` and `*` stay refused by the termination rules); its `ensures` hold no `acc`, `perm`, `old`, `forperm`, `inhale` or `assume`, nor its body; every
  application of itself in its body begins a line (the position map is keyed by line); the only cycle among `pf_` functions is such a
  self-application (no mutual recursion, none through a `requires`, an `ensures` or a `decreases`); a user quantifier of item 11's shape stands in its
  `requires` and `ensures`; an application of a `pf_` function stands in a `pf_` function, a method's `requires`, `ensures`, `invariant` or `assert`
  (on the line of its keyword), never in a `__wf` method, a `decreases`, a prelude or other function or a method's statement, and its callee is a
  `pf_` function of the file; `HEAP_READ_RE` counts an application as a read of memory, so every position that must read none refuses it; the ghost
  functions `hva_<method>__<callee>_<pre|post>` of an `f__wf` method's domain have `Int`, `Bool` or `Ref` parameters and their callee's signature, and the
  `requires` over them are exactly the facts (i) the type range of an application (the callee's result tag `// cerastes:result <lo> <hi>` on its signature
  line, itself a standard C integer range; unguarded), (ii) the callee's `ensures` at the arguments under V, exactly the callee's `requires` that read
  no memory and its user quantifiers over the method's `hvq` ghosts at the arguments (a V without the quantified clause proves what the callee never
  promised), (iii) the keep fact under the guards of a `reads_range` atom and its `ensures` partner, the same block and the inclusion of every range atom
  of the callee at the arguments in that atom's interval (read from the callee's own atoms; none: refused); every `pf_` function has its `__wf` method;
  the prelude functions apply only prelude functions, in no cycle; the map rows of a function: each `requires` `not.wellformed` (`internal`), each
  `ensures` `postcondition.violated` (`postcondition`) and `not.wellformed` (`internal`), a `decreases` measure `termination.failed` (`termination`),
  each body line that begins an application of the function itself `termination.failed` (`termination`) and no other body line any entry.  What a
  `pf_` function's `requires` lines may be is decision 0062 item 6's form Min (`pf_requires_problems`); a non-`pf_`, non-prelude function applies only
  prelude functions (the owner's H');
* the Viper functions of the getters of record 0069 items 8 and 12 (Part B): a top-level `function` whose name starts `pg_` is `pg_<name>__<id>` (`PG_NAME`), bodied, with one EMPTY
  `decreases` line and no `ensures` (the result's range is the `// cerastes:result` tag, as for `pf_`); its `requires` are those of a `pf_` function (form Min) and, one per
  instance, `acc(P_<name>__<id>(x), wildcard)` with `P` a predicate declared in the file and `x` a distinct `Ref` formal of the function, no other `acc`, quantifier or `wildcard`; its body
  is the one line `unfolding acc(P(x), wildcard) in <value>` (the line begins with `unfolding`, so no binder precedes the instance) of one of its instances, the value without a permission,
  `wildcard`, `old`, quantifier, second `unfolding`, predicate name, application of a `pure` function or of a getter, and reading memory only through the leaves `x.v_<t>` or
  `loc(member(x, k), 0).v_<t>` that the predicate's own body states for the unfolded `x`; its `__wf` method exists and assumes, per instance, exactly the pure lines of the predicate's block
  atom at the argument (`lint_getters`; every captured name is looked up in the file, never trusted as text); `assert perm(P(a)) > none` (the framing row of an application) stands as
  a statement of a method with a body, with the map entry `assert.failed` (`permission`) and a declared predicate and a name of the method; an application of a getter stands where a
  `pf_` one does but in no `__wf` method, function or prelude function and never in an `invariant` or a `decreases` (`lint_pg_applications`); `HEAP_READ_RE` counts it as a read;
* an empty input set, and a MANIFEST that names a file which is not there.  The
  manifest is the set of files scripts/run_tests.py expects: its first line is
  `# run-id: <id>` (printed by the run), then one file per line.  Fewer files
  than it lists is a failure, so is an empty manifest, one without a run id,
  and a `.vpr` file that the manifest does not list (a stale file, or one from
  a partial run: the directory is cleared at the start of every run that
  selects a verify test).  With no MANIFEST and no
  `.vpr` file at all, the lint passes (`no emitted Viper to lint`) only when no
  verify test of the tree expects Viper (a `verified` or `error` test in C or
  C++): once one exists, an absent or empty `build/vpr` is a failure.

A comment is `//` to the end of the line.  The lexical gate (record 0067 item 15 (h)) refuses on the raw text any `\r`, any `/*` or `*/`, and a `"` or `@` on a
line that does not start with `//` after spaces and tabs: the lint and Silicon then read the same comments.  Exit status: 0 clean, 1 problems, 2 usage error.
"""

from __future__ import annotations

import argparse
import dataclasses
import re
import sys
from pathlib import Path
from typing import Callable

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_DIR = Path("build") / "vpr"
MANIFEST = rt.VPR_MANIFEST
MAP_SUFFIX = ".map"

# The categories a map entry may carry: the driver's (decision 0011 item 10)
# and `internal`, for the checks whose failure is a bug of the encoder and exit
# status 3 (the automatic range invariants of decision 0012 item 8).
MAP_CATEGORIES = frozenset(rt.DRIVER_CATEGORIES | {"internal"})
# The Viper error ids Silicon's messages map to (the table of scripts/run_tests.py).
# `application.precondition` is not one of them: the prelude's functions have no preconditions
# (encoding.md section 5), so no emitted check can produce it.
MAP_ERROR_IDS = frozenset(viper_id for _text, viper_id, _cat in rt._VIPER_ERRORS
                          if viper_id != "application.precondition")
# The second column of a map line is `<id>`, or `<id>[<reason>]` on a marked range row (decision 0059 item 7): the only
# reason the driver accepts on a marked row is `insufficient.permission`, and only `assert.failed` is marked.
MAP_REASONS = frozenset({"insufficient.permission"})
MAP_MARKED_ID = "assert.failed"
MAP_ID_RE = re.compile(r"^(?P<id>[A-Za-z][\w.]*)(?:\[(?P<reason>[^\[\]]*)\])?$")

INHALE_TAG_RE = re.compile(r"//\s*cerastes:inhale-ok\b[ \t]*(?P<reason>\S.*)?$")
TRUSTED_TAG_RE = re.compile(r"//\s*cerastes:trusted-contract\b[ \t]*(?P<reason>\S.*)?$")
DOMAIN_TAG_RE = re.compile(r"//\s*cerastes:domain-ok\b[ \t]*(?P<record>\S+)?")
AXIOM_TAG_RE = re.compile(r"//\s*cerastes:axiom-ok\b[ \t]*(?P<record>\S+)?")
DECISIONS_DIR = ROOT / "internal" / "decisions"
BLOCK_DOMAIN_RE = re.compile(r"^\s*domain\s+Block\s*\{")
AXIOM_DECL_RE = re.compile(r"^\s*axiom\s+(?P<name>[A-Za-z_$][\w$']*)\s*\{")
NEW_RE = re.compile(r"(?<![\w$'.])new\s*\(")
INHALE_WORD_RE = re.compile(r"\b(inhale|assume)\b")
# record 0067 item 15 (a), the G rule on `[A, B]`: an inhale-exhale assertion assumes `A` where the clause is assumed and exhales `B` where it is checked, so no `[` may stand in the code
# but the two the encoder writes: the label of `old[<label>](e)` and the `[r.f]` of a `forperm`
BRACKET_ALLOWED_RE = re.compile(r"\bold\[[A-Za-z_$][\w$']*\]|\bforperm\s+[\w$']+\s*:\s*Ref\s*\[[\w$']+\.[\w$']+\]")
# record 0069 item 12 amends the gate: the one more bracket is the predicate leak row's `forperm x: Ref [P_<name>__<id>(x)]`, and only on a line that is exactly that row
# (PRED_FORPERM_ROW_RE, below): nothing else on the line, an exemption of the shapes the row has
# record 0067 item 15 (h), the lexical gate (audits A5r and A5r2): `split_source` knows neither Viper's string literals (`@a("...")`, which may span lines and hold `//` or `/*`) nor
# Silicon's `/* */` pairing (`/*/`, `*/*`, a comment that spans lines) nor its newline (a line comment ends at `\n` only, a lone `\r` is no newline to it), so every divergence is a way
# to hide an `inhale` or an inhale-exhale `[A, B]` from the rules that read the code.  The encoder writes none of the three, so the gate refuses them on the RAW text of the file
# (read without newline translation, `read_raw`): (i) any `\r`; (ii) any `/*` or `*/`; (iii) a `"` or an `@` on a line that does not start with `//` after spaces and tabs.  A line is then
# either a whole `//` comment or code with an optional trailing `//` comment, for Silicon and for `split_source` alike.
STRING_OR_ANNOTATION_RE = re.compile(r'["@]')
# record 0067 item 15 (i), audit A5r3: Python's `\b` sees no boundary between a digit and a letter, Silicon's integer literal has no look-ahead (`0inhale false` is `0` then `inhale false`), so every
# `\b` keyword pattern (`inhale`, `assume`, the check words, `while`) misses a keyword glued to a number: a number token directly followed by an identifier-start character is refused (the encoder's
# names, `t__6x`, `v_a__0`, never start a token with a digit).  A top-level or in-body `define` is a macro that can rename a domain function (`define offset_of(p) (0)`): the token is refused.
DIGIT_GLUED_RE = re.compile(r"(?<![A-Za-z0-9_$'])[0-9]+[A-Za-z_$]")
DEFINE_WORD_RE = re.compile(r"(?<![\w$'])define(?![\w$'])")
CHECK_LINE_RE = re.compile(r"^\s*(assert|requires|ensures|invariant|decreases)\b")
CHECK_WORD_RE = re.compile(r"\b(assert|requires|ensures|invariant|decreases)\b")
DECREASES_LINE_RE = re.compile(r"^\s*decreases\b(?P<measure>.*)$")
WHILE_WORD_RE = re.compile(r"(?<![\w$'])while\b")
# What ends a `decreases` clause that runs over several lines: a line that opens a block (`{`, `}`), starts
# another clause, a statement or a declaration (a line that starts with anything else continues the clause).
CLAUSE_END_RE = re.compile(r"^\s*(?:[{}]|(?:assert|requires|ensures|invariant|decreases|while|var|label|goto|inhale|"
                           r"exhale|assume|fold|unfold|apply|package|else|method|function|predicate|domain|field|"
                           r"define|import|axiom|adt|type)(?![\w$']))")
# The Viper error ids a position-map entry may have, by the kind of the line it is
# for (encoding.md section 5): an `assert` is `assert.failed`; a call of a method is
# `call.precondition`; an `invariant` clause is `invariant.not.established` and
# `invariant.not.preserved` (two entries on one line); a method `requires` is
# `not.wellformed` (a failed precondition is reported at the call, never at the clause);
# a method `ensures` is `not.wellformed` and `postcondition.violated`; a `decreases` line with a measure
# is `termination.failed` (a loop's measure is where Silicon reports a loop that does not terminate), and a
# call may also be `termination.failed` (a recursive call whose measure does not decrease, decision 0013).
KIND_IDS = {
    "assert": {"assert.failed"},
    "requires": {"not.wellformed"},
    "ensures": {"not.wellformed", "postcondition.violated"},
    "invariant": {"invariant.not.established", "invariant.not.preserved"},
    "call": {"call.precondition", "termination.failed"},
    "decreases": {"termination.failed"},
}
TOKEN_RE = re.compile(r"[A-Za-z_$][\w$']*|\d+|::|:=|\S")
# Decision 0062 item 12: the Viper function of a `pure` function is `pf_<name>__<id>`.  The pattern of that name is written here and
# nowhere else (a change of the `<id>` rule is this line); `PF_ANY_RE` is every application of a name that starts `pf_`.
PF_NAME = r"pf_[A-Za-z_$][\w$']*__[0-9]+"
PF_NAME_RE = re.compile(rf"^{PF_NAME}$")
PF_APP_RE = re.compile(rf"(?<![\w$'.])(?P<name>{PF_NAME})\s*\(")
PF_ANY_RE = re.compile(r"(?<![\w$'.])(?P<name>pf_[\w$']*)\s*\(")
# Record 0069 items 8 and 12: the Viper function of a getter is `pg_<name>__<id>` (`pg_unf__<id>` for the direct form), a family of its own beside `pf_`; `PFG_NAME_RE` is either (the rules
# that read a function's head, its definition-check method, its result tag and its map rows are the same for both)
PG_NAME = r"pg_[A-Za-z_$][\w$']*__[0-9]+"
PG_NAME_RE = re.compile(rf"^{PG_NAME}$")
PG_ANY_RE = re.compile(r"(?<![\w$'.])(?P<name>pg_[\w$']*)\s*\(")
PFG_NAME_RE = re.compile(rf"^(?:{PF_NAME}|{PG_NAME})$")
TOP_KEYWORDS = ("method", "function", "predicate", "domain", "field", "define", "import")


# ---------------------------------------------------------------------------
# Reading Viper text
# ---------------------------------------------------------------------------

@dataclasses.dataclass
class Source:
    code: list[str]  # per line: the line without comments
    comments: list[str]  # per line: its `//` comment text ("" if none), with the `//`


def split_source(text: str) -> Source:
    """Split each line into code and `//` comment; block comments are blanked
    from the code (their text never counts as a tag)."""
    code: list[str] = []
    comments: list[str] = []
    in_block = False
    for raw in text.split("\n"):
        out = []
        comment = ""
        i = 0
        while i < len(raw):
            if in_block:
                j = raw.find("*/", i)
                if j < 0:
                    i = len(raw)
                else:
                    in_block = False
                    out.append(" ")
                    i = j + 2
                continue
            if raw.startswith("//", i):
                comment = raw[i:]
                break
            if raw.startswith("/*", i):
                in_block = True
                i += 2
                continue
            out.append(raw[i])
            i += 1
        code.append("".join(out))
        comments.append(comment)
    return Source(code, comments)


@dataclasses.dataclass
class Decl:
    kind: str
    name: str
    line: int  # 1-based line of the keyword
    has_body: bool = False
    body_line: int = 0  # 1-based line of the `{` that opens the body (0: none)
    end_line: int = 0  # 1-based last line of the declaration (set by declarations())


def declarations(src: Source) -> list[Decl]:
    """The top-level declarations, with whether each has a body."""
    tokens: list[tuple[str, int]] = []
    for lineno, line in enumerate(src.code, start=1):
        tokens += [(m.group(), lineno) for m in TOKEN_RE.finditer(line)]
    decls: list[Decl] = []
    depth = 0  # braces
    paren = 0
    i = 0
    n = len(tokens)
    trigger_end = -2  # index of the `}` that closed the last trigger set
    while i < n:
        text, lineno = tokens[i]
        prev = tokens[i - 1][0] if i else ""
        if text == "{":
            # a quantifier trigger set (`:: { f(x) }`, and the sets that follow it:
            # `{ f(x) } { g(x) }`), not a body: skip it
            if prev == "::" or i - 1 == trigger_end:
                level = 0
                while i < n:
                    if tokens[i][0] == "{":
                        level += 1
                    elif tokens[i][0] == "}":
                        level -= 1
                        if level == 0:
                            break
                    i += 1
                trigger_end = i
            else:
                if depth == 0 and paren == 0 and decls and not decls[-1].has_body:
                    decls[-1].has_body = True
                    decls[-1].body_line = lineno
                depth += 1
        elif text == "}":
            depth = max(0, depth - 1)
        elif text == "(":
            paren += 1
        elif text == ")":
            paren = max(0, paren - 1)
        elif depth == 0 and paren == 0 and text in TOP_KEYWORDS and prev != "::":
            name = tokens[i + 1][0] if i + 1 < n else ""
            decls.append(Decl(text, name, lineno))
        i += 1
    nlines = len(src.code)
    for k, d in enumerate(decls):
        d.end_line = decls[k + 1].line - 1 if k + 1 < len(decls) else nlines
    return decls


# ---------------------------------------------------------------------------
# Position maps (encoding.md section 5)
# ---------------------------------------------------------------------------

@dataclasses.dataclass(frozen=True)
class MapEntry:
    vpr_line: int
    error_id: str
    category: str
    file: str
    line: int
    column: int
    message: str
    note: str | None
    map_line: int  # line of the map file, for messages
    # a marked range row (decision 0059 item 7): the Silicon reason that is also this row's failure, written
    # `<id>[<reason>]` in the second column; "" for every other row
    expected_reason: str = ""


def parse_map(text: str, name: str) -> tuple[list[MapEntry], list[str]]:
    """The entries of a position map and the problems with its format: one line
    per check, tab-separated `vpr line, viper error id, category, file, line,
    column, message [, note]`; the id of a marked range row is `assert.failed[insufficient.permission]`
    (decision 0059 item 7), read as the id and its expected reason."""
    entries: list[MapEntry] = []
    problems: list[str] = []
    for lineno, raw in enumerate(text.split("\n"), start=1):
        if not raw.strip():
            continue

        def bad(why: str) -> None:
            problems.append(f"{name}:{lineno}: {why}")
        fields = raw.split("\t")
        if len(fields) not in (7, 8):
            bad(f"a position map line has 7 or 8 tab-separated fields, found {len(fields)}")
            continue
        try:
            vpr_line, line, column = int(fields[0]), int(fields[4]), int(fields[5])
        except ValueError:
            bad("the Viper line, line and column of a map entry must be integers")
            continue
        if vpr_line < 1 or line < 1 or column < 1:
            bad("the Viper line, line and column of a map entry start at 1")
            continue
        idm = MAP_ID_RE.match(fields[1])
        if idm is None or idm.group("id") not in MAP_ERROR_IDS:
            bad(f"unknown Viper error id `{fields[1]}`")
            continue
        error_id, reason = idm.group("id"), idm.group("reason")
        if reason is not None:
            if reason not in MAP_REASONS:
                bad(f"unknown expected reason `[{reason}]` (known: " + ", ".join(sorted(MAP_REASONS)) + "; decision 0059 item 7)")
                continue
            if error_id != MAP_MARKED_ID:
                bad(f"an expected reason is only on `{MAP_MARKED_ID}`, found `{fields[1]}` (decision 0059 item 7)")
                continue
        if fields[2] not in MAP_CATEGORIES:
            bad(f"unknown category `{fields[2]}` (known: "
                + ", ".join(sorted(MAP_CATEGORIES)) + ")")
            continue
        if not fields[3].strip() or not fields[6].strip():
            bad("a map entry needs a file and a message")
            continue
        if len(fields) == 8 and not fields[7].strip():
            bad("an empty note field")
            continue
        entries.append(MapEntry(vpr_line, error_id, fields[2], fields[3], line, column,
                                fields[6], fields[7] if len(fields) == 8 else None, lineno, reason or ""))
    return entries, problems


# ---------------------------------------------------------------------------
# One .vpr file
# ---------------------------------------------------------------------------

class CallStatement:
    """`match(line)`: the line is exactly one call statement, `name(args)` or
    `targets := name(args)`, with the call's parentheses closing at the end of the
    line (so `p := h(); p := h()` is not one)."""

    PREFIX = re.compile(r"^\s*(?:[A-Za-z_$][\w$']*(?:\s*,\s*[A-Za-z_$][\w$']*)*\s*:=\s*)?"
                        r"(?P<name>[A-Za-z_$][\w$']*)\s*\(")

    def match(self, code: str):
        m = self.PREFIX.match(code)
        if m is None:
            return None
        depth = 1
        i = m.end()
        while i < len(code) and depth:
            depth += (code[i] == "(") - (code[i] == ")")
            i += 1
        return m if depth == 0 and code[i:].strip() in ("", ";") else None


def decreases_measures(src: Source) -> dict[int, str]:
    """The measure of every `decreases` clause, by the line of its keyword: the text after the keyword,
    and the lines that follow while they do not start a block, another clause, a statement or a
    declaration (`CLAUSE_END_RE`), so that a clause written over several lines (`decreases` on one line and
    `*` or `if c` on the next) is read whole.  Blank lines (and comments) inside a clause are skipped."""
    out: dict[int, str] = {}
    for lineno, code in enumerate(src.code, start=1):
        m = DECREASES_LINE_RE.match(code)
        if not m:
            continue
        parts = [m.group("measure")]
        for more in src.code[lineno:]:
            if more.strip() and CLAUSE_END_RE.match(more):
                break
            parts.append(more)
        out[lineno] = " ".join(" ".join(parts).split())
    return out


BIT_FUNCTION_RE = re.compile(r"^c_(?P<u>u?)(?P<op>and|or|xor)_(?P<width>32|64|128)$")


# The mask functions of `^` (decision 0027 item 3 as revised): `c_[u]xor_mask_N_k(a)` is a ^ (2^k - 1) and
# `c_[u]xor_cmask_N_k(a)` is a ^ ~(2^k - 1); their bodies are remainder forms, their one `ensures` is a range implication.
# Exactly what `parse_xor_mask_fn` (src/viper/prelude.cpp) reads, tightened: k is a decimal without leading zeros, with
# `0 <= k <= N` for the unsigned functions and `0 <= k <= N - 1` for the signed ones (a signed `2^N` is not a value of the type).
XOR_MASK_FUNCTION_RE = re.compile(r"^c_(?P<u>u?)xor_(?P<c>c?)mask_(?P<width>32|64|128)_(?P<k>0|[1-9][0-9]{0,2})$")


def xor_mask_function_ok(name: str) -> bool:
    m = XOR_MASK_FUNCTION_RE.match(name)
    return m is not None and int(m.group("k")) <= int(m.group("width")) - (0 if m.group("u") else 1)


def bit_range_ensures_lines(src: Source, decls: list[Decl]) -> set[int]:
    """The lines of the range postconditions that a bitwise prelude function may carry without a position map
    entry (decision 0012 item 11, amended for 0023): in `function c_[u]<op>_<N>(a: Int, b: Int): Int` the single
    header line `ensures <lo> <= result && result <= <hi>`, where `[lo, hi]` is the range of the computed type
    (`(-2^(N-1)) .. 2^(N-1)-1` for the signed functions, `0 .. 2^N-1` for the unsigned ones).  Any other
    `ensures` line, and a second one in the same function, is not exempt."""
    out: set[int] = set()
    for d in decls:
        if d.kind == "function" and d.has_body and xor_mask_function_ok(d.name):
            out |= xor_mask_range_ensures_line(src, d)
            continue
        m = BIT_FUNCTION_RE.match(d.name) if d.kind == "function" else None
        if m is None or not d.has_body:
            continue
        head = " ".join(src.code[d.line - 1].split())
        if not re.fullmatch(r"function " + re.escape(d.name) + r"\(a: Int, b: Int\): Int", head):
            continue
        width = int(m.group("width"))
        lo, hi = (0, 2 ** width - 1) if m.group("u") else (-2 ** (width - 1), 2 ** (width - 1) - 1)
        want = f"ensures {'(' + str(lo) + ')' if lo < 0 else lo} <= result && result <= {hi}"
        lines = [n for n in range(d.line + 1, d.body_line) if src.code[n - 1].strip().startswith("ensures")]
        if len(lines) == 1 and " ".join(src.code[lines[0] - 1].split()) == want:
            out.add(lines[0])
    return out


def xor_mask_range_ensures_line(src: Source, d: Decl) -> set[int]:
    """The single range postcondition of `function c_[u]xor_[c]mask_N_k(a: Int): Int`, exactly
    `ensures (LO <= a && a <= HI) ==> (LO <= result && result <= HI)` with `[LO, HI]` the range of the N-bit type
    (`LO` in parentheses when negative); empty when the header, the line or the count of `ensures` lines differs."""
    m = XOR_MASK_FUNCTION_RE.match(d.name)
    head = " ".join(src.code[d.line - 1].split())
    if m is None or not xor_mask_function_ok(d.name) or head != f"function {d.name}(a: Int): Int":
        return set()
    width = int(m.group("width"))
    lo, hi = (0, 2 ** width - 1) if m.group("u") else (-2 ** (width - 1), 2 ** (width - 1) - 1)
    lo_text = f"({lo})" if lo < 0 else str(lo)
    want = f"ensures ({lo_text} <= a && a <= {hi}) ==> ({lo_text} <= result && result <= {hi})"
    lines = [n for n in range(d.line + 1, d.body_line) if src.code[n - 1].strip().startswith("ensures")]
    if len(lines) == 1 and " ".join(src.code[lines[0] - 1].split()) == want:
        return {lines[0]}
    return set()


# The prelude functions whose bodies use Viper's `%` and `\` (src/viper/prelude.cpp), by operator.  `%`: `c_urem` guards
# `a >= 0 && b > 0` and `c_rem` calls it with the absolute values.  `\`: `c_div` and `c_udiv` divide by the variable `b`
# in the same guarded way, `c_shr` by `c_pow2(n)`.  The bitwise functions `c_[u]<and|or|xor>_<N>` also use `\`, but only
# with a power-of-two literal (`a \ 2`, `a \ 2^64`), so they need no exemption and are held to the rule.
DIVISION_PRELUDE = {"%": frozenset({"c_rem", "c_urem"}), "\\": frozenset({"c_div", "c_udiv", "c_shr"})}
DIVISOR_RE = re.compile(r"\s*(?P<lit>[0-9]+)(?![\w.$'])")
DIVISION_WHAT = {
    "%": "Viper's Euclidean remainder and is emitted only by a constant mask (`a % 2^k`)",
    "\\": "Viper's floor division and is emitted only by a bit function or a constant mask (`2^k * (a \\ 2^k)`)",
}


def lint_remainders(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0026 item 7: Viper's `%` and `\\` are the Euclidean remainder and the floor division (a remainder in
    `[0, divisor)` for a positive divisor), C's `%` and `/` truncate, and the two must never be confused: C's go
    through `c_rem`/`c_urem` and `c_div`/`c_udiv`.  The emitted ones outside those prelude bodies are the constant-mask
    rewrite (`a % 2^k`, `2^k * (a \\ 2^k)`) and the bit functions' `\\ 2^j`, whose divisor is a power of two.  So outside the
    bodies of the prelude functions that use the operator (`DIVISION_PRELUDE`, by name), every `%` and `\\` must be
    followed by a plain decimal literal 2^k (k >= 0, no sign, no parentheses, no leading zeros); anything the rule
    cannot read as that fails."""
    exempt: dict[str, set[int]] = {op: set() for op in DIVISION_PRELUDE}
    for d in decls:
        if d.kind == "function" and d.has_body:
            for op, names in DIVISION_PRELUDE.items():
                if d.name in names:
                    exempt[op].update(range(d.body_line, d.end_line + 1))
    for lineno, code in enumerate(src.code, start=1):
        for m in re.finditer(r"[%\\]", code):
            op = m.group()
            if lineno in exempt[op]:
                continue
            names = " and ".join(f"`{n}`" for n in sorted(DIVISION_PRELUDE[op]))
            d = DIVISOR_RE.match(code, m.end())
            if d is None:
                add(lineno, f"a `{op}` whose divisor is not a decimal literal: outside the prelude's {names}, "
                            f"`{op}` is {DIVISION_WHAT[op]}, with a power of two as divisor (decision 0026 item 7)")
                continue
            lit = d.group("lit")
            n = int(lit)
            if (len(lit) > 1 and lit[0] == "0") or n < 1 or n & (n - 1):
                add(lineno, f"a `{op}` with the divisor `{lit}`: outside the prelude's {names}, the divisor of "
                            f"`{op}` must be a power of two, 1 or more, written as a decimal literal "
                            "(decision 0026 item 7)")


def tag_above(src: Source, line: int, tag_re: re.Pattern):
    """The match of `tag_re` in the run of comment-only lines directly above `line` (1-based), or None.
    A blank line or a line with code ends the run."""
    i = line - 2
    while i >= 0 and not src.code[i].strip() and src.comments[i]:
        if m := tag_re.search(src.comments[i]):
            return m
        i -= 1
    return None


def record_exists(record: str | None) -> bool:
    """Whether `record` is a number NNNN with a decision record internal/decisions/NNNN-*.md."""
    if record is None or not re.fullmatch(r"[0-9]{4}", record):
        return False
    return any(DECISIONS_DIR.glob(f"{record}-*.md"))


def block_close_line(src: Source, d: Decl) -> int:
    """The line of the `}` that closes the body of `d` (the last line of the file if it never closes)."""
    depth = 0
    for lineno in range(d.body_line or d.line, len(src.code) + 1):
        for ch in src.code[lineno - 1]:
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    return lineno
    return len(src.code)


# The memory model's domain and axioms, exactly (decision 0028 item 2, records 0033-0036): the domain is tagged
# `domain-ok 0028`, each of the four axioms has its own record and this text (whitespace-normalized).  Anything else
# in the domain's axioms is refused, a fifth axiom and an altered body included.
DOMAIN_RECORD = "0028"
BLOCK_AXIOMS: dict[str, tuple[str, str]] = {
    "loc_inv": ("0033", "axiom loc_inv { forall b: Block, i: Int :: { loc(b, i) } "
                        "block_of(loc(b, i)) == b && offset_of(loc(b, i)) == i }"),
    "loc_nonnull": ("0034", "axiom loc_nonnull { forall b: Block, i: Int :: { loc(b, i) } loc(b, i) != null }"),
    "member_inv": ("0035", "axiom member_inv { forall r: Ref, k: Int :: { member(r, k) } "
                           "parent_of(member(r, k)) == r && index_of(member(r, k)) == k }"),
    "member_lv": ("0036", "axiom member_lv { forall r: Ref, k: Int :: { lvloc(member(r, k)) } "
                          "lvloc(member(r, k)) == lvloc(block_of(r)) }"),
}


def lint_domain(src: Source, d: Decl, add: Callable[[int, str], None]) -> bool:
    """Whether the `domain` at `d` is the memory model's: named `Block`, with a body and with
    `// cerastes:domain-ok 0028` directly above (the record exists).  A tag that names another record
    is reported here (and the domain is then refused with it)."""
    if d.name != "Block" or not d.has_body or not BLOCK_DOMAIN_RE.match(src.code[d.line - 1]):
        return False
    tag = tag_above(src, d.line, DOMAIN_TAG_RE)
    if tag is None:
        return False
    if tag.group("record") != DOMAIN_RECORD or not record_exists(DOMAIN_RECORD):
        add(d.line, f"`// cerastes:domain-ok {tag.group('record') or ''}` must name decision {DOMAIN_RECORD} "
                    "(internal/decisions/0028-*.md must exist)")
        return False
    return True


def axiom_text(src: Source, lineno: int) -> str:
    """The text of the axiom that starts at `lineno`, up to its closing brace, whitespace-normalized."""
    depth = 0
    parts: list[str] = []
    for ln in range(lineno, len(src.code) + 1):
        parts.append(src.code[ln - 1])
        depth += src.code[ln - 1].count("{") - src.code[ln - 1].count("}")
        if depth <= 0:
            break
    return " ".join(" ".join(parts).split())


def tagged_axiom_lines(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> set[int]:
    """The lines of the axioms that are accepted: inside an accepted `domain Block`, exactly the four of
    `BLOCK_AXIOMS`, each once, each with its record in `// cerastes:axiom-ok <record>` directly above (the record
    exists) and its exact text.  A missing one is reported at the domain."""
    ok: set[int] = set()
    for d in decls:
        if d.kind != "domain" or not lint_domain(src, d, lambda _l, _w: None):
            continue
        seen: set[str] = set()
        for lineno in range(d.line + 1, block_close_line(src, d) + 1):
            m = AXIOM_DECL_RE.match(src.code[lineno - 1])
            if not m:
                continue
            name = m.group("name")
            if name not in BLOCK_AXIOMS:
                add(lineno, f"`axiom {name}` is not one of the memory model's four axioms "
                            f"({', '.join(BLOCK_AXIOMS)}; decision 0028 item 2)")
                continue
            record, text = BLOCK_AXIOMS[name]
            if name in seen:
                add(lineno, f"`axiom {name}` twice in the domain")
                continue
            seen.add(name)
            tag = tag_above(src, lineno, AXIOM_TAG_RE)
            if tag is None:
                continue  # the generic refusal of an untagged axiom reports it
            if tag.group("record") != record or not record_exists(record):
                add(lineno, f"`// cerastes:axiom-ok {tag.group('record') or ''}` must name decision {record} for "
                            f"`axiom {name}` (internal/decisions/{record}-*.md must exist)")
                continue
            if axiom_text(src, lineno) != text:
                add(lineno, f"`axiom {name}` is not the text of decision {record}: `{text}`")
                continue
            ok.add(lineno)
        for name in BLOCK_AXIOMS:
            if name not in seen:
                add(d.line, f"`domain Block` lacks `axiom {name}` (decision {BLOCK_AXIOMS[name][0]}): the emitter "
                            "writes all four")
    return ok


# The trusted allocation of an address-taken local of type `<t>` (decision 0032 item 4), exactly as the emitter prints it: any method named
# `alloc_<t>` has this header and these two postconditions (whitespace-normalized), `decreases _` and nothing else.
ALLOC_PREFIX = "alloc_"
ALLOC_SUFFIX_RE = re.compile(r"^[A-Za-z0-9_]+$")


def alloc_contract(suffix: str) -> list[str]:
    return [
        f"method alloc_{suffix}() returns (r: Ref)",
        "ensures ((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == 1)",
        f"ensures ((((lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(r.v_{suffix})) && acc(r.d_{suffix})) && "
        f"(!r.d_{suffix})) && acc(lvloc(block_of(r)).lv)",
        "decreases _",
    ]


STRUCT_ALLOC_RE = re.compile(r"^struct_[0-9]+_[A-Za-z0-9_]+$")
FIELD_ANY_RE = re.compile(r"^\s*field\s+(?P<kind>[vd])_(?P<suffix>[A-Za-z0-9_$']+)\s*:")
_STRUCT_INDEX = r"(?:0|[1-9][0-9]*)"
_CHAIN_LOC_RE = re.compile(rf"^loc\(member\((?P<inner>.*),(?P<k>{_STRUCT_INDEX})\),0\)$")
_MEMBER_RE = re.compile(rf"^member\((?P<inner>.*),(?P<k>{_STRUCT_INDEX})\)$")


def parse_struct_chain(text: str, root: str = "r") -> tuple[int, ...] | None:
    """`root` (`r` for an allocation, the pointer's value for a `WF_S`) is (); `loc(member(<chain>, k), 0)` is the chain's tuple plus k,
    with a non-negative literal k and nothing else inside (no `block_of`, `parent_of`, other offset or arithmetic): the grammar of
    decision 0043 item 13."""
    if text == root:
        return ()
    m = _CHAIN_LOC_RE.match(text)
    if not m:
        return None
    inner = parse_struct_chain(m.group("inner"), root)
    return None if inner is None else inner + (int(m.group("k")),)


def parse_struct_member(text: str, root: str = "r") -> tuple[int, ...] | None:
    """`member(<chain>, k)` as the tuple of the chain plus k."""
    m = _MEMBER_RE.match(text)
    if not m:
        return None
    inner = parse_struct_chain(m.group("inner"), root)
    return None if inner is None else inner + (int(m.group("k")),)


def struct_wf_lens_problem(parts: list[str], root: str, counts: dict[tuple[int, ...], int] | None = None,
                           scalar_counts: dict[tuple[int, ...], int] | None = None) -> str | None:
    """The guarded conjunct of `WF_S(v)` in a `program_start` row (decision 0043 item 8): under `v != null && offset_of(v) < len(block_of(v))`
    only `len(member(<chain>, k)) == 1` with a literal k, each member block once, a member of a member only inside a nested struct member,
    and the slot facts `A != B` exactly for the pairs of the root or a nested slot A and a nested slot B below it, chains rooted at the value.
    An array member of the structure states its count instead (decision 0063 items 3 and 15): `len(member(<chain>, k)) == N` with the `N` of
    `counts` (the array members of the allocation `alloc_struct_<n>_<tag>` of that structure, by member key); a count other than 1 for a
    member the allocation does not state as an array is refused.  `scalar_counts` (decision 0064 items 3 and 12, slice 4: the guarded facts of a pointer to a structure that has a matrix member or a member
    array of structures AND a direct array member of scalars, `struct U { int a; int m[2][2]; int b[2]; int c; }`): for a member `counts` does not tie, the count the unit's own allocation states for that
    member's array of scalars (`_SCALAR_ARRAY_COUNTS`) is admitted besides 1, never another count.  Returns the reason, or None."""
    members: list[tuple[int, ...]] = []
    facts: list[tuple[tuple[int, ...], tuple[int, ...]]] = []
    for part in parts:
        if "!=" in part:
            a, _, b = part.partition("!=")
            ca, cb = parse_struct_chain(a, root), parse_struct_chain(b, root)
            if ca is None or cb is None:
                return f"the slot fact `{part}` is not between canonical chains rooted at the value"
            facts.append((ca, cb))
            continue
        m = re.fullmatch(r"len\((?P<m>.*)\)==(?P<n>[0-9]+)", part)
        key = parse_struct_member(m.group("m"), root) if m else None
        if key is None or (int(m.group("n")) != (counts or {}).get(key, 1)
                           and not (key not in (counts or {}) and (scalar_counts or {}).get(key) == int(m.group("n")))):
            if key is not None and key in (counts or {}):
                return (f"`{part}`: the allocation of the structure states `{(counts or {})[key]}` elements for the array member {key} "
                        "(decision 0063 item 15: the count of the allocation)")
            return f"`{part}` is not `len(member(<chain>, <literal>)) == 1` or a slot fact"
        if key in members:
            return f"the member block {key} twice"
        members.append(key)
    mset = set(members)
    if not mset:
        return "no member block"
    for key in mset:
        if key[:-1] and key[:-1] not in mset:
            return f"the member block {key} is not inside a nested struct member"
    structs = {k for k in mset if any(o[:-1] == k for o in mset)}
    expected = {(a, b) for b in structs for a in {()} | structs if len(b) > len(a) and b[:len(a)] == a}
    if len(facts) != len(set(facts)):
        return "a slot fact twice"
    if set(facts) != expected:
        return "the slot facts are not exactly the pairs of the root or a nested slot and a nested slot below it"
    return None


def aggregate_member_rows(middle: list[str], at: int, q1: dict[str, str], key: tuple[int, ...], n: int, declared: dict[str, set[str]]):
    """The rows of an array member whose elements are structures in `alloc_struct_<n>_<tag>` (decision 0064 items 3 and 17), `q1` being the length-facts row
    already read (clause `at - 1`): over `member(X, k)`'s slots `0 <= j && j < n`, `len(member(<chain>, i)) == 1` for each member block of the element (a nested
    structure's own facts inside it); then, for each leaf of the element in declaration order, the quantified rows `acc(C.v_t)`, `acc(C.d_t)`, `!C.d_t` with
    `C` the leaf receiver `loc(member(<chain>, i), 0)` rooted at the slot as the trigger.  Returns (the next clause, [(leaf, field suffix)]) or the reason."""
    if parse_struct_member(q1["b"]) != key:
        return f"the array member {key}: the length facts of its elements are over another block than the one `len(...) == {n}` states"
    if q1["lo"] != "0" or q1["hi"] != str(n):
        return f"the array member {key}: the length facts of its elements are not over `0 <= j && j < {n}`"
    slot = f"loc({q1['b']},{q1['k']})"
    arr: dict[tuple[int, ...], int] = {}
    keys, why = range_lens_members(q1["cons"], slot, arrays_out=arr)
    if why is not None or keys is None:
        return f"the array member {key}: the length facts of its elements: {why}"
    out: list[tuple[tuple[int, ...], str]] = []
    for leaf in element_leaves(keys):
        if leaf in arr:
            # an ARRAY LEAF of scalars of the element (decision 0064 items 3, 6 and 17): its three rows have two bound variables, over the element's own count n and the leaf's own count M
            # (the `len(...) == M` of the length facts above), in this order, over the cell `loc(member(<slot>, a), j)`
            cols = arr[leaf]
            cell = leaf_receiver(f"loc({q1['b']},#0)", leaf, "#1")
            shown = leaf_receiver(f"loc({q1['b']},k)", leaf, "j")
            suffix = ""
            for off, (what, body) in enumerate((("the value permission", "acc({c}.v_{t})"), ("the flag permission", "acc({c}.d_{t})"), ("`!flag`", "(!{c}.d_{t})"))):
                if at >= len(middle):
                    return f"the array member {key}: the array leaf {leaf} of its elements is not followed by {what} of its cells"
                raw = middle[at][len("ensures "):]
                at += 1
                why, renamed = canonical_binders(raw)
                if why is not None:
                    return f"the array member {key}: `{' '.join(raw.split())}`: {why}"
                if off == 0:
                    mv = re.fullmatch(rf"forall#0:Int,#1:Int::\{{{re.escape(norm_viper(cell))}\}}.*==>acc\({re.escape(norm_viper(cell))}\.v_(?P<t>[\w$']+)\)", norm_viper(renamed))
                    if mv is None:
                        return (f"the array member {key}: the first row of the array leaf {leaf} of its elements is not `acc(<cell>.v_t)` of the cell "
                                f"`{shown}` with two bound variables")
                    suffix = mv.group("t")
                want = f"forall #0: Int, #1: Int :: {{ {cell} }} (((0 <= #0) && (#0 < {n})) && ((0 <= #1) && (#1 < {cols}))) ==> " + body.format(c=cell, t=suffix)
                if norm_viper(renamed) != norm_viper(want):
                    return (f"the array member {key}: {what} of the array leaf {leaf} of its elements is not `forall k, j :: {{ {shown} }} "
                            f"0 <= k && k < {n} && 0 <= j && j < {cols} ==> {body.format(c='<that cell>', t='T')}` (the element's own count and the leaf's own count)")
            if suffix not in declared["v"] or suffix not in declared["d"]:
                return f"the field suffix `{suffix}` is not declared (`field v_{suffix}` and `field d_{suffix}`)"
            out.append((leaf, suffix))
            continue
        cell = leaf_receiver(slot, leaf)
        suffix = ""
        for off, (what, shape) in enumerate((("acc({c}.v_{t})", r"acc\({c}\.v_(?P<t>[\w$']+)\)"), ("acc({c}.d_{t})", r"acc\({c}\.d_(?P<t>[\w$']+)\)"),
                                             ("!{c}.d_{t}", r"!{c}\.d_(?P<t>[\w$']+)"))):
            if at >= len(middle):
                return f"the array member {key}: the leaf {leaf} of its elements is not followed by its three quantified permissions (value, flag, `!flag`)"
            q = parse_slot_row(middle[at][len("ensures "):])
            at += 1
            if q is None or q["trig"] != cell or q["lo"] != "0" or q["hi"] != str(n) or q["k"] != q1["k"]:
                return (f"the array member {key}: a quantified row of the leaf {leaf} is not `forall j :: {{ {cell} }} 0 <= j && j < {n} ==> "
                        f"{what.format(c=cell, t='T')}` (value permission, flag permission, `!flag`, in this order)")
            cm = re.fullmatch(shape.format(c=re.escape(cell)), q["cons"])
            if cm is None or (off and cm.group("t") != suffix):
                return f"the array member {key}: a quantified row of the leaf {leaf} is not `{what.format(c=cell, t='T')}` of one field suffix"
            suffix = cm.group("t")
        if suffix not in declared["v"] or suffix not in declared["d"]:
            return f"the field suffix `{suffix}` is not declared (`field v_{suffix}` and `field d_{suffix}`)"
        out.append((leaf, suffix))
    return at, out, arr


def matrix_member_rows(middle: list[str], at: int, q1: dict[str, str], key: tuple[int, ...], n: int, declared: dict[str, set[str]]):
    """The rows of a MATRIX member `T m[N][M]` in `alloc_struct_<n>_<tag>` (decision 0064 items 3, 9 and 17, Part E slice 3b), `q1` being the length-facts row already read (clause
    `at - 1`): the member block `B = member(X, k)` has `len(B) == N` (the caller read it) and `forall k :: { loc(B, k) } 0 <= k && k < N ==> len(member(loc(B, k), 0)) == M` (`q1`, over the
    member's OWN count and a literal M >= 1); then the three quantified rows over the cell `loc(member(loc(B, k), 0), j)` with TWO bound variables over `0 <= k < N` and `0 <= j < M` (the
    member's own counts, not any others), in this order: `acc(C.v_t)`, `acc(C.d_t)`, `!C.d_t`, one declared field suffix t.  Returns (the next clause, the field suffix) or the reason."""
    block = q1["b"]
    if parse_struct_member(block) != key:
        return f"the matrix member {key}: the length facts of its rows are over another block than the one `len(...) == {n}` states"
    if q1["lo"] != "0" or q1["hi"] != str(n):
        return f"the matrix member {key}: the length facts of its rows are not over `0 <= k && k < {n}`"
    lm = re.fullmatch(rf"len\(member\(loc\({re.escape(block)},{re.escape(q1['k'])}\),0\)\)==(?P<m>[1-9][0-9]*)", q1["cons"])
    if lm is None:
        return f"the matrix member {key}: the length facts of its rows are not `len(member(loc(member(X, k), k), 0)) == M` with a literal M >= 1"
    cols = int(lm.group("m"))
    cell = f"loc(member(loc({block}, #0), 0), #1)"
    suffix = ""
    for off, (what, body) in enumerate((("the value permission", "acc({c}.v_{t})"), ("the flag permission", "acc({c}.d_{t})"), ("`!flag`", "(!{c}.d_{t})"))):
        if at + off >= len(middle):
            return f"the matrix member {key} is not followed by {what} of its cells"
        raw = middle[at + off][len("ensures "):]
        why, renamed = canonical_binders(raw)
        if why is not None:
            return f"the matrix member {key}: `{' '.join(raw.split())}`: {why}"
        if off == 0:
            mv = re.fullmatch(rf"forall#0:Int,#1:Int::\{{{re.escape(norm_viper(cell))}\}}.*==>acc\({re.escape(norm_viper(cell))}\.v_(?P<t>[\w$']+)\)", norm_viper(renamed))
            if mv is None:
                return f"the matrix member {key}: its first row is not `acc(<cell>.v_t)` of the cell `loc(member(loc({block}, k), 0), j)` with two bound variables"
            suffix = mv.group("t")
            if suffix not in declared["v"] or suffix not in declared["d"]:
                return f"the field suffix `{suffix}` is not declared (`field v_{suffix}` and `field d_{suffix}`)"
        want = f"forall #0: Int, #1: Int :: {{ {cell} }} (((0 <= #0) && (#0 < {n})) && ((0 <= #1) && (#1 < {cols}))) ==> " + body.format(c=cell, t=suffix)
        if norm_viper(renamed) != norm_viper(want):
            return (f"the matrix member {key}: {what} of its cells is not `forall k, j :: {{ loc(member(loc({block}, k), 0), j) }} 0 <= k && k < {n} && 0 <= j && j < {cols} ==> "
                    f"{body.format(c='loc(member(loc(' + block + ', k), 0), j)', t='T')}` (the member's own counts)")
    return at + 3, suffix


def struct_allocation_problem(src: Source, d: Decl, suffix: str, shape_out: dict | None = None) -> str | None:
    """Decision 0043 items 4 and 13: the trusted allocation `alloc_struct_<n>_<tag>` is pinned by its shape: bodyless, the header
    and `decreases _`; first the root facts of `alloc_<t>`; then clauses in which each member block has `len(member(X, k)) == 1`,
    each leaf exactly `acc(L.v_t) && acc(L.d_t) && !L.d_t` with `L = loc(member(X, k), 0)` and one declared suffix `t`, a nested struct
    member nothing else (its slot is the X of the clauses that follow), and the slot facts `A != B` of item 4, exactly the pairs
    (A, B) with B a nested slot and A the root or a nested slot whose chain B's chain strictly extends; last the liveness clause
    with exactly one `lv` permission on the literal `lvloc(block_of(r))`; every chain in the canonical grammar rooted at `r`, every
    member block and every (receiver, field) once; nothing else.  `shape_out` (a dict the caller owns) receives, when the allocation is read to its end, `elem_arrays`: {(the key of an array member of
    structures, the key of an ARRAY LEAF of its elements): (the member's count N, the leaf's count M, the leaf's field suffix)} and `elem_leaves`: {the key of such a member: (N, {leaf: (its cell count, 1 for a
    cell leaf; its field suffix)} of EVERY leaf of the element)} (decision 0064 items 3, 6 and 17).  Returns the reason, or None."""
    if d.has_body:
        return "it has a body"
    lines = [" ".join(src.code[n - 1].split()) for n in range(d.line, d.end_line + 1) if src.code[n - 1].strip()]
    if len(lines) < 5 or lines[0] != f"method alloc_{suffix}() returns (r: Ref)" or lines[-1] != "decreases _":
        return "its header, `decreases _` or the number of clauses is not the emitter's"
    body = lines[1:-1]
    if not all(l.startswith("ensures ") for l in body):
        return "it has a clause that is not an `ensures`"
    root_text = alloc_contract("x")[1]
    if norm_viper(body[0][len("ensures "):]) != norm_viper(root_text[len("ensures "):]):
        return "its first `ensures` is not the root facts of `alloc_<t>`"
    live = norm_viper("lvloc(block_of(r)) == loc(block_of(r), -2) && acc(lvloc(block_of(r)).lv)")
    if norm_viper(body[-1][len("ensures "):]) != live:
        return "its last `ensures` is not exactly the liveness token (one `lv` permission on `lvloc(block_of(r))`)"
    declared = {"v": set(), "d": set()}
    for line in src.code:
        m = FIELD_ANY_RE.match(line)
        if m:
            declared[m.group("kind")].add(m.group("suffix"))
    members: set[tuple[int, ...]] = set()
    structs: set[tuple[int, ...]] = set()  # member blocks with no leaf: their slot is the next chain
    leaves: set[tuple[tuple[int, ...], str]] = set()
    facts: list[tuple[tuple[int, ...], tuple[int, ...]]] = []
    middle = body[1:-1]
    if not any("len(" in c for c in middle):
        return "it states no member block"
    arrays: set[tuple[int, ...]] = set()  # member blocks that are array members (decision 0063 item 6)
    at = 0
    while at < len(middle):
        clause = middle[at]
        at += 1
        standalone = re.fullmatch(r"len\((?P<m>member\(.*\))\)==(?P<n>[0-9]+)", norm_viper(clause[len("ensures "):]))
        if standalone is not None and (int(standalone.group("n")) != 1 or (at < len(middle) and middle[at].startswith("ensures forall"))):
            # an array member (decision 0063 items 6 and 15): `len(member(X, k)) == N` and then its three quantifiers, in this order, each
            # over the block `member(X, k)` with the trigger `{ loc(member(X, k), j) }` and the range `0 <= j && j < N`
            key = parse_struct_member(standalone.group("m"))
            n = int(standalone.group("n"))
            if key is None:
                return f"`{clause}` is not `len(member(<chain>, <literal>)) == N`"
            if n < 1:
                return f"the array member {key} has the count {n}"
            if key in members:
                return f"the member block {key} twice"
            if key[:-1] and key[:-1] not in structs:
                return f"the member block {key} is not inside a nested struct member"
            if at + 3 > len(middle):
                return f"the array member {key} is not followed by its three quantified permissions (value, flag, `!flag`)"
            members.add(key)
            arrays.add(key)
            if at < len(middle) and (q1 := parse_block_row(middle[at][len("ensures "):])) is not None and "len(member(" in q1["cons"]:
                # an array member whose elements are structures (decision 0064 items 3 and 17): the length facts of the slots, then per leaf of the
                # element the three quantified rows over the leaf receiver, in this order, each leaf once
                at += 1
                mlm = re.fullmatch(rf"len\(member\(loc\({re.escape(q1['b'])},{re.escape(q1['k'])}\),0\)\)==(?P<m>[1-9][0-9]*)", q1["cons"])
                if mlm is not None and (mlm.group("m") != "1" or (at < len(middle) and (bm := _BINDER_LIST_RE.match(middle[at][len("ensures "):])) is not None
                                                               and bm.group("bs").count(",") == 1)):
                    # a matrix member: the elements are rows (a length fact M other than 1, or two bound variables in the row after it)
                    why = matrix_member_rows(middle, at, q1, key, n, declared)
                    if isinstance(why, str):
                        return why
                    at, mt = why
                    if (key + (-2,), mt) in leaves:
                        return f"the leaf {key} twice"
                    leaves.add((key + (-2,), mt))
                    continue
                why = aggregate_member_rows(middle, at, q1, key, n, declared)
                if isinstance(why, str):
                    return why
                at, agg_leaves, agg_arr = why
                for leaf, t in agg_leaves:
                    leaves.add((key + (-1,) + leaf, t))
                    if shape_out is not None and leaf in agg_arr:
                        shape_out.setdefault("elem_arrays", {})[(key, leaf)] = (n, agg_arr[leaf], t)
                if shape_out is not None and agg_arr:
                    shape_out.setdefault("elem_leaves", {})[key] = (n, {leaf: (agg_arr.get(leaf, 1), t) for leaf, t in agg_leaves})
                continue
            suffix_seen: set[str] = set()
            for want in ("acc(loc(B,j).v_T)", "acc(loc(B,j).d_T)", "!loc(B,j).d_T"):
                q = parse_block_row(middle[at][len("ensures "):])
                at += 1
                if q is None or q["lo"] != "0" or q["hi"] != str(n):
                    return f"the array member {key}: a quantified row is not `forall j :: {{ loc(member(X, k), j) }} 0 <= j && j < {n} ==> ...`"
                if parse_struct_member(q["b"]) != key:
                    return f"the array member {key}: a quantified row is over another block than the one `len(...) == {n}` states"
                shape = {"acc(loc(B,j).v_T)": rf"acc\(loc\({re.escape(q['b'])},{re.escape(q['k'])}\)\.v_(?P<t>[\w$']+)\)",
                         "acc(loc(B,j).d_T)": rf"acc\(loc\({re.escape(q['b'])},{re.escape(q['k'])}\)\.d_(?P<t>[\w$']+)\)",
                         "!loc(B,j).d_T": rf"!loc\({re.escape(q['b'])},{re.escape(q['k'])}\)\.d_(?P<t>[\w$']+)"}[want]
                cm = re.fullmatch(shape, q["cons"])
                if cm is None:
                    return f"the array member {key}: a quantified row is not `{want.replace('B', 'member(X, k)')}` (value permission, flag permission, `!flag`, in this order)"
                suffix_seen.add(cm.group("t"))
            if len(suffix_seen) != 1:
                return f"the array member {key}: its three quantified rows are over more than one field suffix"
            (t,) = suffix_seen
            if t not in declared["v"] or t not in declared["d"]:
                return f"the field suffix `{t}` is not declared (`field v_{t}` and `field d_{t}`)"
            if (key, t) in leaves:
                return f"the leaf {key} twice"
            leaves.add((key, t))
            continue
        parts = norm_viper(clause[len("ensures "):]).split("&&")
        lens: list[tuple[int, ...]] = []
        accs: dict[str, tuple[tuple[int, ...], str]] = {}
        nots: list[tuple[tuple[int, ...], str]] = []
        for part in parts:
            if "!=" in part:
                a, _, b = part.partition("!=")
                ca, cb = parse_struct_chain(a), parse_struct_chain(b)
                if ca is None or cb is None:
                    return f"the slot fact `{part}` is not between canonical chains"
                facts.append((ca, cb))
                continue
            m = re.fullmatch(r"len\((?P<m>.*)\)==1", part)
            if m:
                key = parse_struct_member(m.group("m"))
                if key is None:
                    return f"`{part}` is not `len(member(<chain>, <literal>)) == 1`"
                lens.append(key)
                continue
            m = re.fullmatch(r"acc\((?P<l>.*)\.(?P<f>[vd])_(?P<t>[A-Za-z0-9_$']+)\)", part)
            if m:
                lc = parse_struct_chain(m.group("l"))
                if lc is None or not lc:
                    return f"`{part}` is not a permission to a canonical leaf"
                if m.group("f") in accs:
                    return f"`{part}`: a second {m.group('f')} permission in one clause"
                accs[m.group("f")] = (lc, m.group("t"))
                continue
            m = re.fullmatch(r"!(?P<l>.*)\.d_(?P<t>[A-Za-z0-9_$']+)", part)
            if m:
                lc = parse_struct_chain(m.group("l"))
                if lc is None or not lc:
                    return f"`{part}` is not `!L.d_<t>` of a canonical leaf"
                nots.append((lc, m.group("t")))
                continue
            return f"`{part}` is not one of the clauses of decision 0043 item 13"
        if not lens:
            if accs or nots:
                return "a leaf's permissions without its member block's `len(...) == 1`"
            continue  # the slot facts alone
        if len(lens) != 1:
            return "two member blocks in one clause"
        key = lens[0]
        if key in members:
            return f"the member block {key} twice"
        if key[:-1] and key[:-1] not in structs:
            return f"the member block {key} is not inside a nested struct member"
        members.add(key)
        if not accs and not nots:
            structs.add(key)
            continue
        if set(accs) != {"v", "d"} or len(nots) != 1:
            return "a leaf is not exactly `acc(L.v_t) && acc(L.d_t) && !L.d_t`"
        (lv_, tv), (ld_, td), (ln_, tn) = accs["v"], accs["d"], nots[0]
        if not (lv_ == ld_ == ln_ == key and tv == td == tn):
            return "a leaf's value, flag and `!d` are not one cell `loc(member(X, k), 0)` of one field suffix"
        if tv not in declared["v"] or tv not in declared["d"]:
            return f"the field suffix `{tv}` is not declared (`field v_{tv}` and `field d_{tv}`)"
        if (key, tv) in leaves:
            return f"the leaf {key} twice"
        leaves.add((key, tv))
    expected = {(a, b) for b in structs for a in {()} | structs if len(b) > len(a) and b[:len(a)] == a}
    if len(facts) != len(set(facts)):
        return "a slot fact twice"
    if set(facts) != expected:
        return ("the slot facts `A != B` are not exactly the pairs of the root or a nested slot A and a nested slot B below it "
                "(decision 0043 item 4)")
    return None


def lint_allocations(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0032 item 4: a bodyless method `alloc_<t>` is trusted (the tag rule), so its contract is pinned: a different
    postcondition (a dropped `!r.d_<t>`, an extra fact, `ensures false`, another suffix) is an unsound assumption.  The struct
    allocations `alloc_struct_<n>_<tag>` have their own shape (decision 0043 item 13)."""
    for d in decls:
        if d.kind != "method" or not d.name.startswith(ALLOC_PREFIX):
            continue
        suffix = d.name[len(ALLOC_PREFIX):]
        if d.name.startswith(ARR_ALLOC_PREFIX):
            continue  # the array allocations have their own rule (lint_array_allocations, decision 0059 item 3)
        if STRUCT_ALLOC_RE.match(suffix):
            why = struct_allocation_problem(src, d, suffix)
            if why is not None:
                add(d.line, f"`method {d.name}` is not the trusted struct allocation of decision 0043 items 4 and 13: {why}")
            continue
        lines = [" ".join(src.code[n - 1].split()) for n in range(d.line, d.end_line + 1) if src.code[n - 1].strip()]
        if d.has_body or not ALLOC_SUFFIX_RE.match(suffix) or lines != alloc_contract(suffix or "_"):
            add(d.line, f"`method {d.name}` is not the trusted allocation of decision 0032 item 4: it must be bodyless with "
                        "exactly the header, the two `ensures` lines and `decreases _` that the emitter prints for "
                        f"`alloc_{suffix or '<t>'}` (`ensures ((r != null) && ...` with the fields `v_{suffix or '<t>'}`/`d_{suffix or '<t>'}`)")


# Globals and `static` locals (decision 0041 item 4): each is a `unique function GB_<ident>(): Block` of `domain Block`, and the trusted
# `program_start()` gives `main` their initial state.  That method is an assumption (invariant 4), so its contract is pinned row by row, as
# `alloc_<t>` is; the pure facts about the blocks (`len(GB_x()) == 1 && lvloc(GB_x()) == loc(GB_x(), -2)`, true in 0028 item 2's model) are
# a hypothesis that every other method takes as its first `requires` and its callers discharge, never an axiom.
UNIQUE_RE = re.compile(r"(?<![\w$'])unique(?![\w$'])")
GB_DECL_RE = re.compile(r"^\s*unique\s+function\s+(?P<name>GB_[A-Za-z0-9_$']+)\(\)\s*:\s*Block\s*$")
GB_FUNCTION_RE = re.compile(r"^\s*function\s+GB_")
FIELD_DECL_RE = re.compile(r"^\s*field\s+v_(?P<suffix>[A-Za-z0-9_$']+)\s*:\s*(?P<type>[A-Za-z]+)\s*$")
PROGRAM_START = "program_start"
PROGRAM_START_CALL_RE = re.compile(r"(?<![\w$'])program_start\s*\(")
INT_LITERAL_RE = r"-?[0-9]+"


def norm_viper(text: str) -> str:
    """`text` without whitespace and without grouping parentheses (a `(` that does not follow a name is a group; the
    parentheses of a call or of `GB_x()` stay), so that the emitter's full parenthesization and a plain spelling
    of the same `&&` chain compare equal."""
    out: list[str] = []
    stack: list[bool] = []  # True: a call's parenthesis, kept
    prev = ""
    for ch in text:
        if ch.isspace():
            continue
        if ch == "(":
            keep = bool(prev) and (prev.isalnum() or prev in "_$'")
            stack.append(keep)
            if keep:
                out.append(ch)
        elif ch == ")":
            if (stack.pop() if stack else True):
                out.append(ch)
        else:
            out.append(ch)
        prev = ch
    return "".join(out)


# Decision 0063 item 15: the quantified rows over an array's slots in the lines that have no Viper local (`alloc_struct_*`'s `ensures`, the rows of
# `program_start`, a method's contract), the block-term form `forall k: Int :: { loc(B, k) } lo <= k && k < hi ==> CONSEQUENT` with B a block TERM:
# `GB_<g>()` of a declared array global or `member(<chain>, k)` with the canonical chain of decision 0043 item 13 rooted at a formal, a result,
# `r` or `loc(GB_<g>(), 0)`; lo and hi are literals.  (A row in a method's body is over a local, `block_of(v)`: the older rules.)
BLOCK_ROW_RE = re.compile(r"^forall(?P<k>[A-Za-z_$][\w$']*):Int::\{loc\((?P<b>.+?),(?P=k)\)\}(?P<lo>[0-9]+)<=(?P=k)&&(?P=k)<(?P<hi>[0-9]+)==>(?P<cons>.+)$")
GB_TERM_RE = re.compile(r"^(GB_[\w$']+)\(\)$")


def parse_block_row(text: str) -> dict[str, str] | None:
    """The fields of a block-term row (`text` is what follows the keyword; whitespace and grouping parentheses do not matter): k, b (the
    block term), lo, hi (literals) and cons (the consequent), or None when the text is not that shape (extra antecedents, a computed bound)."""
    m = BLOCK_ROW_RE.match(norm_viper(text))
    if m is None or not one_top_implication(text):
        return None
    out = {key: m.group(key) for key in ("k", "b", "lo", "hi", "cons")}
    close = text.find("}")
    if close >= 0:  # the consequent as written, grouping kept (see `parse_slot_row`)
        pieces = _split_top(_strip_wrap(text[close + 1:].strip()), "==>")
        if len(pieces) >= 2:
            out["raw"] = "==>".join(pieces[1:]).strip()
    return out


LOAD_FIELD_RE = re.compile(r"\.v_ptr_struct_[0-9]+_[\w$']+")


def load_root(b: str, roots: set[str]) -> tuple[str, str] | None:
    """Decision 0064 item 15 (contract places through a heap read, scalars only): the one pointer LOAD a block term is rooted at.  `b` (normalized)
    holds exactly one `.v_ptr_struct_<n>_<tag>` read, of a cell `loc(member(<chain>, k), 0)` with at least one member step, the chain canonical and
    rooted at one of `roots` (a formal, a result, `loc(GB_g(), 0)`); returns (the load's text, `b` with that text replaced by `LOAD`), or None."""
    hits = list(LOAD_FIELD_RE.finditer(b))
    if len(hits) != 1:
        return None
    end = hits[0].end()
    close = hits[0].start() - 1
    if close < 0 or b[close] != ")":
        return None
    depth, i = 0, close
    while i >= 0:
        depth += (b[i] == ")") - (b[i] == "(")
        if depth == 0:
            break
        i -= 1
    start = i - len("loc") if i >= 3 and b[i - 3:i] == "loc" else -1
    if start < 0:
        return None
    cell = b[start:hits[0].start()]
    for root in roots:
        if parse_struct_chain(cell, root) is not None:  # the root cell itself (`loc(GB_g(), 0)`, a `T **` formal) or a member cell below it
            return b[start:end], b[:start] + "LOAD" + b[end:]
    return None


def block_term(b: str, gbs: set[str], roots: set[str], loads: bool = False) -> tuple[str, str, tuple[int, ...]] | None:
    """What a normalized block term is: ("gb", `GB_g`, ()) for `GB_g()` of a declared global, ("member", root, chain+k) for `member(<chain>, k)`
    over a canonical chain rooted at one of `roots` (formals and results of the method, `r`, `loc(GB_g(), 0)` of a declared global), or rooted at one
    pointer load of such a chain (`load_root`: ("member", the load's text, chain+k)) where `loads` is set (only the rows of a contract, `block_row_problem`
    and `block_clause_problem`: `bound_locals` roots chains at a Viper variable, never at an expression); None otherwise."""
    m = GB_TERM_RE.match(b)
    if m is not None:
        return ("gb", m.group(1), ()) if m.group(1) in gbs else None
    all_roots = roots | {f"loc({g}(),0)" for g in gbs}
    for root in sorted(all_roots):
        key = parse_struct_member(b, root)
        if key is not None:
            return "member", root, key
    lr = load_root(b, all_roots) if loads else None
    if lr is not None:
        key = parse_struct_member(lr[1], "LOAD")
        if key is not None:
            return "member", lr[0], key
    return None


ZERO_LITERAL_OF_KIND = {"Int": "0", "Bool": "false"}


def zero_literal(fields: dict[str, str], suffix: str) -> str | None:
    kind = fields.get(suffix)
    if kind == "Ref" and suffix.startswith("ptr_"):
        return "null"
    return ZERO_LITERAL_OF_KIND.get(kind or "")


def global_facts_atoms(names: list[str], lens: dict[str, int] | None = None) -> list[str]:
    atoms: list[str] = []
    for n in names:
        atoms += [norm_viper(f"len({n}()) == {(lens or {}).get(n, 1)}"), norm_viper(f"lvloc({n}()) == loc({n}(), -2)")]
    return sorted(atoms)


def clause_texts(src: Source, d: Decl) -> list[tuple[str, int, str]]:
    """(keyword, first line, text after the keyword) of each clause of the header of the method `d`; a clause that runs over
    several lines is joined."""
    out: list[tuple[str, int, str]] = []
    end = d.body_line - 1 if d.has_body else d.end_line
    for n in range(d.line, max(d.line, end) + 1):
        code = src.code[n - 1]
        m = CLAUSE_START_RE.match(code)
        if m:
            out.append((m.group(1), n, code[m.end():]))
        elif out and code.strip() and not code.strip().startswith("{"):
            k, ln, text = out[-1]
            out[-1] = (k, ln, text + " " + code)
    return out


def first_statement(src: Source, d: Decl) -> tuple[str, int]:
    """The text and line of the first statement of the body of `d`: after the `var` declarations."""
    for n in range(d.body_line + 1, d.end_line + 1):
        code = src.code[n - 1].strip()
        if code and not code.startswith("var ") and not code.startswith("var\t"):
            return code, n
    return "", 0


def _own_int_range(suffix: str, lo: int, hi: int) -> bool:
    """Whether `lo <= v <= hi` is the own range of an integer cell of field suffix `suffix`: the fixed range of `VIEW_INT_RANGES`, a standard range (8 to 128 bits) for another integer
    field, `lo <= 0 <= hi` for an enumeration's field (`enum_<name>`, decision 0018), as `_std_type_range` reads a cell atom's range row."""
    if suffix.startswith("enum_"):
        return lo <= 0 <= hi
    if suffix in VIEW_INT_RANGES:
        return (lo, hi) == VIEW_INT_RANGES[suffix]
    return (lo, hi) in VIEW_STANDARD_RANGES


def leaf_value(fields: dict[str, str], suffix: str, c: str, mid: str,
               counts: dict[str, dict[tuple[int, ...], int]] | None = None) -> tuple[bool, str | None]:
    """The value part of a `program_start` row for the cell `c` (normalized text) of field suffix `suffix` (decision 0041 item 4):
    a literal of the type, `null`, the range of an unknown value, `WF` / `WF_S` of an unknown pointer, or `loc(GB_h(), 0)` (returned
    as the target).  Returns (good, target)."""
    kind, target, good = fields.get(suffix), None, False
    if kind == "Int":
        lit = re.fullmatch(re.escape(c) + rf"\.v_{suffix}==(?P<v>{INT_LITERAL_RE})", mid)
        good = lit is not None
        if good and suffix in VIEW_INT_RANGES:
            # audit round A1, finding 4: a listed value is a value of the type (`v_schar == 5000` passed); the witness is the field's own fixed range
            good = VIEW_INT_RANGES[suffix][0] <= int(lit.group("v")) <= VIEW_INT_RANGES[suffix][1]
        if not good and (r := re.fullmatch(rf"({INT_LITERAL_RE})<={re.escape(c)}\.v_{suffix}&&{re.escape(c)}\.v_{suffix}<=({INT_LITERAL_RE})", mid)):
            # question 369: the range of an unknown value is the TYPE'S OWN, not any `lo <= v <= hi` (the lowering states the type's range; a narrower one in a trusted row is an assumption
            # about the cell that nothing gave)
            good = _own_int_range(suffix, int(r.group(1)), int(r.group(2)))
    elif kind == "Bool":
        good = mid in ("", f"{c}.v_{suffix}==true", f"{c}.v_{suffix}==false")
    elif kind == "Ref" and suffix.startswith("ptr_"):
        v = f"{c}.v_{suffix}"
        wf = f"{v}==null||{v}==loc(block_of({v}),offset_of({v}))&&0<=offset_of({v})&&offset_of({v})<=len(block_of({v}))"
        guard = rf"{re.escape(v)}!=null&&offset_of\({re.escape(v)}\)<len\(block_of\({re.escape(v)}\)\)"
        if mid in (f"{v}==null", wf):
            good = True
        elif mid.startswith(wf + "&&") and (r := re.fullmatch(guard + r"==>(?P<lens>.*)", mid[len(wf) + 2:])):
            # a pointer to a struct: WF followed by the guarded WF_S conjunct (decision 0043 item 8)
            good = struct_wf_lens_problem(r.group("lens").split("&&"), v, (counts or {}).get(suffix[len("ptr_"):])) is None
        elif r := re.fullmatch(re.escape(v) + r"==loc\((GB_[\w$']+)\(\),0\)", mid):
            target, good = r.group(1), True
    return good, target


_LEAF_PERM_RE = re.compile(r"^(?P<l>loc\(member\(.*\),[0-9]+\),0\))\.v_(?P<t>[\w$']+)\)$")
_LEAF_FLAG_RE = re.compile(r"^(?P<l>loc\(member\(.*\),[0-9]+\),0\))\.d_(?P<t>[\w$']+)\)&&(?P=l)\.d_(?P=t)(?:&&(?P<value>.*))?$")


def struct_row(row: str, fields: dict[str, str],
               counts: dict[str, dict[tuple[int, ...], int]] | None = None) -> tuple[str, list[tuple[tuple[int, ...], str, str | None]]] | str:
    """The `program_start` row of a struct global (decision 0044 items 8 and 13), normalized: `acc(L.v_t) && acc(L.d_t) && L.d_t && <value>`
    for every leaf L, then exactly one `acc(lvloc(GB_g()).lv)`, nothing else.  Every L is a canonical chain `loc(member(<chain>, k), 0)` rooted at
    `loc(GB_g(), 0)` (no `block_of`, `parent_of`, arithmetic), each leaf once and no leaf's chain a prefix of another's.  Returns (the global,
    [(leaf chain, field suffix, `GB_h` of an address value or None)]) or the reason."""
    m = re.search(r"&&acc\(lvloc\((GB_[\w$']+)\(\)\)\.lv\)$", row)
    if m is None:
        return "it does not end with exactly one `acc(lvloc(GB_x()).lv)`"
    g = m.group(1)
    root = f"loc({g}(),0)"
    parts = row.split("&&acc(")
    if not parts[0].startswith("acc("):
        return "it does not start with a permission"
    parts[0] = parts[0][len("acc("):]
    if parts[-1] != f"lvloc({g}()).lv)":
        return f"it does not end with exactly one `acc(lvloc({g}()).lv)`"
    body = parts[:-1]
    if not body or len(body) % 2:
        return "a leaf is not exactly `acc(L.v_t) && acc(L.d_t) && L.d_t && <value>`"
    leaves: list[tuple[tuple[int, ...], str, str | None]] = []
    for i in range(0, len(body), 2):
        pm, fm = _LEAF_PERM_RE.match(body[i]), _LEAF_FLAG_RE.match(body[i + 1])
        if pm is None or fm is None or pm.group("l") != fm.group("l") or pm.group("t") != fm.group("t"):
            return "a leaf is not exactly `acc(L.v_t) && acc(L.d_t) && L.d_t && <value>` over one cell `loc(member(X, k), 0)` and one field suffix"
        chain = parse_struct_chain(pm.group("l"), root)
        if chain is None or not chain:
            return f"the leaf `{pm.group('l')}` is not a canonical chain `loc(member(<chain>, k), 0)` rooted at `loc({g}(), 0)`"
        suffix = pm.group("t")
        good, target = leaf_value(fields, suffix, pm.group("l"), fm.group("value") or "", counts)
        if not good:
            return (f"the value of the leaf `{pm.group('l')}` (field `v_{suffix}`{'' if suffix in fields else ', not declared'}) is not a literal of its "
                    "type, `null`, `loc(GB_h(), 0)` of a declared global, or an unknown value's range / `WF`")
        leaves.append((chain, suffix, target))
    chains = [c for c, _s, _t in leaves]
    for a in chains:
        for b in chains:
            if a != b and b[:len(a)] == a:
                return f"the leaf {a} is a prefix of the leaf {b}: a nested struct is its leaves, not a cell"
    if len(chains) != len(set(chains)):
        return "a leaf twice (two full permissions to one cell would make `main` vacuous)"
    return g, leaves


def slot_text(g: str, chain: tuple[int, ...]) -> str:
    out = f"loc({g}(),0)"
    for k in chain:
        out = f"loc(member({out},{k}),0)"
    return out


def struct_facts_atoms(g: str, leaves: list[tuple[tuple[int, ...], str, str | None]], arrays: dict[tuple[int, ...], int] | None = None) -> list[str]:
    """The member lengths `len(member(X, k)) == 1` of every member block of the row's struct (every prefix of a leaf chain) and its slot facts
    `X != Y` (Y a nested slot, X the root or a nested slot whose chain Y's chain strictly extends), normalized (decision 0044 item 8)."""
    chains = [c for c, _s, _t in leaves] + list(arrays or {})
    blocks = {c[:i] for c in chains for i in range(1, len(c) + 1)}
    slots = {c[:i] for c in chains for i in range(1, len(c))}
    atoms = [f"len(member({slot_text(g, b[:-1])},{b[-1]}))=={(arrays or {}).get(b, 1)}" for b in sorted(blocks)]
    atoms += [f"{slot_text(g, a)}!={slot_text(g, b)}" for b in sorted(slots) for a in sorted({()} | slots) if len(b) > len(a) and b[:len(a)] == a]
    return atoms


def global_facts_atoms_of(names: list[str], structs: dict[str, list[tuple[tuple[int, ...], str, str | None]]],
                          lens: dict[str, int] | None = None, sarrays: dict[str, dict[tuple[int, ...], int]] | None = None) -> list[str]:
    """The facts of the unit (sorted atoms): each global's scalar facts (`len(GB_g()) == N` for an array global of `lens`, decision 0063 item 15:
    the same N in the three places the facts are pinned), and each struct global's member lengths and slot facts."""
    atoms = global_facts_atoms(names, lens)
    for g, leaves in structs.items():
        atoms += struct_facts_atoms(g, leaves, (sarrays or {}).get(g))
    return sorted(atoms)


def struct_array_counts(src: Source, decls: list[Decl]) -> dict[str, dict[tuple[int, ...], int]]:
    """The array members of each structure allocation `alloc_struct_<n>_<tag>`: `struct_<n>_<tag>` -> {member key: N} (decision 0063 item 15:
    `struct_lens`' conjunct states the count of the allocation).  Read leniently (the allocation's own rule reports a wrong one)."""
    out: dict[str, dict[tuple[int, ...], int]] = {}
    for d in decls:
        if d.kind != "method" or not d.name.startswith(ALLOC_PREFIX) or not STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):]):
            continue
        clauses = [norm_viper(t) for k, _l, t in clause_texts(src, d) if k == "ensures"]
        for i, c in enumerate(clauses[:-1]):
            m = re.fullmatch(r"len\((?P<m>member\(.*\))\)==(?P<n>[0-9]+)", c)
            key = parse_struct_member(m.group("m")) if m else None
            if key is not None and clauses[i + 1].startswith("forall"):
                out.setdefault(d.name[len(ALLOC_PREFIX):], {})[key] = int(m.group("n"))
    return out


# Question 391 / record 0064 item 17 (the table keyed by TYPE): the three number-keyed tables of a unit's structure allocations (`scalar_array_members`, `element_array_members`,
# `matrix_member_shapes`) read every allocation of the unit, and a member key that two allocations state with two counts was left out (the "table collision": one added declaration
# turned a clean file into many problems).  `lint_vpr` now judges a unit with two or more different allocation tables once PER TABLE, with `_ONLY_ALLOC` naming the allocations whose tables
# the readers may see (`None`: all of them, the single run of a unit with one table); the runs are combined per tied group (`lint_vpr`: the declaration and the receiver root of the line), not per line.
_ONLY_ALLOC: frozenset[str] | None = None


def _alloc_selected(d: Decl) -> bool:
    """Whether the allocation `d` is in the filter of this run (`_ONLY_ALLOC`)."""
    return _ONLY_ALLOC is None or d.name[len(ALLOC_PREFIX):] in _ONLY_ALLOC


def scalar_array_members(src: Source, decls: list[Decl]) -> dict[tuple[int, ...], tuple[int, str]]:
    """The array members OF SCALARS of the structure allocations `alloc_struct_<n>_<tag>` of the unit, as {member key: (N, the element's field suffix)} (decision 0063 item 15, decision 0064 items 3
    and 17): a clause `len(member(<chain>, k)) == N` directly followed by the quantified permission row `forall j :: {...} 0 <= j && j < N ==> acc(loc(member(<chain>, k), j).v_t)` of its
    elements (a matrix member's and an array-of-structures member's next clause is a length quantifier, not a permission).  A key that two allocations state with two (N, suffix) pairs is
    ambiguous and left out (fail closed)."""
    out: dict[tuple[int, ...], tuple[int, str]] = {}
    seen: dict[tuple[int, ...], set[tuple[int, str]]] = {}
    chosen: dict[tuple[int, ...], set[tuple[int, str]]] = {}  # the pairs of the allocations that `_ONLY_ALLOC` selects (all of them without a filter)
    for d in decls:
        if d.kind != "method" or not d.name.startswith(ALLOC_PREFIX) or not STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):]):
            continue
        clauses = [norm_viper(t) for k, _l, t in clause_texts(src, d) if k == "ensures"]
        for i, c in enumerate(clauses[:-1]):
            m = re.fullmatch(r"len\((?P<m>member\(.*\))\)==(?P<n>[0-9]+)", c)
            key = parse_struct_member(m.group("m")) if m else None
            if key is None or int(m.group("n")) == 1:
                continue
            nxt = re.fullmatch(r"forall(?P<j>[A-Za-z_$][\w$']*):Int::\{[^{}]*\}\(?0<=(?P=j)&&(?P=j)<(?P<hi>[0-9]+)\)?==>acc\(loc\((?P<b>member\(.*\)),(?P=j)\)\.v_(?P<t>[A-Za-z0-9_$']+)\)", clauses[i + 1])
            if nxt is None or int(nxt.group("hi")) != int(m.group("n")) or nxt.group("b") != m.group("m"):
                continue
            seen.setdefault(key, set()).add((int(m.group("n")), nxt.group("t")))
            if _alloc_selected(d):
                chosen.setdefault(key, set()).add((int(m.group("n")), nxt.group("t")))
    for key, pairs in seen.items():
        # a key two allocations state with two pairs is the table collision: it is read only from the allocations the run selects (`_ONLY_ALLOC`), and left out when they do not decide it
        if len(pairs) == 1:
            out[key] = next(iter(pairs))
        elif _ONLY_ALLOC is not None and len(chosen.get(key, ())) == 1:
            out[key] = next(iter(chosen[key]))
    return out


ARRAY_GROUP_FIRST_RE = re.compile(r"^forall[A-Za-z_$][\w$']*:Int::\{loc\(GB_")


def array_global_group(clauses: list[tuple[str, int, str]], i: int, end: int, fields: dict[str, str], gbs: dict[str, int],
                       counts: dict[str, dict[tuple[int, ...], int]], lens_q0: dict[str, str] | None = None):
    """The row group of an array global in `program_start` (decision 0063 items 9 and 15), starting at clause `i` (the value permission), in
    this order, each row its own `ensures`: the two quantified permissions and the flags over `[0, N)` (`acc(loc(GB_g(), k).v_t)`,
    `acc(... .d_t)`, `loc(GB_g(), k).d_t`); the values (known: one conjunct `loc(GB_g(), i).v_t == c` per listed element, i = 0, 1, ..., then
    one quantifier `m <= k && k < N ==> ... == 0` (`false`, `null`) for the rest when m < N; unknown: `0 <= k && k < N ==> <the type's range or
    WF>` alone; a `bool` array of unknown value states none); last `acc(lvloc(GB_g()).lv)`.  Returns (the next clause index, (g, N, suffix,
    [(line, target)]) or None, [(line, why)]); after a problem the rest of the group is skipped (one report)."""
    problems: list[tuple[int, str]] = []
    first_line = clauses[i][1]
    q0 = lens_q0 if lens_q0 is not None else parse_block_row(clauses[i][2])
    m0 = GB_TERM_RE.match(q0["b"]) if q0 else None
    g = m0.group(1) if m0 else ""
    key: tuple[int, ...] | None = None  # a structure global's array leaf: the member key; the group has no liveness row (the cell row has it)
    if q0 is not None and m0 is None:
        for cand in gbs:
            k0 = parse_struct_member(q0["b"], f"loc({cand}(),0)")
            if k0 is not None:
                g, key = cand, k0
                break

    def fail(ln: int, why: str, at: int):
        problems.append((ln, f"the row group of an array global in `program_start` (decision 0063 item 9): {why}"))
        j = at
        if key is not None:
            return end, None, problems  # one report: the rest of the rows are not read
        while j < end and norm_viper(clauses[j][2]) != f"acc(lvloc({g}()).lv)":
            j += 1
        return min(j + 1, end), None, problems

    if q0 is not None and (m0 is not None or key is not None) and g in gbs and "len(member(" in q0["cons"]:
        if key is not None and _member_sarr_lens(key, q0):
            # an element with an array leaf of scalars in a structure global's array member of structures (slice 3c-4): the unit's own allocation states the count; a group of its own
            return member_sarr_global_group(clauses, i if lens_q0 is not None else i + 1, end, fields, counts, q0, g, key, fail)
        if key is None and range_lens_members(q0["cons"], f"loc({q0['b']},{q0['k']})")[1] is not None \
                and range_lens_members(q0["cons"], f"loc({q0['b']},{q0['k']})", scalar_arrays=True)[1] is None:
            # an element with an array member of scalars (slice 3c-3): the length facts state a count the unit's allocation states; a group of its own
            return sarr_global_group(clauses, i if lens_q0 is not None else i + 1, end, fields, counts, q0, g, fail)
        return aggregate_global_group(clauses, i, end, fields, counts, q0, g, key, fail, lens_q0 is not None)
    if q0 is None or (m0 is None and key is None) or g not in gbs:
        return fail(first_line, "the first row is not the value permission `forall k: Int :: { loc(GB_g(), k) } 0 <= k && k < N ==> acc(loc(GB_g(), k).v_t)` "
                                "of a declared `GB_g` (or of an array member `member(loc(GB_g(), 0), k)` of a structure global)", i + 1)
    n = int(q0["hi"])
    if q0["lo"] != "0" or n < 1:
        return fail(first_line, f"the range is `0 <= k && k < N` with a literal N >= 1, found `{q0['lo']} <= k && k < {q0['hi']}`", i + 1)
    k, b = q0["k"], q0["b"]
    cell = f"loc({b},{k})"
    mv = re.fullmatch(rf"acc\({re.escape(cell)}\.v_(?P<t>[\w$']+)\)", q0["cons"])
    if mv is None or mv.group("t") not in fields:
        return fail(first_line, "the first row is not `acc(loc(GB_g(), k).v_t)` of a declared field `v_t`", i + 1)
    t = mv.group("t")
    want = [(f"acc({cell}.d_{t})", "the flag permission `acc(loc(GB_g(), k).d_t)`"), (f"{cell}.d_{t}", "the flags `loc(GB_g(), k).d_t` (every one true)")]
    for off, (cons, what) in enumerate(want, start=1):
        if i + off >= end:
            return fail(first_line, f"the group ends before {what}", i + off)
        q = parse_block_row(clauses[i + off][2])
        if q is None or q["b"] != b or q["lo"] != "0" or q["hi"] != str(n) or q["cons"] != cons:
            return fail(clauses[i + off][1], f"the row after the value permission is not {what} over `0 <= k && k < {n}`", i + off + 1)
    j = i + 3
    listed = 0
    zero_rest = unknown = False
    targets: list[tuple[int, str | None]] = []
    c0 = lambda idx: f"loc({b},{idx})"  # noqa: E731
    while j < end:
        ln, text = clauses[j][1], norm_viper(clauses[j][2])
        if text == f"acc(lvloc({g}()).lv)" and key is None:
            break
        if zero_rest or unknown:
            if key is not None:
                break  # the next group of the structure global starts here
            return fail(ln, "a row after the quantifier of the values (the group ends with `acc(lvloc(GB_g()).lv)`)", j + 1)
        q = parse_block_row(clauses[j][2])
        if q is not None:
            if key is not None and q["b"] != b:
                break  # the next array member's group
            if q["b"] != b or q["hi"] != str(n):
                return fail(ln, f"the quantifier of the values is over `{{ loc({b}, k) }}` up to `k < {n}`", j + 1)
            zero = zero_literal(fields, t)
            if q["cons"] == f"{cell}.v_{t}=={zero}" and zero is not None:
                if int(q["lo"]) != listed:
                    return fail(ln, f"the zero rest starts at `{q['lo']}` but {listed} elements are listed (it starts where the list ends)", j + 1)
                if listed >= n:
                    return fail(ln, "a zero rest although every element is listed", j + 1)
                zero_rest = True
            else:
                good, target = leaf_value(fields, t, cell, q["cons"], counts)
                if not good or target is not None or re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==[^|&<]+", q["cons"]):
                    return fail(ln, f"the quantifier of the values is neither the zero rest (`{cell}.v_{t} == {zero}`) nor the type's range / `WF` of an unknown value", j + 1)
                if listed != 0 or q["lo"] != "0":
                    return fail(ln, "an unknown value's range quantifier stands alone over `0 <= k && k < N` (no element is listed)", j + 1)
                unknown = True
            j += 1
            continue
        em = re.fullmatch(rf"loc\({re.escape(b)},(?P<i>[0-9]+)\)\.v_{re.escape(t)}==(?P<v>.+)", text)
        if em is None and key is not None:
            break  # a structure global's group ends where the next row is no value of it
        if em is None:
            return fail(ln, f"`{text}` is not a value conjunct `loc({b}, i).v_{t} == c` of a listed element, the quantifier of the rest or "
                            f"`acc(lvloc({g}()).lv)`", j + 1)
        if int(em.group("i")) != listed:
            return fail(ln, f"the listed element {em.group('i')} is out of order: the next one is {listed} (the elements are listed from 0, once each, "
                            "and a slot at or past the list belongs to the rest)", j + 1)
        if listed >= n:
            return fail(ln, f"an element at or past the count {n}", j + 1)
        good, target = leaf_value(fields, t, c0(listed), text, counts)
        if not good or "||" in em.group("v") or "<=" in em.group("v"):
            return fail(ln, f"the listed value `{em.group('v')}` is not a literal of its type, `null` or `loc(GB_h(), 0)` of a declared global", j + 1)
        targets.append((ln, target))
        listed += 1
        j += 1
    if j >= end and key is None:
        return fail(clauses[min(i, end - 1)][1], f"the group has no final `acc(lvloc({g}()).lv)`", end)
    if listed < n and not zero_rest and not unknown and zero_literal(fields, t) is not None and fields.get(t) != "Bool":
        return fail(clauses[j][1], "no zero rest and no range of an unknown value: the elements from "
                                   f"{listed} on have no value row", j + 1)
    if listed < n and not zero_rest and not unknown and fields.get(t) == "Bool" and listed != 0:
        return fail(clauses[j][1], f"no zero rest for the elements from {listed} on", j + 1)
    return (j if key is not None else j + 1), (g, n, t, targets, key, None), problems


# Decision 0064 items 9 and 17 (M4.5e1e2 Part C2): an array of STRUCTURES (a global, a `static` local, a structure global's array member) has, per LEAF
# path of its element, the row group of an array of scalars, with the leaf receiver `loc(member(<chain>, j), 0)` rooted at the slot `loc(B, k)` as the
# trigger and the cell, after one row of length facts over the slots (`forall k :: { loc(B, k) } 0 <= k && k < N ==> len(member(<chain>, j)) == 1 && ...`,
# `range_lens_members`).  The only rows that name an element are the listed values, `loc(member(loc(B, i), j), 0).v_t == c`, one per leaf of each listed
# element (element by element, the leaves in declaration order), then, per leaf in the same order, the quantifier of the elements the list does not reach
# (`m <= k && k < N ==> <receiver>.v_t == 0`) or the type's range of an unknown value over `[0, N)`; last `acc(lvloc(GB_g()).lv)` for a global.
SLOT_ROW_RE = re.compile(r"^forall(?P<k>[A-Za-z_$][\w$']*):Int::\{(?P<trig>.+?)\}(?P<lo>[0-9]+)<=(?P=k)&&(?P=k)<(?P<hi>[0-9]+)==>(?P<cons>.+)$")


def one_top_implication(text: str) -> bool:
    """Audit round L3, finding 4 (the regrouping weakness): whether the quantified row `text` (a `forall ... :: { trigger } BODY`, as written) has a `==>` outside every
    parenthesis after its trigger with no implication before it, that is whether it is `ANTECEDENT ==> CONSEQUENT` as the lint reads it from the normalized text, whose grouping parentheses are gone.  The row
    `(0 <= k && k < N) ==> C` regrouped to `0 <= k && (k < N ==> C)` or `A ==> (B && C)` to `(A ==> B) && C` has the same tokens in the same order, the same normalized text, and
    another meaning (Silicon then verifies a check that must fail); the emitted text writes the implication at the top."""
    close = text.find("}")
    if close < 0:
        return False
    pieces = _split_top(_strip_wrap(text[close + 1:].strip()), "==>")
    # a consequent that is itself an implication written without parentheses (`A ==> B ==> C`, right-associative: `A ==> (B ==> C)`) has more than two pieces and is the same row; the
    # antecedent holds no implication at any depth
    return len(pieces) >= 2 and "==>" not in pieces[0]


def parse_slot_row(text: str) -> dict[str, str] | None:
    """The fields of a quantified row whose trigger is any one term (`parse_block_row` wants `loc(B, k)`; a leaf row of an element has the leaf
    receiver): k, trig (the trigger), lo, hi (literals) and cons; None when the text is not that shape.  Whitespace and grouping parentheses do not matter."""
    m = SLOT_ROW_RE.match(norm_viper(text))
    if m is None or not one_top_implication(text):
        return None
    out = {key: m.group(key) for key in ("k", "trig", "lo", "hi", "cons")}
    # the consequent as written (grouping kept): `cons` has lost its parentheses, which a guarded `a || b && (c ==> d)` needs back (audit round C2, finding 1)
    close = text.find("}")
    if close >= 0:
        pieces = _split_top(_strip_wrap(text[close + 1:].strip()), "==>")
        if len(pieces) >= 2:
            out["raw"] = "==>".join(pieces[1:]).strip()
    return out


def parse_block_leaf_row(text: str) -> dict[str, str] | None:
    """A row of `parse_block_row`'s kind over a LEAF of the elements of an array of structures: the trigger is the leaf receiver `loc(member(<chain>,
    j), 0)` rooted at the slot `loc(B, k)` (B a block term), at least one member step.  The fields are those of `parse_block_row` (k, b, lo, hi, cons)
    and `recv`, the receiver; None otherwise (including a row of the older shape)."""
    q = parse_slot_row(text)
    if q is None:
        return None
    k, trig = q["k"], q["trig"]
    root = trig
    steps = 0
    while (m := _CHAIN_LOC_RE.match(root)) is not None:
        root, steps = m.group("inner"), steps + 1
    if steps == 0 or not root.startswith("loc(") or not root.endswith(f",{k})"):
        return None
    b = root[len("loc("):-len(f",{k})")]
    if parse_struct_chain(trig, f"loc({b},{k})") is None:
        return None
    out = {"k": k, "b": b, "lo": q["lo"], "hi": q["hi"], "cons": q["cons"], "recv": trig}
    if "raw" in q:
        out["raw"] = q["raw"]
    return out


def leaf_receiver(slot: str, leaf: tuple[int, ...], index: str = "0") -> str:
    """The receiver of the leaf `leaf` (member steps) of the element at `slot`: `loc(member(<...>, j), 0)`; `index` replaces the 0 of the LAST step (the cell `index` of an array leaf of
    scalars: `loc(member(<...>, j), index)`)."""
    r = slot
    for n, j in enumerate(leaf):
        r = f"loc(member({r},{j}),{index if n == len(leaf) - 1 else 0})"
    return r


def element_leaves(keys: list[tuple[int, ...]]) -> list[tuple[int, ...]]:
    """The leaf paths of an element whose member blocks are `keys` (`range_lens_members`): the keys that are no prefix of another, in declaration order."""
    kset = set(keys)
    return sorted(k for k in kset if not any(o != k and o[:len(k)] == k for o in kset))


def aggregate_global_group(clauses: list[tuple[str, int, str]], i: int, end: int, fields: dict[str, str], counts, q0: dict[str, str], g: str,
                           key: tuple[int, ...] | None, fail, detached: bool = False):
    """The row group of an array of structures in `program_start` (decision 0064 item 9; see the comment above); `i` is the first clause (the length
    facts), `q0` its `parse_block_row`; `key` is the member key of a structure global's array member (no liveness row then); `detached`: the length facts were read from an earlier clause and `i` is the
    first row of the leaves.  Returns what
    `array_global_group` returns, with the field suffix of the first pointer leaf that holds an address (else of the first leaf)."""
    first = clauses[i][1]
    n, b, k = int(q0["hi"]), q0["b"], q0["k"]
    if q0["lo"] != "0" or n < 1:
        return fail(first, f"the length facts of the elements are over `0 <= k && k < N` with a literal N >= 1, found `{q0['lo']} <= k && k < {q0['hi']}`", i + 1)
    keys, why = range_lens_members(q0["cons"], f"loc({b},{k})")
    if why is not None or keys is None:
        return fail(first, f"the length facts of the elements of an array of structures: {why}", i + 1)
    leaves = element_leaves(keys)
    suffixes: list[str] = []
    j = i if detached else i + 1  # a structure global's length facts are a clause of their own, before the structure's cell row (`detached`)
    for leaf in leaves:
        cell = leaf_receiver(f"loc({b},{k})", leaf)
        t = ""
        for off, (what, shape) in enumerate((("the value permission", "acc({c}.v_{t})"), ("the flag permission", "acc({c}.d_{t})"), ("the flags (every one true)", "{c}.d_{t}"))):
            if j >= end:
                return fail(first, f"the group ends before {what} of the leaf {leaf}", j)
            q = parse_slot_row(clauses[j][2])
            if q is None or q["trig"] != cell or q["lo"] != "0" or q["hi"] != str(n) or q["k"] != k:
                return fail(clauses[j][1], f"the row after the length facts is not {what} of the leaf {leaf} over `0 <= k && k < {n}` with the receiver `{cell}` as trigger", j + 1)
            if off == 0:
                mv = re.fullmatch(rf"acc\({re.escape(cell)}\.v_(?P<t>[\w$']+)\)", q["cons"])
                if mv is None or mv.group("t") not in fields:
                    return fail(clauses[j][1], f"the first row of the leaf {leaf} is not `acc({cell}.v_t)` of a declared field", j + 1)
                t = mv.group("t")
            elif q["cons"] != shape.format(c=cell, t=t):
                return fail(clauses[j][1], f"the row after the value permission of the leaf {leaf} is not {what}", j + 1)
            j += 1
        suffixes.append(t)
    listed = li = 0  # the next listed conjunct is the leaf `li` of the element `listed`
    rest: list[int] = []  # the leaves whose quantifier of the rest or of an unknown value has been seen
    targets: list[tuple[int, str | None]] = []
    ptr_suffix: str | None = None
    rest_lo: int | None = None
    unknown = False
    while j < end:
        ln, text = clauses[j][1], norm_viper(clauses[j][2])
        if text == f"acc(lvloc({g}()).lv)" and key is None:
            break
        q = parse_slot_row(clauses[j][2])
        if q is not None:
            if key is not None and q["trig"] not in {leaf_receiver(f"loc({b},{k})", lf) for lf in leaves}:
                break  # the next array member's group
            if li != 0:
                return fail(ln, f"the element {listed} has only {li} of its {len(leaves)} leaves listed before the quantifier of the rest", j + 1)
            at = len(rest)
            if at >= len(leaves):
                return fail(ln, "a quantifier of the values after every leaf has one", j + 1)
            cell, t = leaf_receiver(f"loc({b},{k})", leaves[at]), suffixes[at]
            zero = zero_literal(fields, t)
            if q["trig"] != cell or q["hi"] != str(n) or q["k"] != k:
                return fail(ln, f"the quantifier of the values of the leaf {leaves[at]} is over `{{ {cell} }}` up to `k < {n}` (the leaves in declaration order, each once)", j + 1)
            if zero is not None and q["cons"] == f"{cell}.v_{t}=={zero}":
                if unknown or int(q["lo"]) != listed:
                    return fail(ln, f"the zero rest of the leaf {leaves[at]} starts at `{q['lo']}` but {listed} elements are listed (it starts where the list ends, for every leaf)", j + 1)
                if listed >= n:
                    return fail(ln, "a zero rest although every element is listed", j + 1)
                rest_lo = listed
            else:
                good, target = leaf_value(fields, t, cell, q["cons"], counts)
                if not good or target is not None or re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==[^|&<]+", q["cons"]):
                    return fail(ln, f"the quantifier of the values of the leaf {leaves[at]} is neither the zero rest (`{cell}.v_{t} == {zero}`) nor the type's range / `WF` of an unknown value", j + 1)
                if listed != 0 or q["lo"] != "0" or (rest_lo is not None):
                    return fail(ln, "an unknown value's range quantifier stands alone over `0 <= k && k < N` (no element is listed, no zero rest beside it)", j + 1)
                unknown = True
            rest.append(at)
            j += 1
            continue
        if rest:
            if key is not None:
                break  # the next group of the structure global starts here
            return fail(ln, "a row after the quantifiers of the values (the group ends with `acc(lvloc(GB_g()).lv)`)", j + 1)
        cell, t = leaf_receiver(f"loc({b},{listed})", leaves[li]), suffixes[li]
        em = re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==(?P<v>.+)", text)
        if em is None:
            if key is not None:
                break  # a structure global's group ends where the next row is no value of it
            return fail(ln, f"`{text}` is not the listed value `{cell}.v_{t} == c` (the elements are listed from 0, each leaf in declaration order, once), the "
                            f"quantifier of the rest or `acc(lvloc({g}()).lv)`", j + 1)
        if listed >= n:
            return fail(ln, f"an element at or past the count {n}", j + 1)
        good, target = leaf_value(fields, t, cell, text, counts)
        if not good or "||" in em.group("v") or "<=" in em.group("v"):
            return fail(ln, f"the listed value `{em.group('v')}` is not a literal of its type, `null` or `loc(GB_h(), 0)` of a declared global", j + 1)
        if target is not None:
            if ptr_suffix not in (None, t):
                return fail(ln, "addresses in pointer leaves of two types (the escape rule reads one pointer field of an array of structures)", j + 1)
            ptr_suffix = t
        targets.append((ln, target))
        li += 1
        if li == len(leaves):
            listed, li = listed + 1, 0
        j += 1
    if li != 0:
        return fail(clauses[min(j, end - 1)][1], f"the element {listed} has only {li} of its {len(leaves)} leaves listed", j)
    if j >= end and key is None:
        return fail(clauses[min(i, end - 1)][1], f"the group has no final `acc(lvloc({g}()).lv)`", end)
    if rest and len(rest) != len(leaves):
        return fail(clauses[min(j, end) - 1][1], f"the quantifier of the values is given for {len(rest)} of the {len(leaves)} leaves (every leaf, in declaration order)", j)
    for idx, t in enumerate(suffixes):
        if listed < n and not rest and zero_literal(fields, t) is not None and not (fields.get(t) == "Bool" and listed == 0):
            return fail(clauses[min(j, end - 1)][1], f"no zero rest and no range of an unknown value: the elements from {listed} on have no value row for the leaf {leaves[idx]}", j + 1)
    return (j if key is not None else j + 1), (g, n, ptr_suffix or suffixes[0], targets, key, frozenset(zip(leaves, suffixes))), []


# Decision 0064 items 3, 9 and 17 (Part E, slice 3c-3): a GLOBAL or `static` local array of structures whose element has an ARRAY MEMBER OF SCALARS (`struct P g[2]` with `struct P { int n; int a[3]; }`).
# The group is `aggregate_global_group`'s per LEAF path of the element, in declaration order, with the array leaf's rows over two bound variables: the three permission rows (the value, the flag, the
# flags) of a cell leaf `forall k :: { loc(member(loc(GB_g(), k), l), 0) } 0 <= k && k < N ==> ...` and of an array leaf `forall k, j :: { loc(member(loc(GB_g(), k), a), j) } 0 <= k && k < N && 0 <= j && j < M ==> ...`;
# then the values: known, element by element (the leaves in declaration order, once each), one conjunct per cell `loc(member(loc(GB_g(), e), l), c).v_t == v` (the array leaf's cells from 0 in order, once each) followed, when
# the list leaves cells of the array out, by ONE one-binder quantifier `c <= j && j < M ==> ... == 0` for them; then, when the list does not reach every element, per leaf in declaration order the quantifier of the
# rest (`m <= k && k < N ==> cell == 0`; the array leaf's with the second binder over `0 <= j < M`); unknown: per leaf the TYPE'S OWN range over `[0, N)` (and `[0, M)`) as one quantifier, alone; last `acc(lvloc(GB_g()).lv)`.
# The array leaf's member, count M and field are those of an array member of scalars of a pinned `alloc_struct_...` of the unit (`_SCALAR_ARRAY_COUNTS`, `_SCALAR_ARRAY_FIELDS`).  The forms of the rest of the elements (the
# quantifiers after the listed elements) have no emitted text yet: they are read as written here and anything else is refused.
def _is_sarr_lens(pq: dict) -> bool:
    """Whether the length facts clause `pq` (`parse_block_row`) of a global is the one of an element with an array member of scalars: refused by the older reading and accepted when the unit's own
    allocation states the count (`range_lens_members(..., scalar_arrays=True)`)."""
    slot = f"loc({pq['b']},{pq['k']})"
    if re.fullmatch(r"len\(member\(" + re.escape(norm_viper(slot)) + r",0\)\)==[1-9][0-9]*", norm_viper(_strip_wrap(pq["cons"]))):
        return False  # the single fact `len(member(slot, 0)) == M` is a global MATRIX's row length (`matrix_global_group`): its route, whatever the unit's table holds
    return range_lens_members(pq["cons"], slot)[1] is not None and range_lens_members(pq["cons"], slot, scalar_arrays=True)[1] is None


def parse_sarr_row(text: str, g: str, block: str | None = None) -> dict | None:
    """A quantified row of a `program_start` group over an array leaf: `forall k: Int, j: Int :: { loc(member(loc(GB_g(), k), a), j) } lo <= k && k < N && 0 <= j && j < M ==> C` (two binders; `row` None) or
    `forall j: Int :: { loc(member(loc(GB_g(), r), a), j) } lo <= j && j < M ==> C` with a literal element r (one binder; `row` = r); fields: `member` (a), `binders`, `row`, `lo`, `hi` (of k, two binders),
    `jlo`, `jhi`, `cell` (the trigger, normalized) and `cons` (normalized); None for another shape.  `block` (the member form, `member_sarr_global_group`): the block term `B` of a structure global's array
    member of structures replaces `GB_g()`: the trigger is `loc(member(loc(B, k), a), j)`."""
    head = _INDEX_HEAD_RE.match(text.strip())
    if head is None:
        return None
    binders = [x.split(":")[0].strip() for x in head.group("bs").split(",")]
    if len(binders) not in (1, 2) or len(set(binders)) != len(binders):
        return None
    recv = norm_viper(head.group("trigger"))
    base = re.escape(g) + r"\(\)" if block is None else re.escape(norm_viper(block))
    m = re.fullmatch(rf"loc\(member\(loc\({base},(?P<x>{IDENT}|[0-9]+)\),(?P<a>[0-9]+)\),(?P<j>{IDENT})\)", recv)
    if m is None or m.group("j") != binders[-1] or (len(binders) == 2 and m.group("x") != binders[0]) or (len(binders) == 1 and not re.fullmatch(r"[0-9]+", m.group("x"))):
        return None
    parts = _split_top(head.group("body"), "==>")
    if len(parts) < 2:
        return None
    try:
        ante = [norm_viper(c) for c in _flatten_and(parts[0])]
    except ValueError:
        return None
    if len(ante) != 2 * len(binders):
        return None
    bounds: list[tuple[str, str]] = []
    for i, b in enumerate(binders):
        lo = re.fullmatch(r"(?P<lo>[0-9]+)<=" + re.escape(b), ante[2 * i])
        hi = re.fullmatch(re.escape(b) + r"<(?P<hi>[1-9][0-9]*)", ante[2 * i + 1])
        if lo is None or hi is None:
            return None
        bounds.append((lo.group("lo"), hi.group("hi")))
    out: dict = {"member": int(m.group("a")), "binders": binders, "row": None if len(binders) == 2 else int(m.group("x")), "jlo": bounds[-1][0], "jhi": bounds[-1][1], "cell": recv,
                 "cons": norm_viper(_strip_wrap("==>".join(parts[1:])))}
    if len(binders) == 2:
        out["lo"], out["hi"] = bounds[0]
    return out


def sarr_global_group(clauses: list[tuple[str, int, str]], i: int, end: int, fields: dict[str, str], counts, q0: dict[str, str], g: str, fail):
    """The row group of a global (or `static` local) array of structures with an array member of scalars in `program_start` (see the comment above), starting at clause `i` (the first row of the first leaf); `q0` is
    `parse_block_row` of the length facts clause that preceded it.  Returns what `aggregate_global_group` returns for a global: (the next clause index, (g, N, field suffix, [(line, target)], None, the element's
    shape) or None, [(line, why)])."""
    n, b, k = int(q0["hi"]), q0["b"], q0["k"]
    first = clauses[i][1] if i < end else clauses[end - 1][1]
    if q0["lo"] != "0" or n < 1:
        return fail(first, f"the length facts of the elements are over `0 <= k && k < N` with a literal N >= 1, found `{q0['lo']} <= k && k < {q0['hi']}`", i)
    slot = f"loc({b},{k})"
    keys, why = range_lens_members(q0["cons"], slot, scalar_arrays=True)
    if why is not None or keys is None:
        return fail(first, f"the length facts of the elements of an array of structures: {why}", i)
    leaves = element_leaves(keys)
    arrays = {lf: _SCALAR_ARRAY_COUNTS[lf] for lf in leaves if lf in _SCALAR_ARRAY_COUNTS}
    if not arrays or any(len(lf) != 1 for lf in arrays) or any(len(lf) != 1 for lf in leaves if lf not in arrays and len(lf) > 1 and lf[:-1] in arrays):
        return fail(first, "an array leaf of scalars at the first level of the element is the only array leaf read here (a deeper one is Part E's later slice)", i)
    suffixes: dict[tuple[int, ...], str] = {}
    j = i
    for leaf in leaves:
        arr = leaf in arrays
        for off, (what, shape) in enumerate((("the value permission", "acc({c}.v_{t})"), ("the flag permission", "acc({c}.d_{t})"), ("the flags (every one true)", "{c}.d_{t}"))):
            if j >= end:
                return fail(first, f"the group ends before {what} of the leaf {leaf}", j)
            if arr:
                q = parse_sarr_row(clauses[j][2], g)
                ok = q is not None and q["row"] is None and q["member"] == leaf[0] and q["lo"] == "0" and q["hi"] == str(n) and q["jlo"] == "0" and q["jhi"] == str(arrays[leaf])
                cell = q["cell"] if q is not None else ""
            else:
                q = parse_slot_row(clauses[j][2])
                cell = leaf_receiver(slot, leaf)
                ok = q is not None and q["trig"] == cell and q["lo"] == "0" and q["hi"] == str(n) and q["k"] == k
            if not ok:
                bound = f"`0 <= k && k < {n}`" + (f" and `0 <= j && j < {arrays[leaf]}`" if arr else "")
                return fail(clauses[j][1], f"the row after the length facts is not {what} of the leaf {leaf} over {bound} with its cell as the trigger", j + 1)
            if off == 0:
                mv = re.fullmatch(rf"acc\({re.escape(cell)}\.v_(?P<t>[\w$']+)\)", q["cons"])
                if mv is None or mv.group("t") not in fields:
                    return fail(clauses[j][1], f"the first row of the leaf {leaf} is not `acc({cell}.v_t)` of a declared field", j + 1)
                suffixes[leaf] = mv.group("t")
                if arr and suffixes[leaf] != _SCALAR_ARRAY_FIELDS.get(leaf):
                    return fail(clauses[j][1], f"the array leaf {leaf} is of the field `{suffixes[leaf]}`, not that of the allocation's own array member `{_SCALAR_ARRAY_FIELDS.get(leaf)}` (decision 0064 item 17)", j + 1)
            elif q["cons"] != shape.format(c=cell, t=suffixes[leaf]):
                return fail(clauses[j][1], f"the row after the value permission of the leaf {leaf} is not {what}", j + 1)
            j += 1

    def cell_of(leaf: tuple[int, ...], e: str | int, c: str | int | None = None) -> str:
        if leaf in arrays:
            return f"loc(member(loc({b},{e}),{leaf[0]}),{c})"
        return leaf_receiver(f"loc({b},{e})", leaf)

    targets: list[tuple[int, str | None]] = []
    ptr_suffix: str | None = None
    e = li = cj = 0  # the next listed item is leaf `li` of element `e` (its array cell `cj`)
    rests: list[tuple[int, ...]] = []  # the leaves whose quantifier of the rest / of an unknown value has been read
    unknown = False
    zero_rest = False
    while j < end:
        ln, text = clauses[j][1], norm_viper(clauses[j][2])
        if text == f"acc(lvloc({g}()).lv)":
            break
        q1 = parse_slot_row(clauses[j][2])
        q2 = parse_sarr_row(clauses[j][2], g)
        if not rests and not unknown and e < n:
            leaf = leaves[li]
            t = suffixes[leaf]
            consumed = False
            if leaf in arrays:
                m_cells = arrays[leaf]
                if cj < m_cells:
                    cell = cell_of(leaf, e, cj)
                    em = re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==(?P<v>.+)", text)
                    if em is not None:
                        good, target = leaf_value(fields, t, cell, text, counts)
                        if not good or "||" in em.group("v") or "<=" in em.group("v"):
                            return fail(ln, f"the listed value `{em.group('v')}` is not a literal of its type, `null` or `loc(GB_h(), 0)` of a declared global", j + 1)
                        if target is not None:
                            if ptr_suffix not in (None, t):
                                return fail(ln, "addresses in pointer leaves of two types", j + 1)
                            ptr_suffix = t
                        targets.append((ln, target))
                        cj += 1
                        consumed = True
                        done = cj == m_cells
                    elif q2 is not None and q2["row"] == e and q2["member"] == leaf[0]:
                        # the cells of this element's array the list leaves out: from the cell after the last listed to the end of the array, equal to the zero of the type
                        zero = zero_literal(fields, t)
                        qcell = q2["cell"]
                        if int(q2["jlo"]) != cj or q2["jhi"] != str(m_cells) or zero is None or q2["cons"] != f"{qcell}.v_{t}=={zero}":
                            return fail(ln, f"the quantifier of the cells of element {e}'s array that the list leaves out is over `{cj} <= j && j < {m_cells}` and states `{qcell}.v_{t} == {zero}`", j + 1)
                        consumed = True
                        done = True
                if consumed:
                    j += 1
                    if done:
                        cj = 0
                        li += 1
                        if li == len(leaves):
                            e, li = e + 1, 0
                    continue
            else:
                cell = cell_of(leaf, e)
                em = re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==(?P<v>.+)", text)
                if em is not None:
                    good, target = leaf_value(fields, t, cell, text, counts)
                    if not good or "||" in em.group("v") or "<=" in em.group("v"):
                        return fail(ln, f"the listed value `{em.group('v')}` is not a literal of its type, `null` or `loc(GB_h(), 0)` of a declared global", j + 1)
                    if target is not None:
                        if ptr_suffix not in (None, t):
                            return fail(ln, "addresses in pointer leaves of two types", j + 1)
                        ptr_suffix = t
                    targets.append((ln, target))
                    li += 1
                    if li == len(leaves):
                        e, li = e + 1, 0
                    j += 1
                    continue
            if li != 0 or cj != 0:
                return fail(ln, f"`{text}` is not what element {e} has next: its leaf {leaf} listed (cell {cj}), the leaves in declaration order, each once", j + 1)
        if q1 is None and q2 is None:
            return fail(ln, f"`{text}` is not a listed value (the elements from 0, each leaf in declaration order, once), a quantifier of the rest or `acc(lvloc({g}()).lv)`", j + 1)
        if rests and len(rests) == len(leaves):
            return fail(ln, "a row after the quantifiers of the values (the group ends with `acc(lvloc(GB_g()).lv)`)", j + 1)
        # the quantifier of the elements the list does not reach (a zero rest) or the type's own range of an unknown value, per leaf in declaration order
        at = len(rests)
        leaf = leaves[at]
        t = suffixes[leaf]
        zero = zero_literal(fields, t)
        if leaf in arrays:
            q = q2
            ok = q is not None and q["row"] is None and q["member"] == leaf[0] and q["hi"] == str(n) and q["jlo"] == "0" and q["jhi"] == str(arrays[leaf])
            cell = q["cell"] if q is not None else ""
        else:
            q = q1
            cell = leaf_receiver(slot, leaf)
            ok = q is not None and q["trig"] == cell and q["hi"] == str(n) and q["k"] == k
        if not ok:
            return fail(ln, f"the quantifier of the values of the leaf {leaf} is over its cell up to `k < {n}`" + (f" and `0 <= j < {arrays[leaf]}`" if leaf in arrays else "") + " (the leaves in declaration order, each once)", j + 1)
        if zero is not None and q["cons"] == f"{cell}.v_{t}=={zero}":
            if unknown or int(q["lo"]) != e:
                return fail(ln, f"the zero rest of the leaf {leaf} starts at `{q['lo']}` but {e} elements are listed (it starts where the list ends, for every leaf)", j + 1)
            if e >= n:
                return fail(ln, "a zero rest although every element is listed", j + 1)
            zero_rest = True
        else:
            # the range of an unknown value is the TYPE'S OWN (question 373's rule 4: `leaf_value` takes any literal range and is not reused alone)
            if re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==[^|&<]+", q["cons"]) or not _block_type_range(q["cons"], cell, t) or q["lo"] != "0" or e != 0 or zero_rest:
                return fail(ln, f"the quantifier of the values of the leaf {leaf} is neither the zero rest (`{cell}.v_{t} == {zero}`) nor the type's own range of an unknown value alone over `0 <= k && k < {n}`", j + 1)
            unknown = True
        rests.append(leaf)
        j += 1
    if j >= end:
        return fail(first, f"the group has no final `acc(lvloc({g}()).lv)`", end)
    if li != 0 or cj != 0:
        return fail(clauses[j][1], f"the element {e} has only {li} of its {len(leaves)} leaves listed", j + 1)
    # a `bool` leaf of an unknown value states no quantifier (decision 0063 item 9: the type's range of a `bool` is none; the exemption below is the same): the trailing `bool` leaves of an unknown group
    trailing_bool = 0
    while unknown and trailing_bool < len(leaves) and fields.get(suffixes[leaves[len(leaves) - 1 - trailing_bool]]) == "Bool":
        trailing_bool += 1
    if rests and len(rests) != len(leaves) - trailing_bool:
        return fail(clauses[j][1], f"the quantifier of the values is given for {len(rests)} of the {len(leaves)} leaves (every leaf, in declaration order)", j + 1)
    for leaf in leaves:
        t = suffixes[leaf]
        if e < n and not rests and zero_literal(fields, t) is not None and not (fields.get(t) == "Bool" and e == 0):
            return fail(clauses[j][1], f"no zero rest and no range of an unknown value: the elements from {e} on have no value row for the leaf {leaf}", j + 1)
    return j + 1, (g, n, ptr_suffix or suffixes[leaves[0]], targets, None, frozenset((lf, suffixes[lf]) for lf in leaves)), []


# Decision 0064 items 3, 9 and 17 (Part E, slice 3c-4): the row group of a STRUCTURE GLOBAL's member array of structures whose element has an ARRAY LEAF of scalars (`static struct T gt` with `struct T { struct P v[2]; int k; }`,
# `struct P { int n; int a[3]; }`).  It follows the structure's cell row, as `aggregate_global_group`'s member form does, and is `sarr_global_group`'s per LEAF path of the element, in declaration order: the three rows of a cell
# leaf (`forall k :: { loc(member(loc(B, k), l), 0) } 0 <= k && k < N ==> ...`) and of the array leaf (two bound variables over `0 <= k < N` and `0 <= j < M`); then either the VALUES, element by element (the leaves in
# declaration order, once each, the array leaf's cells from 0 in order, `loc(member(loc(B, e), a), c).v_t == v`; the cells the list leaves out by one one-binder quantifier `c <= j && j < M ==> ... == 0`), every element listed; or,
# per leaf in declaration order, the quantifier of the type's OWN range over every element (`0 <= k < N`, and `0 <= j < M` for the array leaf), alone (question 373's rule 4: `leaf_value`'s any-literal range is not reused).
# The array leaf's N, M and field are those of the unit's own allocation for the member `key` (`_ELEM_ARRAYS`).  A zero rest over unreached ELEMENTS has no emitted text for this form and is refused.
def _member_sarr_lens(key: tuple[int, ...], q0: dict[str, str]) -> bool:
    """Whether the length facts `q0` of the structure global's array member `key` hold an array leaf of scalars that the unit's allocation states (`_ELEM_ARRAYS`)."""
    slot = f"loc({q0['b']},{q0['k']})"
    keys, why = range_lens_members(q0["cons"], slot)
    counts = range_lens_counts(q0["cons"], slot)
    # (at least two member blocks: an element whose ONLY member is the array has the text of a matrix member's rows and keeps the matrix rules)
    return why is None and keys is not None and len(keys) >= 2 and any(counts.get(lf, 1) != 1 and (key, lf) in _ELEM_ARRAYS for lf in element_leaves(keys))


def member_sarr_global_group(clauses: list[tuple[str, int, str]], i: int, end: int, fields: dict[str, str], counts, q0: dict[str, str], g: str, key: tuple[int, ...], fail):
    """The row group of a structure global's member array of structures with an array leaf of scalars in `program_start` (see the comment above), starting at clause `i` (the first row of the first leaf); `q0` is
    `parse_block_row` of the length facts clause that preceded it.  Returns what `aggregate_global_group` returns for a member: (the next clause index, (g, N, field suffix, [(line, target)], key, the element's shape), [])
    or `fail(...)`'s."""
    n, b, k = int(q0["hi"]), q0["b"], q0["k"]
    first = clauses[i][1] if i < end else clauses[end - 1][1]
    if q0["lo"] != "0" or n < 1:
        return fail(first, f"the length facts of the elements are over `0 <= k && k < N` with a literal N >= 1, found `{q0['lo']} <= k && k < {q0['hi']}`", i)
    slot = f"loc({b},{k})"
    keys, why = range_lens_members(q0["cons"], slot)
    if why is not None or keys is None:
        return fail(first, f"the length facts of the elements of an array of structures: {why}", i)
    leaves = element_leaves(keys)
    lens_counts = range_lens_counts(q0["cons"], slot)
    arrays: dict[tuple[int, ...], tuple[int, str]] = {}
    for lf in leaves:
        if lens_counts.get(lf, 1) == 1:
            continue
        entry = _ELEM_ARRAYS.get((key, lf))
        if len(lf) != 1 or entry is None or entry[0] != n or entry[1] != lens_counts[lf]:
            return fail(first, f"the array leaf {lf} of the elements has {lens_counts[lf]} cells, not the {entry[1] if entry else '?'} of the unit's allocation for the member {key} over {entry[0] if entry else '?'} elements (decision 0064 items 3 and 17)", i)
        arrays[lf] = (entry[1], entry[2])
    if not arrays:
        return fail(first, "no array leaf of scalars in the length facts of the elements", i)
    suffixes: dict[tuple[int, ...], str] = {}
    j = i
    for leaf in leaves:
        arr = leaf in arrays
        for off, (what, shape) in enumerate((("the value permission", "acc({c}.v_{t})"), ("the flag permission", "acc({c}.d_{t})"), ("the flags (every one true)", "{c}.d_{t}"))):
            if j >= end:
                return fail(first, f"the group ends before {what} of the leaf {leaf}", j)
            if arr:
                q = parse_sarr_row(clauses[j][2], g, b)
                ok = q is not None and q["row"] is None and q["member"] == leaf[0] and q["lo"] == "0" and q["hi"] == str(n) and q["jlo"] == "0" and q["jhi"] == str(arrays[leaf][0])
                cell = q["cell"] if q is not None else ""
            else:
                q = parse_slot_row(clauses[j][2])
                cell = leaf_receiver(slot, leaf)
                ok = q is not None and q["trig"] == cell and q["lo"] == "0" and q["hi"] == str(n) and q["k"] == k
            if not ok:
                bound = f"`0 <= k && k < {n}`" + (f" and `0 <= j && j < {arrays[leaf][0]}`" if arr else "")
                return fail(clauses[j][1], f"the row after the length facts is not {what} of the leaf {leaf} over {bound} with its cell as the trigger", j + 1)
            if off == 0:
                mv = re.fullmatch(rf"acc\({re.escape(cell)}\.v_(?P<t>[\w$']+)\)", q["cons"])
                if mv is None or mv.group("t") not in fields:
                    return fail(clauses[j][1], f"the first row of the leaf {leaf} is not `acc({cell}.v_t)` of a declared field", j + 1)
                suffixes[leaf] = mv.group("t")
                if arr and suffixes[leaf] != arrays[leaf][1]:
                    return fail(clauses[j][1], f"the array leaf {leaf} is of the field `{suffixes[leaf]}`, not that of the unit's allocation `{arrays[leaf][1]}` (decision 0064 item 17)", j + 1)
            elif q["cons"] != shape.format(c=cell, t=suffixes[leaf]):
                return fail(clauses[j][1], f"the row after the value permission of the leaf {leaf} is not {what}", j + 1)
            j += 1

    def cell_of(leaf: tuple[int, ...], e: int, c: int | None = None) -> str:
        return leaf_receiver(f"loc({b},{e})", leaf, "0" if c is None else str(c))

    targets: list[tuple[int, str | None]] = []
    ptr_suffix: str | None = None
    e = li = cj = 0  # the next listed item is leaf `li` of element `e` (its array cell `cj`)
    rests: list[tuple[int, ...]] = []  # the leaves whose quantifier of an unknown value has been read
    mine = {leaf_receiver(slot, lf) for lf in leaves if lf not in arrays}
    zero_seen = unknown_seen = False
    while j < end:
        ln, text = clauses[j][1], norm_viper(clauses[j][2])
        q1 = parse_slot_row(clauses[j][2])
        q2 = parse_sarr_row(clauses[j][2], g, b)
        if not rests and e < n:
            leaf = leaves[li]
            t = suffixes[leaf]
            consumed = False
            done = False
            if leaf in arrays:
                m_cells = arrays[leaf][0]
                if cj < m_cells:
                    cell = cell_of(leaf, e, cj)
                    em = re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==(?P<v>.+)", text)
                    if em is not None:
                        good, target = leaf_value(fields, t, cell, text, counts)
                        if not good or "||" in em.group("v") or "<=" in em.group("v"):
                            return fail(ln, f"the listed value `{em.group('v')}` is not a literal of its type, `null` or `loc(GB_h(), 0)` of a declared global", j + 1)
                        if target is not None:
                            if ptr_suffix not in (None, t):
                                return fail(ln, "addresses in pointer leaves of two types", j + 1)
                            ptr_suffix = t
                        targets.append((ln, target))
                        cj += 1
                        consumed = True
                        done = cj == m_cells
                    elif q2 is not None and q2["row"] == e and q2["member"] == leaf[0]:
                        # the cells of this element's array that the list leaves out: from the cell after the last listed to the end of the array, equal to the zero of the type
                        zero = zero_literal(fields, t)
                        qcell = q2["cell"]
                        if cj == 0 or int(q2["jlo"]) != cj or q2["jhi"] != str(m_cells) or zero is None or q2["cons"] != f"{qcell}.v_{t}=={zero}":
                            return fail(ln, f"the quantifier of the cells of element {e}'s array that the list leaves out is over `{cj} <= j && j < {m_cells}` after a listed cell and states `{qcell}.v_{t} == {zero}`", j + 1)
                        consumed = True
                        done = True
                if consumed:
                    j += 1
                    if done:
                        cj = 0
                        li += 1
                        if li == len(leaves):
                            e, li = e + 1, 0
                    continue
            else:
                cell = cell_of(leaf, e)
                em = re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==(?P<v>.+)", text)
                if em is not None:
                    good, target = leaf_value(fields, t, cell, text, counts)
                    if not good or "||" in em.group("v") or "<=" in em.group("v"):
                        return fail(ln, f"the listed value `{em.group('v')}` is not a literal of its type, `null` or `loc(GB_h(), 0)` of a declared global", j + 1)
                    if target is not None:
                        if ptr_suffix not in (None, t):
                            return fail(ln, "addresses in pointer leaves of two types", j + 1)
                        ptr_suffix = t
                    targets.append((ln, target))
                    li += 1
                    if li == len(leaves):
                        e, li = e + 1, 0
                    j += 1
                    continue
            if li != 0 or cj != 0:
                return fail(ln, f"`{text}` is not what element {e} has next: its leaf {leaf} listed (cell {cj}), the leaves in declaration order, each once", j + 1)
        # no listed value follows: this is the quantifier of an unknown value's range per leaf (nothing listed), or the next group of the structure global
        at = len(rests)
        if e != 0 or at >= len(leaves):
            break
        leaf = leaves[at]
        t = suffixes[leaf]
        if leaf in arrays:
            q = q2
            ok = q is not None and q["row"] is None and q["member"] == leaf[0] and q["hi"] == str(n) and q["jlo"] == "0" and q["jhi"] == str(arrays[leaf][0])
            cell = q["cell"] if q is not None else ""
        else:
            q = q1
            cell = leaf_receiver(slot, leaf)
            ok = q is not None and q["trig"] == cell and q["hi"] == str(n) and q["k"] == k
        if not ok:
            if at == 0 and not (q1 is not None and q1["trig"] in mine) and q2 is None:
                break  # not a row of this group: the next group of the structure global starts here
            return fail(ln, f"the quantifier of the values of the leaf {leaf} is over its cell up to `k < {n}`" + (f" and `0 <= j < {arrays[leaf][0]}`" if leaf in arrays else "") + " (the leaves in declaration order, each once)", j + 1)
        # an unknown value's range is the TYPE'S OWN (question 373's rule 4); a known zero (a `static` structure with no initializer, C level) is the zero rest from element 0 for every leaf, in declaration
        # order, the array leaf's with two bound variables; the two are never mixed
        zero = zero_literal(fields, t)
        if zero is not None and q["cons"] == f"{cell}.v_{t}=={zero}" and q["lo"] == "0" and not unknown_seen:
            zero_seen = True
        elif not (re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==[^|&<]+", q["cons"]) or not _block_type_range(q["cons"], cell, t) or q["lo"] != "0" or zero_seen):
            unknown_seen = True
        else:
            return fail(ln, f"the quantifier of the values of the leaf {leaf} is neither the zero rest from element 0 (`{cell}.v_{t} == {zero}`, every leaf) nor the type's own range of an unknown value over `0 <= k && k < {n}` (every leaf); listed values need every element listed", j + 1)
        rests.append(leaf)
        j += 1
    if li != 0 or cj != 0:
        return fail(clauses[min(j, end - 1)][1], f"the element {e} has only {li} of its {len(leaves)} leaves listed", j)
    if rests and len(rests) != len(leaves):
        return fail(clauses[min(j, end) - 1][1], f"the quantifier of the values is given for {len(rests)} of the {len(leaves)} leaves (every leaf, in declaration order)", j)
    if not rests and e < n:
        return fail(clauses[min(j, end - 1)][1], f"the elements from {e} on have no value row: every element is listed, or every leaf has the type's own range (a zero rest over unreached elements is not read for this form)", j)
    return j, (g, n, ptr_suffix or suffixes[leaves[0]], targets, key, frozenset((lf, suffixes[lf]) for lf in leaves)), []


_GB_ROOT_RE = re.compile(r"(GB_[\w$']+)\(\)")


def lint_globals(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> tuple[bool, list[str] | None]:
    """`program_start`'s rows and the global facts of every method (`_lint_globals_rows`); a group of rows is read under the tables of the structure type that `program_start`'s head
    names for its global (record 0064 item 17), and the run's own tables are back when it is done."""
    try:
        return _lint_globals_rows(src, decls, add)
    finally:
        _restore_tables(_DEFAULT_TABLES)


def _lint_globals_rows(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> tuple[bool, list[str] | None]:
    ok_domains = [d for d in decls if d.kind == "domain" and lint_domain(src, d, lambda _l, _w: None)]
    in_domain: set[int] = set()
    for d in ok_domains:
        in_domain.update(range(d.line + 1, block_close_line(src, d) + 1))
    gbs: dict[str, int] = {}  # name -> line, in declaration order
    for lineno, code in enumerate(src.code, start=1):
        if not UNIQUE_RE.search(code):
            if GB_FUNCTION_RE.match(code) and lineno in in_domain:
                add(lineno, "a `GB_` function of `domain Block` must be `unique`: two distinct globals are two blocks "
                            "(decision 0041 item 4)")
            continue
        m = GB_DECL_RE.match(code)
        if m is None or lineno not in in_domain:
            add(lineno, "`unique`: admitted only as `unique function GB_<name>(): Block` inside `domain Block` "
                        "(decision 0041 item 4); distinctness anywhere else would be an assumption")
        elif m.group("name") in gbs:
            add(lineno, f"`unique function {m.group('name')}` declared twice")
        else:
            gbs[m.group("name")] = lineno
    ps = [d for d in decls if d.kind == "method" and d.name == PROGRAM_START]
    if not gbs:
        for d in ps:
            add(d.line, "`method program_start` in a program with no `unique function GB_...`: it exists only for globals "
                        "(decision 0041 item 4)")
        return False, None
    if len(ps) != 1:
        add(min(gbs.values()), "a program with globals (`unique function GB_...`) has exactly one `method program_start()` "
                               f"(decision 0041 item 4), found {len(ps)}")
    fields = {m.group("suffix"): m.group("type") for l in src.code if (m := FIELD_DECL_RE.match(l))}
    counts = struct_array_counts(src, decls)
    facts_atoms: list[str] | None = global_facts_atoms(list(gbs))  # replaced below by the unit's facts, with the struct globals' lengths and slot facts
    for d in ps:
        want_head = "method program_start()"
        header = " ".join(src.code[d.line - 1].split())
        clauses = clause_texts(src, d)
        problem = None
        # A row is `acc(<cell>.v_T) && acc(<cell>.d_T) && <cell>.d_T && <value> && acc(lvloc(GB_x()).lv)` of a scalar global, or the
        # rows of a struct global's leaves (decision 0044 items 8 and 13); first read every row, then the facts they imply.
        rows: dict[str, tuple[int, str, str | None]] = {}  # global -> (line, field suffix, target of a `loc(GB_h(), 0)` value)
        srows: dict[str, tuple[int, list[tuple[tuple[int, ...], str, str | None]]]] = {}  # struct global -> (line, leaves)
        arows: dict[str, tuple[int, str, int, list[tuple[int, str | None]]]] = {}  # array global -> (line, field suffix, N, [(line, target)])
        # a struct global's array leaves (decision 0063 item 9): global -> {member key: (line, field suffix, N, [(line, target)])}
        sarrs: dict[str, dict[tuple[int, ...], tuple[int, str, int, list[tuple[int, str | None]]]]] = {}
        row_problems: list[tuple[int, str]] = []
        ashapes: dict[str, frozenset] = {}  # an array global of structures -> its element's shape: the (leaf path, field suffix) pairs
        pending_lens: dict[tuple[str, tuple[int, ...]], tuple[int, dict[str, str]]] = {}  # (global, member key or ()) -> (line, parse_block_row) of a length facts clause not yet followed by its group
        if d.has_body or header != want_head:
            problem = f"it must be a bodyless `{want_head}`"
        elif trusted_tag(src, d.line) is None:
            problem = "it must carry `// cerastes:trusted-contract <reason>`"
        elif not clauses or clauses[-1][0] != "decreases" or norm_viper(clauses[-1][2]) != "_" \
                or any(k != "ensures" for k, _l, _t in clauses[:-1]):
            problem = "its clauses are `ensures` rows and a final `decreases _`, nothing else"
        else:
            at, stop = 1, len(clauses) - 1
            while at < stop:
                _k, ln, text = clauses[at]
                at += 1
                row = norm_viper(text)
                root_match = _GB_ROOT_RE.search(row)
                root_type = _GB_TABLE_TYPES.get(root_match.group(1)) if root_match is not None else None
                _restore_tables(_tables_of_type(src, decls, root_type) if root_type is not None else _DEFAULT_TABLES)
                if row.startswith("forall"):
                    # a structure global's array member of structures: its length facts are a clause of their own right after the global facts, and the
                    # member's row group follows the structure's cell row (decision 0064 item 9, as built in Part C2)
                    ql = parse_block_row(text)
                    if ql is not None and "len(member(" in ql["cons"]:
                        gm = GB_TERM_RE.match(ql["b"])
                        mk = (gm.group(1), ()) if gm is not None and gm.group(1) in gbs else next(
                            ((cand, parse_struct_member(ql["b"], f"loc({cand}(),0)")) for cand in gbs
                             if parse_struct_member(ql["b"], f"loc({cand}(),0)") is not None), None)
                        if mk is not None and mk not in pending_lens:
                            pending_lens[mk] = (ln, ql)
                            continue
                    # a global matrix: the length facts of its rows, then a row over TWO bound variables (decision 0064 item 9, Part E slice 3a)
                    mxk = next(((pk, pv) for pk, pv in pending_lens.items() if pk[1] and not _member_sarr_lens(pk[1], pv[1])
                                and parse_gb_index_row(_pseudo_member_text(text, pk[0], pk[1])) is not None
                                and parse_gb_index_row(_pseudo_member_text(text, pk[0], pk[1]))["g"] == _pseudo_name(pk[0], pk[1])), None)
                    if mxk is not None:
                        # a structure global's matrix member (decision 0064 items 3, 9 and 17, Part E slice 3b-3): its row group follows the structure's cell row
                        pk, pv = mxk
                        pending_lens.pop(pk)
                        at, group, why = matrix_member_global_group(clauses, at - 1, stop, fields, gbs, counts, pv, pk[0], pk[1])
                        row_problems.extend(why)
                        if group is not None:
                            ag, an, asuffix, atargets, akey, _ashape = group
                            if ag not in srows:
                                row_problems.append((ln, f"the matrix member {akey} of the structure global `{ag}` has its row group before the structure's cell row (decision 0063 item 9)"))
                            elif akey in sarrs.get(ag, {}):
                                row_problems.append((ln, f"a second row group for the matrix member {akey} of `{ag}` (two full permissions would make `main` vacuous)"))
                            else:
                                sarrs.setdefault(ag, {})[akey] = (ln, asuffix, an, atargets)
                        continue
                    sarr_lens = next((pk for pk, (_pl, pq) in pending_lens.items() if not pk[1] and _is_sarr_lens(pq) and f"{pk[0]}()" in row), None)
                    # audit round A1, finding 10 (b) (the fourth session's Task C): a pending length fact of ANOTHER global does not claim this row: the sarr's row names its own global
                    # (`G2.cpp`: the length facts of five global shapes are emitted first, then each group in declaration order, and the first group's row was read as the sarr's of the last)
                    mx = parse_gb_index_row(text) if pending_lens and sarr_lens is None else None
                    if mx is not None and len(mx["binders"]) == 2 and (mx["g"], ()) in pending_lens:
                        at, group, why = matrix_global_group(clauses, at - 1, stop, fields, gbs, counts, pending_lens.pop((mx["g"], ())))
                        row_problems.extend(why)
                        if group is not None:
                            ag, an, asuffix, atargets, _akey, _ashape = group
                            if ag in rows or ag in srows or ag in arows:
                                row_problems.append((ln, f"a second `program_start` row for `{ag}` (two full permissions would make `main` vacuous)"))
                            else:
                                arows[ag] = (ln, asuffix, an, atargets)
                        continue
                    sq = parse_slot_row(text) if pending_lens else None
                    lens_hit = None
                    if sarr_lens is not None and (sq is not None or parse_sarr_row(text, sarr_lens[0]) is not None):
                        lens_hit = sarr_lens  # the first row of the first leaf of an element with an array member of scalars (slice 3c-3), a cell leaf's or an array leaf's
                    elif any(pk[1] and _member_sarr_lens(pk[1], pq) and parse_sarr_row(text, pk[0], pq["b"]) is not None for pk, (_pl, pq) in pending_lens.items()):
                        # the first row of an element whose ARRAY LEAF comes first (slice 3c-4, C level: `struct W { int a[4]; int n; }`): two bound variables
                        lens_hit = next(pk for pk, (_pl, pq) in pending_lens.items() if pk[1] and _member_sarr_lens(pk[1], pq) and parse_sarr_row(text, pk[0], pq["b"]) is not None)
                    elif sq is not None:
                        for pk, (_pl, pq) in pending_lens.items():
                            pkeys, pwhy = range_lens_members(pq["cons"], f"loc({pq['b']},{pq['k']})")
                            if pwhy is None and pkeys and sq["trig"] == leaf_receiver(f"loc({pq['b']},{pq['k']})", element_leaves(pkeys)[0]):
                                lens_hit = pk
                                break
                    # an array global's row group (decision 0063 items 9 and 15): several rows, one global
                    at, group, why = array_global_group(clauses, at - 1, stop, fields, gbs, counts,
                                                        pending_lens.pop(lens_hit)[1] if lens_hit is not None else None)
                    row_problems.extend(why)
                    if group is not None and group[4] is not None:
                        ag, an, asuffix, atargets, akey, _ashape = group
                        if ag not in srows:
                            row_problems.append((ln, f"the array member {akey} of the structure global `{ag}` has its row group before the structure's cell row, or the "
                                                     "structure has no cell leaf (the cell row ends with `acc(lvloc(GB_g()).lv)`; decision 0063 item 9)"))
                        elif akey in sarrs.get(ag, {}):
                            row_problems.append((ln, f"a second row group for the array member {akey} of `{ag}` (two full permissions would make `main` vacuous)"))
                        else:
                            sarrs.setdefault(ag, {})[akey] = (ln, asuffix, an, atargets)
                    elif group is not None:
                        ag, an, asuffix, atargets, _akey, ashape = group
                        if ag in rows or ag in srows or ag in arows:
                            row_problems.append((ln, f"a second `program_start` row for `{ag}` (two full permissions would make `main` vacuous)"))
                        else:
                            arows[ag] = (ln, asuffix, an, atargets)
                            if ashape is not None:
                                ashapes[ag] = ashape
                    continue
                if row.startswith("acc(loc(member("):
                    r = struct_row(row, fields, counts)
                    if isinstance(r, str):
                        row_problems.append((ln, f"a `program_start` struct row is wrong: {r}"))
                        continue
                    g, leaves = r
                    if g not in gbs:
                        row_problems.append((ln, f"a `program_start` struct row names `{g}`, which is not a declared `GB_` global"))
                    elif g in rows or g in srows or g in arows:
                        row_problems.append((ln, f"a second `program_start` row for `{g}` (two full permissions would make `main` vacuous)"))
                    else:
                        srows[g] = (ln, leaves)
                    continue
                lone = re.fullmatch(r"acc\(lvloc\((GB_[\w$']+)\(\)\)\.lv\)", row)
                if lone:
                    # a structure global with no cell leaf (decision 0063 item 9): its cell row is the liveness cell alone, then the array groups
                    lg = lone.group(1)
                    if lg not in gbs:
                        row_problems.append((ln, f"a `program_start` liveness row names `{lg}`, which is not a declared `GB_` global"))
                    elif lg in rows or lg in srows or lg in arows:
                        row_problems.append((ln, f"a second `program_start` row for `{lg}` (two full permissions would make `main` vacuous)"))
                    else:
                        srows[lg] = (ln, [])
                    continue
                m = re.match(r"acc\(loc\((?P<g>GB_[\w$']+)\(\),0\)\.v_(?P<s>[\w$']+)\)&&acc\(loc\((?P=g)\(\),0\)\.d_(?P=s)\)&&"
                             r"loc\((?P=g)\(\),0\)\.d_(?P=s)&&(?P<rest>.*)$", row)
                g = m.group("g") if m else ""
                tail = f"acc(lvloc({g}()).lv)"
                if m is None or g not in gbs or not (m.group("rest") == tail or m.group("rest").endswith("&&" + tail)):
                    row_problems.append((ln, "a `program_start` row is `acc(<cell>.v_T) && acc(<cell>.d_T) && <cell>.d_T && <value> && "
                                             "acc(lvloc(GB_x()).lv)` for a declared `GB_x`, <cell> being `loc(GB_x(), 0)`"))
                    continue
                suffix, c = m.group("s"), f"loc({g}(),0)"
                mid = m.group("rest")[:-len(tail)].rstrip("&")
                good, target = leaf_value(fields, suffix, c, mid, counts)
                if not good:
                    row_problems.append((ln, f"the value of the `program_start` row of `{g}` (field `v_{suffix}`{'' if suffix in fields else ', not declared'}) is not "
                                             "a literal of its type, `null`, `loc(GB_h(), 0)` of a declared global, or an unknown value's range / `WF`"))
                    continue
                if g in rows or g in srows or g in arows:
                    row_problems.append((ln, f"a second `program_start` row for `{g}` (two full permissions would make `main` vacuous)"))
                    continue
                rows[g] = (ln, suffix, target)
            for (pg, pkey), (pln, _pq) in pending_lens.items():
                row_problems.append((pln, f"the length facts of the array of structures `{pg}`{' (member ' + str(pkey) + ')' if pkey else ''} are not followed by its row group "
                                          "(decision 0064 item 9)"))
            for g, (lln, lleaves) in srows.items():
                if not lleaves and not sarrs.get(g):
                    row_problems.append((lln, f"the liveness row of `{g}` stands alone, and no array member of it has a row group: a structure global with no cell leaf "
                                              "is its liveness cell and the groups of its array members (decision 0063 item 9)"))
            # the facts follow the rows: with a row that is wrong or missing the expected facts are unknown, and the row is the problem
            missing = [g for g in gbs if g not in rows and g not in srows and g not in arows]
            facts_atoms = None if row_problems or missing else global_facts_atoms_of(
                list(gbs), {g: lv for g, (_l, lv) in srows.items()}, {g: n for g, (_l, _s, n, _t) in arows.items()},
                {g: {k: v[2] for k, v in arrs.items()} for g, arrs in sarrs.items()})
            if facts_atoms is not None and (len(clauses) < 2 or sorted(norm_viper(clauses[0][2]).split("&&")) != facts_atoms):
                problem = ("its first `ensures` row must be the global facts: `len(GB_x()) == 1 && lvloc(GB_x()) == loc(GB_x(), -2)` "
                           "for each declared `GB_x` (`len(GB_x()) == N` for an array global of N elements, decision 0063 item 15), each once, and "
                           "for each struct global the member lengths `len(member(X, k)) == 1` of every "
                           "slot of its row and its slot facts `X != Y` (decision 0044 item 8), nothing else")
        if problem:
            add(d.line, f"`method program_start` is not the trusted start of decision 0041 item 4: {problem}")
            continue
        for ln, why in row_problems:
            add(ln, why)
        shapes: dict[str, frozenset] = {}  # pointer field suffix -> the shape of the struct globals it points at
        # every address value `loc(GB_h(), 0)`, of a scalar global's row or of a struct global's leaf: (owner, line, field suffix, target)
        addrs = [(g, ln, suffix, target) for g, (ln, suffix, target) in rows.items() if target is not None]
        addrs += [(g, ln, suffix, target) for g, (ln, leaves) in srows.items() for _c, suffix, target in leaves if target is not None]
        addrs += [(g, eln, suffix, target) for g, (_l, suffix, _n, elems) in arows.items() for eln, target in elems if target is not None]
        addrs += [(g, eln, v[1], target) for g, arrs in sarrs.items() for v in arrs.values() for eln, target in v[3] if target is not None]
        for g, ln, suffix, target in addrs:
            pointee = suffix[len("ptr_"):]
            if target in rows:
                if rows[target][1] != pointee:
                    add(ln, f"the row of `{g}` points at `{target}`, which is not a declared global of the pointee's field "
                            f"`v_{pointee}` (decision 0041 item 4)")
            elif target in ashapes:
                # `struct P *pg = g;` is `loc(GB_g(), 0)`, the first element of an array global of structures (decision 0064 item 9): the pointee is a
                # structure of the element's shape, as for a pointer to a structure global
                if not pointee.startswith("struct_"):
                    add(ln, f"the row of `{g}` points at the array of structures `{target}` in a field `v_{suffix}` that is not a pointer to a struct "
                            "(decision 0064 item 9)")
                elif shapes.setdefault(suffix, ashapes[target]) != ashapes[target]:
                    add(ln, f"the field `v_{suffix}` points at globals of two different shapes (`{target}` is not of the pointee's type)")
            elif target in arows:
                if arows[target][1] != pointee:  # `loc(GB_h(), 0)`: the first element of an array global (the decay, decision 0063 item 9)
                    add(ln, f"the row of `{g}` points at the array `{target}`, whose elements are not of the pointee's field "
                            f"`v_{pointee}` (decision 0063 item 9)")
            elif target in srows:
                shape = frozenset((c, sfx) for c, sfx, _t in srows[target][1])
                if not pointee.startswith("struct_"):
                    add(ln, f"`{g}` has an address of the struct global `{target}` in a field `v_{suffix}` that is not a pointer to a struct "
                            "(decision 0044 item 13: the address of a struct global is the value of a `ptr_struct_<n>_<tag>` field)")
                elif shapes.setdefault(suffix, shape) != shape:
                    add(ln, f"the field `v_{suffix}` points at struct globals of two different shapes (`{target}` is not of the pointee's type)")
            else:
                add(ln, f"`{g}` points at `{target}`, which is not a declared global with a row (decision 0041 item 4)")
        for g in gbs:
            if g not in rows and g not in srows and g not in arows and not row_problems:
                add(d.line, f"`method program_start` has no row for `{g}` (decision 0041 item 4: one row per global)")
    # `program_start` is reached once, as the first statement of `main`; every other method takes the facts
    methods = [d for d in decls if d.kind == "method"]
    ps_lines = {d.line for d in ps}
    calls = [n for n, code in enumerate(src.code, start=1) if PROGRAM_START_CALL_RE.search(code) and n not in ps_lines]
    entries: list[Decl] = []
    for n in calls:
        owner = next((d for d in methods if d.line <= n <= d.end_line), None)
        if owner is not None and owner.has_body and first_statement(src, owner) == ("program_start()", n):
            entries.append(owner)
        else:
            add(n, "`program_start()` is called only as the first statement of `main`'s method (decision 0041 item 4)")
    if len(calls) > 1:
        add(calls[1], "`program_start()` is called once (a second call would hold every global's permission twice)")
    # The entry method is reached by the program's start only: a call of it (from another method or from itself, after `program_start()`) would
    # run `program_start()` again and inhale every global's permission twice, and it takes no `requires` (it holds the globals from `program_start`).
    decl_lines = {d.line for d in methods}
    for e in entries:
        if any(k == "requires" for k, _l, _t in clause_texts(src, e)):
            add(e.line, f"`method {e.name}` starts the program (its first statement is `program_start()`): it takes no `requires` "
                        "(decision 0041 item 4)")
        call = re.compile(r"(?<![\w$'.])" + re.escape(e.name) + r"\s*\(")
        for n, code in enumerate(src.code, start=1):
            if n not in decl_lines and call.search(code):
                add(n, f"a call of the entry method `{e.name}`: it runs `program_start()` once, as the program starts; a call would "
                       "inhale every global's permission again (decision 0041 item 4)")
    exempt = {PROGRAM_START} | {e.name for e in entries} | {e.name + "__wf" for e in entries}
    for d in methods:
        if d.name in exempt or d.name.startswith((ALLOC_PREFIX, ARR_ZERO_PREFIX)) or is_pinned_array_copy(src, d):
            continue
        reqs = [(ln, t) for k, ln, t in clause_texts(src, d) if k == "requires"]
        if facts_atoms is not None and (not reqs or sorted(norm_viper(reqs[0][1]).split("&&")) != facts_atoms):
            add(reqs[0][0] if reqs else d.line,
                f"`method {d.name}` of a program with globals must take the global facts as its first `requires` "
                "(`len(GB_x()) == 1 && lvloc(GB_x()) == loc(GB_x(), -2)` for each global, before the amounts' rows; "
                "decision 0041 item 4)")
    return True, facts_atoms


# The ghost amounts (decision 0037 items 6 and 14): a method's `Perm` formals are the amounts of the atoms of its contract.
WILDCARD_RE = re.compile(r"(?<![\w$'.])wildcard(?![\w$'])")
PERM_FORMAL_RE = re.compile(r"^\s*(?P<name>[A-Za-z_$][\w$']*)\s*:\s*Perm\s*$")
CLAUSE_START_RE = re.compile(r"^\s*(requires|ensures|invariant|decreases)\b")


def method_header_text(src: Source, d: Decl) -> str:
    """The header of a method: its lines up to the first clause or the opening brace, joined."""
    header = []
    for n in range(d.line, d.end_line + 1):
        line = src.code[n - 1]
        if CLAUSE_START_RE.match(line) or line.strip().startswith("{"):
            break
        header.append(line)
    return " ".join(header)


def parenthesized_list(text: str, start: int) -> list[str]:
    """The top-level comma-separated parts of the parenthesis that opens at `text[start]`."""
    depth, parts, cur = 0, [], []
    for ch in text[start:]:
        if ch == "(":
            depth += 1
            if depth == 1:
                continue
        elif ch == ")":
            depth -= 1
            if depth == 0:
                break
        if depth == 1 and ch == ",":
            parts.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    parts.append("".join(cur))
    return [x for x in parts if x.strip()]


def method_formals(src: Source, d: Decl) -> list[str]:
    """The text of each formal of a method (the first parenthesis of its header, split at top-level commas)."""
    text = method_header_text(src, d)
    start = text.find("(", text.find(d.name) + len(d.name))
    if start < 0:
        return []
    return parenthesized_list(text, start)


RESULT_PART_RE = re.compile(r"^\s*(?P<name>[A-Za-z_$][\w$']*)\s*:\s*(?P<type>.+?)\s*$")


def method_results(src: Source, d: Decl) -> list[tuple[str, str]]:
    """The (name, type) of each result of a method: the parenthesis after `returns` in its header."""
    text = method_header_text(src, d)
    after = text.find(d.name) + len(d.name)
    m = re.search(r"\)\s*returns\s*\(", text[after:])
    if m is None:
        return []
    start = after + m.end() - 1
    return [(r.group("name"), r.group("type")) for part in parenthesized_list(text, start) if (r := RESULT_PART_RE.match(part))]


def perm_result_rows(src: Source, d: Decl, o: str) -> tuple[list[int], int]:
    """(the lines of the `ensures none < o && o <= write` of a ghost `Perm` result, the first other clause that mentions it)."""
    word = re.compile(r"(?<![\w$'.])" + re.escape(o) + r"(?![\w$'])")
    bounds = re.sub(r"[\s()]", "", f"none<{o}&&{o}<=write")
    rows, first_mention = [], 0
    for n in range(d.line + 1, d.end_line + 1):
        line = src.code[n - 1]
        if not CLAUSE_START_RE.match(line):
            continue
        if line.strip().startswith("ensures") and re.sub(r"[\s()]", "", line.strip()[len("ensures"):]) == bounds:
            rows.append(n)
        elif word.search(line) and not first_mention:
            first_mention = n
    return rows, first_mention


def perm_result_has_row(src: Source, d: Decl, o: str) -> bool:
    """Whether the ghost `Perm` result `o` has exactly one `ensures none < o && o <= write` and no clause before it mentions it."""
    rows, first_mention = perm_result_rows(src, d, o)
    return len(rows) == 1 and not (first_mention and first_mention < rows[0])


def lint_ghost_amounts(src: Source, decls: list[Decl], add: Callable[[int, str], None],
                       wildcard_rows: frozenset[int] = frozenset()) -> None:
    for lineno, code in enumerate(src.code, start=1):
        if WILDCARD_RE.search(code) and lineno not in wildcard_rows:
            add(lineno, "`wildcard`: an amount Silicon chooses is an assumption (decision 0037 item 14); ghost amounts "
                        "are `Perm` formals with `requires none < a && a < write`")
    for d in decls:
        if d.kind != "method" or is_pinned_array_copy(src, d):
            continue  # `copy_arr_<t>`'s amount `rd` has its own bounds, pinned with the clause set (decision 0063 item 13), not by the name
        amounts = [m.group("name") for f in method_formals(src, d) if (m := PERM_FORMAL_RE.match(f))]
        for a in amounts:
            word = re.compile(r"(?<![\w$'.])" + re.escape(a) + r"(?![\w$'])")
            bounds = re.sub(r"[\s()]", "", f"none<{a}&&{a}<write")
            bound_lines = []
            first_mention = 0
            for n in range(d.line + 1, d.end_line + 1):
                line = src.code[n - 1]
                if not CLAUSE_START_RE.match(line):
                    continue
                if re.sub(r"[\s()]", "", line.strip()[len("requires"):]) == bounds and line.strip().startswith("requires"):
                    bound_lines.append(n)
                elif word.search(line) and not first_mention:
                    first_mention = n
            if len(bound_lines) != 1:
                add(d.line, f"`method {d.name}`: the ghost amount `{a}` must have exactly one `requires none < {a} && {a} < write` "
                            f"(decision 0037 items 6 and 14), found {len(bound_lines)}")
            elif first_mention and first_mention < bound_lines[0]:
                add(first_mention, f"`method {d.name}`: a clause mentions the ghost amount `{a}` before its bounds "
                                   f"`requires none < {a} && {a} < write` (line {bound_lines[0]}; Silicon's well-formedness check "
                                   "needs the bounds first, decision 0037 item 6)")
        # Decision 0052 item 5: a ghost `Perm` *result* (the output amount of a partnerless `ensures` atom) has exactly one
        # `ensures none < o && o <= write`, before any clause that mentions it: the amount is positive and at most `write`
        # whatever the body or a trusted contract says, so a caller's `t, o := f(...)` receives a bounded amount.
        for o, typ in method_results(src, d):
            if typ != "Perm":
                continue
            rows, first_mention = perm_result_rows(src, d, o)
            if len(rows) != 1:
                add(d.line, f"`method {d.name}`: the ghost amount result `{o}` must have exactly one `ensures none < {o} && {o} <= write` "
                            f"(decision 0052 item 5), found {len(rows)}")
            elif first_mention and first_mention < rows[0]:
                add(first_mention, f"`method {d.name}`: a clause mentions the ghost amount result `{o}` before its bounds "
                                   f"`ensures none < {o} && {o} <= write` (line {rows[0]}; decision 0052 item 5)")


IDENT = r"[A-Za-z_$][\w$']*"
BLOCK_BASE_RE = re.compile(rf"^block_of\(({IDENT})\)$")
# What a guard `g ==> forall ...` may not hold (decision 0060 item 16): a guard is a plain condition, not a permission, a quantifier or a
# labelled `old`; in an `assert` it also reads no heap (an `assert`'s failure must be its own row's, never a read in its guard).
GUARD_BAD_RE = re.compile(r"(?<![\w$'])(?:forall|acc|perm|forperm)(?![\w$'])|(?<![\w$'])old\s*\[")



# The ghost amounts of loops (decision 0038 item 9): snapshots of `perm(...)` in `Perm` locals, used as amounts in invariants.
PERM_LOCAL_RE = re.compile(r"(?<![\w$'.])var\s+(?P<names>[A-Za-z_$][\w$']*(?:\s*,\s*[A-Za-z_$][\w$']*)*)\s*:\s*Perm\b"
                           r"(?P<rest>.*)$")
PERM_CALL_RE = re.compile(r"(?<![\w$'.])perm\s*\(")


def perm_local_names(src: Source, d: Decl) -> set[str]:
    """The `Perm` locals of a method with a body: its `var <name>: Perm` lines after the opening brace (the formals and
    the results of the header are not locals)."""
    names: set[str] = set()
    if not d.has_body:
        return names
    for n in range(d.body_line, d.end_line + 1):
        if m := PERM_LOCAL_RE.search(src.code[n - 1]):
            names |= {x.strip() for x in m.group("names").split(",")}
    return names


def _statement_rhs(code: str, start: int) -> str:
    """The text of an assignment's right-hand side that starts at `start`: up to a top-level `;` or `}` or the line's end."""
    depth = 0
    for i in range(start, len(code)):
        ch = code[i]
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif depth == 0 and ch in ";}":
            return code[start:i].strip()
    return code[start:].strip()


def _strip_outer_parens(text: str) -> str:
    text = text.strip()
    while text.startswith("(") and text.endswith(")"):
        depth = 0
        for i, ch in enumerate(text):
            depth += ch == "("
            depth -= ch == ")"
            if depth == 0 and i < len(text) - 1:
                return text
        text = text[1:-1].strip()
    return text


def _perm_divisor(text: str) -> tuple[str, int] | None:
    """(the dividend, the divisor) of `A / N` with a top-level `/` and a decimal literal N, or None."""
    depth, last = 0, -1
    for i, ch in enumerate(text):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == "/" and depth == 0:
            last = i
    if last < 0:
        return None
    m = re.fullmatch(r"\(*\s*(\d+)\s*\)*", text[last + 1:].strip())
    return (text[:last], int(m.group(1))) if m else None


def _split_conditional(text: str) -> tuple[str, str, str] | None:
    """(condition, then, else) of a top-level `c ? a : b`, or None."""
    text = _strip_outer_parens(text)
    depth, q = 0, -1
    for i, ch in enumerate(text):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == "?" and depth == 0:
            q = i
            break
    if q < 0:
        return None
    depth, nested = 0, 0
    for i in range(q + 1, len(text)):
        ch = text[i]
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif depth == 0 and ch == "?":
            nested += 1
        elif depth == 0 and ch == ":":
            if nested == 0:
                return text[:q], text[q + 1:i], text[i + 1:]
            nested -= 1
    return None


def _sq(text: str) -> str:
    return "".join(_strip_outer_parens(text).split())


RANGE_LIVENESS_RE = re.compile(rf"^perm\(lvloc\(block_of\(({IDENT})\)\)\.lv\)$")


def _min_leaves(e: str, formals: frozenset[str]) -> list[str] | None:
    """The leaves of a minimum written as Viper has it, `X < Y ? X : Y` nested (squashed text): `perm(...)` calls and names of the
    method's own `Perm` formals; None if `e` is anything else (a `Perm` local, a literal, another comparison)."""
    t = _sq(e)
    if t.startswith("perm(") and _group_end(t, 4) == len(t) - 1:
        return [t]
    if re.fullmatch(IDENT, t) and t in formals:
        return [t]
    cond = _split_conditional(e)
    if cond is None:
        return None
    c, a, b = cond
    sides = _split_top(_strip_outer_parens(c), "<")
    if len(sides) != 2 or _sq(sides[0]) != _sq(a) or _sq(sides[1]) != _sq(b):
        return None
    left, right = _min_leaves(a, formals), _min_leaves(b, formals)
    return None if left is None or right is None else left + right


PERM_LEAF_FIELD_RE = re.compile(rf"^perm\((?P<cell>.+)\.(?P<f>[vd])_(?P<t>{IDENT})\)$")
CELL_TERM_RE = re.compile(r"^loc\((?P<m>member\(.+\)),0\)$")


def _site_amount_inner(d: str, formals: frozenset[str] = frozenset(), slots: dict[str, str] | None = None) -> bool:
    """Decision 0063 item 8 (a `reads(*p)` or `reads(p->a)` site with array parts): the amount a structure site's call row divides is the minimum, in
    nested conditionals, over the permissions the site holds: for each CELL leaf `F = loc(member(<chain>, k), 0)` (chain canonical, rooted at the
    variable R) `perm(F.v_t)` and `perm(F.d_t)`, for each array part's first slot `S = loc(block_of(B), offset_of(B))` (B a variable, the part's
    bound local) `perm(S.v_t)` and `perm(S.d_t)`, the liveness `perm(lvloc(block_of(R)).lv)` of the root, and the method's own `Perm` formals.  The
    value and the flag of every cell and slot must both be in it (a missing one would let the amount exceed what the method holds), exactly one
    liveness leaf, no other `perm`, local or literal.  A slot's base B must be a local the method assigns once `loc(member(<chain>, k), 0)` with the
    chain rooted at the liveness variable R (`slots`: local -> the root of its chain), so a minimum over some other variable's slot is refused.
    Not checked: that every cell leaf of the site is present (a missing cell leaf only lowers nothing: the amount may then exceed what the cell
    holds, which the call's own `exhale` reports as a false alarm, never a proof).
    A plain scalar cell site (audit round 3 S2: a call with array parts binds every cell site's amount to a `Perm` local): the cell IS the
    liveness variable R, so the leaves are `perm(R.v_t)` and `perm(R.d_t)` (value and flag of one type, both required) and the liveness
    `perm(lvloc(block_of(R)).lv)` of the same R; a cell that is another variable than the liveness one is refused as before."""
    leaves = _min_leaves(d, formals)
    if leaves is None:
        return False
    live = [m.group(1) for l in leaves if (m := RANGE_LIVENESS_RE.match(l))]
    if len(set(live)) != 1:
        return False
    root = live[0]
    held: dict[tuple[str, str], set[str]] = {}  # (cell kind and text, suffix) -> {v, d}
    for leaf in leaves:
        if leaf in formals or RANGE_LIVENESS_RE.match(leaf):
            continue
        m = PERM_LEAF_FIELD_RE.match(leaf)
        if m is None:
            return False
        cell = m.group("cell")
        sm = re.fullmatch(rf"loc\(block_of\(({IDENT})\),offset_of\(\1\)\)", cell)
        if cell == root:
            kind = "root"
        elif sm:
            if (slots or {}).get(sm.group(1)) != root:
                return False
            kind = "slot"
        elif (cm := CELL_TERM_RE.match(cell)) is not None and parse_struct_member(cm.group("m"), root) is not None:
            kind = "cell"
        elif (base := _agg_slot_base(cell)) is not None and (slots or {}).get(base) == root:
            kind = "leaf"  # a leaf of the first slot of an array part whose elements are structures (decision 0064 items 7 and 17)
        else:
            return False
        held.setdefault((f"{kind}:{cell}", m.group("t")), set()).add(m.group("f"))
    if any(key.startswith("root:") for key, _ in held):
        # a plain scalar cell site is the root cell alone (one type); a structure site never holds a cell that is its root
        if len(held) != 1:
            return False
    return all(fs == {"v", "d"} for fs in held.values())


def _agg_slot_base(cell: str) -> str | None:
    """The base local B of a leaf cell of the first slot of an array part of structures: `loc(member(<S>, j), 0)` (one or more member steps) with
    `<S>` the slot `loc(block_of(B), offset_of(B))` of a variable B; None otherwise.  Squashed text."""
    steps = 0
    while (m := re.fullmatch(r"loc\(member\((.+),\d+\),0\)", cell)) is not None:
        cell, steps = m.group(1), steps + 1
    sm = re.fullmatch(rf"loc\(block_of\(({IDENT})\),offset_of\(\1\)\)", cell)
    return sm.group(1) if sm is not None and steps >= 1 else None


def _first_slot_leaf(cell: str, slot: str) -> bool:
    """Whether `cell` is a leaf of the first slot of a range over structures (decision 0064 item 7: the receiver of a leaf
    path of the element at the range's first slot): `loc(member(<S>, j), 0)` with `<S>` the slot `loc(block_of(B), offset_of(B))`
    itself or, for a leaf of a nested structure, another such cell, so `loc(member(loc(member(<slot>, 1), 0), 0), 0)`; at least one
    member step (the slot itself is a scalar range's cell).  Squashed text."""
    steps = 0
    while cell != slot:
        m = re.fullmatch(r"loc\(member\((.+),\d+\),0\)", cell)
        if m is None:
            return False
        cell, steps = m.group(1), steps + 1
    return steps >= 1


def _struct_range_minimum_ok(leaves: list[str], slot: str, big: str, formals: frozenset[str]) -> bool:
    """The minimum a `reads_range` over structures' call row divides (decision 0064 item 7, Amounts: the minimum over each leaf
    path's first slot, the liveness cell and the caller's own read amounts): for every leaf cell of the first slot both its value and
    its flag permission (of one type), the liveness cell `big`, and nothing else but the method's own `Perm` formals.  A leaf of
    another range's slot, a cell of another variable, a `Perm` local, a literal or a missing value or flag is refused.  Not checked:
    that every leaf of the element is in it (a missing leaf only leaves the amount above what that leaf holds, which the call's own
    exhale reports as a false alarm, never a proof: `_site_amount_inner`'s note)."""
    held: dict[tuple[str, str], set[str]] = {}
    for leaf in leaves:
        if leaf == big or leaf in formals:
            continue
        m = PERM_LEAF_FIELD_RE.match(leaf)
        if m is None or not _first_slot_leaf(m.group("cell"), slot):
            return False
        held.setdefault((m.group("cell"), m.group("t")), set()).add(m.group("f"))
    return big in leaves and all(fs == {"v", "d"} for fs in held.values())


def _range_amount_inner(d: str, formals: frozenset[str] = frozenset(), slots: dict[str, str] | None = None,
                        offsets: dict[str, set[str]] | None = None) -> bool:
    """The amount a range atom's call row divides (decision 0060 item 6, S44 (c), audit round 2 S5): the liveness
    `perm(lvloc(block_of(B)).lv)` of a variable B (an `owns_range`), or, for a `reads_range`, `n > 0 ? min(perm(F.v_t), perm(F.d_t),
    perm(L), a_1, ...) : perm(L)` over the first slot `F = loc(block_of(B), offset_of(B))`, the minimum written as nested conditionals
    (Viper has no `min`) and the `a_i` the method's own `Perm` formals (the caller's read amounts, which only lower the amount).  The
    three `perm`s of the first slot and the liveness cell must all be in it; no other `perm`, local or literal may be.
    Record 0065 item 8 (Part C), a CALL of a `reads_range` at an offset: `offsets` is {B: {T}} of the call group whose window holds the assignment
    (`lint_perm_locals` hands it in for the lines between a group's shape row and its call, never anywhere else), and for such a B the first slot
    is `loc(block_of(B), offset_of(B) + T)`, T the group's bound offset local, all three `perm`s of the slot at the same T; the zero form's slot
    is then not accepted for that B.  A B that is not a base of the group keeps the zero form's slot, byte for byte."""
    live = RANGE_LIVENESS_RE.match(_sq(d))
    if live:
        return True
    cond = _split_conditional(d)
    if cond is None:
        return False
    if _site_amount_inner(d, formals, slots):
        return True
    c, a, b = cond
    live = RANGE_LIVENESS_RE.match(_sq(b))
    n = re.fullmatch(r"(.+)>0", _sq(c))
    if live is None or n is None or not _heap_free(n.group(1)):
        return False
    bb, big = live.group(1), _sq(b)
    leaves = _min_leaves(a, formals)
    if leaves is None:
        return False
    slot = f"loc(block_of({bb}),offset_of({bb}))"
    if offsets and bb in offsets:
        # the slot of a range at an offset: the group's own T (one identifier or literal), tried one at a time so that all three `perm`s read the same T
        def at_offset(t: str) -> bool:
            slot_t = f"loc(block_of({bb}),offset_of({bb})+{t})"
            # a range over structures at an offset: the structure minimum over the leaves of the element at THAT slot (every leaf path peels back to the one slot string, T included)
            if any((m := PERM_LEAF_FIELD_RE.match(leaf)) is not None and m.group("cell") != slot_t for leaf in leaves if leaf != big and leaf not in formals):
                return _struct_range_minimum_ok(leaves, slot_t, big, formals)
            return _range_amount_slot_ok(leaves, slot_t, big, formals)

        return any(at_offset(t) for t in sorted(offsets[bb]))
    if any((m := PERM_LEAF_FIELD_RE.match(leaf)) is not None and m.group("cell") != slot for leaf in leaves if leaf != big and leaf not in formals):
        return _struct_range_minimum_ok(leaves, slot, big, formals)
    return _range_amount_slot_ok(leaves, slot, big, formals)


def _range_amount_slot_ok(leaves: list[str], slot: str, big: str, formals: frozenset[str]) -> bool:
    """The scalar minimum of `_range_amount_inner` over the first slot `slot`: `perm(slot.v_t)`, `perm(slot.d_t)` of ONE type, the liveness `big` and
    the method's own `Perm` formals, nothing else (the part of `_range_amount_inner` that the offset form shares, text for text)."""
    types = {m.group(1) for leaf in leaves if (m := re.fullmatch(rf"perm\({re.escape(slot)}\.v_({IDENT})\)", leaf))}
    if len(types) != 1:
        return False
    t = next(iter(types))
    required = {f"perm({slot}.v_{t})", f"perm({slot}.d_{t})", big}
    return required <= set(leaves) and all(leaf in required or leaf in formals for leaf in leaves)


def range_amount_dividend_ok(d: str, formals: frozenset[str] = frozenset(), slots: dict[str, str] | None = None,
                             offsets: dict[str, set[str]] | None = None) -> bool:
    """`_range_amount_inner`, or `g ? <that> : write` for a guarded atom (`g` plain: no permission, quantifier or heap read)."""
    if _range_amount_inner(d, formals, slots, offsets):
        return True
    cond = _split_conditional(d)
    if cond is None or _sq(cond[2]) != "write":
        return False
    return (GUARD_BAD_RE.search(cond[0]) is None and _heap_free(cond[0]) and _range_amount_inner(cond[1], formals, slots, offsets)
            and not RANGE_LIVENESS_RE.match(_sq(cond[0])))


def perm_value_ok(text: str, formals: frozenset[str] = frozenset(), slots: dict[str, str] | None = None,
                  offsets: dict[str, set[str]] | None = None) -> bool:
    """Whether `text` is `perm(...)`, `none`, `write` or a conditional `c ? a : b` of those (parentheses anywhere), or the amount of
    a range atom's call row divided by a decimal literal of 2 or more: `perm(lvloc(block_of(B)).lv) / (N + 1)`, with the guard
    `(g ? perm(...) : write)` and, for `reads_range`, the minimum over the first slot (decision 0060 item 6: `range_amount_dividend_ok`).
    Any other quotient, a product or a sum could exceed what the method holds, and stays refused."""
    text = _strip_outer_parens(text)
    if text in ("none", "write"):
        return True
    div = _perm_divisor(text)
    if div is not None:
        return div[1] >= 2 and range_amount_dividend_ok(div[0], formals, slots, offsets)
    m = PERM_CALL_RE.match(text)
    if m:
        depth = 0
        for i in range(m.end() - 1, len(text)):
            depth += text[i] == "("
            depth -= text[i] == ")"
            if depth == 0:
                return i == len(text) - 1
        return False
    depth, q = 0, -1
    for i, ch in enumerate(text):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == "?" and depth == 0:
            q = i
            break
    if q < 0:
        return False
    depth, nested, colon = 0, 0, -1
    for i in range(q + 1, len(text)):
        ch = text[i]
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif depth == 0 and ch == "?":
            nested += 1
        elif depth == 0 and ch == ":":
            if nested == 0:
                colon = i
                break
            nested -= 1
    if colon < 0:
        return False
    return perm_value_ok(text[q + 1:colon], formals, slots, offsets) and perm_value_ok(text[colon + 1:], formals, slots, offsets)


def while_loops(src: Source, d: Decl):
    """[(line of `while`, the tokens of its `invariant` clauses, the tokens of its body)] of a method with a body; a token is
    (text, line).  The body is between the braces that open it and the matching `}` (a quantifier's trigger set `:: { f(x) }`
    is not a body)."""
    tokens: list[tuple[str, int]] = []
    for lineno in range(d.line, d.end_line + 1):
        tokens += [(m.group(), lineno) for m in TOKEN_RE.finditer(src.code[lineno - 1])]
    out = []
    n = len(tokens)
    for k, (text, lineno) in enumerate(tokens):
        if text != "while" or (k and tokens[k - 1][0] in ("::", "'")):
            continue
        i = k + 1
        if i < n and tokens[i][0] == "(":
            depth = 0
            while i < n:
                depth += tokens[i][0] == "("
                depth -= tokens[i][0] == ")"
                i += 1
                if depth == 0:
                    break
        inv: list[tuple[str, int]] = []
        clause = ""
        trigger_end = -2
        while i < n:
            t = tokens[i][0]
            prev = tokens[i - 1][0] if i else ""
            if t == "{":
                if prev == "::" or i - 1 == trigger_end:
                    level = 0
                    while i < n:
                        level += tokens[i][0] == "{"
                        level -= tokens[i][0] == "}"
                        if level == 0:
                            break
                        if clause == "invariant":
                            inv.append(tokens[i])
                        i += 1
                    trigger_end = i
                    i += 1
                    continue
                break
            if t in ("invariant", "decreases"):
                clause = t
            elif clause == "invariant":
                inv.append(tokens[i])
            i += 1
        body: list[tuple[str, int]] = []
        if i < n and tokens[i][0] == "{":
            level = 0
            j = i
            while j < n:
                level += tokens[j][0] == "{"
                level -= tokens[j][0] == "}"
                body.append(tokens[j])
                j += 1
                if level == 0:
                    break
        out.append((lineno, inv, body))
    return out


GHOST_REF_LOCAL_RE = re.compile(r"(?<![\w$'.])var\s+(?P<names>[A-Za-z_$][\w$']*(?:\s*,\s*[A-Za-z_$][\w$']*)*)\s*:\s*Ref\b")
EB_NAME_RE = re.compile(r"eb_\d+")
LB_NAME_RE = re.compile(r"lb_\d+__\d+")
AW_NAME_RE = re.compile(r"a[wb]_q\d+__\d+")
REF_FIELD_END_RE = re.compile(r"\.v_ptr_[\w$']+$")
LEAF_CELL_RE = re.compile(r"^loc\(member\((?P<base>.*), -?\d+\), 0\)$", re.S)


def ref_read_ok(text: str, conditional: bool) -> bool:
    """Whether `text` is `null` or a plain read of a pointer cell's field (`<place>.v_ptr_...`, a `?:` inside the place is
    part of the place), or, when `conditional` is set, a `c ? a : b` of those (the chain-guarded read of decision 0045 items 4
    and 6: `ite(<framing guards>, read, null)`)."""
    text = _strip_outer_parens(text)
    if text == "null":
        return True
    depth, q = 0, -1
    for i, ch in enumerate(text):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == "?" and depth == 0:
            q = i
            break
    if q < 0:
        return bool(REF_FIELD_END_RE.search(text))
    if not conditional:
        return False
    depth, nested, colon = 0, 0, -1
    for i in range(q + 1, len(text)):
        ch = text[i]
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif depth == 0 and ch == "?":
            nested += 1
        elif depth == 0 and ch == ":":
            if nested == 0:
                colon = i
                break
            nested -= 1
    if colon < 0:
        return False
    return ref_read_ok(text[q + 1:colon], True) and ref_read_ok(text[colon + 1:], True)


def lint_ghost_refs(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0045 item 14: the ghost `Ref` locals that snapshot the object a contract place designates.  `eb_<N>` (the
    method-entry snapshot of a load-rooted `requires` place) is assigned once, outside every loop, from `null` or a read of a
    pointer cell (or a conditional of those: the chain-guarded read); `lb_<N>__<L>` (the loop-entry snapshot) only from `null`
    or a plain read of a pointer cell, outside every loop body (the loop never assigns it, so the loop's automatic place keeps
    one object); `aw_q<j>__<L>` (a written atom's object at the top of an iteration) is assigned once, from such a read or a
    conditional of them, and only in the leading statements of a loop body, before anything else of the iteration.
    `ab_q<j>__<L>` (decision 0054 item 4: a written `owns_block` site's pointer at the top of an iteration) is the same ghost."""
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        names: set[str] = set()
        for n in range(d.body_line, d.end_line + 1):
            if m := GHOST_REF_LOCAL_RE.search(src.code[n - 1]):
                names |= {x.strip() for x in m.group("names").split(",")}
        ghosts = {x for x in names if EB_NAME_RE.fullmatch(x) or LB_NAME_RE.fullmatch(x) or AW_NAME_RE.fullmatch(x)}
        if not ghosts:
            continue
        loops = while_loops(src, d)
        bodies = [(b[0][1], b[-1][1], b) for _ln, _inv, b in loops if b]   # (line of `{`, line of `}`, tokens)
        assigns: dict[str, list[tuple[int, str]]] = {g: [] for g in ghosts}
        for n in range(d.body_line, d.end_line + 1):
            code = src.code[n - 1]
            for g in sorted(ghosts):
                for a in re.finditer(r"(?<![\w$'.])" + re.escape(g) + r"\s*:=", code):
                    assigns[g].append((n, _statement_rhs(code, a.end())))

        def in_loop(line: int) -> bool:
            return any(lo < line <= hi for lo, hi, _b in bodies)

        for g in sorted(ghosts):
            lst = assigns[g]
            if EB_NAME_RE.fullmatch(g):
                if len(lst) != 1:
                    add(d.line, f"ghost `Ref` local `{g}` is assigned {len(lst)} times: the method-entry snapshot is assigned once "
                                "(decision 0045 item 14)")
                for n, rhs in lst:
                    if in_loop(n):
                        add(n, f"ghost `Ref` local `{g}` is assigned inside a loop: the method-entry snapshot is assigned once at the "
                               "method's entry (decision 0045 item 14)")
                    elif not ref_read_ok(rhs, True):
                        add(n, f"ghost `Ref` local `{g}` is assigned `{rhs}`: a snapshot is `null`, a read of a pointer cell or a "
                               "conditional of those (decision 0045 item 14)")
            elif LB_NAME_RE.fullmatch(g):
                if not 1 <= len(lst) <= 2:
                    add(d.line, f"ghost `Ref` local `{g}` is assigned {len(lst)} times: `:= null`, then at most one guarded read, "
                                "right before its loop (decision 0045 item 14)")
                for k, (n, rhs) in enumerate(lst):
                    if in_loop(n):
                        add(n, f"ghost `Ref` local `{g}` is assigned inside a loop: the loop-entry snapshot is assigned only before "
                               "its loop (decision 0045 item 14)")
                    elif (k == 0 and rhs != "null") or (k > 0 and not ref_read_ok(rhs, False)):
                        add(n, f"ghost `Ref` local `{g}` is assigned `{rhs}`: `null` first, then a plain read of a pointer cell "
                               "(decision 0045 item 14)")
            else:
                if len(lst) != 1:
                    add(d.line, f"ghost `Ref` local `{g}` is assigned {len(lst)} times: a written atom's object is assigned once, "
                                "at the top of an iteration (decision 0045 item 14)")
                for n, rhs in lst:
                    host = [(lo, hi) for lo, hi, _b in bodies if lo < n <= hi]
                    if not host:
                        add(n, f"ghost `Ref` local `{g}` is assigned outside a loop body: it holds the written atom's object at the "
                               "top of each iteration (decision 0045 item 14)")
                        continue
                    lo, _hi = min(host, key=lambda h: h[1] - h[0])
                    # only ghost assignments between the loop's `{` and this one
                    for m in range(lo + 1, n):
                        if src.code[m - 1].strip() and not any(re.match(r"\s*" + re.escape(x) + r"\s*:=", src.code[m - 1]) for x in ghosts if AW_NAME_RE.fullmatch(x)):
                            add(n, f"ghost `Ref` local `{g}` is assigned after other statements of the loop body (line {m}): it is "
                                   "the first statement of an iteration (decision 0045 item 14)")
                            break
                    leaf = LEAF_CELL_RE.match(_strip_outer_parens(rhs))   # a struct atom's leaf cell: loc(member(<chain read>, k), 0)
                    if not ref_read_ok(leaf.group("base") if leaf else rhs, True):
                        add(n, f"ghost `Ref` local `{g}` is assigned `{rhs}`: a read of a pointer cell, `null`, a conditional of "
                               "those or, for a struct atom, a leaf cell `loc(member(<such a read>, k), 0)` (decision 0045 item 14)")



CALL_RHS_RE = re.compile(r"^(?P<callee>[A-Za-z_$][\w$']*)\s*\(.*\)$", re.S)


def perm_call_target_ok(src: Source, by_name: dict[str, Decl], code: str, start: int, end: int, rhs: str) -> bool:
    """Decision 0052 item 5 (amending 0038 item 9): a `Perm` local that is a target of a multi-target call `t, o := f(...)` is the
    output amount of a partnerless atom when the callee is a method of this file whose result at that position is a `Perm` with
    exactly one `ensures none < o && o <= write` before any clause that mentions it (the amount a caller receives is bounded
    whatever the callee does).  The target is `code[start:end]`; every other call target, and every other right-hand side, is
    the rule of decision 0038 item 9."""
    m = CALL_RHS_RE.match(rhs)
    callee = by_name.get(m.group("callee")) if m else None
    if callee is None:
        return False
    colon = code.index(":=", end)
    targets = re.search(r"((?:[A-Za-z_$][\w$']*\s*,\s*)*[A-Za-z_$][\w$']*)\s*$", code[:colon])
    if targets is None:
        return False
    names = [t.strip() for t in targets.group(1).split(",")]
    results = method_results(src, callee)
    position = len(re.findall(r"[A-Za-z_$][\w$']*", code[targets.start():start]))
    if len(results) != len(names) or position >= len(results):
        return False
    o, typ = results[position]
    return typ == "Perm" and perm_result_has_row(src, callee, o)


def member_bound_slots(src: Source, d: Decl) -> dict[str, str]:
    """The locals of method `d` that the body assigns exactly once `loc(member(<chain>, k), 0)` (a member's bound local, decision 0063 item 15), as
    {local: the variable the canonical chain is rooted at}."""
    assigns: dict[str, list[str]] = {}
    for n in range(d.line + 1, d.end_line + 1):
        line = src.code[n - 1]
        if (m := LOCAL_ASSIGN_RE.match(line)):
            for t in (x.strip() for x in m.group("lhs").split(",")):
                assigns.setdefault(t, []).append(norm_viper(m.group("rhs")) if "," not in m.group("lhs") else "<multi-target>")
        elif (m := LOCAL_VAR_INIT_RE.match(line)):
            assigns.setdefault(m.group("x"), []).append(norm_viper(m.group("rhs")))
    out: dict[str, str] = {}
    for x, rhss in assigns.items():
        bm = BOUND_RHS_RE.match(rhss[0]) if len(rhss) == 1 else None
        rm = re.match(rf"^(?:member\(loc\()*member\(({IDENT}),", bm.group("b")) if bm and bm.group("j") == "0" else None
        if rm and parse_struct_member(bm.group("b"), rm.group(1)) is not None:
            out[x] = rm.group(1)
    return out


def _offset_amount_windows(src: Source, d: Decl, by_name: dict[str, Decl]) -> list[tuple[int, int, str, str]]:
    """Record 0065 item 8 (Part C): [(shape row, call, A, T)] of the calls of the method `d` whose callee holds a range at an offset, found as
    `lint_offset_calls` finds them (the call statement, the argument A at the formal's position, the nearest shape row above the call with T and N).
    The amount of a `reads_range` call row is assigned between a group's shape row and its call, and only there may its first slot be `offset_of(A) + T`."""
    out: list[tuple[int, int, str, str]] = []
    stmt = CallStatement()
    for n in range(d.body_line, d.end_line + 1):
        m = stmt.match(src.code[n - 1])
        if m is None or m.group("name") not in by_name:
            continue
        callee = by_name[m.group("name")]
        formals = [fm.group("name") for f in method_formals(src, callee) if (fm := re.match(rf"^\s*(?P<name>{IDENT})\s*:", f))]
        ranges = _offset_callee_ranges(src, callee, formals) if formals else []
        args = [a.strip() for a in parenthesized_list(src.code[n - 1], m.end() - 1)]
        if not ranges or len(args) != len(formals):
            continue
        for pos, _k, _cnt in ranges:
            a = args[pos]
            if re.fullmatch(IDENT, a) is None:
                continue
            shape_re = _offset_call_shape_re(a)
            for q in range(n - 1, d.body_line, -1):
                sm = shape_re.fullmatch(" ".join(src.code[q - 1].split()))
                if sm is not None:
                    if re.fullmatch(IDENT, sm.group("t")) is not None:  # T is one identifier: a literal T (not in any real text) keeps the amount refused
                        out.append((q, n, a, sm.group("t")))
                    break
    return out


def lint_perm_locals(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0038 item 9: the amounts of a loop's invariant are `Perm` locals that snapshot what the method holds.  A
    local is assigned only `perm(...)`, `none`, `write` or a conditional of those (an assignment of anything else, `wildcard`
    included, could give the invariant an amount that the method does not hold or above `write`); it is never assigned inside
    a loop whose invariant mentions it (the loop head havocs what the body assigns, so the amount could exceed `write`
    and make the body vacuous); and `perm(...)` is not written in an invariant (Viper refuses it: the snapshot is the way)."""
    by_name = {x.name: x for x in decls if x.kind == "method"}
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        names = perm_local_names(src, d)
        formals = frozenset(m.group("name") for f in method_formals(src, d) if (m := PERM_FORMAL_RE.match(f)))
        slots = member_bound_slots(src, d)
        windows = _offset_amount_windows(src, d, by_name)

        def offsets_at(line: int) -> dict[str, set[str]] | None:
            found: dict[str, set[str]] = {}
            for q, call, a, t in windows:
                if q <= line < call:
                    found.setdefault(a, set()).add(t)
            return found or None

        for n in range(d.body_line, d.end_line + 1):
            code = src.code[n - 1]
            if (m := PERM_LOCAL_RE.search(code)) and ":=" in m.group("rest"):
                rhs = _statement_rhs(m.group("rest"), m.group("rest").index(":=") + 2)
                if not perm_value_ok(rhs, formals, slots, offsets_at(n)) and not WILDCARD_RE.search(rhs):  # wildcard: reported by its own rule
                    add(n, f"`Perm` local `{m.group('names')}` is initialized with `{rhs}`: a snapshot is `perm(...)`, `none`, "
                           "`write` or a conditional of those (decision 0038 item 9)")
            for name in sorted(names):
                # `name` is a target when `:=` follows it directly or after more targets: `a, b := m(args)` assigns both (decision
                # 0044 item 13: a multi-target call is one assignment of every target; the first target must be seen too)
                for a in re.finditer(r"(?<![\w$'.])" + re.escape(name) + r"\s*(?=(?:,\s*[A-Za-z_$][\w$']*\s*)*:=)", code):
                    rhs = _statement_rhs(code, code.index(":=", a.end()) + 2)
                    if not perm_value_ok(rhs, formals, slots, offsets_at(n)) and not WILDCARD_RE.search(rhs):  # wildcard: reported by its own rule
                        if perm_call_target_ok(src, by_name, code, a.start(), a.end(), rhs):
                            continue
                        add(n, f"`Perm` local `{name}` is assigned `{rhs}`: a snapshot is `perm(...)`, `none`, `write` or a "
                               "conditional of those, never arithmetic or another variable (decision 0038 item 9; `wildcard` has its own rule)")
        for line, inv, body in while_loops(src, d):
            used = {t for t, _ln in inv} & names
            for k, (t, ln) in enumerate(inv):
                if t == "perm" and k + 1 < len(inv) and inv[k + 1][0] == "(" and (k == 0 or inv[k - 1][0] != "."):
                    add(ln, "`perm(...)` in a loop invariant: Viper refuses it (decision 0038 item 9); the invariant uses a "
                            "`Perm` local snapshotted before the loop")
            for k, (t, ln) in enumerate(body):
                j = k + 1  # the targets after this one: `kv, other := m(args)` assigns kv as well
                while j + 1 < len(body) and body[j][0] == "," and re.fullmatch(r"[A-Za-z_$][\w$']*", body[j + 1][0]):
                    j += 2
                if t in used and j < len(body) and body[j][0] == ":=" and (k == 0 or body[k - 1][0] != "."):
                    add(ln, f"`Perm` local `{t}` is assigned inside the loop of line {line}, whose invariant uses it as an "
                            "amount: the loop head havocs what the body assigns (decision 0038 item 9)")


# The allocator ghost of an owning loop variable in a vlibc heap program (decision 0052 item 3 Loops, shapes L1-L3): `tve_<v>__<loop> :=
# (<x> != null) ? tv_<y> : true` is the token value the owner held at the loop's entry, a method-level `Bool` that the loop's invariant and
# its rows compare with the token.  It is assigned only that way (the value is the owner's own ghost, never a read of a token), and never
# inside a loop whose invariant mentions it (the loop head would havoc it and the invariant would no longer say which allocator's block
# the owner holds).
TVE_WORD_RE = re.compile(r"(?<![\w$'.])tve_[\w$']*")
TVE_ASSIGN_RE = re.compile(r"^\s*tve_[\w$']*\s*:=\s*\(\s*[A-Za-z_$][\w$']*\s*!=\s*null\s*\)\s*\?\s*tv_[\w$']*\s*:\s*true\s*$")


def lint_owner_loop_ghosts(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    for lineno, code in enumerate(src.code, start=1):
        m = re.match(r"^\s*(?P<name>tve_[\w$']*)\s*:=", code)
        if m and not TVE_ASSIGN_RE.match(code):
            add(lineno, f"`{m.group('name')}` is assigned something but `(<x> != null) ? tv_<y> : true`: the allocator ghost of an owning loop "
                        "variable is its own token value, never a read of a token or another expression (decision 0052 item 3)")
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        for line, inv, body in while_loops(src, d):
            used = {t for t, _ln in inv if TVE_WORD_RE.fullmatch(t)}
            for k, (t, ln) in enumerate(body):
                if t in used and k + 1 < len(body) and body[k + 1][0] == ":=" and (k == 0 or body[k - 1][0] != "."):
                    add(ln, f"`{t}` is assigned inside the loop of line {line}, whose invariant mentions it: the loop head havocs what "
                            "the body assigns (decision 0052 item 3)")


# The loop-entry ghosts of the loop carriers (decision 0054 items 3 and 4), each a local that the lowering assigns once before its loop
# and the loop never assigns, so the invariant that names it states a fact about the loop's entry and not an assumption:
#   `ev_<v>__<L>` (`Ref`): the owner `v`'s value at entry, `ev_<v>__<L> := <v>`; the value set `v == ev || v == null || v == x...` names it;
#   `hs_<v>__<L>` (`Bool`): `held_<v>` at entry, `hs_<v>__<L> := held_<v>`; the invariant is `held_<v> == hs_<v>__<L>`, its back-edge row
#       `if (!(hs_<v>__<L> ==> held_<v>)) {`, `assert false`, `}`;
#   `dup_...__<L>` and `ad_...__<L>` (`Bool`): whether two carriers shared a block at entry, `S := ((a != null) && (b != null)) &&
#       (block_of(a) == block_of(b))`; it is used negated (`!S`) as a carrier guard and, positively, only in the exclusivity clause
#       `invariant S || (!(<the same pair formula>))` and its back-edge row `if (!(S || (!(<formula>)))) {`.
# Each is assigned exactly once, before the `while` of its own loop (the number after the last `__`, in the order of the loops'
# `while`s; an inner loop's ghost may stand in the outer loop's body), from exactly that right-hand side.
LOOP_GHOST_LOCAL_RE = re.compile(r"(?<![\w$'.])var\s+(?P<names>[A-Za-z_$][\w$']*(?:\s*,\s*[A-Za-z_$][\w$']*)*)\s*:\s*(?P<type>[A-Za-z]+)\b")
EV_NAME_RE = re.compile(r"^ev_(?P<v>[A-Za-z_$][\w$']*)__(?P<l>\d+)$")
HS_NAME_RE = re.compile(r"^hs_(?P<v>[A-Za-z_$][\w$']*)__(?P<l>\d+)$")
SNAP_NAME_RE = re.compile(r"^(?:dup|ad)_[\w$']*__\d+$")
PAIR_FORMULA_RE = re.compile(r"^\(\((?P<a>[A-Za-z_$][\w$']*)!=null\)&&\((?P<b>[A-Za-z_$][\w$']*)!=null\)\)&&"
                             r"\(block_of\((?P=a)\)==block_of\((?P=b)\)\)$")
INV_LINE_RE = re.compile(r"^\s*invariant\b(?P<rest>.*)$")


def _nospace(text: str) -> str:
    return re.sub(r"\s+", "", text)


def lint_loop_entry_ghosts(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        types: dict[str, str] = {}
        for n in range(d.body_line, d.end_line + 1):
            if m := LOOP_GHOST_LOCAL_RE.search(src.code[n - 1]):
                for x in (x.strip() for x in m.group("names").split(",")):
                    types[x] = m.group("type")
        ghosts: dict[str, str] = {}
        for x, t in types.items():
            kind = "ev" if EV_NAME_RE.match(x) else "hs" if HS_NAME_RE.match(x) else "snap" if SNAP_NAME_RE.match(x) else None
            if kind is None:
                continue
            ghosts[x] = kind
            if t != ("Ref" if kind == "ev" else "Bool"):
                add(d.line, f"loop-entry ghost `{x}` is a `{t}` local: `ev_...` is a `Ref`, `hs_...`, `dup_...` and `ad_...` are `Bool` "
                            "(decision 0054 item 3)")
        if not ghosts:
            continue
        loops = while_loops(src, d)   # numbered in the order of their `while`, as the lowering numbers them
        assigns: dict[str, list[tuple[int, str]]] = {g: [] for g in ghosts}
        for n in range(d.body_line, d.end_line + 1):
            code = src.code[n - 1]
            for g in ghosts:
                for a in re.finditer(r"(?<![\w$'.])" + re.escape(g) + r"\s*:=", code):
                    assigns[g].append((n, _statement_rhs(code, a.end())))
        rhs_of: dict[str, str] = {}
        for g, kind in sorted(ghosts.items()):
            lst = assigns[g]
            loop_no = int(re.search(r"__(\d+)$", g).group(1))
            if len(lst) != 1:
                add(d.line, f"loop-entry ghost `{g}` is assigned {len(lst)} times: it is assigned once, right before its loop "
                            "(decision 0054 item 3)")
            if loop_no >= len(loops):
                add(d.line, f"loop-entry ghost `{g}` names loop {loop_no}, which the method does not have (decision 0054 item 3)")
            for n, rhs in lst:
                if loop_no < len(loops) and n >= loops[loop_no][0]:
                    add(n, f"loop-entry ghost `{g}` is assigned at or after the `while` of its own loop: the loop head would havoc it and "
                           "the invariant that names it would no longer say anything about the entry (decision 0054 item 3)")
                if kind == "ev":
                    want = EV_NAME_RE.match(g).group("v")
                    ok = _nospace(rhs) == want
                    what = f"`{want}`, the owner's own value"
                elif kind == "hs":
                    want = "held_" + HS_NAME_RE.match(g).group("v")
                    ok = _nospace(rhs) == want
                    what = f"`{want}`"
                else:
                    ok = PAIR_FORMULA_RE.match(_nospace(rhs)) is not None
                    what = "`((a != null) && (b != null)) && (block_of(a) == block_of(b))`"
                    rhs_of[g] = _nospace(rhs)
                if not ok:
                    add(n, f"loop-entry ghost `{g}` is assigned `{rhs}`: its right-hand side is exactly {what} (decision 0054 item 3)")
        alt = "|".join(re.escape(g) for g in sorted(ghosts, key=len, reverse=True))
        word_re = re.compile(r"(?<![\w$'.])(" + alt + r")(?![\w$'])")
        for n in range(d.body_line, d.end_line + 1):
            code = src.code[n - 1]
            if not word_re.search(code):
                continue
            if re.match(r"^\s*(?:var\s+(?:" + alt + r")\s*:|(?:" + alt + r")\s*:=)", code):
                continue
            norm = _nospace(code)
            for g in sorted({m.group(1) for m in word_re.finditer(code)}):
                kind = ghosts[g]
                if kind == "hs":
                    v = HS_NAME_RE.match(g).group("v")
                    if norm == f"invariantheld_{v}=={g}":
                        continue
                    if is_ending_row(src, n) and norm == f"if(!({g}==>held_{v})){{":
                        continue
                    add(n, f"`{g}` appears outside `invariant held_{v} == {g}` and its back-edge row `if (!({g} ==> held_{v})) {{`: it is "
                           "the loop-entry value of the owner's flag and nothing else (decision 0054 item 3)")
                elif kind == "ev":
                    v = EV_NAME_RE.match(g).group("v")
                    m = INV_LINE_RE.match(code)
                    terms = _nospace(m.group("rest")).replace("(", "").replace(")", "").split("||") if m else []
                    if terms and terms[0] == f"{v}=={g}" and all(re.fullmatch(re.escape(v) + r"==[A-Za-z_$][\w$']*", t) for t in terms[1:]):
                        continue
                    add(n, f"`{g}` appears outside the value set `invariant {v} == {g} || {v} == null || {v} == x...`: it is the "
                           "owner's entry value and only the value set names it (decision 0054 item 3)")
                else:
                    f = rhs_of.get(g)
                    if f is not None and PAIR_FORMULA_RE.match(f):
                        if norm == f"invariant{g}||(!({f}))":
                            continue
                        if is_ending_row(src, n) and norm == f"if(!({g}||(!({f})))){{":
                            continue
                    bare = [m for m in word_re.finditer(code) if m.group(1) == g and not code[:m.start()].rstrip().endswith("!")]
                    if bare:
                        add(n, f"`{g}` is used positively outside the exclusivity clause `invariant {g} || (!(<its pair formula>))` and its "
                               f"back-edge row: a carrier guard is `!{g}` (decision 0054 item 3)")


# The token clause of a loop carrier (decision 0054 items 3 and 4): an `invariant` that holds `acc(loc(block_of(P), -1).tok ...)` is an
# implication whose antecedent names `P`, so a carrier never holds a token for a pointer its guard does not mention (a written site's
# `P != null ==> ...`, an owner's `held_o && ... ==> ...`, a place's `... && P != null ==> ...`).
TOK_ACC = "acc(loc(block_of("


# The ghost pointer of a block site read through memory (decision 0064 item 15, step A and step 1): `abp_<i>__<loop>` (`Ref`) names the block whose array parts a
# loop carries, because the quantified permissions need a variable as their trigger.  It is assigned in two shapes only, each under the single-statement
# `if (C) {` ... `}` the emitter writes:
#   (a) `if ((!(E == null)) && (E != null)) { abp := E }` with E `kv_<x> > none ? loc(GB_<g>(), 0).v_ptr_<t> : null`, a held global's pointer, at the loop's entry;
#   (b) `if (G && (X != null)) { abp := X }` with G a `Bool` local and X a `Ref` local or formal, at the back edge of a loop that may write the pointer:
#       the ghost takes the pointer the body ends with, and only where it is a block.
ABP_ASSIGN_RE = re.compile(rf"^\s*(?P<n>abp_[\w$']*)\s*:=\s*(?P<rhs>.+?)\s*$")
ABP_ENTRY_RE = re.compile(r"^(?P<kv>kv_[\w$']+)>none\?(?P<cell>loc\((?P<gb>GB_[\w$']+)\(\),0\)\.v_ptr_[\w$']+):null$")


def _plain_assignments_at(src: Source, d: Decl, name: str) -> list[tuple[int, str]]:
    """(line, the squashed right-hand side) of the statements `name := rhs` of the method `d`."""
    out: list[tuple[int, str]] = []
    for n in range(d.body_line, d.end_line + 1):
        m = re.match(rf"^\s*{re.escape(name)}\s*:=\s*(?P<rhs>.+?)\s*$", src.code[n - 1])
        if m is not None:
            out.append((n, norm_viper(m.group("rhs"))))
    return out


def _plain_assignments(src: Source, d: Decl, name: str) -> list[str]:
    """The squashed right-hand sides of the statements `name := rhs` of the method `d`."""
    return [rhs for _, rhs in _plain_assignments_at(src, d, name)]


def _enclosing_loop_start(src: Source, d: Decl, lineno: int) -> int | None:
    """The line of the `{` that opens the body of the innermost `while` around line `lineno` of the method `d` (the emitter writes `while (c)`, its `invariant` and
    `decreases` lines, then a `{` of its own), None outside every loop."""
    stack: list[int | None] = []
    pending = False
    for n in range(max(d.body_line, 1) + 1, lineno):
        code = src.code[n - 1].strip()
        if code.startswith("while"):
            pending = True
        elif code.startswith("}"):
            if stack:
                stack.pop()
            if code.endswith("{"):
                stack.append(None)
        elif code.endswith("{") and not code.endswith("{ }"):
            stack.append(n if pending and code == "{" else None)
            pending = False
    inner = [x for x in stack if x is not None]
    return inner[-1] if inner else None


def _abp_tie_invariants(src: Source, d: Decl, name: str) -> set[str]:
    """The squashed `E` of the loop invariants `G ==> E == <name>` of the method `d`: the pointer the ghost `name` stands for (decision 0064 item 15)."""
    out: set[str] = set()
    for n in range(d.body_line, d.end_line + 1):
        m = INV_LINE_RE.match(src.code[n - 1])
        if m is None:
            continue
        parts = norm_viper(m.group("rest")).split("==>", 1)
        if len(parts) == 2 and parts[1].endswith(f"=={name}") and len(parts[1]) > len(name) + 2:
            out.add(parts[1][:-(len(name) + 2)])
    return out


def lint_abp_ghosts(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    gb_names = {m.group("name") for l in src.code if (m := GB_DECL_RE.match(l))}
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        refs = method_locals(src, d, REF_LOCAL_RE)
        bools = method_locals(src, d, BOOL_LOCAL_RE)
        perms = perm_local_names(src, d)
        pointers = refs | set(_formal_names(src, d))
        formals = set(_formal_names(src, d))
        for n in range(d.body_line, d.end_line + 1):
            m = ABP_ASSIGN_RE.match(src.code[n - 1])
            if m is None:
                continue
            name, rhs = m.group("n"), norm_viper(m.group("rhs"))
            prev = src.code[n - 2].strip() if n >= 2 else ""
            nxt = src.code[n].strip() if n < len(src.code) else ""
            im = re.match(r"^if\s*\((?P<c>.*)\)\s*\{$", prev)
            cond = norm_viper(im.group("c")) if im is not None and nxt == "}" else None
            if name not in refs:
                add(n, f"`{name}` is assigned but is no declared `Ref` local of the method")
            elif cond is None:
                add(n, f"`{name}` is assigned outside a single-statement `if (C) {{ ... }}`: a ghost block pointer takes its value only where its guard holds")
            elif (em := ABP_ENTRY_RE.match(rhs)) is not None:
                if cond != f"!{rhs}==null&&{rhs}!=null" or em.group("gb") not in gb_names or em.group("kv") not in perms:
                    add(n, f"`{name}` takes a held global's pointer under a guard that is not `(!(E == null)) && (E != null)` of that very E, or of a Perm local "
                           "and a declared global that it does not name")
                elif _plain_assignments(src, d, em.group("kv")) != [f"perm({em.group('cell')})"]:
                    add(n, f"`{name}` reads a global's pointer under `{em.group('kv')}`, which is not the one snapshot `{em.group('kv')} := perm(<that very cell>)` "
                           "of the method: the guard's amount and the pointer it guards are one cell's")
                elif rhs not in _abp_tie_invariants(src, d, name):
                    add(n, f"`{name}` takes `{m.group('rhs')}` but no loop invariant `G ==> <that pointer> == {name}` of the method ties the ghost to it")
            elif re.fullmatch(IDENT, rhs) and rhs in pointers:
                cm = re.fullmatch(rf"({IDENT})&&{re.escape(rhs)}!=null", cond)
                if cm is None or cm.group(1) not in bools:
                    add(n, f"`{name}` is retaken from `{rhs}` under a guard that is not `G && ({rhs} != null)` with G a `Bool` local")
                else:
                    ties = _abp_tie_invariants(src, d, name)
                    g = cm.group(1)
                    start = _enclosing_loop_start(src, d, n)
                    xs = _plain_assignments_at(src, d, rhs)
                    gs = _plain_assignments_at(src, d, g)
                    # the pointer and the guard the ghost is retaken from are the ones the body ENDS with: each is assigned once, from the invariant's E, inside this
                    # loop's body (a copy of E taken before the loop holds the entry's pointer, not the pointer the body leaves)
                    x_ok = (len(xs) == 1 and xs[0][1] in ties and start is not None and xs[0][0] > start) or (rhs in formals and rhs in ties)
                    g_ok = len(gs) == 1 and gs[0][1] in {f"!{e}==null" for e in ties} and start is not None and gs[0][0] > start
                    if not ties:
                        add(n, f"`{name}` is retaken from `{rhs}` but no loop invariant `G ==> <pointer> == {name}` of the method names the pointer it stands for")
                    elif not x_ok:
                        add(n, f"`{name}` is retaken from `{rhs}`, which is not (assigned once from) the pointer `E` of the invariant `G ==> E == {name}`")
                    elif not g_ok:
                        add(n, f"`{name}` is retaken under `{g}`, which is not the one local assigned `!(E == null)` for the pointer `E` of the invariant `G ==> E == {name}`")
            else:
                add(n, f"`{name}` is assigned `{m.group('rhs')}`: a ghost block pointer is a held global's pointer or a pointer local that is not null")


def lint_carrier_clauses(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        for n in range(d.body_line, d.end_line + 1):
            m = INV_LINE_RE.match(src.code[n - 1])
            if m is None:
                continue
            text = _nospace(m.group("rest"))
            i = text.find(TOK_ACC)
            while i >= 0:
                start = i + len("acc(loc(")
                end = _group_end(text, start + len("block_of"))
                arg = text[start + len("block_of("):end] if end >= 0 else ""
                tail = text[end + 1:] if end >= 0 else ""
                if end >= 0 and re.match(r",\(?-1\)?\)\.tok", tail):
                    depth, arrow = 0, -1
                    for k in range(len(text)):
                        c = text[k]
                        depth += c == "("
                        depth -= c == ")"
                        if depth == 0 and text.startswith("==>", k):
                            arrow = k
                            break
                    if arrow < 0 or arrow > i or arg not in text[:arrow]:
                        add(n, f"an `invariant` holds the token of `block_of({arg})` outside an implication whose antecedent names "
                               f"`{arg}`: a loop carrier is guarded by its pointer (decision 0054 items 3 and 4)")
                        break
                i = text.find(TOK_ACC, i + 1)


# Owning globals, `static` locals and address-taken owners (decision 0054 items 5, 6 and 8) and the owning leaves of struct objects
# (decision 0055 items 5 and 9).  The lowering gives each such owner the method-level ghost `held_<o>` (for a global or `static` local
# `<o>` is its block's name, `GB_<name>`; an owning local also has `tv_<o>`), and `main`'s leak row exempts the block of an owning global
# by a term `held_GB_x && t == loc(block_of(loc(GB_x(), 0).v_ptr_T), -1)`.  An owning leaf of a struct has the ghost `held_<root>_<k>...`
# (`<root>` the global's block `GB_x` or the struct local's variable, `k...` the member path) and the leaf's cell `loc(member(<chain>, k),
# 0).v_ptr_T` in place of the owner's own cell.  The lint reads only the Viper, so:
#   * `program_start` carries one tag line `// cerastes:owning-global GB_<name>` per owning pointer global, and
#     `// cerastes:owning-global GB_<name>/<k>[/<k>...]` per owning leaf of a struct global (right after its head, before its first
#     clause), each naming a declared `unique function GB_<name>()` once; a member path is pinned against the global's `program_start`
#     row (a pointer leaf of that struct, 0055 item 9), a struct global is tagged only by member paths; `held_GB_x...` exists only for a
#     tagged block or leaf, under the name the tag spells (`held_GB_x_<k>_<k>`);
#   * a `held_<o>` is assigned only: `false`; `<x> != null` (the owner received a value; its value row precedes) or `<leaf cell> != null`
#     (an owning leaf, the cell of that very leaf); `held_<o> && ((<x> != null) && (perm(tok(<x>)) > none))` (after a call or a free,
#     local); `(held_<o> && (perm(<C>) > none)) && ((<C> != null) && (perm(tok(<C>)) > none))` (after a call or a free, global or
#     address-taken owner, `<C>` the owner's own cell `loc(GB_x(), 0).v_ptr_T` or `<o>.v_ptr_T`, or the leaf's cell: the ghost's name must
#     be the one that cell spells); `held_<o> || (((<x> != null) && (offset_of(<x>) == 0)) && (perm(tok(<x>)) == write))` (an address-taken
#     owner that received a block): it never becomes `true` without a read of the token's permission; and, after a call that passes a
#     pointer variable `<a>` whose value may be the owner's own struct (decision 0056 item 4(a), the guarded update of 0054 item 6),
#     `(<a> == <R>) ? (<t> != null) : held_<o>` for an owning leaf, `<R>` the leaf's own root address (the struct local's variable, or
#     `loc(GB_x(), 0)` of the struct global) and `<t>` the temp that the nearest earlier assignment just read from that very leaf's cell
#     under the same guard, `<t> := ((<a> == <R>) && (perm(<cell>) > none)) ? <cell> : null` (see `guarded_update_problem`): the ghost
#     changes only where `<a>` is the owner and the cell's permission was read, and never to `true` on a value that was not read there;
#   * a `tv_<o>` (an owning local's allocator ghost) is assigned only `(<x> != null) ? tok(<x>) : tv_<o>`;
#   * an exemption term of a `forperm` row with a `held_GB_x` guard names exactly `t == loc(block_of(loc(GB_x(), 0).v_ptr_T), -1)`, with a
#     leaf's ghost exactly `t == loc(block_of(<that leaf's cell>), -1)` (a deeper term, 0055 S4, extends `exemption_term_problem`);
#   * a comparison of `held_GB_x...` with a value is `held_GB_x == (<its cell> != null)`, as the loop invariant and its rows say.
OWNING_GLOBAL_TAG_RE = re.compile(r"//\s*cerastes:owning-global\b[ \t]*(?P<name>\S+)?")
GB_CALL_RE = re.compile(r"(?<![\w$'])(?P<name>GB_[A-Za-z0-9_$']+)\s*\(\s*\)")
GHOST_ANY_RE = re.compile(r"(?<![\w$'.])(?P<ghost>held_GB_[\w$']*)")
LOCAL_GHOST_COMPARE_RE = re.compile(r"(?<![\w$'.])(?P<ghost>held_(?!GB_)[\w$']+)\s*==(?!>)")
OWNER_ASSIGN_RE = re.compile(r"(?<![\w$'.])(?P<g>(?:held|tv)_[\w$']+)\s*:=")
_ID = r"[A-Za-z_$][\w$']*"
_SLOT = r"loc\(block_of\((?P<{n}>.+?)\),\(?-1\)?\)\.tok"
_LEAF_CELL_RE = re.compile(r"^(?P<slot>loc\(member\(.*,[0-9]+\),0\))\.v_ptr_[\w$']+$")
_PATH_INDEX_RE = re.compile(r"0|[1-9][0-9]*")


def leaf_cell_owner(c: str) -> tuple[str, str, tuple[int, ...]] | None:
    """A leaf's cell `loc(member(<chain>, k), 0).v_ptr_T` (normalized text) as (`global` or `local`, the block `GB_x` or the variable, the
    member path), the chain rooted at `loc(GB_x(), 0)` or at the variable and nothing else inside (the grammar of decision 0043 item 13)."""
    m = _LEAF_CELL_RE.match(c)
    if m is None:
        return None
    slot = m.group("slot")
    if g := re.search(r"loc\((GB_[\w$']+)\(\),0\)", slot):
        path = parse_struct_chain(slot, g.group(0))
        return ("global", g.group(1), path) if path else None
    if v := re.search(rf"member\(({_ID}),", slot):
        path = parse_struct_chain(slot, v.group(1))
        return ("local", v.group(1), path) if path else None
    return None


def leaf_ghost_name(root: str, path: tuple[int, ...]) -> str:
    return "held_" + root + "".join(f"_{k}" for k in path)


def owner_assignment_ok(g: str, rhs: str) -> bool:
    r = _nospace(rhs)
    e = re.escape(g)
    if g.startswith("tv_"):
        return re.fullmatch(rf"\((?P<x>{_ID})!=null\)\?loc\(block_of\((?P=x)\),\(?-1\)?\)\.tok:{e}", r) is not None
    if r == "false" or re.fullmatch(rf"{_ID}!=null", r):
        return True
    if m := re.fullmatch(r"(?P<c>.+)!=null", r):
        lo = leaf_cell_owner(m.group("c"))
        if lo is not None:
            return g == leaf_ghost_name(lo[1], lo[2])
    # decision 0059 item 10: `holds_token(x)` is `x != null && offset_of(x) == 0 && perm(tok) > none` (a pointer into the middle of a block holds no token)
    if re.fullmatch(rf"{e}&&\(\(\((?P<x>{_ID})!=null\)&&\(offset_of\((?P=x)\)==0\)\)&&\(perm\(loc\(block_of\((?P=x)\),\(?-1\)?\)\.tok\)>none\)\)", r):
        return True
    if re.fullmatch(rf"{e}\|\|\(\(\((?P<x>{_ID})!=null\)&&\(offset_of\((?P=x)\)==0\)\)&&\(perm\(loc\(block_of\((?P=x)\),\(?-1\)?\)\.tok\)==write\)\)", r):
        return True
    m = re.fullmatch(rf"\({e}&&\(perm\((?P<c>.+?)\)>none\)\)&&\(\(\((?P=c)!=null\)&&\(offset_of\((?P=c)\)==0\)\)&&\(perm\(loc\(block_of\((?P=c)\),\(?-1\)?\)\.tok\)>none\)\)", r)
    if m:
        c = m.group("c")
        if lo := leaf_cell_owner(c):
            return g == leaf_ghost_name(lo[1], lo[2])
        if gm := re.fullmatch(r"loc\((?P<gb>GB_[\w$']+)\(\),0\)\.v_ptr_[\w$']+", c):
            return g == "held_" + gm.group("gb")
        return re.fullmatch(rf"{_ID}\.v_ptr_[\w$']+", c) is not None and c.split(".")[0] == g[len("held_"):]
    return False


def guarded_update_form(g: str, rhs: str) -> tuple[str, str, str] | None:
    """`(<a> == <R>) ? (<t> != null) : <g>` (decision 0056 item 4(a)) as (a, R, t), `<R>` an identifier or `loc(GB_x(), 0)`, for an
    owner ghost `held_...`; None for any other text (which `owner_assignment_ok` and its message then judge)."""
    if not g.startswith("held_"):
        return None
    m = re.fullmatch(rf"\((?P<a>{_ID})==(?P<r>{_ID}|loc\(GB_[\w$']+\(\),0\))\)\?\((?P<t>{_ID})!=null\):{re.escape(g)}", _nospace(rhs))
    return None if m is None else (m.group("a"), m.group("r"), m.group("t"))


def leaf_root_address(lo: tuple[str, str, tuple[int, ...]]) -> str:
    """The address of the struct a leaf belongs to, as the guard of a guarded update names it: a struct local's variable, a struct
    global's `loc(GB_x(), 0)` (normalized text)."""
    kind, root, _path = lo
    return root if kind == "local" else f"loc({root}(),0)"


def guarded_update_problem(src: Source, lineno: int, g: str, form: tuple[str, str, str]) -> str | None:
    """Why `held_<leaf> := (a == R) ? (t != null) : held_<leaf>` is not the guarded update of decision 0056 item 4(a), or None: the
    nearest earlier assignment to `t` (in the same method) is exactly `((a == R) && (perm(C) > none)) ? C : null` with the same `a`
    and `R`, `C` the cell of the very leaf the ghost's name spells, and `R` the address of the struct that leaf belongs to."""
    a, r, t = form
    rhs = None
    for n in range(lineno - 1, max(0, lineno - 40), -1):
        code = src.code[n - 1]
        if re.match(r"^(method|function)\b", code):
            break
        m = re.match(rf"^\s*{re.escape(t)}\s*:=", code)
        if m:
            rhs = _nospace(_statement_rhs(code, m.end()))
            break
    where = "(decision 0054 item 6, decision 0056 item 4(a))"
    if rhs is None:
        return f"`{g}` is updated under `{a} == {r}` but `{t}` is not read just before it {where}"
    m = re.fullmatch(rf"\(\({re.escape(a)}=={re.escape(r)}\)&&\(perm\((?P<c>.+)\)>none\)\)\?(?P=c):null", rhs)
    if m is None:
        return (f"`{g}` is updated from `{t}`, whose nearest earlier assignment `{rhs}` is not `(({a} == {r}) && (perm(<cell>) > none)) ? "
                f"<cell> : null`: the guard and the permission read belong to the update {where}")
    lo = leaf_cell_owner(m.group("c"))
    if lo is None or g != leaf_ghost_name(lo[1], lo[2]):
        return f"`{g}` is updated from the cell `{m.group('c')}`, which is not the leaf its name spells {where}"
    if r != leaf_root_address(lo):
        return f"`{g}` is updated under `{a} == {r}`, which is not the address of the struct its leaf belongs to ({leaf_root_address(lo)}) {where}"
    return None


def program_start_shapes(src: Source, start: Decl | None) -> dict[str, set[tuple[tuple[int, ...], str]]]:
    """The struct globals of `program_start`'s rows, each as the set of its leaves (member path, field suffix): what a member path of an
    owning-leaf tag is pinned against.  A row that does not parse is `lint_globals`' problem, not read here."""
    if start is None:
        return {}
    fields = {m.group("suffix"): m.group("type") for l in src.code if (m := FIELD_DECL_RE.match(l))}
    shapes: dict[str, set[tuple[tuple[int, ...], str]]] = {}
    for _k, _ln, text in clause_texts(src, start):
        row = norm_viper(text)
        if row.startswith("acc(loc(member("):
            r = struct_row(row, fields)
            if not isinstance(r, str):
                shapes[r[0]] = {(c, sfx) for c, sfx, _t in r[1]}
    return shapes


def exemption_term_problem(ghost: tuple[str, tuple[int, ...] | None], loc_text: str) -> bool:
    """Whether `t == <loc_text>` is the exemption term of the ghost `ghost` = (block, member path or None for a pointer global): exactly the
    block of that owner's own cell and no other.  A deeper term (a chain under a static owner, record 0055 S4) is added here."""
    gb, path = ghost
    cell = f"loc({gb}(),0)" if not path else slot_text(gb, path)
    want = rf"loc\(block_of\({re.escape(cell)}\.v_ptr_[\w$']+\),\(?-1\)?\)"
    return re.fullmatch(want, _nospace(loc_text)) is not None


def ghost_cell_text(ghost: tuple[str, tuple[int, ...] | None]) -> str:
    """The normalized block cell of an owner ghost `(block, member path)`: `loc(GB_x(),0)` or the leaf's slot; `.v_ptr_T` reads it."""
    gb, path = ghost
    return f"loc({gb}(),0)" if not path else slot_text(gb, path)


def temp_entry_problem(src: Source, lineno: int, t: str, g: str) -> str | None:
    """`held_<o> := t != null` of an owning leaf (decision 0055 items 5 and 6): when the temp `t` was just assigned a leaf's cell, bare
    (an unguarded entry) or as `<guard> ? <cell> : null` (an entry under a by-value site's guard, or the gives-back after a callee whose
    `ensures` covers the leaf, where the guard is exactly `perm(<cell>) > none`), the cell is the cell the ghost's name spells, the
    else branch is `null`, and a guard that reads a permission reads that cell's.  Any other `t` (a stored value) is not read here."""
    rhs = None
    for n in range(lineno - 1, max(0, lineno - 40), -1):
        code = src.code[n - 1]
        if re.match(r"^(method|function)\b", code):
            break
        m = re.match(rf"^\s*{re.escape(t)}\s*:=", code)
        if m:
            rhs = _nospace(_statement_rhs(code, m.end()))
            break
    if rhs is None:
        return None
    guard, cell, other = None, rhs, "null"
    top = _split_top(rhs, "?")
    if len(top) == 2:
        branches = _split_top(top[1], ":")
        if len(branches) == 2:
            guard, cell, other = top[0], branches[0], branches[1]
    lo = leaf_cell_owner(cell)
    if lo is None:
        return None
    if g != leaf_ghost_name(lo[1], lo[2]):
        return f"`{g}` is set from the leaf cell `{cell}`, which is another leaf's: a leaf's ghost reads its own cell"
    if other != "null":
        return f"`{g}` is set from `{rhs}`, whose else branch is not `null`"
    if guard is not None and "perm(" in guard and re.fullmatch(rf"\(?perm\({re.escape(cell)}\)>none\)?", guard) is None:
        return f"`{g}` is set from `{rhs}`, whose guard reads a permission that is not `perm({cell}) > none`"
    return None


HP_TOKEN_RE = re.compile(r"(?<![\w$'.])hp_[\w$']+")
HP_ASSIGN_RE = re.compile(r"(?<![\w$'.])(?P<hp>hp_[\w$']+)\s*:=")
HP_VAR_RE = re.compile(r"^\s*var\s+hp_[\w$']+\s*:\s*Bool\s*$")
_HP_NAME_RE = re.compile(r"^hp_(?P<held>held_[\w$']+)__(?P<n>[0-9]+)$")
_CARRY_INV_RE = re.compile(r"^invariant\((?P<hp>hp_[\w$']+)==>\((?P<g>held_[\w$']+)==\((?P<c>.+?)!=null\)\)\)&&\(\(!(?P=hp)\)==>\(!(?P=g)\)\)$")
_CARRY_ROW_RE = re.compile(r"^if\(!\(\(\(perm\((?P<c>.+?)\)>none\)==>\((?P<g>held_[\w$']+)==\((?P=c)!=null\)\)\)&&"
                           r"\(\(!\(perm\((?P=c)\)>none\)\)==>\(!(?P=g)\)\)\)\)\{$")


def operands_of_nonnull(n: str) -> list[str]:
    """The left operand of each `!= null` of the normalized text `n`: the term back to the unmatched `(` or the nearest operator."""
    out = []
    for m in re.finditer(r"!=null", n):
        k, depth = m.start() - 1, 0
        while k >= 0:
            ch = n[k]
            if ch == ")":
                depth += 1
            elif ch == "(":
                if depth == 0:
                    break
                depth -= 1
            elif depth == 0 and ch in ",&|=!<>":
                break
            k -= 1
        out.append(n[k + 1:m.start()])
    return out


def lint_leaf_carry(src: Source, decls: list[Decl], ghosts: dict[str, tuple[str, tuple[int, ...] | None]],
                    add: Callable[[int, str], None]) -> set[int]:
    """The loop carry of an owning leaf's ghost (decision 0055 item 7, `leaf_held_agrees`): at the loop's entry the snapshot `hp_<held>__<n> :=
    perm(<cell>) > none`, the invariant `(hp ==> (held == (<cell> != null))) && ((!hp) ==> (!held))` and its entry and back-edge rows
    `if (!(((perm(<cell>) > none) ==> (held == (<cell> != null))) && ((!(perm(<cell>) > none)) ==> (!held)))) {`.  `<cell>` is the leaf's own
    cell, the one the ghost's name spells (`leaf_ghost_name`; a global leaf's ghost is a tagged one), in all of them; the snapshot of a loop is
    assigned once, before the invariant that reads it, and is read nowhere else.  Returns the lines it found well formed, which the older
    comparison rules (`held == (<cell> != null)`) then leave alone."""
    carry: set[int] = set()
    methods = [d for d in decls if d.kind == "method"]
    snaps: dict[int, dict[str, int]] = {}

    def cell_ok(g: str, c: str) -> bool:
        lo = leaf_cell_owner(c)
        return lo is not None and g == leaf_ghost_name(lo[1], lo[2]) and (lo[0] == "local" or g in ghosts)

    for lineno, code in enumerate(src.code, start=1):
        d = next((m for m in methods if m.line <= lineno <= m.end_line), None)
        n = _nospace(code)
        if (a := HP_ASSIGN_RE.search(code)) is not None:
            hp = a.group("hp")
            mine = snaps.setdefault(d.line if d else -1, {})
            rhs = _nospace(_statement_rhs(code, a.end()))
            nm = _HP_NAME_RE.match(hp)
            pm = re.fullmatch(r"perm\((?P<c>.+)\)>none", rhs)
            if hp in mine:
                add(lineno, f"`{hp}` is assigned twice: a loop's snapshot is assigned once, at its entry (decision 0055 items 7 and 9)")
            elif nm is None or pm is None or not cell_ok(nm.group("held"), pm.group("c")):
                add(lineno, f"`{hp}` is assigned `{rhs}`: it is `perm(<cell>) > none` of the very cell its ghost's name spells, the leaf's own "
                            "(decision 0055 items 7 and 9)")
            else:
                mine[hp] = lineno
            continue
        if (m := _CARRY_ROW_RE.match(n)) is not None:
            if cell_ok(m.group("g"), m.group("c")):
                carry.add(lineno)
            continue
        if (m := _CARRY_INV_RE.match(n)) is not None:
            nm = _HP_NAME_RE.match(m.group("hp"))
            if (nm is not None and nm.group("held") == m.group("g") and cell_ok(m.group("g"), m.group("c"))
                    and snaps.get(d.line if d else -1, {}).get(m.group("hp"), lineno) < lineno):
                carry.add(lineno)
                continue
        if HP_TOKEN_RE.search(code) and not HP_VAR_RE.match(code):
            add(lineno, "an `hp_` snapshot is read only in the loop carry of its own leaf ghost, `(hp ==> (held == (<its cell> != null))) && "
                        "((!hp) ==> (!held))`, after its assignment (decision 0055 items 7 and 9)")
    return carry


HSL_TOKEN_RE = re.compile(r"(?<![\w$'.])hsl_[\w$']+")
HSL_ASSIGN_RE = re.compile(r"(?<![\w$'.])(?P<g>hsl_[\w$']+)\s*:=")
HSL_VAR_RE = re.compile(r"^\s*var\s+(?P<g>hsl_[\w$']+)\s*:\s*(?P<type>\w+)\s*$")
_HSL_NAME_RE = re.compile(r"^hsl_(?P<held>held_[\w$']+)__(?P<n>[0-9]+)$")


def lint_leaf_entry_snapshot(src: Source, decls: list[Decl], ghosts: dict[str, tuple[str, tuple[int, ...] | None]],
                             add: Callable[[int, str], None]) -> set[int]:
    """The entry snapshot `hsl_<held>__<n>` of a leaf `main` reaches only by type (decision 0056 item 5): a `Bool` local, assigned once,
    before the `while` of loop `<n>` of its method, as `<held> && (perm(<cell>) > none)` where `<held>` is the leaf's ghost and `<cell>` the
    very cell its name spells (the leaf's own, `leaf_ghost_name`; a global leaf's ghost is a tagged one).  It is read only in
      * the pair `invariant (hsl ==> (held == (<cell> != null))) && ((!hsl) ==> (!held))` and its entry and back-edge rows
        `if (!((hsl ==> (held == (<cell> != null))) && ((!hsl) ==> (!held)))) {` (`<held>` and `<cell>` the snapshot's own); and
      * as the first conjunct of a guard (`hsl && ...`, never negated or alone in another formula), the site's guard that `main` carries
        the leaf under.
    Returns the lines of the pair, which the older comparison rules (`held == (<cell> != null)`) then leave alone."""
    pair: set[int] = set()
    methods = [d for d in decls if d.kind == "method" and d.has_body]

    def cell_ok(g: str, c: str) -> bool:
        lo = leaf_cell_owner(c)
        return lo is not None and g == leaf_ghost_name(lo[1], lo[2]) and (lo[0] == "local" or g in ghosts)

    for d in methods:
        names: dict[str, int] = {}
        for n in range(d.body_line, d.end_line + 1):
            if (m := HSL_VAR_RE.match(src.code[n - 1])) is not None:
                names[m.group("g")] = n
                if m.group("type") != "Bool":
                    add(n, f"`{m.group('g')}` is a `{m.group('type')}` local: an entry snapshot is `Bool` (decision 0056 item 5)")
        if not names and not any(HSL_TOKEN_RE.search(src.code[n - 1]) for n in range(d.body_line, d.end_line + 1)):
            continue
        loops = while_loops(src, d)
        assigned: dict[str, int] = {}
        seen_assign: set[str] = set()
        for n in range(d.body_line, d.end_line + 1):
            code = src.code[n - 1]
            for a in HSL_ASSIGN_RE.finditer(code):
                g = a.group("g")
                seen_assign.add(g)
                rhs = _nospace(_statement_rhs(code, a.end()))
                nm = _HSL_NAME_RE.match(g)
                m = re.fullmatch(r"(?P<h>held_[\w$']+)&&\(perm\((?P<c>.+)\)>none\)", rhs)
                loop_no = int(nm.group("n")) if nm else -1
                if g in assigned:
                    add(n, f"`{g}` is assigned twice: an entry snapshot is assigned once, before its loop (decision 0056 item 5)")
                elif g not in names:
                    add(n, f"`{g}` is assigned but not declared as a `Bool` local of this method (decision 0056 item 5)")
                elif nm is None or m is None or m.group("h") != nm.group("held") or not cell_ok(m.group("h"), m.group("c")):
                    add(n, f"`{g}` is assigned `{rhs}`: it is `<held> && (perm(<cell>) > none)` of the leaf its name spells, `held` and the "
                           "cell that leaf's own (decision 0056 item 5)")
                elif loop_no >= len(loops) or n >= loops[loop_no][0]:
                    add(n, f"`{g}` is assigned at or after the `while` of its own loop (or names a loop the method does not have): the loop "
                           "head would havoc it, and it would no longer say anything about the entry (decision 0056 item 5)")
                else:
                    assigned[g] = n
        for g in names:
            if g not in seen_assign:
                add(names[g], f"`{g}` is declared but never assigned: an entry snapshot is assigned once, before its loop (decision 0056 item 5)")
        for n in range(d.body_line, d.end_line + 1):
            code = src.code[n - 1]
            toks = list(HSL_TOKEN_RE.finditer(code))
            if not toks or HSL_VAR_RE.match(code) or (HSL_ASSIGN_RE.match(code.strip()) and len(toks) == 1):
                continue
            norm = _nospace(code)
            for g in sorted({m.group() for m in toks}):
                nm = _HSL_NAME_RE.match(g)
                if nm is None:
                    add(n, f"`{g}` is not named `hsl_<held ghost>__<loop>` (decision 0056 item 5)")
                    continue
                held = nm.group("held")
                body = rf"\({re.escape(g)}==>\({re.escape(held)}==\((?P<c>.+?)!=null\)\)\)&&\(\(!{re.escape(g)}\)==>\(!{re.escape(held)}\)\)"
                shapes = (rf"invariant{body}", rf"if\(!\({body}\)\)\{{")
                hit = next((m for s in shapes if (m := re.fullmatch(s, norm)) is not None), None)
                if hit is not None:
                    if not cell_ok(held, hit.group("c")):
                        add(n, f"`{g}` is compared with `{hit.group('c')} != null`, which is not the cell of the leaf `{held}` spells "
                               "(decision 0056 item 5)")
                    elif g not in assigned or assigned[g] >= n:
                        add(n, f"`{g}` is read before its assignment (decision 0056 item 5)")
                    else:
                        pair.add(n)
                    continue
                # a guard: every occurrence is the first conjunct of a `&&`, after `(`, `:=` or the start of the formula
                for m in re.finditer(re.escape(g), norm):
                    before, after = norm[:m.start()], norm[m.end():]
                    if not (after.startswith("&&") and (before.endswith("(") or before.endswith(":=") or before.endswith("invariant")
                                                        or before.endswith("assert") or before == "")):
                        add(n, f"`{g}` appears other than as the first conjunct of a guard `{g} && ...` or in its pair `({g} ==> ({held} == "
                               f"(<cell> != null))) && ((!{g}) ==> (!{held}))` (decision 0056 item 5)")
                        break
    return pair


EXM_TOKEN_RE = re.compile(r"(?<![\w$'.])exm_(?P<n>[0-9]+)(?![\w$'])")
EXM_ASSIGN_RE = re.compile(r"(?<![\w$'.])exm_(?P<n>[0-9]+)\s*:=")
EXM_VAR_RE = re.compile(r"^\s*var\s+exm_[0-9]+\s*:\s*Bool\s*$")
_EXM_LEAF_RE = re.compile(r"^(?P<g>held_[\w$']+)&&\(perm\((?P<n>.+)\)>none\)$")
_EXM_SHAPE_RE = re.compile(r"^\((?P<g>[\w$']+)&&\((?P<x>.+?)!=null\)\)&&\(perm\((?P<n>.+)\)>none\)$")


def lint_exemption_ghosts(src: Source, decls: list[Decl], ghosts: dict[str, tuple[str, tuple[int, ...] | None]],
                          add: Callable[[int, str], None]) -> dict[int, dict[int, tuple[int, str]]]:
    """`main`'s deeper exemption (decision 0055 S4): the Bool locals `exm_<n>`, each assigned exactly once, in a method, as
    `(<g> && (<X> != null)) && (perm(<N>) > none)` where `<g>` is the `held_` ghost of a TAGGED owner and `<X>` that owner's own cell, or
    an earlier `exm_<m>` and `<X>` the cell `<N>` of that one, and `<N>` is `loc(member(<X>, k), 0).v_T`: the cell of a member of the block
    `<X>` points to.  Returns, per method (the line of its keyword), each `exm_<n>` as (its line, its cell `<N>`) for the `forperm` rows."""
    info: dict[int, dict[int, tuple[int, str]]] = {}
    methods = [d for d in decls if d.kind == "method"]

    def method_of(lineno: int) -> Decl | None:
        return next((d for d in methods if d.line <= lineno <= d.end_line), None)

    for lineno, code in enumerate(src.code, start=1):
        if not EXM_TOKEN_RE.search(code):
            continue
        d = method_of(lineno)
        a = EXM_ASSIGN_RE.search(code)
        if d is None:
            add(lineno, "an `exm_<n>` ghost stands only inside a method: it frames `main`'s exemption of a static owner's deeper blocks (decision 0055 item 9)")
        elif EXM_VAR_RE.match(code):
            continue
        elif a is not None:
            n = int(a.group("n"))
            mine = info.setdefault(d.line, {})
            rhs = _nospace(_statement_rhs(code, a.end()))
            if n in mine:
                add(lineno, f"`exm_{n}` is assigned twice: each exemption ghost is assigned exactly once (decision 0055 item 9)")
                continue
            m = _EXM_SHAPE_RE.match(rhs)
            problem = None
            nxt = ""
            if (lm := _EXM_LEAF_RE.match(rhs)) is not None:
                # a leaf's own block: `held_<leaf> && (perm(<that leaf's cell>) > none)`, the cell the next level is rooted at
                g, nxt = lm.group("g"), lm.group("n")
                if g not in ghosts or not ghosts[g][1]:
                    problem = f"`{g}` is not the ghost of an owning leaf tagged `// cerastes:owning-global GB_x/<k>...`"
                elif re.fullmatch(re.escape(ghost_cell_text(ghosts[g])) + r"\.v_ptr_[\w$']+", nxt) is None:
                    problem = f"`{g}` reads the permission to its own leaf's cell, `{ghost_cell_text(ghosts[g])}.v_ptr_T`, and no other"
            elif m is None:
                problem = "it is `(<held ghost or earlier exm> && (<cell> != null)) && (perm(<member cell>) > none)`"
            else:
                g, x, nxt = m.group("g"), m.group("x"), m.group("n")
                if g in ghosts:
                    if re.fullmatch(re.escape(ghost_cell_text(ghosts[g])) + r"\.v_ptr_[\w$']+", x) is None:
                        problem = f"`{g}` guards the cell of its own owner, `{ghost_cell_text(ghosts[g])}.v_ptr_T`, and no other"
                elif (gm := re.fullmatch(r"exm_([0-9]+)", g)) is not None:
                    prev = mine.get(int(gm.group(1)))
                    if prev is None:
                        problem = f"`{g}` is not assigned before it (rooting an exemption through an unassigned ghost)"
                    elif x != prev[1]:
                        problem = f"`{g}` guards the cell `{prev[1]}` that it read, and no other"
                else:
                    problem = f"`{g}` is not the ghost of an owner tagged `// cerastes:owning-global` nor an earlier `exm_` ghost"
                if problem is None and re.fullmatch(r"loc\(member\(" + re.escape(x) + r",[0-9]+\),0\)\.v_[\w$']+", nxt) is None:
                    problem = "the cell it reads is `loc(member(<X>, k), 0).v_T`, a member of the block `<X>` points to"
            if problem:
                add(lineno, f"`exm_{n}` is assigned `{rhs}`: {problem} (decision 0055 item 9)")
            mine[n] = (lineno, nxt)
        elif not FORPERM_LINE_RE.match(code):
            add(lineno, "an `exm_<n>` ghost is read only in the `forperm` row of the exemption it frames (decision 0055 item 9)")
    return info


def lint_owning_global_tags(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    declared: dict[str, int] = {}
    for code in src.code:
        if m := GB_DECL_RE.match(code):
            declared[m.group("name")] = declared.get(m.group("name"), 0) + 1
    start = next((d for d in decls if d.kind == "method" and d.name == PROGRAM_START), None)
    first_clause = last_clause = None   # `program_start` is a bodyless trusted method: its head, then its clauses
    if start is not None:
        clauses = [n for n in range(start.line + 1, start.end_line + 1) if re.match(r"^\s*(requires|ensures|decreases)\b", src.code[n - 1])]
        first_clause, last_clause = (clauses[0], clauses[-1]) if clauses else (None, start.line)
    shapes = program_start_shapes(src, start)
    tagged: set[str] = set()                              # owning pointer globals
    tagged_leaves: set[tuple[str, tuple[int, ...]]] = set()   # owning leaves of struct globals
    for lineno, comment in enumerate(src.comments, start=1):
        m = OWNING_GLOBAL_TAG_RE.search(comment) if comment else None
        if m is None:
            continue
        name = m.group("name")
        gb, *rest = name.split("/") if name else [None]
        path = tuple(int(k) for k in rest) if all(_PATH_INDEX_RE.fullmatch(k) for k in rest) else None
        if start is None or not start.line <= lineno <= last_clause:
            add(lineno, "`// cerastes:owning-global` stands only inside `method program_start`: it names an owning global whose block "
                        "`main`'s leak row exempts (decision 0054 item 8)")
        elif name is None or declared.get(gb, 0) != 1:
            add(lineno, f"`// cerastes:owning-global {name or ''}` names no single `unique function GB_...` declared in this file "
                        "(decision 0054 item 8)")
        elif path is None or (rest and not path):
            add(lineno, f"`// cerastes:owning-global {name}`: the member path is `/<k>[/<k>...]`, each `k` a decimal index (decision 0055 item 9)")
        elif path and not any(c == path and sfx.startswith("ptr_") for c, sfx in shapes.get(gb, ())):
            add(lineno, f"`// cerastes:owning-global {name}`: `{path}` is not a pointer leaf of the struct global `{gb}` in `program_start`'s "
                        "rows: the member path names the owning field's leaf (decision 0055 item 9)")
        elif not path and gb in shapes:
            add(lineno, f"`// cerastes:owning-global {name}` tags a struct global without a member path: write `{gb}/<k>` for each owning "
                        "leaf (decision 0055 item 9)")
        elif (gb, path) in tagged_leaves or (not path and gb in tagged):
            add(lineno, f"`{name}` is tagged `// cerastes:owning-global` twice (decision 0054 item 8)")
        elif first_clause is not None and lineno > first_clause:
            add(lineno, "`// cerastes:owning-global` stands right after the head of `method program_start`, before its first clause "
                        "(decision 0054 item 8)")
        elif path:
            tagged_leaves.add((gb, path))
        else:
            tagged.add(gb)
    ghosts: dict[str, tuple[str, tuple[int, ...] | None]] = {}
    for gb in tagged:
        ghosts["held_" + gb] = (gb, None)
    for gb, path in tagged_leaves:
        ghosts.setdefault(leaf_ghost_name(gb, path), (gb, path))
    tagged_blocks = tagged | {gb for gb, _p in tagged_leaves}
    carry_lines = lint_leaf_carry(src, decls, ghosts, add) | lint_leaf_entry_snapshot(src, decls, ghosts, add)
    for lineno, code in enumerate(src.code, start=1):
        for gm in sorted({m.group("ghost") for m in GHOST_ANY_RE.finditer(code)}):
            if gm not in ghosts:
                if gm[len("held_"):] in declared:
                    add(lineno, f"the ownership ghost `{gm}` of `{gm[len('held_'):]}` in a program whose `program_start` does not tag "
                                f"`// cerastes:owning-global {gm[len('held_'):]}`: only an owning global has one (decision 0054 item 5)")
                else:
                    add(lineno, f"the ownership ghost `{gm}` in a program whose `program_start` tags no `// cerastes:owning-global GB_x/<k>...` "
                                "that spells it: only a tagged owning global or an owning leaf of a tagged struct global has one "
                                "(decision 0055 item 9)")
                break
        for a in OWNER_ASSIGN_RE.finditer(code):
            rhs = _statement_rhs(code, a.end())
            tm = re.fullmatch(rf"({_ID})!=null", _nospace(rhs)) if a.group("g").startswith("held_") else None
            if tm and owner_assignment_ok(a.group("g"), rhs) and (why := temp_entry_problem(src, lineno, tm.group(1), a.group("g"))):
                add(lineno, f"{why} (decision 0055 items 5 and 6, item 9)")
            guarded = None if owner_assignment_ok(a.group("g"), rhs) else guarded_update_form(a.group("g"), rhs)
            if guarded is not None:
                if (why := guarded_update_problem(src, lineno, a.group("g"), guarded)):
                    add(lineno, why)
            elif not owner_assignment_ok(a.group("g"), rhs):
                add(lineno, f"`{a.group('g')}` is assigned `{rhs}`: an owner's ghost is assigned `false`, `<x> != null`, `held && ...` "
                            "(the update after a call or a free, which reads the token's permission), `held || ...` (a block received "
                            "through an address) or, for `tv_`, the conditional read of the token (decision 0054 items 5 and 6); an owning "
                            "leaf's ghost names its own leaf's cell (decision 0055 item 9)")
        for gm in sorted({m.group("ghost") for m in re.finditer(r"(?<![\w$'.])(?P<ghost>held_GB_[\w$']*)\s*==(?!>)", code)} if lineno not in carry_lines else set()):
            if gm not in ghosts:
                continue
            gb, path = ghosts[gm]
            cell_text = f"loc({gb}(),0)" if not path else slot_text(gb, path)
            cell = rf"{re.escape(cell_text)}\.v_ptr_[\w$']+"
            n = _nospace(code)
            if not (re.fullmatch(rf"invariant{re.escape(gm)}==\({cell}!=null\)", n)
                    or re.fullmatch(rf"if\(!\({re.escape(gm)}==\({cell}!=null\)\)\)\{{", n)):
                add(lineno, f"`{gm}` is compared with something but `({cell_text.replace(',', ', ')}.v_ptr_T != null)`, in the loop invariant "
                            "or its row (decision 0054 item 5)")
    ref_vars = {m.group(1) for l in src.code if (m := re.match(r"^\s*var\s+([\w$']+)\s*:\s*Ref\b", l))}
    exm_info = lint_exemption_ghosts(src, decls, ghosts, add)
    for lineno, code in enumerate(src.code, start=1):
        for gm in sorted({m.group("ghost") for m in LOCAL_GHOST_COMPARE_RE.finditer(code)} if lineno not in carry_lines else set()):
            n = _nospace(code)
            leafish = any(re.fullmatch(rf"held_{re.escape(v)}(?:_[0-9]+)+", gm) for v in ref_vars) or any(
                leaf_cell_owner(c) is not None for c in operands_of_nonnull(n))
            if not leafish:
                continue
            ok = False
            for shape in (rf"invariant{re.escape(gm)}==\((?P<c>.+)!=null\)", rf"if\(!\({re.escape(gm)}==\((?P<c>.+)!=null\)\)\)\{{"):
                if (m := re.fullmatch(shape, n)) is not None:
                    c = m.group("c")
                    lo = leaf_cell_owner(c)
                    ok = (re.fullmatch(_ID, c) is not None and gm == "held_" + c) or (lo is not None and gm == leaf_ghost_name(lo[1], lo[2]))
            if not ok:
                add(lineno, f"`{gm}` is compared with something but `(<its own cell> != null)`, in the loop invariant or its entry and back-edge "
                            "rows: an owning local's own value, or an owning leaf's own cell, the one its name spells (decision 0055 items 7 and 9)")
    for lineno, code in enumerate(src.code, start=1):
        m = FORPERM_LINE_RE.match(code)
        if m is None:
            continue
        body = _strip_wrap(m.group("body").strip())
        enclosing = next((d for d in decls if d.kind == "method" and d.line <= lineno <= d.end_line), None)
        for disjunct in _flatten_or(body):
            conjuncts = _and_leaves(disjunct)  # decision 0059 item 10 nests `held && offset_of(p) == 0` as one operand of the term
            helds = [c for c in conjuncts if re.fullmatch(r"held_[\w$']*", c)]
            for e in (c for c in conjuncts if re.fullmatch(r"exm_[0-9]+", c)):
                got = exm_info.get(enclosing.line if enclosing else -1, {}).get(int(e[len("exm_"):]))
                tt = next((re.match(r"^t\s*==\s*(?P<loc>loc\(.*\))$", c, re.S) for c in conjuncts if c.startswith("t")), None)
                if got is None or got[0] > lineno:
                    add(lineno, f"`{e}` is read by this exemption row but not assigned before it in this method (decision 0055 item 9)")
                elif tt is None or re.fullmatch(rf"loc\(block_of\({re.escape(got[1])}\),\(?-1\)?\)", _nospace(tt.group("loc"))) is None:
                    add(lineno, f"the exemption term guarded by `{e}` is exactly `t == loc(block_of({got[1]}), -1)`: the block of the cell `{e}` "
                                "read, one member further than its guard (decision 0055 item 9)")
                elif not has_offset_zero(conjuncts, got[1]):
                    add(lineno, f"the exemption term guarded by `{e}` holds `offset_of({got[1]}) == 0`: the cell `{e}` read must start its block "
                                "(decision 0059 item 10)")
            if not helds:
                continue
            for c in conjuncts:
                t = re.match(r"^t\s*==\s*(?P<loc>loc\(.*\))$", c, re.S)
                if t is None:
                    continue
                gbs = {g.group("name") for g in GB_CALL_RE.finditer(t.group("loc"))}
                for g in sorted(gbs - tagged_blocks):
                    add(lineno, f"an exemption term `held_... && t == loc(block_of(...{g}()...), -1)` names the cell of `{g}`, which "
                                f"`program_start` does not tag `// cerastes:owning-global {g}`: only an owning global's block is exempt "
                                "at `main`'s end (decision 0054 item 8)")
                pointer = token_term_pointer(t.group("loc"))
                if pointer is not None and not has_offset_zero(conjuncts, pointer):
                    add(lineno, f"the exemption term `held_... && t == loc(block_of({pointer}), -1)` holds `offset_of({pointer}) == 0`: a held owner "
                                "exempts the block its pointer starts, never one it points into (decision 0059 item 10)")
                for h in helds:
                    if h not in ghosts:
                        continue
                    if not exemption_term_problem(ghosts[h], t.group("loc")):
                        gb, path = ghosts[h]
                        own = f"loc({gb}(), 0)" if not path else slot_text(gb, path).replace(",", ", ")
                        add(lineno, f"the exemption term guarded by `{h}` is exactly `t == loc(block_of({own}.v_ptr_T), "
                                    "-1)`: a held owning global exempts its own block and no other (decision 0054 item 8)")


# The heap's free token (decision 0047 items 6, 7 and 10).  `field tok: Bool` is the ghost token of a heap block at slot -1: held at
# `write` and true by whoever owns the allocation.  It is created by a view's postcondition (a bodyless trusted method) or a
# function's `ensures`, consumed by a call whose `requires` has the block site (`free`), and read by the leak rows `forperm`.  Nothing
# in a method body may make or take one, so the lint refuses every statement form that could: an `exhale`, an assignment, an `inhale`,
# a condition.  The text of the view methods themselves is pinned by `lint_views` (above).
TOK_WORD_RE = re.compile(r"(?<![\w$'])tok(?![\w$'])")
FORPERM_WORD_RE = re.compile(r"(?<![\w$'])forperm(?![\w$'])")
FORPERM_LINE_RE = re.compile(r"^\s*assert\s+forperm\s+(?P<v>[A-Za-z_$][\w$']*)\s*:\s*Ref\s*\[\s*(?P=v)\.tok\s*\]\s*::\s*(?P<body>\S.*)$")
TOKEN_SLOT_RE = re.compile(r"loc\(\s*block_of\(.*\)\s*,\s*\(?\s*-\s*1\s*\)?\s*\)$", re.S)
TOK_FIELD_DECL = "field tok: Bool"
TOK_STATEMENT_RE = re.compile(r"^\s*(?P<kw>assert|requires|ensures|invariant)\b")
# The loop value snapshot of decision 0050 item 5: `ktv_<n> := loc(block_of(...), -1).tok`, taken when the loop's `kt_<n> > none`
# (one line `if (kt_<n> > none) { ktv_<n> := ... }`, or the assignment alone on a line right below `if (kt_<n> > none) {`).  It is the
# only read of a token's value that is stored: a local `Bool` that the loop's invariant and back-edge row compare with the cell.
KTV_ASSIGN = r"(?P<v>ktv_[\w$']*)\s*:=\s*(?P<slot>loc\(.*\))\.tok"
KTV_IF = r"if\s*\(\s*(?P<g>kt(?:_[\w$']*)?)\s*>\s*none\s*\)\s*\{"
KTV_ONE_LINE_RE = re.compile(rf"^\s*{KTV_IF}\s*{KTV_ASSIGN}\s*\}}\s*$", re.S)
KTV_ALONE_RE = re.compile(rf"^\s*{KTV_ASSIGN}\s*$", re.S)
KTV_IF_LINE_RE = re.compile(rf"^\s*{KTV_IF}\s*$")
# The ending rows of a heap place's back edge (decision 0047 item 10 as amended at M4.5d2v): `if (!(<row>)) {`, then `assert false`, then
# `}` stands for `assert <row>` whose failure ends the path (so the rows after it assume it).  The row is read like an assert's
# conjuncts (a `tok` in it only as `loc(block_of(...), -1).tok`); an `if` with anything else in its body, or a condition that is not
# the negation of one parenthesised row, is an ordinary `if` and may not read `tok`.
ENDING_IF_RE = re.compile(r"^\s*if\s*\(\s*!\s*(?P<row>\(.*\))\s*\)\s*\{\s*$", re.S)


# The owner's token value (decision 0052 item 3, 0050 item 5): `tv_<v> := (<x> != null) ? loc(block_of(<x>), -1).tok : tv_<v>`, taken
# at the initialization or assignment of an owning local right after its value row (which checks the whole block is held where `<x>`
# is not null).  It is the second read of a token's value that is stored: a method-level `Bool` that only the owner's ending rows and
# the loop's place compare with the cell.  Only this exact shape: the same ghost on both sides, the same pointer in the guard and the slot.
TV_ASSIGN_RE = re.compile(r"^\s*(?P<v>tv_[\w$']*)\s*:=\s*\(\s*(?P<x>[A-Za-z_$][\w$']*)\s*!=\s*null\s*\)\s*\?\s*"
                          r"loc\(\s*block_of\(\s*(?P=x)\s*\)\s*,\s*\(?\s*-\s*1\s*\)?\s*\)\.tok\s*:\s*(?P=v)\s*$")


def is_ending_row(src: Source, lineno: int) -> bool:
    """The line `lineno` (1-based) is `if (!(<row>)) {` and the next two lines are exactly `assert false` and `}`."""
    m = ENDING_IF_RE.match(src.code[lineno - 1])
    if m is None or _group_end(m.group("row"), 0) != len(m.group("row")) - 1:
        return False
    rest = [c.strip() for c in src.code[lineno:lineno + 2]]
    return rest == ["assert false", "}"]


def strip_perm_calls(text: str) -> str:
    """`text` without its `perm(...)` calls (balanced), for a snapshot's right-hand side."""
    out = []
    i = 0
    while i < len(text):
        m = PERM_CALL_RE.match(text, i)
        if m:
            depth = 1
            j = m.end()
            while j < len(text) and depth:
                depth += (text[j] == "(") - (text[j] == ")")
                j += 1
            out.append(" ")
            i = j
            continue
        out.append(text[i])
        i += 1
    return "".join(out)


# The typed views of the allocation functions (decision 0047 items 2, 4 and 7).  A view is a bodyless trusted method, so its contract is
# an assumption (invariant 4): it is pinned as `alloc_<t>` is, by rebuilding the expected clauses from the type's leaves, which are read
# from the text itself (a leaf is an `acc(C.v_t)` and `acc(C.d_t)` pair in member order; the member blocks and slot facts of a
# structure are checked with `struct_wf_lens_problem`).  Whatever is added to, missing from or reordered in what the rebuilt text says
# (a `true`-ed flag on a `malloc` cell, `ensures false`, a second token, a wider range) makes the two texts differ.
# Record 0050 item 9 (M4.5d2v): a view of vlibc's own `vlibc_malloc`, `vlibc_calloc` or `vlibc_free` has the same text with the
# token's value `false` (`!loc(block_of(...), -1).tok`): the block belongs to vlibc's heap (item 3), not the platform's.
VIEW_TAG_RE = re.compile(r"vlibc:\s+(?P<routine>(?:vlibc_)?(?:malloc|calloc|free))\b[^\n]*;\s*typed view:")
VIEW_NAME_RE = re.compile(r"^f_(?P<routine>(?:vlibc_)?(?:malloc|calloc|free))__[0-9]+$")
VIEW_INT_RANGES = {
    "schar": (-128, 127), "uchar": (0, 255), "short": (-32768, 32767), "ushort": (0, 65535),
    "int": (-2**31, 2**31 - 1), "uint": (0, 2**32 - 1), "long": (-2**63, 2**63 - 1), "ulong": (0, 2**64 - 1),
}
VIEW_STANDARD_RANGES = {(-(2**(n - 1)), 2**(n - 1) - 1) for n in (8, 16, 32, 64, 128)} | {(0, 2**n - 1) for n in (8, 16, 32, 64, 128)}


def _group_end(text: str, start: int) -> int:
    """The index of the `)` matching the `(` at `start`, or -1."""
    depth = 0
    for i in range(start, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return i
    return -1


def _strip_wrap(text: str) -> str:
    text = text.strip()
    while text.startswith("(") and _group_end(text, 0) == len(text) - 1:
        text = text[1:-1].strip()
    return text


def _split_top(text: str, op: str) -> list[str]:
    parts, depth, start, i = [], 0, 0, 0
    while i < len(text):
        c = text[i]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and text.startswith(op, i):
            parts.append(text[start:i])
            start = i + len(op)
            i += len(op)
            continue
        i += 1
    parts.append(text[start:])
    return parts


def _flatten_and(text: str) -> list[str]:
    """The conjuncts of a fully parenthesized `&&` chain, as raw text (an operand with `||` or `==>` stays whole)."""
    text = _strip_wrap(text)
    parts = _split_top(text, "&&")
    if len(parts) == 1:
        return [text]
    if len(_split_top(text, "||")) > 1 or len(_split_top(text, "==>")) > 1:
        raise ValueError("an unparenthesized mix of `&&` with `||` or `==>`")
    out: list[str] = []
    for part in parts:
        out += _flatten_and(part)
    return out


def _view_wf(x: str) -> str:
    return f"({x} == null) || ((({x} == loc(block_of({x}), offset_of({x}))) && (0 <= offset_of({x}))) && (offset_of({x}) <= len(block_of({x}))))"


def _chain_cell(chain: tuple[int, ...], root: str) -> str:
    cell = root
    for k in chain:
        cell = f"loc(member({cell}, {k}), 0)"
    return cell


def _lens_members(parts: list[str], root: str, counts: dict[tuple[int, ...], int] | None = None) -> tuple[list[tuple[int, ...]], str | None]:
    why = struct_wf_lens_problem(parts, root, counts)
    if why is not None:
        return [], why
    keys = []
    for part in parts:
        m = re.fullmatch(r"len\((?P<m>.*)\)==[0-9]+", part)
        if m:
            keys.append(parse_struct_member(m.group("m"), root))
    return keys, None


def _leaf_kind(t: str) -> str:
    if t == "bool":
        return "bool"
    if t.startswith("ptr_"):
        return "ptr"
    if t.startswith("enum_"):
        return "enum"
    return "int"


def view_problem(src: Source, d: Decl, routine: str, declared: dict[str, set[str]], has_globals: bool = False,
                 global_facts: list[str] | None = None, vlibc: bool = False) -> str | None:
    """The reason why the view method `d` is not the text decision 0047 gives its allocation type, or None.  In a program with
    globals every method takes the global facts as its first `requires` (decision 0041 item 4), views included: exactly one such
    leading `requires`, equal to the facts of the program (`global_facts`, from `program_start`), and no other.  `routine` is the
    base name (`malloc`, `calloc`, `free`); `vlibc` says the view is of the `vlibc_` routine, whose token conjunct is `!tok`
    (decision 0050 items 3 and 9)."""
    if d.has_body:
        return "it has a body"
    shown = ("vlibc_" if vlibc else "") + routine
    name_m = VIEW_NAME_RE.match(d.name)
    if name_m is None or name_m.group("routine") != shown:
        return f"its name is not `f_{shown}__<n>`"
    lines = [" ".join(src.code[n - 1].split()) for n in range(d.line, d.end_line + 1) if src.code[n - 1].strip()]
    root = "p_ptr__0" if routine == "free" else "res"
    keyword = "requires" if routine == "free" else "ensures"
    header = f"method {d.name}(p_ptr__0: Ref)" if routine == "free" else f"method {d.name}() returns (res: Ref)"
    if has_globals and len(lines) == 5 and lines[1].startswith("requires "):
        facts_line = lines[1][len("requires "):]
        if global_facts is not None and sorted(norm_viper(facts_line).split("&&")) != global_facts:
            return "its leading `requires` is not the global facts of the program (`len(GB_x()) == 1 && lvloc(GB_x()) == loc(GB_x(), -2)` for each global, as every method takes them)"
        lines = lines[:1] + lines[2:]
    elif has_globals:
        return "a view in a program with globals takes exactly one leading `requires`, the global facts of the program (decision 0041 item 4)"
    if len(lines) != 4 or lines[0] != header or lines[3] != "decreases _":
        return f"its header, its two `{keyword}` clauses and `decreases _` are not the emitter's"
    if not (lines[1].startswith(keyword + " ") and lines[2].startswith(keyword + " ")):
        return f"its two clauses are not both `{keyword}`"
    first, second = lines[1][len(keyword) + 1:], lines[2][len(keyword) + 1:]
    try:
        implies = _split_top(_strip_wrap(second), "==>")
        if len(implies) != 2 or norm_viper(implies[0]) != norm_viper(f"!({root} == null)"):
            return f"its second clause is not `!({root} == null) ==> <the block>`"
        raw = _flatten_and(implies[1])
    except ValueError as e:
        return str(e)
    atoms = [norm_viper(a) for a in raw]
    token_value = ("!" if vlibc else "") + f"loc(block_of({root}), (-1)).tok"
    prefix = [f"{root} != null", _view_wf(root), f"offset_of({root}) == 0", f"acc(loc(block_of({root}), (-1)).tok)",
              token_value, f"lvloc(block_of({root})) == loc(block_of({root}), (-2))",
              f"acc(lvloc(block_of({root})).lv)", f"len(block_of({root})) == 1"]
    if atoms[:len(prefix)] != [norm_viper(a) for a in prefix]:
        return ("the block part does not begin with the pointer, its well-formedness, offset 0, the token and its value "
                f"({'`!tok`: a block of vlibc\'s heap' if vlibc else '`tok`: a block of the platform\'s heap'}), the liveness equation "
                "and cell and `len == 1`")
    i = len(prefix)
    lens: list[str] = []
    while i < len(atoms) and not atoms[i].startswith(("acc(", "forall")):
        lens.append(atoms[i])
        i += 1
    members: list[tuple[int, ...]] = []
    counts: dict[tuple[int, ...], int] = {}
    if lens:
        # decision 0064 item 15 (heap storage): an array member states its count, `len(member(<chain>, k)) == N`; the rows of its leaf decide
        # whether the member is an array leaf (a cell has `len == 1` and `acc` lines)
        for part in lens:
            cm = re.fullmatch(r"len\((?P<m>.*)\)==(?P<n>[0-9]+)", part)
            ck = parse_struct_member(cm.group("m"), root) if cm else None
            if ck is not None and int(cm.group("n")) > 1:
                counts[ck] = int(cm.group("n"))
        members, why = _lens_members(lens, root, counts)
        if why is not None:
            return f"the structure's member blocks: {why}"
    structs = {k for k in members if any(o[:-1] == k for o in members)}
    for key in counts:
        if key in structs:
            return f"the member block {key} is a nested structure and states `len == {counts[key]}`: only an array member states a count other than 1"
    leaf_chains = sorted(k for k in members if k not in structs) if lens else [()]
    # the leaves, in the text: `acc(C.v_t)`, `acc(C.d_t)` and the facts under the flag
    leaves: list[tuple[tuple[int, ...], str, str]] = []  # chain, suffix, the rebuilt facts
    arrays: dict[tuple[int, ...], tuple[str, int, str, list[str]]] = {}  # array leaf: chain -> (suffix, N, the bound variable, its rows)
    # the leaves in the order `block_conj` writes them (decision 0064 item 15): the cell leaves in member order (value permission, flag
    # permission, the range under the flag), then (`calloc`: the cell flags), then the array leaves in member order (the three quantified rows
    # each), then (`calloc`: the array flags); an array leaf is one whose member states a count other than 1 or whose rows are quantified
    array_chains = [c for c in leaf_chains if lens and (c in counts or any(
        re.match(r"forall[A-Za-z_$][\w$']*:Int::\{loc\(" + re.escape(norm_viper(f"member({_chain_cell(c[:-1], root)}, {c[-1]})")) + ",", a) for a in atoms))]
    cell_chains = [c for c in leaf_chains if c not in array_chains]
    order = cell_chains + array_chains
    transitioned = False
    for chain in order:
        if chain in array_chains and not transitioned:
            transitioned = True
            if routine == "calloc":
                while i < len(atoms) and not atoms[i].startswith("forall"):
                    i += 1  # the cell flags: compared with the rebuilt text below
        if chain in array_chains:
            # an array leaf of scalars (decision 0064 item 15, question 292): three quantified rows over `[0, N)`, N the member's `len`, the
            # trigger the element's cell `loc(member(<parent>, k), j)`, one field suffix: the value permission, the flag permission and (but for
            # a `bool`) the type's range under the flag; each (receiver, field) pair once
            n = counts.get(chain, 1)
            blk = norm_viper(f"member({_chain_cell(chain[:-1], root)}, {chain[-1]})")
            rows_text: list[str] = []
            suffix = ""
            kvar = ""
            for off in range(3):
                if i + off >= len(atoms):
                    break
                am = re.fullmatch(r"forall(?P<k>[A-Za-z_$][\w$']*):Int::\{loc\(" + re.escape(blk) + r",(?P=k)\)\}0<=(?P=k)&&(?P=k)<(?P<hi>[0-9]+)==>(?P<cons>.+)",
                                  atoms[i + off])
                if am is None or am.group("hi") != str(n) or (off and am.group("k") != kvar):
                    return (f"array leaf {chain}: row {off + 1} is not `forall k: Int :: {{ loc({blk}, k) }} 0 <= k && k < {n} ==> ...` over the member's "
                            f"own block with the count `len({blk}) == {n}` the view states (value permission, flag permission, the type's range under the flag)")
                kvar = am.group("k")
                cell = f"loc({blk},{kvar})"
                if off == 0:
                    vm = re.fullmatch(r"acc\(" + re.escape(cell) + r"\.v_(?P<t>[A-Za-z0-9_$']+)\)", am.group("cons"))
                    if vm is None:
                        return f"array leaf {chain}: row 1 is not `acc({cell}.v_<t>)`"
                    suffix = vm.group("t")
                    if suffix not in declared["v"] or suffix not in declared["d"]:
                        return f"the field suffix `{suffix}` is not declared (`field v_{suffix}` and `field d_{suffix}`)"
                    if _leaf_kind(suffix) == "ptr" and suffix.startswith("ptr_struct_"):
                        return f"array leaf {chain}: an array of pointers to structures is not a pinned view shape"
                    rows_text.append(f"acc({cell}.v_{suffix})")
                elif off == 1:
                    if am.group("cons") != f"acc({cell}.d_{suffix})":
                        return f"array leaf {chain}: row 2 is not `acc({cell}.d_{suffix})`"
                    rows_text.append(f"acc({cell}.d_{suffix})")
                    if _leaf_kind(suffix) == "bool":
                        break
                elif _leaf_kind(suffix) == "ptr":
                    # an array of pointers to scalars (the three clauses of a cell's pointer leaf, over the elements): the well-formedness of the value under the flag
                    value, flag = f"{cell}.v_{suffix}", f"{cell}.d_{suffix}"
                    if norm_viper(am.group("cons")) != norm_viper(f"{flag} ==> ({_view_wf(value)})"):
                        return f"array leaf {chain}: row 3 is not `{flag} ==> WF({value})`"
                    rows_text.append(f"{flag} ==> ({_view_wf(value)})")
                else:
                    value, flag = f"{cell}.v_{suffix}", f"{cell}.d_{suffix}"
                    m2 = re.fullmatch(re.escape(flag) + r"==>(?P<lo>-?[0-9]+)<=" + re.escape(value) + "&&" + re.escape(value) + r"<=(?P<hi>-?[0-9]+)",
                                      am.group("cons"))
                    if m2 is None:
                        return f"array leaf {chain}: row 3 is not `{flag} ==> lo <= value && value <= hi`"
                    lo, hi = int(m2.group("lo")), int(m2.group("hi"))
                    kind = _leaf_kind(suffix)
                    ok = lo <= 0 <= hi if kind == "enum" else (lo, hi) == VIEW_INT_RANGES[suffix] if suffix in VIEW_INT_RANGES else (lo, hi) in VIEW_STANDARD_RANGES
                    if not ok:
                        return f"array leaf {chain}: the range [{lo}, {hi}] is not the range of its field `{suffix}` (decision 0018)"
                    rows_text.append(f"{flag} ==> (({lo}) <= {value} && {value} <= {hi})")
            need = 2 if _leaf_kind(suffix) == "bool" else 3
            if len(rows_text) != need:
                return f"array leaf {chain}: the rows of the leaf are cut short ({len(rows_text)} of {need})"
            i += need
            arrays[chain] = (suffix, n, kvar, [f"forall {kvar}: Int :: {{ loc({blk}, {kvar}) }} 0 <= {kvar} && {kvar} < {n} ==> ({t})" for t in rows_text])
            leaves.append((chain, suffix, "<array>"))
            continue
        cell = _chain_cell(chain, root)
        m = re.fullmatch(r"acc\((?P<c>.*)\.v_(?P<t>[A-Za-z0-9_$']+)\)", atoms[i]) if i < len(atoms) else None
        if m is None or m.group("c") != norm_viper(cell):
            return f"leaf {chain or 'res'}: `acc({cell}.v_<t>)` is expected here"
        t = m.group("t")
        if t not in declared["v"] or t not in declared["d"]:
            return f"the field suffix `{t}` is not declared (`field v_{t}` and `field d_{t}`)"
        if i + 1 >= len(atoms) or atoms[i + 1] != norm_viper(f"acc({cell}.d_{t})"):
            return f"leaf {chain or 'res'}: `acc({cell}.d_{t})` is expected after its value permission"
        i += 2
        kind = _leaf_kind(t)
        value, flag = f"{cell}.v_{t}", f"{cell}.d_{t}"
        if kind == "bool":
            facts = ""
        elif kind == "ptr":
            fact_raw = raw[i] if i < len(raw) else ""
            rhs = _split_top(_strip_wrap(fact_raw), "==>")
            if len(rhs) != 2 or norm_viper(rhs[0]) != norm_viper(flag):
                return f"leaf {chain or 'res'}: the pointer's facts are not `{flag} ==> ...`"
            sub = _flatten_and(rhs[1])
            if len(sub) == 1:
                facts = f"{flag} ==> ({_view_wf(value)})"
            elif len(sub) == 2:
                g = _split_top(_strip_wrap(sub[1]), "==>")
                if len(g) != 2:
                    return f"leaf {chain or 'res'}: the pointee's member blocks are not `guard ==> lens`"
                pointee = [norm_viper(a) for a in _flatten_and(g[1])]
                pcounts: dict[tuple[int, ...], int] = {}
                for part in pointee:  # the pointee's array member states its count (decision 0064 item 15), as the view's own do
                    pm = re.fullmatch(r"len\((?P<m>.*)\)==(?P<n>[0-9]+)", part)
                    pk = parse_struct_member(pm.group("m"), norm_viper(value)) if pm else None
                    if pk is not None and int(pm.group("n")) > 1:
                        pcounts[pk] = int(pm.group("n"))
                _members, why = _lens_members(pointee, norm_viper(value), pcounts)
                if why is not None:
                    return f"leaf {chain or 'res'}: the pointee's member blocks: {why}"
                facts = (f"{flag} ==> (({_view_wf(value)}) && (({value} != null && offset_of({value}) < len(block_of({value}))) "
                         f"==> ({' && '.join(pointee)})))")
            else:
                return f"leaf {chain or 'res'}: the pointer's facts are not its well-formedness and its pointee's member blocks"
            i += 1
        else:
            fact = atoms[i] if i < len(atoms) else ""
            m2 = re.fullmatch(re.escape(norm_viper(flag)) + r"==>(?P<lo>-?[0-9]+)<=" + re.escape(norm_viper(value)) + "&&"
                              + re.escape(norm_viper(value)) + r"<=(?P<hi>-?[0-9]+)", fact)
            if m2 is None:
                return f"leaf {chain or 'res'}: the facts under its flag are not `{flag} ==> lo <= value && value <= hi`"
            lo, hi = int(m2.group("lo")), int(m2.group("hi"))
            if kind == "enum":
                ok = lo <= 0 <= hi
            elif t in VIEW_INT_RANGES:
                ok = (lo, hi) == VIEW_INT_RANGES[t]
            else:
                ok = (lo, hi) in VIEW_STANDARD_RANGES
            if not ok:
                return f"leaf {chain or 'res'}: the range [{lo}, {hi}] is not the range of its field `{t}` (decision 0018)"
            facts = f"{flag} ==> (({lo}) <= {value} && {value} <= {hi})"
            i += 1
        leaves.append((chain, t, facts))
    # rebuild the whole text
    body = [*prefix, *lens]
    zero = {"bool": "false", "ptr": "null"}
    cell_leaves = [(c, t, f) for c, t, f in leaves if c not in arrays]
    for chain, t, facts in cell_leaves:
        cell = _chain_cell(chain, root)
        body += [f"acc({cell}.v_{t})", f"acc({cell}.d_{t})"] + ([facts] if facts else [])
    if routine == "calloc" and arrays:
        body += [f"{_chain_cell(c, root)}.d_{t}" for c, t, _ in cell_leaves]
    for chain in arrays:
        body += arrays[chain][3]
    tail: list[str] = []
    if routine == "calloc":
        if arrays:
            # the array leaves' flags, then the zero clauses: a cell's `C.v_t == 0`; an array leaf of scalars (decision 0064 item 15, question 351,
            # TO CONFIRM against the emitted text after the joined proof) one clause per ELEMENT, the contract read `root->a[j] == 0` as the
            # lowering frames it (the slot of each cell leaf of the array's own field suffix, in member order, then the array's own range: `contract_read`'s framing of an `owns_block`
            # site, cells before arrays whatever the member order), j a literal in `[0, N)`, each once; the zero clauses are
            # compared as a multiset (their order is the lowering's)
            for c in arrays:
                t, n, kv, _rows = arrays[c]
                blk = f"member({_chain_cell(c[:-1], root)}, {c[-1]})"
                body.append(f"forall {kv}: Int :: {{ loc({blk}, {kv}) }} 0 <= {kv} && {kv} < {n} ==> loc({blk}, {kv}).d_{t}")
                first_slot = f"loc({blk}, 0)"
                for j in range(n):
                    slot = f"loc({blk}, {j})"
                    expr = zero.get(_leaf_kind(t), "0")
                    tests = [f"(!({root} == null)) && ({_chain_cell(cc, root)} == {slot})" for cc, ct, _f0 in cell_leaves if ct == t]
                    # then the range of EVERY array leaf of the same field suffix, in member order (the slot may be one of another array's slots)
                    for c2, (t2, n2, _kv2, _rows2) in arrays.items():
                        if t2 == t:
                            blk2 = f"member({_chain_cell(c2[:-1], root)}, {c2[-1]})"
                            first2 = f"loc({blk2}, 0)"
                            tests.append(f"(!({root} == null)) && (((block_of({slot}) == block_of({first2})) && (offset_of({first2}) <= offset_of({slot}))) && "
                                         f"(offset_of({slot}) < (offset_of({first2}) + {n2})))")
                    for test in reversed(tests):
                        expr = f"(({test}) ? {slot}.v_{t} : {expr})"
                    tail.append(f"{expr} == {zero.get(_leaf_kind(t), '0')}")
            tail += [f"{_chain_cell(c, root)}.v_{t} == {zero.get(_leaf_kind(t), '0')}" for c, t, _ in cell_leaves]
        else:
            body += [f"{_chain_cell(c, root)}.d_{t}" for c, t, _ in cell_leaves]
            body += [f"{_chain_cell(c, root)}.v_{t} == {zero.get(_leaf_kind(t), '0')}" for c, t, _ in cell_leaves]
    if arrays:
        # the atoms are compared one by one (the text without grouping parentheses cannot tell a conjunct inside a quantifier from one beside it)
        got = atoms[len(prefix) + len(lens):]
        want_head = [norm_viper(b) for b in body[len(prefix) + len(lens):]]
        want_tail = sorted(norm_viper(b) for b in tail)
        if got[:len(want_head)] != want_head or sorted(got[len(want_head):]) != want_tail:
            return ("the block part is not exactly what its type's leaves give: the cells' lines, each array leaf's rows once (value permission, "
                    "flag permission, range under the flag), and for a `calloc` view the flags and one zero clause per element, each once, "
                    "and nothing else")
    body += tail
    expected_second = f"!({root} == null) ==> ({' && '.join(body)})"
    if norm_viper(second) != norm_viper(expected_second) and not arrays:
        return ("the block part is not exactly what its type's leaves give" +
                (" (a `calloc` view adds the flags and then the zero values of every leaf, and nothing else)" if routine == "calloc"
                 else " (a `malloc` view states no flag and no value, a `free` view only what `owns_block` takes)"))
    expected_first = _view_wf(root)
    if lens:
        expected_first += f" && (({root} != null && offset_of({root}) < len(block_of({root}))) ==> ({' && '.join(lens)}))"
    if norm_viper(first) != norm_viper(expected_first):
        return "its first clause is not the pointer's well-formedness (and the member block lengths of a structure under `offset_of < len`)"
    return None


# Record 0065 items 16 and 17, Part H1 (M4.5e2 session 5): the two views of an ARRAY-ALLOCATED integer type, pinned as exactly as the older views
# (`view_problem` is not loosened: a view that is not one of the older texts is tried against these two, and refused with these reasons when its
# header or its block part is of the array family).  The COUNTED allocation view of `malloc(n * sizeof(T))`
#     method f_malloc__<id>(p_n__0: Int) returns (res: Ref)
#       requires ((-2147483648) <= p_n__0) && (p_n__0 <= 2147483647)
#       requires 0 <= p_n__0
#       ensures WF(res)
#       ensures !(res == null) ==> (res != null && WF(res) && offset_of(res) == 0 && acc(tok) && tok && <liveness> && acc(lv)
#                                   && len(block_of(res)) == p_n__0
#                                   && forall k :: { loc(block_of(res), k) } 0 <= k && k < p_n__0 ==> acc(loc(block_of(res), k).v_T)
#                                   && ... the flag permission ... && ... F.d_T ==> the range of T under the flag ...)
#       decreases _
# and the DEALLOCATION view of such a type, `free` of the whole block it is given: the older text with `len(block_of(p)) == 1` deleted and the three
# rows over `[0, len(block_of(p_ptr__0)))`.  Both are assumptions (a trusted contract, invariant 4), so the whole text is rebuilt and compared: a count
# `>=` or missing, a range wider or narrower than the count, a changed trigger, another binder, a dropped or added conjunct, a clause beyond the pinned
# ones, a vlibc form (M8) and a program with globals (not built) are all refused.  The element type is one of the six standard integer suffixes that
# record 0065 item 16 accepts (not a character type, `bool`, an enumeration or a pointer).
ARRAY_VIEW_SUFFIXES = ("short", "ushort", "int", "uint", "long", "ulong")
ARRAY_VIEW_COUNT = "p_n__0"
# the reason tail of the whole-block `free` view (lower.cpp, audit H1 issue 4): the element type's own name (`Type::str()`, so a C spelling) between backticks
WHOLE_BLOCK_FREE_TAIL_RE = re.compile(r"; typed view: the whole block of `(?P<t>[^`]+)` elements, every element owned \(decision 0065 item 17\)")
ARRAY_VIEW_TYPE_NAMES = {
    "short": {"short", "short int", "signed short", "signed short int"},
    "ushort": {"unsigned short", "unsigned short int", "ushort"},
    "int": {"int", "signed int"},
    "uint": {"unsigned int", "unsigned", "uint"},
    "long": {"long", "long int", "signed long", "signed long int", "long long", "long long int", "signed long long", "signed long long int"},
    "ulong": {"unsigned long", "unsigned long int", "unsigned long long", "unsigned long long int", "ulong"},
}
# the count's own type range, the first `requires` of the counted view: `size_t`'s (what the encoder passes: the count of a `malloc(n * sizeof(T))`, a `calloc`'s
# `nmemb` and its conversion to `size_t`), and `int`'s (the VIR self-test cases' view, whose count is a plain `int` formal)
ARRAY_VIEW_COUNT_RANGES = ("(0 <= p_n__0) && (p_n__0 <= 18446744073709551615)", "((-2147483648) <= p_n__0) && (p_n__0 <= 2147483647)")


def _array_view_rows(root: str, hi: str, suffix: str) -> list[str]:
    """The three quantified rows of an array-allocated block `block_of(root)` over `[0, hi)` for the field suffix `suffix`."""
    lo_t, hi_t = VIEW_INT_RANGES[suffix]
    cell = f"loc(block_of({root}), k)"
    head = f"forall k: Int :: {{ {cell} }} (0 <= k) && (k < {hi}) ==> "
    return [head + f"acc({cell}.v_{suffix})", head + f"acc({cell}.d_{suffix})",
            head + f"({cell}.d_{suffix} ==> (({lo_t}) <= {cell}.v_{suffix}) && ({cell}.v_{suffix} <= {hi_t}))"]


def array_view_candidate(src: Source, d: Decl, routine: str) -> bool:
    """Whether the view `d` is of the array family (so that its refusal is `array_view_problem`'s): a `malloc` with the formal `p_n__0`, or a `free`
    whose block part is quantified over `[0, len(block_of(p_ptr__0)))`."""
    text = " ".join(src.code[n - 1] for n in range(d.line, d.end_line + 1))
    if routine == "malloc":
        return f"({ARRAY_VIEW_COUNT}:" in text.replace(" ", "")
    return routine == "free" and re.search(r"forallk:Int::\{loc\(block_of\(p_ptr__0\),k\)\}\(*0<=k\)*&&\(*k<len\(block_of\(p_ptr__0\)\)", text.replace(" ", "")) is not None


def array_view_problem(src: Source, d: Decl, routine: str, declared: dict[str, set[str]], has_globals: bool = False, vlibc: bool = False,
                       global_facts: list[str] | None = None) -> str | None:
    """The reason why the view method `d` is not the text record 0065 items 16 and 17 give the view of an array-allocated type, or None."""
    if d.has_body:
        return "it has a body"
    if vlibc:
        return "a vlibc view of an array-allocated type is not built (record 0065 item 16: the counted view is the platform's; vlibc's is M8)"
    name_m = VIEW_NAME_RE.match(d.name)
    if name_m is None or name_m.group("routine") != routine:
        return f"its name is not `f_{routine}__<n>`"
    lines = [" ".join(src.code[n - 1].split()) for n in range(d.line, d.end_line + 1) if src.code[n - 1].strip()]
    if has_globals:
        # decision 0041 item 4, as for the older views: exactly one leading `requires`, the global facts of the program, and nothing else new
        if len(lines) < 2 or not lines[1].startswith("requires "):
            return "a view in a program with globals takes exactly one leading `requires`, the global facts of the program (decision 0041 item 4)"
        if global_facts is not None and sorted(norm_viper(lines[1][len("requires "):]).split("&&")) != global_facts:
            return "its leading `requires` is not the global facts of the program (`len(GB_x()) == 1 && lvloc(GB_x()) == loc(GB_x(), -2)` for each global, as every method takes them)"
        lines = lines[:1] + lines[2:]
    counted = routine == "malloc"
    root = "res" if counted else "p_ptr__0"
    header = f"method {d.name}({ARRAY_VIEW_COUNT}: Int) returns (res: Ref)" if counted else f"method {d.name}(p_ptr__0: Ref)"
    keyword = "ensures" if counted else "requires"
    # the counted view's `requires`: the range of the formal's own type (every method states it, here `int`'s: the count's type), then the encoder's `0 <= n`
    pre = ["requires " + ARRAY_VIEW_COUNT_RANGES[0], "requires 0 <= " + ARRAY_VIEW_COUNT] if counted else []
    pre_norms = [[norm_viper(x) for x in pre]] + ([[norm_viper("requires " + ARRAY_VIEW_COUNT_RANGES[1]), norm_viper(pre[1])]] if counted else [])
    if len(lines) != 4 + len(pre) or lines[0] != header or lines[-1] != "decreases _" or [norm_viper(x) for x in lines[1:1 + len(pre)]] not in pre_norms:
        return ("its header, its clauses and `decreases _` are not the emitter's: " + (f"`{header}`, `requires {ARRAY_VIEW_COUNT_RANGES[0]}` (`size_t`'s range; the VIR cases' `int` formal has `requires {ARRAY_VIEW_COUNT_RANGES[1]}`), `requires 0 <= {ARRAY_VIEW_COUNT}`, two `ensures` clauses"
                if counted else f"`{header}`, two `requires` clauses") + " and `decreases _`")
    first_line, second_line = lines[1 + len(pre)], lines[2 + len(pre)]
    if not (first_line.startswith(keyword + " ") and second_line.startswith(keyword + " ")):
        return f"its two block clauses are not both `{keyword}`"
    first, second = first_line[len(keyword) + 1:], second_line[len(keyword) + 1:]
    if norm_viper(first) != norm_viper(_view_wf(root)):
        return "its first clause is not the pointer's well-formedness"
    try:
        implies = _split_top(_strip_wrap(second), "==>")
        if len(implies) != 2 or norm_viper(implies[0]) != norm_viper(f"!({root} == null)"):
            return f"its second clause is not `!({root} == null) ==> <the block>`"
        atoms = [norm_viper(a) for a in _flatten_and(implies[1])]
    except ValueError as e:
        return str(e)
    prefix = [f"{root} != null", _view_wf(root), f"offset_of({root}) == 0", f"acc(loc(block_of({root}), (-1)).tok)", f"loc(block_of({root}), (-1)).tok",
              f"lvloc(block_of({root})) == loc(block_of({root}), (-2))", f"acc(lvloc(block_of({root})).lv)"]
    if counted:
        prefix.append(f"len(block_of({root})) == {ARRAY_VIEW_COUNT}")
    m = re.fullmatch(r"forallk:Int::\{loc\(block_of\(" + re.escape(root) + r"\),k\)\}0<=k&&k<[^=]+==>acc\(loc\(block_of\(" + re.escape(root)
                     + r"\),k\)\.v_(?P<t>[A-Za-z0-9_$']+)\)", atoms[len(prefix)] if len(atoms) > len(prefix) else "")
    if m is None:
        return ("the block part does not begin with the pointer, its well-formedness, offset 0, the token and its value, the liveness equation and cell"
                + (f", `len(block_of(res)) == {ARRAY_VIEW_COUNT}`" if counted else " (and no `len == 1`)")
                + f" and then the three rows `forall k: Int :: {{ loc(block_of({root}), k) }} 0 <= k && k < "
                + (ARRAY_VIEW_COUNT if counted else f"len(block_of({root}))") + " ==> ...`")
    suffix = m.group("t")
    if suffix not in ARRAY_VIEW_SUFFIXES:
        return f"the element suffix `{suffix}` is not one of the standard integer types of record 0065 item 16 ({', '.join(ARRAY_VIEW_SUFFIXES)})"
    if suffix not in declared["v"] or suffix not in declared["d"]:
        return f"the field suffix `{suffix}` is not declared (`field v_{suffix}` and `field d_{suffix}`)"
    hi = ARRAY_VIEW_COUNT if counted else f"len(block_of({root}))"
    want = [norm_viper(a) for a in [*prefix, *_array_view_rows(root, hi, suffix)]]
    if atoms != want:
        return (f"the block part is not exactly what an array-allocated `{suffix}` gives: the pointer, its well-formedness, offset 0, the token and its value, "
                "the liveness equation and cell, "
                + (f"`len(block_of(res)) == {ARRAY_VIEW_COUNT}`" if counted else "no length fact")
                + f", then the value permission, the flag permission and the type's range under the flag, each over `[0, {hi})` with the trigger "
                  f"`loc(block_of({root}), k)`, once, and nothing else")
    if not counted:
        # audit H1, issue 4: the whole-block free view says what it assumes, in the lowering's exact text (the one-object text "one int (4 bytes), decision 0047" is the
        # one-cell view's and is wrong here: the view owns every element)
        tag = trusted_tag(src, d.line)
        reason = tag.group("reason") if tag is not None and tag.group("reason") else ""
        tail = WHOLE_BLOCK_FREE_TAIL_RE.search(reason)
        if reason.count("typed view:") != 1 or tail is None or tail.end() != len(reason):
            return ("its tag does not end with the whole-block view's own text `; typed view: the whole block of `<T>` elements, every element owned "
                    "(decision 0065 item 17)` (the one-object text of the one-cell view, and the length-generic text of the VIR helper, are not it)")
        if tail.group("t") not in ARRAY_VIEW_TYPE_NAMES[suffix]:
            return f"its tag names the element type `{tail.group('t')}`, not a C spelling of an array-allocated `{suffix}`"
    return None


TYPED_VIEW_WORD_RE = re.compile(r";\s*typed view:")
VIEW_ROUTINE_TAG_RE = re.compile(r"vlibc:\s+(?:vlibc_)?(?:malloc|calloc|free)\b")


def lint_views(src: Source, decls: list[Decl], add: Callable[[int, str], None], has_globals: bool = False,
               global_facts: list[str] | None = None, accepted: set[int] | None = None) -> None:
    """Decision 0047 items 2, 4 and 7, decision 0064 item 15: the pinned text of every typed view.  The lines of a view that passed (the pin is
    the only rule that reads a quantifier of a view, `lint_quantified_rows` skips exactly these lines) are added to `accepted`."""
    declared = {"v": set(), "d": set()}
    for line in src.code:
        m = FIELD_ANY_RE.match(line)
        if m:
            declared[m.group("kind")].add(m.group("suffix"))
    for d in decls:
        if d.kind != "method" or d.has_body and not VIEW_NAME_RE.match(d.name):
            continue
        tag = trusted_tag(src, d.line)
        if tag is None:
            continue
        vt = VIEW_TAG_RE.search(tag.group(0))
        if vt is None:
            if not d.has_body and VIEW_ROUTINE_TAG_RE.search(tag.group(0)):
                add(d.line, f"`method {d.name}` is tagged as vlibc's malloc, calloc or free but not as a typed view "
                            "(`; typed view:` in the reason): the allocation functions, and the `vlibc_` ones of decision 0050 item 3, are "
                            "trusted only as the views of decision 0047 items 2 and 4, whose text is pinned")
            elif not d.has_body and TYPED_VIEW_WORD_RE.search(tag.group(0)):
                # decision 0050 item 9: a method whose tag claims to be a typed view that no pattern above recognises was skipped
                add(d.line, f"`method {d.name}` is tagged `; typed view:` but is not a view of `malloc`, `calloc`, `free` or their "
                            "`vlibc_` forms (decision 0047 items 2 and 4, decision 0050 item 3): a bodyless method may not claim to "
                            "be a pinned view without being one")
            continue
        routine = vt.group("routine")
        vlibc = routine.startswith("vlibc_")
        base = routine[len("vlibc_"):] if vlibc else routine
        why = view_problem(src, d, base, declared, has_globals, global_facts, vlibc)
        if why is not None and base in ("malloc", "free") and array_view_candidate(src, d, base):
            # record 0065 items 16 and 17 (Part H1): the views of an array-allocated type; a refusal of this family is reported with its own reason
            why = array_view_problem(src, d, base, declared, has_globals, vlibc, global_facts)
        elif why is None and base == "free":
            # a one-cell view (the older rule accepted it) keeps its one-object text; the whole-block view's text on it is a lie about what it assumes
            if re.search(r"whole block|item 17|length-generic", tag.group(0)) is not None:
                why = "its tag is the whole-block view's text (decision 0065 item 17), but the view owns one cell (`len(block_of(p)) == 1`)"
        if why is not None:
            add(d.line, f"`method {d.name}` is not the trusted typed view of decision 0047 items 2 and 4: {why}")
        elif accepted is not None:
            accepted.update(range(d.line, d.end_line + 1))


def _flatten_or(text: str) -> list[str]:
    """The disjuncts of a possibly nested `||` chain (`((A || B) || C)`, as the lowering nests it, or `A || (B || C)`), as raw text."""
    text = _strip_wrap(text.strip())
    parts = _split_top(text, "||")
    if len(parts) == 1:
        return [text]
    out: list[str] = []
    for part in parts:
        out += _flatten_or(part)
    return out


def _and_leaves(text: str) -> list[str]:
    """The conjuncts of a nested `&&` chain at any grouping (`(A && B) && (C && D)` is A, B, C, D), as raw text."""
    text = _strip_wrap(text.strip())
    parts = _split_top(text, "&&")
    if len(parts) == 1:
        return [text]
    out: list[str] = []
    for part in parts:
        out += _and_leaves(part)
    return out


def token_term_pointer(loc_text: str) -> str | None:
    """`P` of `loc(block_of(P), -1)` (the token slot of the block of P), the text between `block_of(` and its closing parenthesis."""
    m = re.match(r"^loc\(\s*block_of\(", loc_text)
    if m is None:
        return None
    end = _group_end(loc_text, m.end() - 1)
    return None if end < 0 else loc_text[m.end():end]


def has_offset_zero(conjuncts: list[str], pointer: str) -> bool:
    """Whether the conjuncts hold `offset_of(<pointer>) == 0` (decision 0059 item 10: an exemption names a block's token only through a
    pointer to the start of the block)."""
    want = _nospace(f"offset_of({pointer}) == 0")
    return any(_nospace(c) == want for c in conjuncts)


# The loop-carried exemption terms of records 0050 and 0056 (record 0059 item 10 leaves them unrestated: they are reached only through owners,
# whose updates require `offset_of == 0`).  A term that lacks `offset_of(P) == 0` is accepted only when it is exactly one of these families,
# each over a pointer variable `P` (an identifier), so that a carried shape that is not one of them is refused:
#   temp      `T && t == loc(block_of(U), -1)` with `T` and `U` the loop's temporaries `t__<n>`;
#   kt        `P != null && kt_<...> > none && t == loc(block_of(P), -1)` (one kt snapshot compare), with alias guards: `block_of(P) != block_of(X)`,
#             `!ad_<...>`, `!((P != null && X != null) && block_of(P) == block_of(X))`;
#   replaced  `P != null && t == loc(block_of(P), -1)` (a replaced or written loop's owner), with the nullness guards `!(P == null)` or
#             `!(((P == null) ? n : n) != n)` of a block site read through a loop.
CARRY_ID = r"[A-Za-z_$][\w$']*"


def carried_term_family(leaves: list[str], term: str, pointer: str) -> str | None:
    """The loop-carry family of a term (`temp`, `kt` or `replaced`, see above), or None."""
    p = _nospace(pointer)
    if not re.fullmatch(CARRY_ID, p):
        return None
    others = [_nospace(l) for l in leaves if l != term]
    if len(others) == 1 and re.fullmatch(r"t__[0-9]+", others[0]) and re.fullmatch(r"t__[0-9]+", p):
        return "temp"
    nonnull = f"{p}!=null"
    if nonnull not in others:
        return None
    rest = list(others)
    rest.remove(nonnull)
    kts = [x for x in rest if re.fullmatch(r"kt_[\w$']*>none", x)]
    if len(kts) == 1:
        rest.remove(kts[0])
        e = re.escape(p)
        if all(re.fullmatch(rf"block_of\({e}\)!=block_of\({CARRY_ID}\)|!ad_[\w$']*|"
                            rf"!\(\(\({e}!=null\)&&\({CARRY_ID}!=null\)\)&&\(block_of\({e}\)==block_of\({CARRY_ID}\)\)\)", x)
               for x in rest):
            return "kt"
        return None
    e = re.escape(p)
    if all(re.fullmatch(rf"!\({e}==null\)|!\(\(\({e}==null\)\?[0-9]+:[0-9]+\)!=[0-9]+\)", x) for x in rest):
        return "replaced"
    return None


def forperm_exemption_problem(body: str, carried_ok: bool = False) -> str | None:
    """Decision 0054 item 8: the exemption of a `forperm` leak row is `false` or a disjunction of terms, each a conjunction of guards
    with exactly one `t == loc(block_of(<pointer>), -1)`; `t` appears nowhere else, so an exemption only names the token of a block
    by its location (a carried token), never `true`, `t != ...` or a negated term.  The loop-carry families of `carried_term_family` (terms
    without `offset_of(P) == 0`) are accepted only when `carried_ok`: in the row of a loop's back edge (`LOOP_LEAK_ROW_MESSAGE` in its map
    entry), where the lowering emits them; a function's `ensures` and end rows hold the conjunct, whatever their guard looks like."""
    body = _strip_wrap(body.strip())
    if body == "false":
        return None
    for disjunct in _flatten_or(body):
        conjuncts = _and_leaves(disjunct)
        terms = [c for c in conjuncts if (m := re.match(r"^t\s*==\s*(?P<loc>loc\(.*\))$", c, re.S)) and TOKEN_SLOT_RE.search(m.group("loc"))
                 and _group_end(m.group("loc"), 3) == len(m.group("loc")) - 1]
        if len(terms) == 1:
            pointer = token_term_pointer(re.match(r"^t\s*==\s*(?P<loc>loc\(.*\))$", terms[0], re.S).group("loc"))
            if (pointer is None or not has_offset_zero(conjuncts, pointer)) and (
                    pointer is None or not carried_ok or carried_term_family(conjuncts, terms[0], pointer) is None):
                return ("an exemption term of a `forperm` leak row holds `offset_of(<pointer>) == 0` for the pointer of its `t == loc(block_of(<pointer>), -1)`: "
                        "a pointer into the middle of a block carries no token, unless the row is a loop's back edge and the term exactly one of "
                        "the loop-carry families of decisions 0050 and 0056 (decision 0059 item 10)")
        if len(terms) != 1:
            return ("an exemption term of a `forperm` leak row is `<guards> && t == loc(block_of(<pointer>), -1)` with exactly one "
                    "such comparison: it names a carried token by its location (decision 0054 item 8)")
        for c in conjuncts:
            if c not in terms and re.search(r"(?<![\w$'.])t(?![\w$'])", c):
                return ("`t` appears in a `forperm` exemption outside the comparison `t == loc(block_of(<pointer>), -1)`: a guard "
                        "that tests the token itself would exempt more than a carried block (decision 0054 item 8)")
    return None


# The map message of the leak row at a loop's back edge (lower.cpp: "an iteration of this loop may end while it still owns an allocation that the
# loop does not carry to the next iteration"): the one row whose exemption may hold the loop-carry terms.
LOOP_LEAK_ROW_MESSAGE = "an iteration of this loop may end while it still owns an allocation"


# ---------------------------------------------------------------------------
# Predicates (record 0069 item 12; record 0067 item 17's allow-list holds `predicate`, `fold`, `unfold`).  G rules only: a predicate's name and body, its
# instances in a method's clauses, `perm` of an instance, `fold` and `unfold`, and the leak row through a predicate.  Every other line that names a predicate
# is refused (default deny), so a new shape is a decision here, never silently admitted.
# ---------------------------------------------------------------------------

PRED_ID = r"P_[A-Za-z0-9_]+__[0-9]+"
_IDENT = r"[A-Za-z_][A-Za-z0-9_]*"
PRED_WORD_RE = re.compile(rf"(?<![\w$'])P_[A-Za-z0-9_]*__[0-9]+(?![\w$'])", re.A)
PRED_HEAD_RE = re.compile(rf"^predicate (?P<name>{PRED_ID})\(p: Ref\)(?P<brace> \{{)?$", re.A)
PRED_FORPERM_ROW_RE = re.compile(
    rf"^\s*assert forperm x: Ref \[(?P<pred>{PRED_ID})\(x\)\] :: (?P<ex>false|x == {_IDENT}|\(x == {_IDENT}\)(?: \|\| \(x == {_IDENT}\))+)\s*$", re.A)
PRED_FORPERM_BRACKET_RE = re.compile(rf"\bforperm x: Ref \[{PRED_ID}\(x\)\]", re.A)
PRED_CLAUSE_RE = re.compile(r"^\s*(?P<kw>requires|ensures)\s+(?P<body>\S.*)$")
PRED_ACC_RE = re.compile(rf"^acc\((?P<pred>{PRED_ID})\((?P<x>{_IDENT})\), write\)$", re.A)
PRED_PERM_ROW_RE = re.compile(rf"^\s*assert perm\((?P<pred>{PRED_ID})\((?P<a>{_IDENT}|null)\)\) >= write\s*$", re.A)
# the framing row of a getter application (record 0069 item 8): the instance is held, at least in part
PRED_PERM_NONE_ROW_RE = re.compile(rf"^\s*assert perm\((?P<pred>{PRED_ID})\((?P<a>{_IDENT})\)\) > none\s*$", re.A)
# the two lines of a getter's Viper function that name a predicate (record 0069 items 8 and 12): its instance line `requires acc(P(x), wildcard)` (one per instance) and its body
# `unfolding acc(P(x), wildcard) in <value>`, on one line that BEGINS with `unfolding`, so that no binder stands before the instance's name
PG_INSTANCE_RE = re.compile(rf"^\s*requires\s+acc\((?P<pred>{PRED_ID})\((?P<x>{_IDENT})\), wildcard\)\s*$", re.A)
PG_BODY_RE = re.compile(rf"^\s*unfolding acc\((?P<pred>{PRED_ID})\((?P<x>{_IDENT})\), wildcard\) in (?P<e>\S.*)$", re.A)
# the leak row of a nullable instance that an `ensures` hands back (record 0070 item 7, audit A finding 1): its units beyond one are a leak, `assert perm(P(a)) <= write`, before the `forperm` row of `P`
PRED_PERM_LE_ROW_RE = re.compile(rf"^\s*assert perm\((?P<pred>{PRED_ID})\((?P<a>{_IDENT})\)\) <= write\s*$", re.A)
PRED_FOLD_RE = re.compile(rf"^\s*(?P<kw>fold|unfold) acc\((?P<pred>{PRED_ID})\((?P<a>{_IDENT})\), write\)\s*$", re.A)
# a binder on a line that names a predicate: a `let` or a quantifier scopes over the rest of the line and can make a name stand for anything (audit A12r: `let x == (a) in ... acc(P(x), write)`)
PRED_BINDER_RE = re.compile(r"(?<![\w$'])(?:let|forall|exists)(?![\w$'])")
# the conjuncts of a predicate's body: the lines of a block atom (record 0047 item 6, 0069 item 3) about `p`, without the liveness permission
_PRED_CORE = ("p != null",
              "(p == null) || (((p == loc(block_of(p), offset_of(p))) && (0 <= offset_of(p))) && (offset_of(p) <= len(block_of(p))))",
              "offset_of(p) == 0",
              "acc(loc(block_of(p), (-1)).tok)",
              "loc(block_of(p), (-1)).tok",
              "lvloc(block_of(p)) == loc(block_of(p), (-2))")
# every integer a predicate rule captures is CANONICAL (`0` or no leading zero): `member(p, 00)` and `member(p, 0)` are one location to Silicon and two keys to a rule that reads the text
# (record 0069 item 12, audit A12r); the token check (record 0067 item 17 (d)) refuses a leading zero everywhere, this is the rule's own guard
_NAT = r"(?:0|[1-9][0-9]*)"
_PRED_LEAF = rf"(?P<leaf>loc\(member\(p, {_NAT}\), {_NAT}\)|p)"
_PRED_LEN_BLOCK_RE = re.compile(rf"^len\(block_of\(p\)\) == (?P<n>{_NAT})$")
_PRED_LEN_MEMBER_RE = re.compile(rf"^len\(member\(p, (?P<k>{_NAT})\)\) == (?P<n>{_NAT})$")
_PRED_ACC_V_RE = re.compile(rf"^acc\({_PRED_LEAF}\.v_(?P<t>[A-Za-z0-9_]+)\)$")
_PRED_ACC_D_RE = re.compile(rf"^acc\({_PRED_LEAF}\.d_(?P<t>[A-Za-z0-9_]+)\)$")
_PRED_FLAG_RE = re.compile(rf"^{_PRED_LEAF}\.d_(?P<t>[A-Za-z0-9_]+)$")
_PRED_RANGE_RE = re.compile(rf"^{_PRED_LEAF}\.d_(?P<t>[A-Za-z0-9_]+) ==> \(\(\(?(?P<lo>0|-?[1-9][0-9]*)\)? <= (?P=leaf)\.v_(?P=t)\) && \((?P=leaf)\.v_(?P=t) <= (?P<hi>{_NAT})\)\)$")
# the held row of a nested instance (record 0070 item 6): `assert perm(Q(x->m)) >= write`, under `(x != null) ==> (...)` for the fold of a nullable predicate, `x` a name or `null`
_PRED_LINK_ARG = rf"(?P<link>loc\(member\((?P<root>{_IDENT}), (?P<k>{_NAT})\), 0\)\.v_(?P<t>ptr_struct_[A-Za-z0-9_]+))"
PRED_PERM_LINK_ROW_RE = re.compile(rf"^\s*assert perm\((?P<pred>{PRED_ID})\({_PRED_LINK_ARG}\)\) >= write\s*$", re.A)
PRED_PERM_LINK_GUARDED_RE = re.compile(rf"^\s*assert \((?P<g>{_IDENT}) != null\) ==> \(perm\((?P<pred>{PRED_ID})\({_PRED_LINK_ARG}\)\) >= write\)\s*$", re.A)
_WEAK_OPS = ("==>", "||", "?")


def _weak_at_top(text: str) -> bool:
    """Whether `text` holds an operator that binds weaker than `&&` (`==>`, `<==>`, `||`, `?:`) outside every parenthesis."""
    depth = 0
    for i, c in enumerate(text):
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
        elif depth == 0 and (text.startswith("==>", i) or text.startswith("||", i) or c == "?"):
            return True
    return False


def and_chain(text: str) -> list[str] | None:
    """The conjuncts of a nested `&&` chain at any grouping, or None when some level mixes `&&` with an operator that binds weaker (`a ==> b && c` is `a ==> (b && c)`, `a || b && c` is
    `a || (b && c)`: splitting at the `&&` would read a guard as a conjunct).  The emitter parenthesizes every binary node, so a clean chain has no such level."""
    text = _strip_wrap(text.strip())
    parts = _split_top(text, "&&")
    if len(parts) == 1:
        return [text]
    out: list[str] = []
    for part in parts:
        if _weak_at_top(part):
            return None
        sub = and_chain(part)
        if sub is None:
            return None
        out += sub
    return out


def _pred_leaf_range_ok(t: str, lo: int, hi: int) -> bool:
    """Whether `lo <= v <= hi` is the range line of a predicate leaf of field suffix `t`: the exact range of a type of `VIEW_INT_RANGES`, or `lo <= 0 <= hi` for an enumeration's `enum_*`
    field (the unit-level rule of audit A1 ties it to the range the unit states); a `bool` has none."""
    if t.startswith("enum_"):
        return lo <= 0 <= hi
    return t in VIEW_INT_RANGES and (lo, hi) == VIEW_INT_RANGES[t]


_PRED_PTR_T = r"ptr_struct_[A-Za-z0-9_]+"
# a link leaf's range line (record 0070 item 3: a pointer leaf as an ordinary block atom writes it): `d_ptr_T ==> (WF(v) && (GUARD ==> lens of the pointee))`
_PRED_PTR_IMPL_RE = re.compile(rf"^{_PRED_LEAF}\.d_(?P<t>ptr_[A-Za-z0-9_]+) ==> (?P<rest>.+)$", re.S)
_PRED_NESTED_ARG_RE = re.compile(rf"^loc\(member\(p, (?P<k>{_NAT})\), 0\)\.v_(?P<t>{_PRED_PTR_T})$")
_PRED_NESTED_ACC_RE = re.compile(rf"^acc\((?P<q>{PRED_ID})\((?P<arg>.+)\), write\)$", re.A)


@dataclasses.dataclass(frozen=True)
class PredShape:
    """What the rules about OTHER lines need of a declared predicate (record 0070 items 1 and 3): `nullable` (its body starts with the guard `p != null ==>`), `members` (the number of
    `len(member(p, k)) == 1` facts of a structure's block atom, None for a scalar block) and `nested` (the one nested instance as (predicate, member k, field type), or None)."""
    nullable: bool
    members: int | None
    nested: tuple[str, str, str] | None
    readable: bool = True


def _pred_guard(body: str) -> tuple[bool, str] | str:
    """The guard of a predicate body (record 0070 item 3): `(nullable, the text under the guard)`, or the reason.  A body that holds an `==>` outside every parenthesis is `p != null ==> (B)`,
    exactly: its antecedent is `p != null`, its consequent has no further guard (a second guard is a weaker operator in `and_chain`)."""
    text = body.strip()
    if "<==>" in text:
        return "the body holds `<==>`"
    parts = _split_top(text, "==>")
    if len(parts) == 1:
        return False, text
    if len(parts) != 2 or norm_viper(_strip_wrap(parts[0])) != "p!=null":
        return "the body holds an `==>` that is not the guard `p != null ==> (...)`, once, over the whole body (record 0070 item 3)"
    inner = _strip_wrap(parts[1])
    if len(_split_top(inner, "==>")) != 1:
        return "the body holds a second guard: the guard `p != null ==> (...)` stands once, over the whole body (record 0070 item 3)"
    return True, inner


def pred_shape_of(body: str) -> PredShape | None:
    """The shape of a predicate body as far as the other rules need it, read leniently (`pred_body_problem` is the strict reader); None when the body cannot be split."""
    g = _pred_guard(body)
    if isinstance(g, str):
        return None
    nullable, inner = g
    leaves = and_chain(inner)
    if leaves is None:
        return None
    members = sum(1 for c in leaves if _PRED_LEN_MEMBER_RE.match(c))
    nested = None
    for c in leaves:
        am = _PRED_NESTED_ACC_RE.match(c)
        if am is not None and (nm := _PRED_NESTED_ARG_RE.match(am.group("arg"))) is not None:
            nested = (am.group("q"), nm.group("k"), nm.group("t"))
            break
    return PredShape(nullable, members or None, nested)


def _ptr_wf_text(v: str) -> str:
    return f"({v} == null) || ((({v} == loc(block_of({v}), offset_of({v}))) && (0 <= offset_of({v}))) && (offset_of({v}) <= len(block_of({v}))))"


def _pred_ptr_range_problem(v: str, rest: str) -> tuple[str | None, int]:
    """The range line under a link leaf's flag (record 0070 item 3): `d ==> (WF(v) && ((v != null && offset_of(v) < len(block_of(v))) ==> lens))` with `v` the link's value, WF the pointer's
    well-formedness (null, or a location inside a block) and `lens` one `len(member(v, k)) == 1` for each member k = 0 .. n-1 of the pointee in order.  Returns (the reason or None, n)."""
    parts = and_chain(_strip_wrap(rest))
    if parts is None or len(parts) != 2:
        return f"the range line of the link `{_clip_text(v)}` is the pointer's well-formedness and the guarded lengths of its pointee, two conjuncts", 0
    if norm_viper(_strip_wrap(parts[0])) != norm_viper(_ptr_wf_text(v)):
        return f"the range line of the link `{_clip_text(v)}` does not start with its well-formedness `{_clip_text(v)} == null || {_clip_text(v)} == loc(block_of(..), offset_of(..)) && 0 <= offset_of(..) <= len(block_of(..))`", 0
    guarded = _split_top(parts[1], "==>")
    if len(guarded) != 2 or norm_viper(_strip_wrap(guarded[0])) != norm_viper(f"{v} != null && offset_of({v}) < len(block_of({v}))"):
        return f"the range line of the link `{_clip_text(v)}` has no guard `v != null && offset_of(v) < len(block_of(v)) ==> (lengths)`", 0
    lens = and_chain(_strip_wrap(guarded[1]))
    n = len(lens or [])
    if not lens or [norm_viper(c) for c in lens] != [norm_viper(f"len(member({v}, {k})) == 1") for k in range(n)]:
        return f"the lengths under the guard of the link `{_clip_text(v)}` are `len(member(v, k)) == 1` for k = 0, 1, ... in order, each once", 0
    return None, n


def pred_body_problem(body: str, preds: dict[str, PredShape] | None = None, me: str | None = None) -> str | None:
    """Why `body` is not a predicate body of record 0070 item 3, or None: ONE block atom's lines about `p` without the liveness permission (record 0047 item 4, record 0069 item 3), under the guard
    `p != null ==>` once over the whole body when the predicate is nullable, and then at most ONE nested unit of a declared predicate `Q` (`preds`, by name; `me` is this predicate): its argument a link
    leaf `loc(member(p, k), 0).v_ptr_struct_...` of the block atom, the unit `Q` has (not nullable: `a != null && acc(Q(a), write) && acc(lvloc(block_of(a)).lv, write)`, nullable: `acc(Q(a), write) &&
    (a != null ==> acc(lvloc(block_of(a)).lv, write))`), the last lines of the body.  The block atom: the six core lines each once, one `len(block_of(p)) == 1`, one `len(member(p, k)) == 1` per member k
    that holds a leaf, and per scalar leaf (`p` itself or `loc(member(p, k), 0)`) of an integer field `t` the permissions `acc(v_t)` and `acc(d_t)`, the flag `d_t` and `d_t ==> lo <= v_t <= hi` with the
    range of `t`, and per link leaf of a pointer field `ptr_struct_...` the same with the pointer's range line (`_pred_ptr_range_problem`); each exactly once; nothing else, no operator weaker than `&&` but
    the guard.  A body is ASSUMED where it is unfolded, so a body no block atom has (two lengths, a repeated line, an empty range, a second guard) would give an unfold a contradiction."""
    g = _pred_guard(body)
    if isinstance(g, str):
        return g
    _nullable, inner = g
    leaves = and_chain(inner)
    if leaves is None or (len(leaves) == 1 and _weak_at_top(inner)):
        return "the body mixes `&&` with an operator that binds weaker (`==>`, `||`, `?:`) at one level: its conjuncts cannot be read apart"
    nested: tuple[str, str] | None = None
    named = [i for i, c in enumerate(leaves) if PRED_WORD_RE.search(c)]
    if named:
        first = named[0]
        am = _PRED_NESTED_ACC_RE.match(leaves[first])
        if am is None:
            return f"the body holds `{_clip_text(leaves[first])}`, which names a predicate and is no `acc(Q(p->m), write)` (record 0070 item 3)"
        q, arg = am.group("q"), am.group("arg")
        qs = (preds or {}).get(q)
        if qs is None:
            return f"the nested instance is of `{q}`, which is no predicate of this file (record 0070 item 1)"
        if (nm := _PRED_NESTED_ARG_RE.match(arg)) is None:
            return f"the nested instance `{q}({_clip_text(arg)})` is not over a link leaf `loc(member(p, k), 0).v_ptr_struct_...` of the block atom (record 0070 item 1)"
        if not qs.readable:
            return f"the nested instance is of `{q}`, whose body is refused (reported at `{q}`)"
        if qs.members is None:
            return f"the nested instance is of `{q}`, a predicate over a scalar block: its argument `{_clip_text(arg)}` points to a structure"
        live = f"acc(lvloc(block_of({arg})).lv, write)"
        if qs.nullable:
            start, want = first, [f"acc({q}({arg}), write)", f"({arg} != null) ==> {live}"]
        else:
            start, want = first - 1, [f"{arg} != null", f"acc({q}({arg}), write)", live]
        if start < 0 or [norm_viper(c) for c in leaves[start:start + len(want)]] != [norm_viper(c) for c in want]:
            return (f"the nested unit of `{q}` is " + (f"`acc({q}(a), write)` and `a != null ==> acc(lvloc(block_of(a)).lv, write)`" if qs.nullable else
                    f"`a != null`, `acc({q}(a), write)` and `acc(lvloc(block_of(a)).lv, write)`") + f" over the link `{_clip_text(arg)}`, never an unguarded liveness permission under a nullable predicate "
                    "(two null instances would hold one cell twice) (record 0070 item 3)")
        after_unit = leaves[start + len(want):]
        if any(PRED_WORD_RE.search(c) for c in leaves[:start]) or any(PRED_WORD_RE.search(c) and "pg_" not in c for c in after_unit):
            return "a second nested instance (a tree) is not built (record 0070: M8)"
        if after_unit:
            if any("pg_" in c for c in after_unit):
                return f"the body holds a value clause `{_clip_text(after_unit[0])}` after its nested unit: a value clause is not built yet (record 0070 item 1, M4.5f2 Part B)"
            return f"the body holds `{_clip_text(after_unit[0])}` after its nested unit: the nested unit is the last line (record 0070 item 3)"
        nested = (q, arg)
        leaves = leaves[:start]
    for c in _PRED_CORE:
        if leaves.count(c) != 1:
            return f"the body holds `{_clip_text(c)}` {leaves.count(c)} times: a block atom has each of its core lines once"
    block_lens: list[int] = []
    member_lens: dict[str, list[int]] = {}
    seen: dict[str, dict[tuple[str, str], int]] = {"v": {}, "d": {}, "flag": {}, "range": {}}
    ptr_lens: dict[tuple[str, str], int] = {}
    for c in leaves:
        if c in _PRED_CORE:
            continue
        if (m := _PRED_LEN_BLOCK_RE.match(c)) is not None:
            block_lens.append(int(m.group("n")))
        elif (m := _PRED_LEN_MEMBER_RE.match(c)) is not None:
            member_lens.setdefault(m.group("k"), []).append(int(m.group("n")))
        elif (m := _PRED_ACC_V_RE.match(c)) is not None:
            seen["v"][(m.group("leaf"), m.group("t"))] = seen["v"].get((m.group("leaf"), m.group("t")), 0) + 1
        elif (m := _PRED_ACC_D_RE.match(c)) is not None:
            seen["d"][(m.group("leaf"), m.group("t"))] = seen["d"].get((m.group("leaf"), m.group("t")), 0) + 1
        elif (m := _PRED_FLAG_RE.match(c)) is not None:
            seen["flag"][(m.group("leaf"), m.group("t"))] = seen["flag"].get((m.group("leaf"), m.group("t")), 0) + 1
        elif (m := _PRED_RANGE_RE.match(c)) is not None:
            t = m.group("t")
            # exactly three cases (record 0069 item 12, audit BL issue 5): a type of the fixed table with its exact range, an enumeration's `enum_<n>_<name>` with a range that holds 0, and a
            # `bool`, which has no range line; any other suffix (a standard range under another type's name) is refused
            if not _pred_leaf_range_ok(t, int(m.group("lo")), int(m.group("hi"))):
                return f"the range of `{_clip_text(c)}` is not the range of the integer field `{t}` (an unfold would assume a range that its value does not have)"
            seen["range"][(m.group("leaf"), t)] = seen["range"].get((m.group("leaf"), t), 0) + 1
        elif (m := _PRED_PTR_IMPL_RE.match(c)) is not None and m.group("t").startswith("ptr_struct_") and m.group("leaf") != "p":
            leaf, t = m.group("leaf"), m.group("t")
            why, n = _pred_ptr_range_problem(f"{leaf}.v_{t}", m.group("rest"))
            if why is not None:
                return why
            ptr_lens[(leaf, t)] = n
            seen["range"][(leaf, t)] = seen["range"].get((leaf, t), 0) + 1
        else:
            return f"the body holds `{_clip_text(c)}`, which is no line of a block atom about `p` (record 0069 item 3): a predicate body is assumed where it is unfolded"
    if block_lens != [1]:
        return f"the body's `len(block_of(p))` facts are {block_lens}: one `len(block_of(p)) == 1`"
    cells = sorted(seen["v"])
    if not cells:
        return "the body holds no leaf of the block"
    if len({leaf for leaf, _t in cells}) != len(cells):
        return "a leaf with two field types"
    for leaf, t in cells:
        if t.startswith("ptr_struct_"):
            if leaf == "p":
                return f"the leaf `p` has the field type `{t}`: a predicate over a pointer to a pointer is not built (record 0070: M8)"
            continue
        if t.startswith("ptr_"):
            # any other pointer member (to an integer, a `bool`, an enumeration, a pointer) stays refused: record 0070's "Not built" list names M8
            return f"the leaf `{leaf}` has the field type `{t}`: a pointer member that is not a pointer to a structure is no leaf of a predicate (M8)"
        if t != "bool" and not t.startswith("enum_") and t not in VIEW_INT_RANGES:
            return f"the leaf `{leaf}` has the field type `{t}`, which is neither a `bool`, an enumeration nor a type with a fixed integer range (a predicate over it is not built)"
    for kind, table in seen.items():
        # a `bool` leaf has `acc(v)`, `acc(d)` and the flag, and no range line
        want = [c for c in cells if c[1] != "bool"] if kind == "range" else cells
        if sorted(table) != want or any(n != 1 for n in table.values()):
            return f"the leaves with their `{kind}` line are not the leaves with their `v` permission, each once: a leaf has `acc(v)`, `acc(d)`, the flag and its range (a `bool` none), exactly once each"
    members = {re.fullmatch(rf"loc\(member\(p, ({_NAT})\), ({_NAT})\)", leaf) for leaf, _t in cells}
    if {leaf for leaf, _t in cells} == {"p"}:
        if member_lens:
            return "an integer block holds no `len(member(p, k))` fact"
    else:
        if None in members or any(m.group(2) != "0" for m in members if m is not None):
            return "the leaves of a structure are `loc(member(p, k), 0)`, one per member (an array member's elements are not built)"
        ks = {m.group(1) for m in members if m is not None}
        if set(member_lens) != ks or any(v != [1] for v in member_lens.values()):
            return f"the `len(member(p, k)) == 1` facts are for the members {sorted(member_lens)}, the leaves are of the members {sorted(ks)}"
    if nested is not None:
        q, arg = nested
        nm = _PRED_NESTED_ARG_RE.match(arg)
        key = (f"loc(member(p, {nm.group('k')}), 0)", nm.group("t"))
        if key not in ptr_lens:
            return f"the nested instance `{q}({_clip_text(arg)})` is over a leaf that is no link of the block atom (a pointer leaf `{key[0]}.v_{key[1]}` with its range line)"
        qmembers = (preds or {})[q].members
        if ptr_lens[key] != qmembers:
            return (f"the link `{_clip_text(arg)}` states the lengths of {ptr_lens[key]} members of its pointee, and `{q}`'s block atom has {qmembers}: the link's pointee is `{q}`'s "
                    "parameter's pointee (record 0070 item 1)")
    return None


def _clip_text(s: str, n: int = 90) -> str:
    return s if len(s) <= n else s[:n] + "..."


def lint_predicates(src: Source, decls: list[Decl], entries: list[MapEntry] | None, add: Callable[[int, str], None]) -> frozenset[int]:
    """Record 0069 item 12.  Returns the lines of the predicate bodies and of the leak rows through a predicate, which the free-token rules (`lint_heap_token`) skip: this function reads them."""
    owner: dict[int, Decl] = {}
    for d in decls:
        for ln in range(d.line, (d.end_line or d.line) + 1):
            owner[ln] = d
    by_line: dict[int, list[MapEntry]] = {}
    for e in entries or []:
        by_line.setdefault(e.vpr_line, []).append(e)
    classified: set[int] = set()
    forperm_lines: set[int] = set()
    le_rows: list[int] = []
    body_lines: set[int] = set()
    declared = {d.name for d in decls if d.kind == "predicate"}
    shapes: dict[str, PredShape] = {}
    for d in decls:
        if d.kind == "predicate":
            body_lines_of = [ln for ln in range(d.line, (d.end_line or d.line) + 1) if src.code[ln - 1].strip()]
            sh = pred_shape_of(src.code[body_lines_of[-2] - 1].strip()) if len(body_lines_of) == 3 else None
            shapes[d.name] = sh if sh is not None else PredShape(False, None, None, False)
    # the links that a nested instance may stand over: (predicate, member k, field type) of each declared predicate's nested instance (record 0070 item 3)
    nested_edges = {sh.nested for sh in shapes.values() if sh.nested is not None}
    # a `fold` of a predicate that is not nullable writes its rows unguarded, over `null` too (the block atom's null row then fails, record 0070 item 6)
    # (a row names no predicate, so an edge that a predicate that is not nullable also owns may stand unguarded)
    guarded_owners = {sh.nested for sh in shapes.values() if sh.nested is not None and sh.nullable} - {sh.nested for sh in shapes.values() if sh.nested is not None and not sh.nullable}
    name_cache: dict[int, tuple[set[str], set[str]]] = {}

    def names(d: Decl) -> tuple[set[str], set[str]]:
        """(the formals and results of the method's head, those and its locals): the only names a predicate row may use for an instance, an argument or an exemption term.  The row's own bound
        variable `x` is never one (record 0069 item 12, audit A12r): a name that is looked up, never one the line binds."""
        if d.line not in name_cache:
            head = set(_formal_names(src, d)) | {n for n, _t in method_results(src, d)}
            local = set(head)
            for ln in range(d.line, (d.end_line or d.line) + 1):
                if (m := re.match(rf"^\s*var\s+({_IDENT})\s*:", src.code[ln - 1])) is not None:
                    local.add(m.group(1))
            name_cache[d.line] = (head - {"x"}, local - {"x"})
        return name_cache[d.line]

    ensures_instances: dict[str, set[tuple[str, str]]] = {}
    clause_instances: dict[int, list[tuple[str, str]]] = {}
    contract_instances: dict[tuple[int, str], list[tuple[str, str]]] = {}

    # the predicate declarations
    for d in decls:
        if d.kind != "predicate":
            continue
        classified.add(d.line)
        head = src.code[d.line - 1].strip()
        hm = PRED_HEAD_RE.match(head)
        if hm is None:
            add(d.line, f"`predicate {d.name}`: the head is `predicate P_<name>__<id>(p: Ref)` (record 0069 item 12)")
            continue
        lines = [ln for ln in range(d.line, (d.end_line or d.line) + 1) if src.code[ln - 1].strip()]
        # one form: `predicate P(p: Ref) {`, the body on a line of its own, `}`.  The type witness's form (a `// cerastes:struct-types` comment, the `{` on the next line) is
        # not emitted today and `lint_struct_witness` refuses the comment on a predicate head: whoever emits it extends both rules (record 0069 item 12)
        if not hm.group("brace") or src.comments[d.line - 1].strip():
            add(d.line, "a predicate head is exactly `predicate P_<name>__<id>(p: Ref) {` with no comment (record 0069 item 12)")
            continue
        want = 3
        if len(lines) != want or src.code[lines[-1] - 1].strip() != "}":
            add(d.line, f"`predicate {d.name}`: its text is the head, the body on one line and a closing `}}` (record 0069 item 12)")
            continue
        classified.update(lines)
        body_lines.add(lines[-2])
        why = pred_body_problem(src.code[lines[-2] - 1].strip(), shapes, d.name)
        if why is None and shapes[d.name].nested is not None:
            # the predicate graph (an edge per nested instance) has no cycle but a self-loop (record 0070 item 1)
            seen_q: set[str] = set()
            q = shapes[d.name].nested[0]
            while q != d.name and q not in seen_q and q in shapes and shapes[q].nested is not None:
                seen_q.add(q)
                q = shapes[q].nested[0]
            if q == d.name and shapes[d.name].nested[0] != d.name:
                why = "it is on a cycle of nested instances through other predicates: mutual recursion among predicates is not built (record 0070: M8)"
        if why is not None:
            add(lines[-2], f"`predicate {d.name}`: {why}")

    # the clauses: instances beside their non-null and liveness lines
    for lineno, code in enumerate(src.code, start=1):
        if not PRED_WORD_RE.search(code):
            continue
        d = owner.get(lineno)
        cm = PRED_CLAUSE_RE.match(code)
        if d is not None and d.kind == "function" and d.name.startswith("pg_"):
            # a getter's two lines (record 0069 item 12): their shapes are classified here, everything else that names a predicate stays unclassified and is refused below; the
            # captured names (the predicate, the formal) are looked up by `lint_getters`, never trusted as text.  No binder can stand before the instance on these shapes (anchored)
            if PG_INSTANCE_RE.match(code) is not None or PG_BODY_RE.match(code) is not None:
                classified.add(lineno)
            continue
        if PRED_BINDER_RE.search(code):
            add(lineno, "a `let` or a quantifier on a line that names a predicate: a binder scopes over the rest of the line and can make a name stand for an instance it is not (record 0069 item 12)")
            classified.add(lineno)
            continue
        if cm is not None and d is not None and d.kind == "method" and not d.name.endswith("__wf"):
            leaves = and_chain(cm.group("body"))
            problem = None
            inst: list[tuple[str, str]] = []
            if leaves is None:
                problem = ("the clause mixes `&&` with an operator that binds weaker (`==>`, `||`, `?:`) at one level: an instance under a guard is no instance of the contract "
                           "(`g ==> a && acc(P(a), write)` is `g ==> (a && ...)`)")
            else:
                for c in leaves:
                    am = PRED_ACC_RE.match(c)
                    if am is not None:
                        inst.append((am.group("pred"), am.group("x")))
                if not d.has_body:
                    problem = "an instance in the contract of a method without a body (record 0069 item 4: an instance has a fold behind it, and a trusted or bodiless contract has none)"
                if problem is None:
                    key = (d.line, cm.group("kw"))
                    again = [i for i in inst if i in contract_instances.get(key, [])]
                    if len(set(inst)) != len(inst) or again:
                        problem = "the same instance twice in one contract (a requires or an ensures)"
                    contract_instances.setdefault(key, []).extend(inst)
                if problem is None:
                    for pred, x in inst:
                        if pred not in declared:
                            problem = f"`{pred}` is no predicate of this file"
                            break
                        if x not in names(d)[0]:
                            problem = f"the instance `{pred}({x})` is of `{x}`, which is no formal or result of the method (an instance is of a parameter or a result, never of a name the clause binds)"
                            break
                if problem is None:
                    normed = [norm_viper(c) for c in leaves]
                    for pred, x in inst:
                        live = f"acc(lvloc(block_of({x})).lv, write)"
                        if shapes[pred].nullable:
                            # the unit of a nullable predicate (record 0070 item 3): the liveness permission only under `x != null ==>`; an unguarded one is trap 2 (two null instances would hold one cell twice)
                            if normed.count(norm_viper(f"({x} != null) ==> {live}")) != 1 or norm_viper(live) in normed:
                                problem = (f"`acc({pred}({x}), write)` of a nullable predicate stands with `{x} != null ==> acc(lvloc(block_of({x})).lv, write)` beside it, once, and no liveness permission "
                                           "that is not under that guard")
                                break
                        elif f"{x} != null" not in leaves or live not in leaves:
                            problem = f"`acc({pred}({x}), write)` stands without `{x} != null` and `acc(lvloc(block_of({x})).lv, write)` beside it"
                            break
                if problem is None and any(PRED_WORD_RE.search(c) and PRED_ACC_RE.match(c) is None for c in leaves):
                    problem = "a predicate name that is no `acc(P(x), write)` conjunct"
            if problem is None and inst:
                classified.add(lineno)
                clause_instances[lineno] = inst
                if cm.group("kw") == "ensures":
                    ensures_instances.setdefault(d.name, set()).update(inst)
            elif problem is not None:
                add(lineno, f"an instance of a predicate in a clause: {problem} (record 0069 item 12)")
                classified.add(lineno)
            continue
        lm = PRED_PERM_LINK_ROW_RE.match(code) or PRED_PERM_LINK_GUARDED_RE.match(code)
        if lm is not None and d is not None and d.kind == "method" and not d.name.endswith("__wf"):
            classified.add(lineno)
            root, pred = lm.group("root"), lm.group("pred")
            guard = lm.groupdict().get("g")
            if pred not in declared or (pred, lm.group("k"), lm.group("t")) not in nested_edges:
                add(lineno, f"`perm({pred}({_clip_text(lm.group('link'))}))`: the nested instance of a declared predicate over its link leaf `loc(member(x, k), 0).v_ptr_struct_...` (record 0070 item 6)")
            elif root != "null" and root not in names(d)[1]:
                add(lineno, f"`perm({pred}(...))`: the link of `{root}`, which is no formal, result or local of the method (record 0070 item 6)")
            elif root == "null" and guard is None and (pred, lm.group("k"), lm.group("t")) in guarded_owners:
                add(lineno, "the held row of a nested instance of a nullable predicate over a link of `null` stands under the guard `(null != null) ==>` (record 0070 item 6)")
            elif guard is not None and guard != root:
                add(lineno, f"the guard `{guard} != null ==>` of a held row is the link's own `{root} != null ==>` (record 0070 item 6)")
            continue
        pm = PRED_PERM_ROW_RE.match(code)
        if pm is not None and d is not None and d.kind == "method" and not d.name.endswith("__wf"):
            classified.add(lineno)
            if pm.group("pred") not in declared or (pm.group("a") != "null" and pm.group("a") not in names(d)[1]):
                add(lineno, f"`perm({pm.group('pred')}({pm.group('a')}))`: a declared predicate of a formal, a result, a local or `null` (record 0069 item 12)")
            continue
        nm = PRED_PERM_NONE_ROW_RE.match(code)
        if nm is not None:
            classified.add(lineno)
            if d is None or d.kind != "method" or not d.has_body or d.name.endswith("__wf"):
                add(lineno, "`assert perm(P(a)) > none` only as a statement of a method with a body that is not a `__wf` method (the definition check's row is `prior ==> G`; record 0069 item 12)")
            else:
                if nm.group("pred") not in declared or nm.group("a") not in names(d)[1]:
                    add(lineno, f"`perm({nm.group('pred')}({nm.group('a')})) > none`: a declared predicate of a formal, a result or a local (record 0069 item 12)")
                if entries is not None:
                    es = by_line.get(lineno, [])
                    if not es or any(e.error_id != "assert.failed" or e.category != "permission" for e in es):
                        add(lineno, "the map entry of the framing row `assert perm(P(a)) > none` is `assert.failed` with the category `permission` (record 0069 item 12)")
            continue
        le = PRED_PERM_LE_ROW_RE.match(code)
        if le is not None and d is not None and d.kind == "method" and d.has_body and not d.name.endswith("__wf"):
            classified.add(lineno)
            le_rows.append(lineno)
            if entries is not None:
                es = by_line.get(lineno, [])
                if not es or any(e.category != "leak" or e.error_id != "assert.failed" for e in es):
                    add(lineno, "the map entry of the row `assert perm(P(a)) <= write` is `assert.failed` with the category `leak` (record 0070 item 7)")
            continue
        fm = PRED_FOLD_RE.match(code)
        if fm is not None:
            classified.add(lineno)
            if d is not None and d.kind == "method" and fm.group("a") == "null" and fm.group("kw") == "unfold":
                add(lineno, "`unfold` of a null constant is not built (record 0070: M8); only a `fold` takes `null`")
            elif d is not None and d.kind == "method" and (fm.group("pred") not in declared or (fm.group("a") not in names(d)[1] and not (fm.group("a") == "null" and fm.group("kw") == "fold"))):
                add(lineno, f"`{fm.group('kw')} acc({fm.group('pred')}({fm.group('a')}), write)`: a declared predicate of a formal, a result or a local (record 0069 item 12), or `null` for a `fold` (record 0070 item 6)")
            if d is None or d.kind != "method" or not d.has_body or d.name.endswith("__wf"):
                add(lineno, f"`{fm.group('kw')}` only as a statement of a method with a body that is not a `__wf` method (record 0069 item 12)")
            if entries is not None:
                es = by_line.get(lineno, [])
                if not es or any(e.error_id != f"{fm.group('kw')}.failed" or e.category != "internal" for e in es):
                    add(lineno, f"the map entry of a `{fm.group('kw')}` line is `{fm.group('kw')}.failed` with the category `internal` (record 0069 item 12)")
            continue
        rm = PRED_FORPERM_ROW_RE.match(code)
        if rm is not None and d is not None and d.kind == "method" and d.has_body and not d.name.endswith("__wf"):
            classified.add(lineno)
            forperm_lines.add(lineno)
            if entries is not None:
                es = by_line.get(lineno, [])
                if not es or any(e.category != "leak" or e.error_id != "assert.failed" for e in es):
                    add(lineno, "the map entry of the `forperm` row through a predicate is `assert.failed` with the category `leak` (record 0069 item 12)")
            continue

    # the liveness permissions of a contract list (record 0070 item 3, audit AL): in a `requires` list or an `ensures` list that holds an instance, every conjunct that holds a `.lv` permission is
    # the unit's own liveness conjunct of exactly one instance of the list, exactly once in the list; every conjunct that holds an `acc` is an instance's `acc(P(x), write)` or such a liveness
    # conjunct (an atom of the instance's block beside it would hold a cell twice: an inconsistent contract that Silicon verifies vacuously)
    for d in decls:
        if d.kind != "method" or d.name.endswith("__wf") or not d.has_body:
            continue
        for kw in ("requires", "ensures"):
            clauses = [(line, text) for k, line, text in clause_texts(src, d) if k == kw]
            parsed = [(line, text, and_chain(text)) for line, text in clauses]
            insts = [(am.group("pred"), am.group("x")) for _l, _t, ls in parsed for c in (ls or []) if (am := PRED_ACC_RE.match(c)) is not None and am.group("pred") in declared]
            if not insts:
                continue
            want: dict[str, int] = {}
            for pred, x in insts:
                live = f"acc(lvloc(block_of({x})).lv, write)"
                key = norm_viper(f"({x} != null) ==> {live}" if shapes[pred].nullable else live)
                want[key] = want.get(key, 0) + 1
            have: dict[str, list[int]] = {}
            for line, text, ls in parsed:
                if ls is None:
                    if re.search(r"(?<![\w$'.])acc(?![\w$'])|\.lv(?![\w$'])", text):
                        add(line, f"a `{kw}` of a method that holds an instance mixes `&&` with an operator that binds weaker around an `acc` or a liveness permission (record 0070 item 3)")
                    continue
                for c in ls:
                    nc = norm_viper(c)
                    if re.search(r"\.lv(?![\w$'])", c):
                        if nc not in want:
                            add(line, f"a liveness permission in the `{kw}` of a method that holds an instance that is no unit's own `acc(lvloc(block_of(x)).lv, write)` (under `x != null ==>` for a nullable "
                                      "predicate), exactly (record 0070 item 3)")
                        else:
                            have.setdefault(nc, []).append(line)
                    elif re.search(r"(?<![\w$'.])acc(?![\w$'])", c) and PRED_ACC_RE.match(c) is None:
                        add(line, f"an atom beside an instance in the `{kw}` of a method: `{_clip_text(c)}` (an instance holds its block's cells: record 0070 item 3, record 0069 item 4)")
            for key, n in want.items():
                lines = have.get(key, [])
                if len(lines) != n:
                    add(lines[0] if lines else d.line, f"the unit's liveness permission `{key}` stands {len(lines)} times in the `{kw}` of the method, once for each instance it belongs to ({n}) (record 0070 item 3)")

    # the rows `assert perm(P(a)) <= write` (record 0070 item 7): one per `ensures` instance `(P, a)` of a NULLABLE predicate, at most once (its presence is no lint rule), `a` a formal or result of the method (looked up), each in the
    # run of such rows of its predicate that stands right before the `forperm` row of that predicate
    expected_le: dict[tuple[int, str, str], int] = {}
    for dd in decls:
        if dd.kind == "method" and dd.has_body and not dd.name.endswith("__wf"):
            for pred, x in sorted(ensures_instances.get(dd.name, set())):
                if shapes[pred].nullable:
                    expected_le[(dd.line, pred, x)] = 0
    for lineno in le_rows:
        lm2 = PRED_PERM_LE_ROW_RE.match(src.code[lineno - 1])
        assert lm2 is not None
        pred, a, d = lm2.group("pred"), lm2.group("a"), owner[lineno]
        key = (d.line, pred, a)
        if pred not in declared or not shapes[pred].nullable:
            add(lineno, f"`assert perm({pred}({a})) <= write` is the leak row of a nullable predicate of this file (record 0070 item 7)")
        elif a not in names(d)[0] or key not in expected_le:
            add(lineno, f"`assert perm({pred}({a})) <= write`: `{a}` is no formal or result of the method that its `ensures` holds an instance of `{pred}` over (record 0070 item 7)")
        else:
            expected_le[key] += 1
            nxt = lineno + 1
            while nxt <= len(src.code) and (m3 := PRED_PERM_LE_ROW_RE.match(src.code[nxt - 1])) is not None and m3.group("pred") == pred:
                nxt += 1
            fp = PRED_FORPERM_ROW_RE.match(src.code[nxt - 1]) if nxt <= len(src.code) else None
            if fp is None or fp.group("pred") != pred:
                add(lineno, f"`assert perm({pred}({a})) <= write` stands in the run of such rows right before the `forperm` row through `{pred}` (record 0070 item 7)")
    for (dline, pred, x), n in expected_le.items():
        if n > 1:
            add(dline, f"the `ensures` of this method hands back a nullable instance `{pred}({x})`, and its leak row `assert perm({pred}({x})) <= write` stands {n} times, at most once (record 0070 item 7)")

    # the leak rows' exemptions: `false`, or exactly the `ensures` instances of that predicate
    for lineno in sorted(forperm_lines):
        rm = PRED_FORPERM_ROW_RE.match(src.code[lineno - 1])
        assert rm is not None
        ex = rm.group("ex")
        if rm.group("pred") not in declared:
            add(lineno, f"the leak row through `{rm.group('pred')}`, which is no predicate of this file (record 0069 item 12)")
            continue
        if ex == "false":
            continue
        xs = set(re.findall(rf"x == ({_IDENT})", ex))
        d = owner[lineno]
        if not xs <= names(d)[0]:
            add(lineno, f"the leak row through `{rm.group('pred')}` names {', '.join(sorted(xs - names(d)[0])) or rm.group('pred')}, which is no declared predicate or no formal or result of the method (an exemption names what the method hands back, never `x`)")
            continue
        want = {x for pred, x in ensures_instances.get(d.name, set()) if pred == rm.group("pred")}
        if xs != want:
            add(lineno, f"the exemption of a leak row through `{rm.group('pred')}` is `false` or `x == a` over exactly the `ensures` instances of that predicate "
                        f"({', '.join(sorted(want)) or 'none'}), not {', '.join(sorted(xs))} (record 0069 item 12)")

    for lineno, code in enumerate(src.code, start=1):
        if PRED_WORD_RE.search(code) and lineno not in classified:
            add(lineno, "a predicate name outside the shapes the encoder writes: its declaration, `acc(P(x), write)` beside `x != null` and the liveness permission in a method's `requires` or "
                        "`ensures`, `assert perm(P(x)) >= write`, `fold`/`unfold acc(P(x), write)` in a method with a body, and the leak row `assert forperm x: Ref [P(x)] :: <exemption>` "
                        "(record 0069 item 12)")
    return frozenset(body_lines | forperm_lines)



def pred_leaf_table(src: Source, d: Decl) -> dict[str, str] | None:
    """The leaves of the declared predicate `d`'s body, as {leaf text over `p`: field type}: `p` itself (an integer block) or `loc(member(p, k), 0)` per member; None when the body is not one that
    `pred_body_problem` accepts (that rule reports it)."""
    lines = [ln for ln in range(d.line, (d.end_line or d.line) + 1) if src.code[ln - 1].strip()]
    if len(lines) != 3:
        return None
    body = src.code[lines[-2] - 1].strip()
    shape = pred_shape_of(body)
    if shape is None or shape.nullable or shape.nested is not None or pred_body_problem(body) is not None:
        return None  # a getter over a nullable predicate or over one with a nested instance is M4.5f2's Part B (record 0070 item 8)
    out: dict[str, str] = {}
    for c in and_chain(body) or []:
        m = _PRED_ACC_V_RE.match(c)
        if m is not None:
            out[m.group("leaf")] = m.group("t")
    return out


def _leaf_over(root: str, leaf: str) -> str:
    """The leaf text `leaf` of a predicate over its formal `p`, written over `root`."""
    return root if leaf == "p" else leaf.replace("member(p, ", f"member({root}, ", 1)


def lint_getters(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Record 0069 item 12, the getter's Viper function `pg_<name>__<id>` (a G rule, by default deny; every name a rule captures is looked up, never trusted as text).  A `pg_` function
    is bodied with exactly one `decreases` line, empty, and no `ensures` (the result's range is the `// cerastes:result` tag, 0062 item 6); its `requires` are those of a `pf_` function
    (`pf_requires_problems`) and, one per instance, `acc(P(x), wildcard)` with `P` a predicate declared in the file and `x` a distinct `Ref` formal of the function, and no other `acc`,
    quantifier or `wildcard` (an atom beside an instance is refused by the encoder, so by the lint); its body is the one line `unfolding acc(P(x), wildcard) in <value>` of one of
    its instances, the value holding no permission, no `old`, no second `unfolding`, no application of a `pure` function or of a getter, no flag or token, and reading memory only through
    leaves `x.v_<t>` / `loc(member(x, k), 0).v_<t>` of the predicate's own body, over the unfolded `x`; its definition-check method `pg_<name>__<id>__wf` exists and assumes, per instance,
    exactly the pure lines of the predicate's block atom at the argument (non-null, well-formed, offset 0, the liveness tie, the block's length and one length per member)."""
    predicates = {d.name: d for d in decls if d.kind == "predicate"}
    methods = {d.name: d for d in decls if d.kind == "method"}
    functions = {d.name for d in decls if d.kind == "function"}
    measures = decreases_measures(src)
    for d in decls:
        if d.kind == "method" and d.name.startswith("pg_") and not d.name.endswith("__wf"):
            add(d.line, f"`method {d.name}`: a name that starts `pg_` is a getter's function or its `__wf` method (record 0069 item 12)")
        elif d.kind == "method" and d.name.startswith("pg_") and d.name[:-4] not in functions:
            add(d.line, f"`method {d.name}` is the definition check of a getter that this file does not declare (record 0069 item 12)")
        if d.kind != "function" or not d.name.startswith("pg_"):
            continue
        what = f"`function {d.name}` (record 0069 item 12)"
        if PG_NAME_RE.match(d.name) is None:
            add(d.line, f"{what}: a function whose name starts `pg_` is a `pg_<name>__<id>`")
            continue
        if not d.has_body:
            add(d.line, f"{what}: a getter has a body (the `unfolding`)")
            continue
        params = dict(pf_signature(src, d)[0])
        clauses = clause_texts(src, d)
        decreases = [c for c in clauses if c[0] == "decreases"]
        if len(decreases) != 1 or measures.get(decreases[0][1], "x") != "":
            add(d.line, f"{what}: exactly one `decreases` line and it is empty (a getter applies nothing recursive: Silicon checks the termination of a function only where one is present)")
        instances: list[tuple[str, str]] = []
        for kw, line, text in clauses:
            if kw == "ensures":
                add(line, f"{what}: a getter has no `ensures` (its result's range is the `// cerastes:result` tag of its head: record 0062 item 6)")
            elif kw == "requires" and USER_QUANT_RE.search(text) is None:
                im = PG_INSTANCE_RE.match(f"requires {text.strip()}")
                if im is not None:
                    pred, x = im.group("pred"), im.group("x")
                    if pred not in predicates:
                        add(line, f"{what}: `{pred}` is no predicate declared in this file")
                    elif params.get(x) != "Ref":
                        add(line, f"{what}: the instance `{pred}({x})` is of `{x}`, which is no `Ref` formal of the function (an instance is of a parameter, never of a name the line binds)")
                    elif x in [i[1] for i in instances]:
                        add(line, f"{what}: two instances of the formal `{x}` (the instances stand over distinct parameters)")
                    instances.append((pred, x))
                elif re.search(r"(?<![\w$'])acc(?![\w$'])", text) or WILDCARD_RE.search(text) or PRED_WORD_RE.search(text) or FORALL_RE.search(text):
                    add(line, f"{what}: a `requires` of a getter is an instance `acc(P(x), wildcard)` or a line of a `pure` function without permission: an atom, a quantifier or a `wildcard` beside the "
                              "instance is the encoder's refusal (record 0069 item 8)")
            elif kw == "requires":
                add(line, f"{what}: a quantified `requires` beside the instance is the encoder's refusal (record 0069 item 8)")
        if not instances:
            add(d.line, f"{what}: a getter holds at least one instance (`requires acc(P(x), wildcard)`)")
        # the body: one line
        body = [(n, c.strip()) for n, c in _pf_body_text(src, d) if c.strip()]
        if body and body[-1][1] == "}":
            body.pop()
        elif body and body[-1][1].endswith("}"):
            add(body[-1][0], f"{what}: the closing brace of the body is on a line of its own")
        if len(body) != 1:
            add(d.line, f"{what}: the body is the one line `unfolding acc(P(x), wildcard) in <value>`, found {len(body)} lines")
            continue
        n, line = body[0]
        bm = PG_BODY_RE.match(line)
        if bm is None:
            add(n, f"{what}: the body is `unfolding acc(P(x), wildcard) in <value>` and begins its line")
            continue
        pred, x, e = bm.group("pred"), bm.group("x"), bm.group("e")
        if (pred, x) not in instances:
            add(n, f"{what}: the body unfolds `{pred}({x})`, which is no instance of the function's `requires` (an unfolding of an instance the function does not hold)")
            continue
        if pred not in predicates:
            continue  # reported at the instance line
        if re.search(r"(?<![\w$'.])unfolding(?![\w$'])", e):
            add(n, f"{what}: a second `unfolding` in the value (nested unfolding is not built)")
        if PRED_WORD_RE.search(e):
            add(n, f"{what}: the value names a predicate")
        if PF_FORBIDDEN_RE.search(e) or WILDCARD_RE.search(e) or re.search(r"(?<![\w$'.])(?:exists|forall)(?![\w$'])", e):
            add(n, f"{what}: the value holds no permission, `wildcard`, `old`, `forperm`, `inhale`, `assume` or quantifier")
        for lm in re.finditer(rf"(?<![\w$'.])let\s+({IDENT})\s*==", e):
            if lm.group(1) in params:
                add(n, f"{what}: a `let` in the value binds `{lm.group(1)}`, a formal of the function (the name would stand for another object than the unfolded one)")
        if PF_ANY_RE.search(e) or PG_ANY_RE.search(e) or HVA_APP_START_RE.search(e):
            add(n, f"{what}: the value applies no `pure` function and no getter (a getter applies no getter; an application of a `pure` function is not built under an unfolding)")
        table = pred_leaf_table(src, predicates[pred])
        if table is None:
            add(n, f"{what}: the predicate `{pred}` has no body this rule can read the leaves of")
            continue
        allowed = {_leaf_over(x, leaf): t for leaf, t in table.items()}
        for fm in re.finditer(r"\.\s*(?P<f>[A-Za-z_$][\w$']*)", e):
            f = fm.group("f")
            if not f.startswith("v_"):
                add(n, f"{what}: the value reads `.{f}`: only the value fields `.v_<t>` of the unfolded object's leaves (never a flag, a token or the liveness cell)")
                continue
            before = e[:fm.start()]
            rm = re.search(rf"(?<![\w$'.])(?P<recv>loc\(member\((?P<root>{IDENT}), (?P<k>{_NAT})\), 0\)|(?P<root2>{IDENT}))$", before)
            if rm is None:
                add(n, f"{what}: the value reads `{(before[-30:] + fm.group(0)).strip()}`, which is no leaf `x.v_<t>` or `loc(member(x, k), 0).v_<t>`")
                continue
            recv = rm.group("recv")
            if f[2:].startswith("ptr_"):
                add(n, f"{what}: the value reads the pointer leaf `{recv}.{f}`: a pointer leaf read as a value is not built (record 0070: M8)")
                continue
            if allowed.get(recv) != f[2:]:
                add(n, f"{what}: the value reads `{recv}.{f}`, which is no leaf of the predicate `{pred}` over the unfolded `{x}` (the leaves are {sorted(allowed.items())})")
        # the definition-check method
        wf = methods.get(d.name + "__wf")
        if wf is None or not wf.has_body:
            continue  # `lint_pf_wf_methods` reports a missing method
        expected: dict[str, list[str]] = {}
        for ipred, ix in instances:
            if ipred not in predicates or params.get(ix) != "Ref":
                continue
            itable = pred_leaf_table(src, predicates[ipred])
            if itable is None:
                continue
            members = sorted({int(m.group(1)) for leaf in itable if (m := re.fullmatch(rf"loc\(member\(p, ({_NAT})\), 0\)", leaf)) is not None})
            lines = [f"{ix} != null", _view_wf(ix), f"offset_of({ix}) == 0", f"lvloc(block_of({ix})) == loc(block_of({ix}), (-2))", f"len(block_of({ix})) == 1"]
            lines += [f"len(member({ix}, {k})) == 1" for k in members]
            expected[ix] = sorted(norm_viper(c) for c in lines)
        seen: dict[str, int] = {}
        for kw, line, text in clause_texts(src, wf):
            if kw != "requires" or "lvloc(" not in text:
                continue
            leaves = and_chain(text)
            got = sorted(norm_viper(c) for c in leaves) if leaves is not None else None
            hit = next((ix for ix, want in expected.items() if want == got), None)
            if hit is None:
                add(line, f"`method {wf.name}`: a `requires` that names the liveness cell is the pure lines of a block atom at an instance's argument (non-null, well-formed, offset 0, the "
                          "liveness tie, the block's length, one length per member of the predicate's body), exactly those, none other (record 0069 item 12)")
            else:
                seen[hit] = seen.get(hit, 0) + 1
        for ix in expected:
            if seen.get(ix, 0) != 1:
                add(wf.line, f"`method {wf.name}` assumes the pure lines of the block atom at `{ix}` {seen.get(ix, 0)} times, once for each instance of the getter (record 0069 item 12)")


def pg_wildcard_rows(src: Source, decls: list[Decl]) -> frozenset[int]:
    """The lines of a getter's Viper function where `wildcard` may stand (record 0069 item 12): its instance lines `requires acc(P(x), wildcard)` and its one body line `unfolding acc(P(x), wildcard)
    in <value>`; `lint_getters` reads each of them (a `wildcard` anywhere else, and in a value, is the ghost-amount rule's)."""
    out: set[int] = set()
    for d in decls:
        if d.kind != "function" or not d.name.startswith("pg_") or not d.has_body:
            continue
        for n in range(d.line, d.end_line + 1):
            code = src.code[n - 1]
            if PG_INSTANCE_RE.match(code) is not None or PG_BODY_RE.match(code) is not None:
                out.add(n)
    return frozenset(out)


def getter_instances(src: Source, d: Decl) -> list[tuple[str, str]]:
    """(predicate, formal) of each instance line `requires acc(P(x), wildcard)` of the getter's function `d`, in order."""
    out: list[tuple[str, str]] = []
    for kw, _line, text in clause_texts(src, d):
        if kw == "requires" and (im := PG_INSTANCE_RE.match(f"requires {text.strip()}")) is not None:
            out.append((im.group("pred"), im.group("x")))
    return out


def contract_instance_pointers(src: Source, d: Decl, lists: tuple[str, ...] = ("requires", "ensures")) -> set[tuple[str, str]]:
    """(predicate, pointer) of each `acc(P(x), write)` conjunct of the clauses `lists` of the method `d`."""
    out: set[tuple[str, str]] = set()
    for kw, _line, text in clause_texts(src, d):
        if kw in lists:
            for c in and_chain(text) or []:
                if (am := PRED_ACC_RE.match(c)) is not None:
                    out.add((am.group("pred"), am.group("x")))
    return out


def getter_guard_problem(guard: str, instances: list[tuple[str, str]], args: list[str], pointer_ok: Callable[[str, str], bool]) -> str | None:
    """Why `guard` is not the guard `G` of an application of a getter whose instances are `instances` over the arguments `args` (one per instance, in order): per instance `false` or a
    disjunction of `a == q` equalities of that instance's argument with a pointer `q` that the enclosing contract holds an instance of that predicate for (looked up by `pointer_ok`);
    several instances join their parts with `&&` (record 0069 item 8)."""
    g = _strip_wrap(guard.strip())
    parts = _split_top(g, "&&") if len(instances) > 1 else [g]
    if len(parts) != len(instances):
        return f"the guard has {len(parts)} parts, the getter {len(instances)} instances (one part per instance, joined by `&&`)"
    for part, (pred, _x), arg in zip(parts, instances, args):
        part = _strip_wrap(part.strip())
        if part == "false":
            continue
        for term in _split_top(part, "||"):
            sides = [_strip_wrap(x.strip()) for x in _split_top(_strip_wrap(term.strip()), "==")]
            if len(sides) != 2 or sides[0] != _strip_wrap(arg.strip()) or not pointer_ok(pred, sides[1]):
                return (f"`{term.strip()}` is no equality of the instance's argument `{arg.strip()}` with a pointer that the contract holds an instance of `{pred}` for "
                        "(the guard is `false` or a disjunction of such equalities)")
    return None


def lint_pg_applications(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Record 0069 item 12: an application of a getter (`pg_<name>__<id>`) stands where an application of a `pf_` function does, in a method's `requires`, `ensures` or `assert` on the line of
    its keyword, and never in an `invariant`, a `decreases`, a `__wf` method, a function (a getter applies no getter, a `pure` function none) or the prelude; its callee is a `pg_` function of
    the file.  It is never unguarded: `(G ? pg(args) : d)` with `d` the result type's default and `G` per instance of the getter `false` or a disjunction of equalities of the instance's argument
    with a pointer the contract holds an instance of (looked up), and in a method's `requires` or `ensures` the method has a body.  At a call or a return (an `assert` row) the framing rows
    `assert perm(P(a)) > none`, one per instance argument, stand immediately before it; in a contract `f__wf` holds a row `prior ==> G` for each guard."""
    funcs = {d.name: d for d in decls if d.kind == "function"}
    methods = {d.name: d for d in decls if d.kind == "method"}
    decreases_lines = decreases_line_set(src)
    owner_of: dict[int, Decl] = {}
    for d in decls:
        for n in range(d.line, d.end_line + 1):
            owner_of[n] = d
    contract_guards: dict[str, list[str]] = {}
    for lineno, code in enumerate(src.code, start=1):
        for m in PG_ANY_RE.finditer(code):
            name = m.group("name")
            if code[:m.start()].rstrip().endswith(("function", "method")):
                continue  # the declaration of the function itself, or of its `__wf` method
            owner = owner_of.get(lineno)
            where = f"an application of the getter `{name}` (record 0069 item 12)"
            if PG_NAME_RE.match(name) is None or name not in funcs:
                add(lineno, f"{where}: the callee is a `pg_<name>__<id>` function of this file")
                continue
            if owner is None or owner.kind != "method":
                add(lineno, f"{where}: stands in a method's clause or `assert`, not in a function (a getter applies no getter)")
                continue
            if lineno in decreases_lines:
                add(lineno, f"{where}: stands in no `decreases`")
                continue
            if owner.name.endswith("__wf"):
                add(lineno, f"{where}: stands in no `__wf` method")
                continue
            km = re.match(r"^\s*(requires|ensures|assert)\b", code)
            if km is None:
                add(lineno, f"{where}: stands in a method's `requires`, `ensures` or `assert` (never an `invariant`), on the line of its keyword")
                continue
            kw = km.group(1)
            if kw != "assert" and not owner.has_body:
                add(lineno, f"{where}: stands in the contract of a method with a body (a bodiless contract has no instance behind it)")
                continue
            # the guard: `(G ? pg(args) : d)`
            getter = funcs[name]
            instances = getter_instances(src, getter)
            params, ret = pf_signature(src, getter)
            end = _group_end(code, m.end() - 1)
            if end < 0:
                add(lineno, f"{where}: its argument list is not closed on the line")
                continue
            args = [a for a in _split_args(code[m.end():end])]
            before = code[:m.start()].rstrip()
            if not before.endswith("?"):
                add(lineno, f"{where}: stands unguarded: an application is `(G ? pg(args) : d)` (a false guard yields the result type's default, and the framing row `perm(P(a)) > none` "
                            "is what fails then)")
                continue
            q = len(before) - 1
            depth, o = 0, -1
            for i in range(q - 1, -1, -1):
                if before[i] == ")":
                    depth += 1
                elif before[i] == "(":
                    if depth == 0:
                        o = i
                        break
                    depth -= 1
            # an application under `old(...)` (record 0069 item 10) is `old(G ? pg(args) : d)`: the `old(` is the conditional's own opening parenthesis, and `G` reads the `requires` instances
            enclosing = []
            depth2 = 0
            for i in range(m.start() - 1, -1, -1):
                if code[i] == ")":
                    depth2 += 1
                elif code[i] == "(":
                    if depth2 == 0:
                        enclosing.append(i)
                    else:
                        depth2 -= 1
            old_at = [i for i in enclosing if re.search(r"(?<![\w$'.])old\s*$", code[:i]) is not None]
            under_old = bool(old_at)
            if under_old and old_at != [o]:
                add(lineno, f"{where}: under `old` it is exactly `old(G ? pg(args) : d)`: the `old(` is the conditional's own opening parenthesis")
                continue
            if under_old and kw == "requires":
                add(lineno, f"{where}: `old` stands in an `ensures` and in the `assert` rows of a return, never in a `requires`")
                continue
            default = {"Int": "0", "Bool": "false", "Ref": "null"}.get(ret, "")
            am = re.match(r"\s*:\s*([\w]+)\s*\)", code[end + 1:])
            if o < 0 or am is None or am.group(1) != default:
                add(lineno, f"{where}: its `(G ? pg(args) : d)` has the default `{default}` of the result type `{ret}` after the colon and the closing parenthesis right after it")
                continue
            names_of_params = [n for n, _t in params]
            if len(args) != len(names_of_params):
                add(lineno, f"{where}: it takes {len(names_of_params)} arguments, found {len(args)}")
                continue
            inst_args = [args[names_of_params.index(x)] for _p, x in instances if x in names_of_params]
            if len(inst_args) != len(instances):
                continue  # `lint_getters` reports the getter
            # the instances the guard reads: the `requires` list for a `requires` and under `old`, the `ensures` list for an `ensures` (the application's state)
            held = contract_instance_pointers(src, owner, ("requires",) if kw == "requires" or under_old else ("ensures",))
            head = set(_formal_names(src, owner)) | {n for n, _t in method_results(src, owner)}
            locals_ = set(head)
            for ln in range(owner.line, (owner.end_line or owner.line) + 1):
                if (vm := re.match(rf"^\s*var\s+({_IDENT})\s*:", src.code[ln - 1])) is not None:
                    locals_.add(vm.group(1))
            if kw == "assert":
                ok = lambda pred, ptr: ptr in locals_
            else:
                ok = lambda pred, ptr: (pred, ptr) in held
            why = getter_guard_problem(code[o + 1:q], instances, inst_args, ok)
            if why is not None:
                add(lineno, f"{where}: {why}")
                continue
            if kw == "assert" and under_old:
                pass  # an application under `old` has no framing row: its framing is the `requires`, which the `prior ==> G` row of `__wf` shows
            elif kw == "assert":
                run: set[tuple[str, str]] = set()
                k = lineno - 1
                while k >= 1 and (fm := PRED_PERM_NONE_ROW_RE.match(src.code[k - 1])) is not None:
                    run.add((fm.group("pred"), fm.group("a")))
                    k -= 1
                for (pred, _x), a in zip(instances, inst_args):
                    if (pred, _strip_wrap(a.strip())) not in run:
                        add(lineno, f"{where}: the framing row `assert perm({pred}({a.strip()})) > none` stands immediately before it (after the instance rows, before the clause's own row)")
            else:
                guard_text = _strip_wrap(code[o + 1:q].strip())
                gparts = _split_top(guard_text, "&&") if len(instances) > 1 else [guard_text]
                contract_guards.setdefault(owner.name, []).extend(norm_viper(_strip_wrap(g.strip())) for g in gparts)
    # the definition check of a contract: a row `prior ==> G` for each guard of the method's contract
    for mname, guards in contract_guards.items():
        wf = methods.get(mname + "__wf")
        have: dict[str, int] = {}
        if wf is not None:
            for n in range(wf.line, (wf.end_line or wf.line) + 1):
                am = re.match(r"^\s*assert\s+(.*)$", src.code[n - 1])
                if am is not None:
                    sides = _split_top(am.group(1), "==>")
                    if len(sides) <= 2:
                        # `prior ==> G`, or `G` alone when the prior is empty (`assert false` for the guard `false`)
                        key = norm_viper(_strip_wrap(sides[-1].strip()))
                        have[key] = have.get(key, 0) + 1
        need: dict[str, int] = {}
        for g in guards:
            need[g] = need.get(g, 0) + 1
        for g, cnt in need.items():
            if have.get(g, 0) < cnt:
                add(methods[mname].line, f"`method {mname}`: the contract applies a getter under the guard `{g}`, and `{mname}__wf` has no row `prior ==> {g}` for it (the definition check's framing row: "
                                         "the guard can never be stronger than its row; record 0069 item 8)")


def lint_heap_token(src: Source, decls: list[Decl], add: Callable[[int, str], None], loop_rows: frozenset[int] = frozenset(),
                    predicate_lines: frozenset[int] = frozenset()) -> set[int]:
    """The rules of the free token (see above).  Returns the lines of the `forperm` assertions, whose map entries the caller
    checks against the category `leak`."""
    forperm_lines: set[int] = set()
    decl_lines = {d.line for d in decls if d.kind == "field" and d.name == "tok"}
    used: list[int] = []
    for lineno, code in enumerate(src.code, start=1):
        if lineno in predicate_lines:
            used.append(lineno)  # a predicate's body and a leak row through a predicate: `lint_predicates` reads them (record 0069 item 12)
            continue
        if lineno in decl_lines:
            if " ".join(code.split()) != TOK_FIELD_DECL:
                add(lineno, f"`field tok` must be exactly `{TOK_FIELD_DECL}` (the free token of a heap block, decision 0047)")
            continue
        has_forperm = bool(FORPERM_WORD_RE.search(code))
        tok_hits = list(TOK_WORD_RE.finditer(code))
        if not has_forperm and not tok_hits:
            continue
        used.append(lineno)
        if has_forperm:
            m = FORPERM_LINE_RE.match(code)
            if m is None:
                add(lineno, "`forperm` is only the statement `assert forperm t: Ref [t.tok] :: <exemption>` of a `leak` row "
                            "(decision 0047 item 7)")
                continue
            if TOK_WORD_RE.search(m.group("body")):
                add(lineno, "the exemption of a `forperm` leak row does not mention `tok`: it names the places the method "
                            "hands back (decision 0047 item 7)")
            elif (why := forperm_exemption_problem(m.group("body"), lineno in loop_rows)) is not None:
                add(lineno, why)
            forperm_lines.add(lineno)
            continue
        for h in tok_hits:
            before = code[:h.start()]
            if not before.endswith(".") or not TOKEN_SLOT_RE.search(before[:-1]):
                add(lineno, "`tok` outside the token slot of a block: it is only `loc(block_of(...), -1).tok` (decision 0047 "
                            "item 4)")
                break
        else:
            stripped = code.strip()
            if re.match(r"^exhale\b", stripped):
                add(lineno, "`exhale` of a `tok` place: a token is consumed only by a call whose `requires` has the block "
                            "site (decision 0047 item 6)")
            elif is_ending_row(src, lineno):
                pass  # an ending back-edge row: the token rules above have read its `tok`s as an assert's
            elif (km := KTV_ONE_LINE_RE.match(code) or KTV_ALONE_RE.match(code)) is not None:
                above = next((c for c in reversed(src.code[:lineno - 1]) if c.strip()), "")
                guard = km.group("g") if "g" in km.groupdict() else None
                if guard is None and (gm := KTV_IF_LINE_RE.match(above)) is not None:
                    guard = gm.group("g")
                # (the slot itself is the loop above's check: any `.tok` not at `loc(block_of(...), -1)` is reported there)
                if guard is None:
                    add(lineno, f"`{km.group('v')} := ....tok` outside `if (kt_<n> > none) {{ ... }}`: the loop value snapshot is taken "
                                "only where the loop holds the token (decision 0050 item 5)")
                elif not guard.startswith("kt_") or km.group("v") != "ktv" + guard[2:]:
                    add(lineno, f"`{km.group('v')}` is taken under the guard of `{guard}`: the snapshot of a place's value is taken where "
                                "that same place's `kt_<n>` is held, so its name is `ktv_<n>` for the guard `kt_<n> > none` "
                                "(decision 0050 item 5)")
            elif TV_ASSIGN_RE.match(code):
                pass  # an owner's token value (decision 0052 item 3): the one conditional read of a token that is stored
            elif re.search(r"\.tok\s*:=", code):
                add(lineno, "assignment to `tok`: a token is created only by a postcondition (decision 0047 item 2)")
            elif TOK_STATEMENT_RE.match(code):
                pass  # a conjunct of a view, a block site, an explicit row or a loop place
            elif re.match(r"^\s*(?:var\s+)?[A-Za-z_$][\w$']*\s*(?::\s*Perm\s*)?:=", code):
                rhs = code.split(":=", 1)[1]
                if TOK_WORD_RE.search(strip_perm_calls(rhs)):
                    add(lineno, "`tok` in the right-hand side of an assignment beyond the `perm(...)` snapshot of a loop "
                                "place's amount (decision 0047 item 10)")
            else:
                add(lineno, f"`tok` in `{stripped.split()[0] if stripped else ''}`: it is only a conjunct of a `requires`, "
                            "`ensures`, `invariant` or `assert`, or inside the `perm(...)` of a snapshot (decision 0047 items "
                            "4, 7 and 10)")
    if decl_lines and not used:
        add(min(decl_lines), "`field tok: Bool` in a program that never uses a token: only a heap program (one with a view "
                             "call or a block site) declares it (decision 0047 item 7)")
    if used and not decl_lines:
        add(used[0], "`tok` is used but `field tok: Bool` is not declared")
    return forperm_lines



# The flag rows of a marked closure site and the row of `cerastes::not_invalidating` (decision 0058 items 2 and 4).
# A marked (`ref_to_uninit`) closure site read through a load keeps the flags of the entry cells only when its pointer is
# tied (`E == old(E)`): the row `(old(L != null) && old(E.d)) ==> E.d` compares the entry block's flag with the return
# block's, so without the equality (B1 of audit round 1) it compares two different blocks and cannot be proved.  A site
# through a load that is not tied claims no flags and has no such row.
KEPT_ROW_RE = re.compile(r"\(\(old\((?P<guard>.+?)\) && old\((?P<cell>[^&]+?\.d_\w+)\)\) ==> (?P=cell)\)")
FLAG_FIELD_RE = re.compile(r"\.d_\w+$")
MEMBER_CELL_RE = re.compile(r"loc\(member\((?P<base>.+), \d+\), 0\)")
NOT_INVALIDATING_ROW_MARK = "does not return it, but"


def _double_negation(body: str) -> bool:
    """Whether `body` is exactly one `!(!(CLAUSE))`: the outer negation's group ends at the end of the text, and so
    does the inner one's (a text that merely starts with `!(!(` is not)."""
    body = body.strip()
    if not body.startswith("!(") or _group_end(body, 1) != len(body) - 1:
        return False
    inner = body[2:-1].strip()
    return inner.startswith("!(") and _group_end(inner, 1) == len(inner) - 1


def lint_marked_kept_rows(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """A Kept row for a pointer read through a load (the text `.v_` in it: a formal, a result or a global's own cell
    cannot change, and their rows stand as in decision 0042 item 5) stands in a clause that also holds the equality
    `E == old(E)` (a written tie lands after the closure, a spliced one beside its framing atom: its place in the clause
    does not matter, its presence does: an untied site is never emitted as Kept); and where the row stands in an `assert`
    (the return assertion of the clause) that assertion is the one atomic `assert !(!(CLAUSE))`, so that Silicon's check
    of the contract passes after the one user error (decision 0058 item 4, B1)."""
    for lineno, code in enumerate(src.code, start=1):
        text = code.strip()
        in_ensures = text.startswith("ensures ")
        in_assert = text.startswith("assert ")
        if not (in_ensures or in_assert):
            continue
        for m in KEPT_ROW_RE.finditer(code):
            pointer = FLAG_FIELD_RE.sub("", m.group("cell"))
            # a cell of a block reached through a pointer (`loc(member(E, k), 0)`, a member of the pointee structure) is
            # kept under the tie of that pointer E (E is itself a loaded pointer, so one step reaches it)
            if (cell := MEMBER_CELL_RE.fullmatch(pointer)) is not None:
                pointer = cell.group("base")
            if ".v_" not in pointer:
                continue
            tie = f"{pointer} == old({pointer})"
            if tie not in code:
                add(lineno, f"a marked closure site's kept-flag row for `{pointer}` (a pointer read through a load) is in a "
                            f"clause without `{tie}`: without the tie the row compares the flag of two "
                            "different blocks and cannot be proved; an untied site claims no flags (decision 0058 item 4, "
                            "audit B1)")
            if in_assert and not _double_negation(text[len("assert "):]):
                add(lineno, f"the return assertion that holds a marked closure site's kept-flag row for `{pointer}` is not the "
                            "one atomic `assert !(!(CLAUSE))` (decision 0058 item 4, audit B1): the tie and the row would "
                            "be two checks, and a failed tie would leave the row to Silicon's own check of the contract")


def _guard_parts(consequent: str) -> list[str]:
    """The guards of a consequent: `(GP) ==> (GE)` as [GP, GE], a lone `GE` as [GE]."""
    inner = _strip_wrap(consequent)
    parts = _split_top(inner, "==>")
    return [_strip_wrap(x) for x in parts]


def _assert_row(code: str) -> tuple[str, list[str]] | None:
    """(antecedent, guards) of an `assert ANT ==> CONSEQUENT` line, or None."""
    text = code.strip()
    if not text.startswith("assert "):
        return None
    parts = _split_top(text[len("assert "):], "==>")
    if len(parts) != 2:
        return None
    return _strip_wrap(parts[0]), _guard_parts(parts[1])


def lint_not_invalidating_rows(src: Source, decls: list[Decl], entries: list["MapEntry"],
                               add: Callable[[int, str], None]) -> None:
    """The `f__wf` row of `cerastes::not_invalidating` (decision 0058 item 2, "taken implies returned on every path"),
    found by its map message: an `assert` of a `__wf` method of the form `ANT ==> (GP ==> GE)` (or `ANT ==> GE` for an
    unguarded requires site), whose guards are the converse of an earlier row of the same method, the partner row
    `ANT' ==> (GE ==> GP)` (so a mutant that restates the existing row, or drops the swap, is refused), and whose
    antecedent holds the antecedent of that row.  The partner row exists for a bodiless contract (its base method has no
    body) and is required there; for a function with a body only the form and the place are checked."""
    for e in entries:
        if NOT_INVALIDATING_ROW_MARK not in e.message or "cerastes::not_invalidating" not in e.message:
            continue
        line = e.vpr_line
        if line > len(src.code):
            continue
        owner = next((d for d in decls if d.kind == "method" and d.line <= line <= d.end_line), None)
        if owner is None or not owner.name.endswith("__wf"):
            add(line, "the row of `cerastes::not_invalidating` (taken implies returned) is not in a `__wf` method "
                      "(decision 0058 item 2)")
            continue
        row = _assert_row(src.code[line - 1])
        if row is None:
            add(line, "the row of `cerastes::not_invalidating` is not an `assert ANT ==> CONSEQUENT` line (decision 0058 item 2)")
            continue
        antecedent, guards = row
        if len(guards) == 1:
            continue
        if len(guards) != 2:
            add(line, "the row of `cerastes::not_invalidating` has the consequent `GP ==> GE` or `GE`, not "
                      "a longer chain (decision 0058 item 2)")
            continue
        gp, ge = guards
        partner = None
        for earlier in range(owner.line, line):
            other = _assert_row(src.code[earlier - 1])
            if other is not None and len(other[1]) == 2 and other[1] == [ge, gp]:
                partner = other
                break
        base = next((d for d in decls if d.kind == "method" and d.name == owner.name[:-len("__wf")]), None)
        if partner is None and base is not None and base.has_body:
            # a function with a body has no partner row (the existing row and the tie are asserted for a bodiless
            # contract, decision 0054 item 2): the converse is checked against it only where it exists
            continue
        if partner is None:
            add(line, "the row of `cerastes::not_invalidating` (`GP ==> GE`) has no earlier row in its `__wf` method "
                      "with the two guards swapped (the partner row `GE ==> GP`): the new row is the converse of "
                      "the existing one (decision 0058 item 2)")
        elif partner[0] not in antecedent:
            add(line, "the antecedent of the row of `cerastes::not_invalidating` does not hold the antecedent of its "
                      "partner row: it is the contract up to and including the site's clause (decision 0058 item 2)")



# ---------------------------------------------------------------------------
# Arrays (decision 0059): the trusted allocations, the quantified rows, `old[label]`
# ---------------------------------------------------------------------------

# The trusted allocation of an automatic array of `<t>` (decision 0059 item 3) and its zero fill: bodyless, tagged, and an
# assumption (invariant 4), so every line is pinned like `alloc_<t>`'s.  The quantifiers are one per field and each over the
# absolute slot with the trigger `{ loc(block_of(r), k) }`; `zero_arr_<t>` takes and returns the same two `acc`
# quantifiers over the same range, so it cannot conjure a permission (an `ensures` range wider than the `requires`, or an
# `ensures acc` with no `requires acc`, would).  The zero literal is the field's: `0` for an Int field, `false` for Bool, `null` for
# Ref (S43 evidences int only; the other two follow from the field's declared type).
ARR_ALLOC_PREFIX = "alloc_arr_"
ARR_ZERO_PREFIX = "zero_arr_"
ARR_SUFFIX_RE = re.compile(r"^[A-Za-z0-9_]+$")
ZERO_LITERAL = {"Int": "0", "Bool": "false", "Ref": "null"}


def _arr_quantified(body: str, r: str = "r") -> str:
    return f"forall k: Int :: {{ loc(block_of({r}), k) }} ((0 <= k) && (k < n)) ==> {body}"


def array_alloc_clauses(t: str) -> list[tuple[str, str]]:
    """The (keyword, text) clauses of `alloc_arr_<t>` as S43 pins them (whitespace and grouping are not compared)."""
    q = _arr_quantified
    return [
        ("requires", "1 <= n"),
        ("ensures", "((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)"),
        ("ensures", "(lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)"),
        ("ensures", q(f"acc(loc(block_of(r), k).v_{t})")),
        ("ensures", q(f"acc(loc(block_of(r), k).d_{t})")),
        ("ensures", q(f"(!loc(block_of(r), k).d_{t})")),
    ]


def array_zero_clauses(t: str, zero: str) -> list[tuple[str, str]]:
    q = _arr_quantified
    return [
        ("requires", "((1 <= n) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)"),
        ("requires", q(f"acc(loc(block_of(r), k).v_{t})")),
        ("requires", q(f"acc(loc(block_of(r), k).d_{t})")),
        ("ensures", q(f"acc(loc(block_of(r), k).v_{t})")),
        ("ensures", q(f"acc(loc(block_of(r), k).d_{t})")),
        ("ensures", q(f"(loc(block_of(r), k).v_{t} == {zero})")),
        ("ensures", q(f"loc(block_of(r), k).d_{t}")),
    ]


ARR_COPY_PREFIX = "copy_arr_"


def array_copy_clauses(t: str) -> list[tuple[str, str]]:
    """The (keyword, text) clauses of `copy_arr_<t>` (decision 0063 item 13: the copy of n elements between two distinct blocks, as
    s47_g_copy_*.vpr write it): the destination's value and flag permissions over `[0, n)`, the source's at the amount `rd` (`none < rd <= write`), every
    source flag set, the blocks distinct and starting at slot 0 with n slots; back: the same permissions, each destination value the source's old value at the
    same index, each destination flag set, each source value unchanged and each source flag still set (S47 (g): without it the source's next read fails its
    `uninitialized` row)."""
    def q(b: str, body: str) -> str:
        return f"forall k: Int :: {{ loc(block_of({b}), k) }} ((0 <= k) && (k < n)) ==> {body}"
    d, s_ = "d", "s"
    cd, cs = "loc(block_of(d), k)", "loc(block_of(s), k)"
    return [
        ("requires", "(1 <= n) && (d == loc(block_of(d), 0)) && (len(block_of(d)) == n) && (s == loc(block_of(s), 0)) && (len(block_of(s)) == n)"),
        ("requires", "block_of(d) != block_of(s)"),
        ("requires", "(none < rd) && (rd <= write)"),
        ("requires", q(d, f"acc({cd}.v_{t})")), ("requires", q(d, f"acc({cd}.d_{t})")),
        ("requires", q(s_, f"acc({cs}.v_{t}, rd)")), ("requires", q(s_, f"acc({cs}.d_{t}, rd)")), ("requires", q(s_, f"{cs}.d_{t}")),
        ("ensures", q(d, f"acc({cd}.v_{t})")), ("ensures", q(d, f"acc({cd}.d_{t})")),
        ("ensures", q(s_, f"acc({cs}.v_{t}, rd)")), ("ensures", q(s_, f"acc({cs}.d_{t}, rd)")),
        ("ensures", q(d, f"{cd}.v_{t} == old({cs}.v_{t})")), ("ensures", q(d, f"{cd}.d_{t}")),
        ("ensures", q(s_, f"{cs}.v_{t} == old({cs}.v_{t})")), ("ensures", q(s_, f"{cs}.d_{t}")),
    ]


def _exact(text: str) -> str:
    """`text` without whitespace only: the grouping parentheses stay (audit round A2, finding 5: `norm_viper` drops them, so `(R && (0 <= l && l < 3)) ==> F` and `(R && (0 <= l)) && ((l < 3) ==> F)`,
    two different formulas, compare equal; a trusted clause is compared by its emitted grouping)."""
    return re.sub(r"\s+", "", text)


def _clause_split_exact(code: str) -> tuple[str, str] | None:
    m = re.match(r"^\s*(requires|ensures)\s+(.*)$", code)
    return (m.group(1), _exact(m.group(2))) if m else None


def _clause_split(code: str) -> tuple[str, str] | None:
    m = re.match(r"^\s*(requires|ensures)\s+(.*)$", code)
    return (m.group(1), norm_viper(m.group(2))) if m else None


def array_allocation_problem(src: Source, d: Decl, field_types: dict[str, str]) -> str | None:
    alloc = d.name.startswith(ARR_ALLOC_PREFIX)
    copy = d.name.startswith(ARR_COPY_PREFIX)
    if d.name.startswith(ROW_ARRAY_PREFIXES):
        # an array of rows (decision 0064 items 3 and 6, Part E): the clause set is generated from the name and compared; it never falls through to the other rules
        why = row_array_problem(src, d, alloc, field_types)[0]
        return None if why is None else f"(an array of rows, decision 0064 items 3 and 6) {why}"
    t = d.name[len(ARR_ALLOC_PREFIX if alloc else ARR_COPY_PREFIX if copy else ARR_ZERO_PREFIX):]
    if not ARR_SUFFIX_RE.match(t):
        return f"the element suffix `{t}` is not an identifier"
    if not copy and any("member(" in src.code[n - 1] for n in range(d.line, d.end_line + 1)):
        # an element that is a structure (decision 0064 item 17): the clauses name the element's members, so the layout is read from them
        why = aggregate_array_problem(src, d, alloc, field_types)[0]
        return None if why is None else f"(an element that is a structure, decision 0064 items 3 and 6) {why}"
    if f"v_{t}" not in field_types or f"d_{t}" not in field_types:
        return f"the field suffix `{t}` is not declared (`field v_{t}` and `field d_{t}`)"
    lines = [(n, src.code[n - 1]) for n in range(d.line, d.end_line + 1) if src.code[n - 1].strip()]
    if d.has_body:
        return "it has a body (a trusted method is bodyless)"
    header = " ".join(lines[0][1].split())
    want_header = (f"method {d.name}(n: Int) returns (r: Ref)" if alloc else
                   f"method {d.name}(d: Ref, s: Ref, n: Int, rd: Perm)" if copy else f"method {d.name}(r: Ref, n: Int)")
    if header != want_header:
        return f"its header is not `{want_header}`"
    if " ".join(lines[-1][1].split()) != "decreases _":
        return "it does not end with `decreases _`"
    want_clauses = (array_alloc_clauses(t) if alloc else array_copy_clauses(t) if copy
                    else array_zero_clauses(t, ZERO_LITERAL.get(field_types[f"v_{t}"], "?")))
    # the allocation and the zero fill are compared by their grouping too (audit round A2, finding 5); the copy's clauses stay compared as before (its own pinned text is no allocation's)
    norm = norm_viper if copy else _exact
    split = _clause_split if copy else _clause_split_exact
    want = sorted((kw, norm(text)) for kw, text in want_clauses)
    got = []
    for _n, code in lines[1:-1]:
        c = split(code)
        if c is None:
            return f"a line that is not a `requires` or `ensures` clause: `{' '.join(code.split())}`"
        got.append(c)
    # `n >= 1` and `1 <= n` are one requirement (the record writes the first, S43's fixtures the second)
    got = [(kw, "1<=n" if text == "n>=1" else text) for kw, text in got]
    got.sort()
    if got != want:
        extra = [c for c in got if c not in want]
        missing = [c for c in want if c not in got]
        return ("its clauses are not the pinned ones"
                + (f"; unexpected `{extra[0][0]} {extra[0][1]}`" if extra else "")
                + (f"; missing `{missing[0][0]} {missing[0][1]}`" if missing else ""))
    return None


# The trusted allocation of an automatic array whose element is a structure (decision 0064 items 3, 6 and 17): `alloc_arr_<E>(n)` and its zero fill
# `zero_arr_<E>(r, n)`.  The element's layout is not in the name, so the clauses are read: the SLOT of element `k` is `loc(block_of(r), k)`; the length
# facts are ONE quantifier over `[0, n)` with that slot as its trigger whose consequent is what `struct_wf_lens_problem` accepts of a structure at `slot`
# (`len(member(<chain>, j)) == 1` for each member block, a nested structure's own members, the slot facts `A != B` of decision 0043 item 4); each LEAF (a
# member block with no member of its own) has, as the leaf receiver `loc(<chain>, 0)` of the canonical chain rooted at the slot, three quantifiers over
# `[0, n)` with that receiver as trigger (the value permission, the flag permission, `!flag`), each (receiver, field) once.  A leaf with an array member
# (the second binder) and a count other than 1 are Part E's: the rule refuses them (`struct_wf_lens_problem` gets no counts).
AGG_QUANT_RE = re.compile(r"^forall(?P<k>[A-Za-z_$][\w$']*):Int::\{(?P<trigger>[^{}]*)\}(?P<lo>[\w$']+)<=(?P=k)&&(?P=k)<(?P<hi>[\w$']+)==>(?P<cons>.+)$")
AGG_SLOT = "loc(block_of(r),k)"
AGG_ROOT_FACTS = norm_viper("((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)")
AGG_LIVE_FACTS = norm_viper("(lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)")
AGG_ZERO_ROOT_FACTS = norm_viper("((1 <= n) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)")
# a leaf that is an ARRAY member of the element (decision 0064 items 3 and 6, Part E slice 3c: `struct W { int a[4]; int n; } v[2]`): its rows have a second bound variable `j` over
# `0 <= j < M` (a literal), the trigger is `loc(member(<slot chain>, a), j)`, and the length facts state `len(member(slot, a)) == M` (`struct_wf_lens_problem` with the counts)
AGG_QUANT2_RE = re.compile(r"^forallk:Int,j:Int::\{(?P<trigger>[^{}]*)\}0<=k&&k<n&&0<=j&&j<(?P<m>[0-9]+)==>(?P<cons>.+)$")
# a leaf that is a MATRIX member of the element (decision 0064 item 13, "Three dimensions", shape (ii): `struct W { int a; int m[2][3]; } v[2]`, `v[i].m[j][l]`): its rows have three bound variables
# `k, j, l` over `0 <= k < n`, `0 <= j < R` and `0 <= l < C` (literals), the trigger is `loc(member(loc(member(<slot>, m), j), 0), l)` with `m` the member's own index (a MATRIX AS A DIRECT MEMBER
# of the element only), and the length facts state `len(member(slot, m)) == R` and, as one nested quantifier over the member's rows, `len(member(loc(member(slot, m), k1), 0)) == C`
# (`AGG_NESTED_LENS_RE`; matched on the clause's whitespace-free RAW text with its exact parentheses, since `norm_viper` drops the grouping that tells which conjuncts the nested quantifier holds
# and what its antecedent is: `(0 <= k1) && ((k1 < 2) ==> F)` would read as the real fact)
AGG_QUANT3_RE = re.compile(r"^forallk:Int,j:Int,l:Int::\{(?P<trigger>[^{}]*)\}0<=k&&k<n&&0<=j&&j<(?P<r>[0-9]+)&&0<=l&&l<(?P<c>[0-9]+)==>(?P<cons>.+)$")
AGG_MATRIX_TRIGGER_RE = re.compile(rf"^loc\(member\(loc\(member\(loc\(block_of\(r\),k\),(?P<m>{_STRUCT_INDEX})\),j\),0\),l\)$")
AGG_LENS_HEAD = "forallk:Int::{loc(block_of(r),k)}((0<=k)&&(k<n))==>"
AGG_NESTED_LENS_RE = re.compile(rf"^\{{loc\(member\(loc\(block_of\(r\),k\),(?P<m>{_STRUCT_INDEX})\),#1\)\}}\(\(0<=#1\)&&\(#1<(?P<r>[0-9]+)\)\)==>"
                                rf"\(len\(member\(loc\(member\(loc\(block_of\(r\),k\),(?P=m)\),#1\),0\)\)==(?P<c>[0-9]+)\)$")
_AGG_ACC_RE = re.compile(r"^acc\((?P<cell>.+)\.(?P<f>[vd])_(?P<t>[\w$']+)\)$")
_AGG_NOT_FLAG_RE = re.compile(r"^!(?P<cell>.+)\.d_(?P<t>[\w$']+)$")
_AGG_FLAG_RE = re.compile(r"^(?P<cell>.+)\.d_(?P<t>[\w$']+)$")
_AGG_ZERO_RE = re.compile(r"^(?P<cell>.+)\.v_(?P<t>[\w$']+)==(?P<z>.+)$")


def agg_row_exact(chain: tuple[int, ...], role: tuple[str, str], arr_m: int | None, mat_c: int | None, zero: str) -> str:
    """The whitespace-free text of the quantified row of an allocation or zero fill over the leaf `chain` as the lowering writes it (audit round A2, finding 5: the rows are compared by their
    grouping too): one, two or three bound variables, the antecedent's ranges nested to the left, the trigger the leaf's receiver, the consequent by `role`."""
    slot = "loc(block_of(r), k)"
    t = role[1]
    if mat_c is not None:
        trig = f"loc(member(loc(member({slot}, {chain[0]}), j), 0), l)"
        head = "forall k: Int, j: Int, l: Int"
        ante = f"((((0 <= k) && (k < n)) && ((0 <= j) && (j < {arr_m}))) && ((0 <= l) && (l < {mat_c})))"
    elif arr_m is not None:
        trig = f"loc(member({_chain_cell(chain[:-1], slot)}, {chain[-1]}), j)"
        head = "forall k: Int, j: Int"
        ante = f"(((0 <= k) && (k < n)) && ((0 <= j) && (j < {arr_m})))"
    else:
        trig = _chain_cell(chain, slot)
        head = "forall k: Int"
        ante = "((0 <= k) && (k < n))"
    body = {"acc_v": f"acc({trig}.v_{t})", "acc_d": f"acc({trig}.d_{t})", "not_d": f"(!{trig}.d_{t})", "zero": f"({trig}.v_{t} == {zero})", "flag": f"{trig}.d_{t}"}[role[0]]
    return _exact(f"{head} :: {{ {trig} }} {ante} ==> {body}")


def agg_lens_nested_parts(raw: str) -> tuple[list[str], dict[int, tuple[int, int]], str | None]:
    """The length facts of an allocation `alloc_arr_<E>` that holds a nested quantifier (`raw`: the clause after `ensures`, with its own parentheses): (the other conjuncts as `struct_wf_lens_problem`
    reads them, {matrix member: (R, C)} of the nested quantifiers, why not).  The head is exactly `forall k :: { loc(block_of(r), k) } 0 <= k && k < n ==>`; every conjunct that starts with a quantifier is one
    nested quantifier over a member's rows (`AGG_NESTED_LENS_RE`, its binder any name that is neither `k` nor a formal), each member once."""
    s = re.sub(r"\s+", "", raw)
    if not s.startswith(AGG_LENS_HEAD):
        return [], {}, "the length facts do not begin `forall k :: { loc(block_of(r), k) } (0 <= k && k < n) ==>`"
    try:
        parts = _flatten_and(s[len(AGG_LENS_HEAD):])
    except ValueError:
        return [], {}, "the length facts are not a parenthesized conjunction"
    plain: list[str] = []
    nested: dict[int, tuple[int, int]] = {}
    for part in parts:
        q = _strip_wrap(part)
        if not q.startswith("forall"):
            plain.append(norm_viper(q))
            continue
        hm = re.match(rf"^forall(?P<b>{IDENT}):Int::(?P<rest>.*)$", q)
        if hm is None or hm.group("b") in _ROW_FORMALS or hm.group("b") == "k":
            return [], {}, f"`{q}` is not a nested quantifier over a member's rows with a bound variable that is neither `k` nor a formal"
        b = hm.group("b")
        rest = re.sub(IDENT, lambda mm: "#1" if mm.group(0) == b else mm.group(0), hm.group("rest"))
        nm = AGG_NESTED_LENS_RE.match(rest)
        if nm is None:
            return [], {}, (f"`{q}` is not `forall j :: {{ loc(member(slot, m), j) }} 0 <= j && j < R ==> len(member(loc(member(slot, m), j), 0)) == C` "
                            "over a matrix member of the element (decision 0064 item 13)")
        key = int(nm.group("m"))
        if key in nested:
            return [], {}, f"the nested length facts of the member {key} twice"
        nested[key] = (int(nm.group("r")), int(nm.group("c")))
    return plain, nested, None


def aggregate_array_problem(src: Source, d: Decl, alloc: bool, field_types: dict[str, str]) -> tuple[str | None, dict[tuple[int, ...], str]]:
    """(why the trusted method `d` (an `alloc_arr_<E>` when `alloc`, else a `zero_arr_<E>`) is not the allocation or zero fill of an array of
    structures, or None; the leaves it states: chain -> field suffix)."""
    none: dict[tuple[int, ...], str] = {}
    if d.has_body:
        return "it has a body (a trusted method is bodyless)", none
    lines = [(n, src.code[n - 1]) for n in range(d.line, d.end_line + 1) if src.code[n - 1].strip()]
    header = " ".join(lines[0][1].split())
    want_header = f"method {d.name}(n: Int) returns (r: Ref)" if alloc else f"method {d.name}(r: Ref, n: Int)"
    if header != want_header:
        return f"its header is not `{want_header}`", none
    if " ".join(lines[-1][1].split()) != "decreases _":
        return "it does not end with `decreases _`", none
    clauses: list[tuple[str, str]] = []
    raws: list[str] = []
    for _n, code in lines[1:-1]:
        c = _clause_split(code)
        if c is None:
            return f"a line that is not a `requires` or `ensures` clause: `{' '.join(code.split())}`", none
        clauses.append(c)
        raws.append(re.match(r"^\s*(?:requires|ensures)\s+(.*)$", code).group(1))
    seen: dict[str, int] = {}

    def once(what: str) -> str | None:
        seen[what] = seen.get(what, 0) + 1
        return f"{what} twice" if seen[what] > 1 else None

    lens_parts: list[str] | None = None
    nested_lens: dict[int, tuple[int, int]] = {}  # matrix member -> (R, C) of the nested length facts
    roles: dict[tuple[tuple[int, ...], str], dict[str, str]] = {}  # (chain, role) -> field suffix, one entry per quantified row
    for (kw, text), raw in zip(clauses, raws):
        if kw == "requires" and alloc:
            if text not in ("1<=n", "n>=1"):
                return f"the `requires {text}` is not `1 <= n`", none
            if (why := once("`requires 1 <= n`")) is not None:
                return why, none
            continue
        if text == (AGG_ROOT_FACTS if alloc else AGG_ZERO_ROOT_FACTS) and kw == ("ensures" if alloc else "requires"):
            if (why := once("the root facts")) is not None:
                return why, none
            continue
        if alloc and kw == "ensures" and text == AGG_LIVE_FACTS:
            if (why := once("the liveness token")) is not None:
                return why, none
            continue
        m = AGG_QUANT_RE.match(text)
        arr_m: int | None = None
        mat_c: int | None = None
        if m is None and (m3 := AGG_QUANT3_RE.match(text)) is not None:
            # a matrix member of the element (decision 0064 item 13, three dimensions, shape (ii)): three bound variables, the member's own R and C
            trigger, cons = m3.group("trigger"), m3.group("cons")
            arr_m, mat_c = int(m3.group("r")), int(m3.group("c"))
            tm3 = AGG_MATRIX_TRIGGER_RE.fullmatch(trigger)
            if tm3 is None or arr_m < 1 or mat_c < 1:
                return (f"`{kw} {text}`: the trigger of a three-binder row is not `loc(member(loc(member(<slot>, m), j), 0), l)` of a matrix member `m` of the element with `0 <= j < R` and "
                        "`0 <= l < C`, R and C literals (decision 0064 item 13, three dimensions)"), none
            chain = (int(tm3.group("m")),)
        elif m is None:
            m2 = AGG_QUANT2_RE.match(text)
            if m2 is None:
                return f"`{kw} {text}` is not one of the clauses of decision 0064 items 3 and 6", none
            trigger, cons = m2.group("trigger"), m2.group("cons")
            tm = re.fullmatch(r"loc\((?P<blk>member\(.*\)),j\)", trigger)
            chain = parse_struct_member(tm.group("blk"), AGG_SLOT) if tm is not None else None
            arr_m = int(m2.group("m"))
            if not chain or arr_m < 1:
                return (f"`{kw} {text}`: the trigger of a two-binder row is not `loc(member(<chain>, a), j)` of the canonical chain rooted at the slot with `0 <= j < M`, M a "
                        "literal (decision 0064 items 3 and 17)"), none
        else:
            if m.group("k") != "k" or m.group("lo") != "0" or m.group("hi") != "n":
                return f"`{kw} {text}`: a quantified clause is over `0 <= k && k < n` with the binder `k`", none
            trigger, cons = m.group("trigger"), m.group("cons")
            if trigger == AGG_SLOT:
                if not (alloc and kw == "ensures"):
                    return "the length facts stand in the `ensures` of an allocation only", none
                if (why := once("the length facts")) is not None:
                    return why, none
                if "forall" in cons:
                    lens_parts, nested_lens, why = agg_lens_nested_parts(raw)
                    if why is not None:
                        return f"the length facts: {why}", none
                else:
                    if not one_top_implication(raw):
                        return f"the length facts `{' '.join(raw.split())}` are not `0 <= k && k < n ==> <facts>` with the implication at the top (audit round L3, finding 4: a regrouped row has the same tokens)", none
                    lens_parts = cons.split("&&")
                continue
            chain = parse_struct_chain(trigger, AGG_SLOT)
            if not chain:
                return (f"`{kw} {text}`: the trigger is not the slot `loc(block_of(r), k)` (the length facts) or a leaf receiver `loc(<chain>, 0)` "
                        "of the canonical chain rooted at the slot (decision 0064 item 17)"), none
        role = None
        cm = _AGG_ACC_RE.match(cons)
        if cm is not None and cm.group("cell") == trigger:
            role = ("acc_" + cm.group("f"), cm.group("t"))
        elif (cm := _AGG_NOT_FLAG_RE.match(cons)) is not None and cm.group("cell") == trigger and alloc and kw == "ensures":
            role = ("not_d", cm.group("t"))
        elif (cm := _AGG_FLAG_RE.match(cons)) is not None and cm.group("cell") == trigger and not alloc and kw == "ensures":
            role = ("flag", cm.group("t"))
        elif (cm := _AGG_ZERO_RE.match(cons)) is not None and cm.group("cell") == trigger and not alloc and kw == "ensures":
            zero = ZERO_LITERAL.get(field_types.get(f"v_{cm.group('t')}", ""), "?")
            if cm.group("z") != zero:
                return f"`{kw} {text}`: the zero literal of the field `v_{cm.group('t')}` is `{zero}`", none
            role = ("zero", cm.group("t"))
        if role is None:
            return f"`{kw} {text}`: the consequent is not one of the leaf's rows (`acc` of the value or the flag, `!flag`, the zero or the flag set) of the receiver", none
        if _exact(raw) != agg_row_exact(chain, role, arr_m, mat_c, ZERO_LITERAL.get(field_types.get(f"v_{role[1]}", ""), "?")):
            return f"`{kw} {' '.join(raw.split())}` is not the row the lowering writes for the leaf {chain} (its grouping is compared: audit round A2, finding 5)", none
        key = (chain, f"{kw} {role[0]}")
        if key in roles:
            return f"the leaf {chain}: `{kw} {role[0]}` twice (each (receiver, field) is given once)", none
        roles[key] = {"t": role[1], "m": arr_m, "c": mat_c}
    if alloc:
        if not {"`requires 1 <= n`", "the root facts", "the liveness token", "the length facts"} <= set(seen):
            return "a clause is missing (`requires 1 <= n`, the root facts, the length facts or the liveness token)", none
        assert lens_parts is not None
        counts = {chain: row["m"] for (chain, _role), row in roles.items() if row["m"] is not None}
        if (why := struct_wf_lens_problem(lens_parts, AGG_SLOT, counts or None)) is not None:
            return f"the length facts: {why}", none
        # the nested length facts are exactly those of the matrix leaves: each matrix member `m` states its rows' length C once, and the R and C are the leaf's own
        matrix_leaves = {chain[0]: (row["m"], row["c"]) for (chain, _role), row in roles.items() if row["c"] is not None}
        # an element with several matrix members (real text: the audit's `a_init` {n, m1[2][3], m2[2][3]} and `c_inv_wmat_3` {m1[2][3], k, m2[3][2]}): each matrix member is a leaf of its own
        # (its rows at ITS member index with ITS counts, `roles` and the leaf key are per member), and the nested length facts must equal, member by member, the leaves the rows state
        if nested_lens != matrix_leaves:
            return (f"the nested length facts {sorted(nested_lens.items())} (member: (R, C)) are not the matrix leaves' {sorted(matrix_leaves.items())} "
                    "(decision 0064 item 13: each matrix member states its rows' length once, with the counts of its own rows)"), none
        members = {parse_struct_member(m.group("m"), AGG_SLOT) for p in lens_parts if (m := re.fullmatch(r"len\((?P<m>.*)\)==[0-9]+", p))}
        members.discard(None)
        want_leaves = {key for key in members if not any(o[:-1] == key and o != key for o in members)}
        need = ("ensures acc_v", "ensures acc_d", "ensures not_d")
    else:
        if "the root facts" not in seen:
            return "the `requires` of the root facts is missing", none
        want_leaves = {chain for chain, _role in roles}
        need = ("requires acc_v", "requires acc_d", "ensures acc_v", "ensures acc_d", "ensures zero", "ensures flag")
    have = {chain for chain, _role in roles}
    if have != want_leaves or not have:
        return (f"the leaves {sorted(have)} of its quantified clauses are not the leaves {sorted(want_leaves)} of the element's members"
                if alloc else "it states no leaf"), none
    leaves: dict[tuple[int, ...], str] = {}
    for chain in sorted(have):
        suffixes = set()
        for role in need:
            row = roles.get((chain, role))
            if row is None:
                return f"the leaf {chain} lacks its `{role}` row", none
            suffixes.add(row["t"])
        if len({role for (c, role) in roles if c == chain} - set(need)):
            return f"the leaf {chain} has a row that is not one of `{', '.join(need)}`", none
        if len(suffixes) != 1:
            return f"the leaf {chain}: its rows are over more than one field suffix", none
        (t,) = suffixes
        if f"v_{t}" not in field_types or f"d_{t}" not in field_types:
            return f"the field suffix `{t}` is not declared (`field v_{t}` and `field d_{t}`)", none
        counts_of = {(roles[(chain, role)]["m"], roles[(chain, role)]["c"]) for role in need}
        if len(counts_of) != 1:
            return f"the leaf {chain}: its rows do not all have the same bound variables and the same counts", none
        ((arr_count, mat_count),) = counts_of
        if arr_count is None:
            leaves[chain] = t
        elif mat_count is not None:
            # a matrix leaf: the key of its two index steps as `index_leaf_key` reads a three-binder row's steps: (member, R), then (0, C)
            leaves[((chain[0], arr_count), (0, mat_count))] = t
        else:
            # an array leaf: the key of the leaf path as `index_leaf_key` reads a row's steps: (member, 0) for a structure step, (member, M) for the array's index step
            leaves[tuple((c, 0) for c in chain[:-1]) + ((chain[-1], arr_count),)] = t
    return None, leaves


def array_field_types(src: Source) -> dict[str, str]:
    field_types: dict[str, str] = {}
    for line in src.code:
        m = re.match(r"^\s*field\s+(?P<name>[vd]_[A-Za-z0-9_$']+)\s*:\s*(?P<type>[A-Za-z]+)\s*$", line)
        if m:
            field_types[m.group("name")] = m.group("type")
    return field_types


def is_pinned_array_copy(src: Source, d: Decl) -> bool:
    """Whether `d` is a `copy_arr_<t>` with exactly the pinned clause set: the exemptions of the trusted copy from the global facts and from the ghost-amount
    bounds are granted by the clauses, not by the name (a method that only carries the prefix is an ordinary method with those rules, and is refused as a copy)."""
    return (d.kind == "method" and d.name.startswith(ARR_COPY_PREFIX)
            and array_allocation_problem(src, d, array_field_types(src)) is None)


def lint_array_allocations(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0059 items 3 and 12: `alloc_arr_<t>` and `zero_arr_<t>` are trusted (the tag rule), so each has exactly the
    contract the record states, beside `alloc_<t>`'s `len == 1` rule (a different postcondition would be an unsound assumption)."""
    field_types = array_field_types(src)
    for d in decls:
        if d.kind != "method" or not d.name.startswith((ARR_ALLOC_PREFIX, ARR_ZERO_PREFIX, ARR_COPY_PREFIX)):
            continue
        why = array_allocation_problem(src, d, field_types)
        if why is None and d.name.startswith(ARR_ZERO_PREFIX) and any("member(" in src.code[n - 1] for n in range(d.line, d.end_line + 1)):
            # decision 0064 item 6: the zero fill of an element structure takes and gives the leaves its allocation gives
            alloc = next((a for a in decls if a.kind == "method" and a.name == ARR_ALLOC_PREFIX + d.name[len(ARR_ZERO_PREFIX):]), None)
            if alloc is not None and (alloc_why := aggregate_array_problem(src, alloc, True, field_types))[0] is None:
                if aggregate_array_problem(src, d, False, field_types)[1] != alloc_why[1]:
                    why = f"(an element that is a structure, decision 0064 items 3 and 6) its leaves are not the leaves of `{alloc.name}` (line {alloc.line})"
        if why is not None:
            if d.name.startswith(ARR_COPY_PREFIX):
                add(d.line, f"`method {d.name}` is not the trusted array copy of decision 0063 item 13: {why}")
                continue
            what = "trusted array allocation" if d.name.startswith(ARR_ALLOC_PREFIX) else "trusted zero fill"
            add(d.line, f"`method {d.name}` is not the {what} of decision 0059 item 3: {why}")


# Decision 0064 item 6 (audit round 2, issue 7): every way out of the scope of an array of structures exhales exactly what its allocation gave.  In a method
# with `X := alloc_arr_<E>(N)` (N a literal) of an aggregate element, each run of consecutive `exhale forall` rows over `block_of(X)` is the allocation's set of
# (receiver, field) rows over `0 <= k && k < N` (each leaf's value and flag permission, each once), and is directly preceded (a `perm(lvloc(block_of(X)).lv) ==
# write` assert may stand between) by a run of marked `assert forall` rows of the same set (the lifetime rows); a method that allocates and has no such exit
# and no `assert false` (a path that never leaves) is refused.  A row over another variable is the older rules'.
ALLOC_ARR_CALL_RE = re.compile(rf"^\s*(?P<v>{IDENT})\s*:=\s*(?P<alloc>alloc_arr_[A-Za-z0-9_$']+)\s*\((?P<n>[^()]*)\)\s*$")
LIVE_EXHALE_RE = re.compile(rf"^\s*exhale\s+acc\(lvloc\(block_of\((?P<v>{IDENT})\)\)\.lv\)\s*$")
END_LABEL_RE = re.compile(r"^\s*label\s+l_end\s*$")
GOTO_END_RE = re.compile(r"^\s*goto\s+l_end\s*$")
LIVE_WRITE_RE = re.compile(rf"^\s*assert\s+perm\(lvloc\(block_of\((?P<v>{IDENT})\)\)\.lv\)\s*==\s*write\b")


def _aggregate_leaf_rows(src: Source, d: Decl) -> list[tuple[int, str, str, tuple[int, ...], str, str, str]]:
    """(line, `assert` or `exhale`, X, leaf chain, field, lo, hi) of the unguarded quantified permission rows over a leaf of the elements of X in `d`."""
    rows = []
    for n in range(d.line, d.end_line + 1):
        m = QUANT_STMT_RE.match(src.code[n - 1])
        if m is None or m.group("kw") not in ("assert", "exhale"):
            continue
        guard, body = split_guard(m.group("rest"))
        ir = parse_index_row(body) if body is not None and guard is None else None
        if ir is not None and len(ir.binders) >= 2:
            # a row with a bound variable per index step (an array of rows, decision 0064 item 17): the leaf key is its steps with their counts
            acc_i = index_acc(ir)
            if acc_i is not None and acc_i[1] is None and not ir.extras:
                rows.append((n, m.group("kw"), ir.x, index_leaf_key(ir), acc_i[0], ir.ranges[0][0], ir.ranges[0][1]))
            continue
        q = parse_leaf_row(body) if body is not None and guard is None else None
        if q is None or q[2]:
            continue
        acc = _row_acc(q)
        xm = BLOCK_BASE_RE.match(_squash(q[1]))
        chain = parse_struct_chain(q[6], f"loc({_squash(q[1])},{q[0]})")
        if acc is None or acc[1] is not None or xm is None or not chain:
            continue
        rows.append((n, m.group("kw"), xm.group(1), chain, acc[0], q[4], q[5]))
    return rows


def lint_scope_exits(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0064 item 6 (the lint half of `Every way out exhales exactly what the allocation gave`): see the comment above."""
    field_types = array_field_types(src)
    by_name = {d.name: d for d in decls if d.kind == "method"}
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        allocs: dict[str, tuple[int, int | None, set[tuple[tuple[int, ...], str]]]] = {}
        for n in range(d.line, d.end_line + 1):
            m = ALLOC_ARR_CALL_RE.match(src.code[n - 1])
            ad = by_name.get(m.group("alloc")) if m else None
            if m is None or ad is None or not any("member(" in src.code[k - 1] for k in range(ad.line, ad.end_line + 1)):
                continue
            if ad.name.startswith((ROW_ALLOC_PREFIX, MAT_ALLOC_PREFIX)):
                why, leaves = row_array_problem(src, ad, True, field_types)  # an array of rows: the leaf key is its bounds (decision 0064 item 6, Part E)
            else:
                why, leaves = aggregate_array_problem(src, ad, True, field_types)
            if why is not None:
                continue  # `lint_array_allocations` reports it
            want = {(chain, f"{kind}_{t}") for chain, t in leaves.items() for kind in "vd"}
            count = int(m.group("n")) if re.fullmatch(r"[0-9]+", m.group("n").strip()) else None
            allocs[m.group("v")] = (n, count, want)
        if not allocs:
            continue
        rows = [r for r in _aggregate_leaf_rows(src, d) if r[2] in allocs]
        # runs of consecutive rows of one kind over one array
        runs: list[list[tuple[int, str, str, tuple[int, ...], str, str, str]]] = []
        for r in rows:
            if runs and runs[-1][-1][1] == r[1] and runs[-1][-1][2] == r[2] \
                    and all(not src.code[k - 1].strip() for k in range(runs[-1][-1][0] + 1, r[0])):
                runs[-1].append(r)
            else:
                runs.append([r])
        exits: dict[str, int] = {}
        lifetime: set[int] = set()  # the first line of each marked run that stands directly before an exit's exhales (the loops' back-edge rows are others)
        for run in runs:
            if run[0][1] != "exhale":
                continue
            prev = run[0][0] - 1
            while prev >= d.line and not src.code[prev - 1].strip():
                prev -= 1
            lm = LIVE_WRITE_RE.match(src.code[prev - 1]) if prev >= d.line else None
            if lm is not None and lm.group("v") == run[0][2]:
                prev -= 1
                while prev >= d.line and not src.code[prev - 1].strip():
                    prev -= 1
            for rr in runs:
                if rr[-1][0] == prev and rr[0][1] == "assert" and rr[0][2] == run[0][2]:
                    lifetime.add(rr[0][0])
        for i, run in enumerate(runs):
            kind, x = run[0][1], run[0][2]
            at, count, want = allocs[x]
            if kind == "assert" and run[0][0] not in lifetime:
                continue
            got = [(r[3], r[4]) for r in run]
            what = "the scope exit's `exhale`s" if kind == "exhale" else "the lifetime rows before a scope exit"
            if len(set(got)) != len(got):
                add(run[0][0], f"{what} over `{x}` give a (receiver, field) row twice (decision 0064 item 6)")
            elif set(got) != want:
                missing = sorted(want - set(got), key=str)
                extra = sorted(set(got) - want, key=str)
                add(run[0][0], f"{what} over `{x}` are not the rows of its allocation (line {at}): "
                    + (f"missing {missing[0]}" if missing else f"unexpected {extra[0]}") + " (decision 0064 item 6: every way out exhales exactly what the allocation gave)")
            bad = [r for r in run if r[5] != "0" or (count is not None and r[6] != str(count))]
            if bad:
                add(bad[0][0], f"{what} over `{x}` range over `{bad[0][5]} <= k && k < {bad[0][6]}`, not the allocation's `0 <= k && k < {count}` (line {at}; decision 0064 item 6)")
            if kind != "exhale":
                continue
            exits[x] = exits.get(x, 0) + 1
            prev = run[0][0] - 1
            while prev >= d.line and not src.code[prev - 1].strip():
                prev -= 1
            lm = LIVE_WRITE_RE.match(src.code[prev - 1]) if prev >= d.line else None
            if lm is not None and lm.group("v") == x:
                prev -= 1
                while prev >= d.line and not src.code[prev - 1].strip():
                    prev -= 1
            marked = next((r for r in rows if r[0] == prev), None)
            if marked is None or marked[1] != "assert" or marked[2] != x:
                add(run[0][0], f"the scope exit's `exhale`s over `{x}` are not directly preceded by its lifetime rows (marked `assert`s over the same rows, decision 0064 item 6)")
            else:
                chain_run = next((rr for rr in runs if rr[-1][0] == prev), None)
                if chain_run is None or {(r[3], r[4]) for r in chain_run} != set(got):
                    add(run[0][0], f"the lifetime rows before the exhale over `{x}` are not the same (receiver, field) rows as the exhale's (decision 0064 item 6)")
        # the audit's b01x: every `exhale forall` of the exits blanked.  A method with a missing-return `assert false` is no help: the liveness cell is
        # exhaled at each exit after the rows, so each `exhale acc(lvloc(block_of(v)).lv)` must stand directly after the whole run of its exhales
        run_ends = {run[-1][0]: run[0][2] for run in runs if run[0][1] == "exhale"}
        lv_exits: dict[str, int] = {}
        for n in range(d.line, d.end_line + 1):
            lm = LIVE_EXHALE_RE.match(src.code[n - 1])
            if lm is None or lm.group("v") not in allocs:
                continue
            x = lm.group("v")
            lv_exits[x] = lv_exits.get(x, 0) + 1
            prev = n - 1
            while prev >= d.line and not src.code[prev - 1].strip():
                prev -= 1
            if run_ends.get(prev) != x:
                add(n, f"the exit's `exhale` of the liveness cell of `{x}` is not directly preceded by the exhales of its rows (decision 0064 item 6: every way out exhales "
                       "exactly what the allocation gave)")
        end_label = next((n for n in range(d.end_line, d.line - 1, -1) if END_LABEL_RE.match(src.code[n - 1])), None)
        for x, (at, _count, _want) in allocs.items():
            if end_label is None:
                # a hand-written method (no `label l_end`): a path that never leaves has an `assert false` and no exit
                never = any("assert false" in src.code[k - 1] for k in range(d.line, d.end_line + 1))
                if exits.get(x, 0) == 0 and lv_exits.get(x, 0) == 0 and not never:
                    add(at, f"the array `{x}` allocated here is never exhaled at a scope exit (decision 0064 item 6: every way out exhales exactly what the allocation gave)")
                continue
            # an emitted method (audit round C1, finding 6): the missing-return `assert false` that ends every method with a result hides nothing.  Walking
            # from the allocation, the liveness cell's exhale (the last line of an exit) stands between the allocation, or the previous `goto l_end`, and
            # each `goto l_end`, and before the `label l_end` that ends the method; a path that leaves without it is refused.  An array of an inner block
            # has its exit at the block's end, which stands before a later `goto l_end` outside the block.
            have = False
            seen_goto = False
            for n in range(at + 1, end_label + 1):
                lm = LIVE_EXHALE_RE.match(src.code[n - 1])
                if lm is not None and lm.group("v") == x:
                    have = True
                    continue
                is_goto = GOTO_END_RE.match(src.code[n - 1]) is not None
                if not is_goto and n != end_label:
                    continue
                if n == end_label:
                    # after a `goto l_end` the missing-return `assert false` that ends a method with a result needs no exit of its own (the paths ended at
                    # the gotos); with no `goto l_end` at all the end is the only way out
                    prev = n - 1
                    while prev > at and not src.code[prev - 1].strip():
                        prev -= 1
                    if seen_goto and src.code[prev - 1].strip() == "assert false":
                        continue
                if not have:
                    where = "this `goto l_end`" if is_goto else "the end of the method"
                    add(n, f"the array `{x}` allocated at line {at} is not exhaled before {where}: the exit's exhale of its liveness cell is missing "
                           "(decision 0064 item 6: every way out exhales exactly what the allocation gave)")
                have = False
                seen_goto = seen_goto or is_goto


# Decision 0064 item 7: the length facts a range atom over structures states are tied to the leaves its permission rows name.  In a method's `requires` or
# `ensures`, the rows over one range of one pointer (the same clause kind, block and bounds): a row over a leaf receiver `loc(member(...), 0)` needs the
# length-facts row of that range to state the member block of the leaf and of every nested structure member above it, and a leaf with no length-facts row at
# all is refused (a permission row over a member block of unknown length is not a well-formed atom).
def lint_range_length_facts(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    for d in decls:
        if d.kind != "method" or d.name.startswith((ARR_ALLOC_PREFIX, ARR_ZERO_PREFIX, ARR_COPY_PREFIX, ALLOC_PREFIX)) or d.name == PROGRAM_START:
            continue
        lens: dict[tuple[str, str, str, str], tuple[int, set[tuple[int, ...]]]] = {}
        leaves: dict[tuple[str, str, str, str], list[tuple[int, tuple[int, ...]]]] = {}
        for n in range(d.line, (d.body_line or d.end_line + 1)):
            m = QUANT_STMT_RE.match(src.code[n - 1])
            if m is None or m.group("kw") not in ("requires", "ensures"):
                continue
            guard, body = split_guard(m.group("rest"))
            if body is None:
                continue
            q = parse_range_quantifier_full(body)
            if q is not None:
                cs = _squash(q[3])
                if not q[2] and "len(member(" in cs:
                    keys, why = range_lens_members(cs, f"loc({_squash(q[1])},{q[0]})", scalar_arrays=True, nested_out={})
                    if why is None and keys is not None:
                        xm = BLOCK_BASE_RE.match(_squash(q[1]))
                        lens[(m.group("kw"), xm.group(1) if xm else "", q[4], q[5])] = (n, set(keys))
                continue
            q = parse_leaf_row(body)
            if q is None:
                continue
            chain = parse_struct_chain(q[6], f"loc({_squash(q[1])},{q[0]})")
            xm = BLOCK_BASE_RE.match(_squash(q[1]))
            if chain and xm:
                leaves.setdefault((m.group("kw"), xm.group(1), q[4], q[5]), []).append((n, chain))
        for key, rows in leaves.items():
            have = lens.get(key)
            if have is None:
                add(rows[0][0], f"the rows over the leaves of the elements of `{key[1]}` in this `{key[0]}` have no length-facts row over the same range "
                                "(decision 0064 item 7: `len(member(<chain>, j)) == 1` for each member block of the element)")
                continue
            for line, chain in rows:
                need = [chain[:i] for i in range(1, len(chain) + 1)]
                missing = [c for c in need if c not in have[1]]
                if missing:
                    add(line, f"the length facts (line {have[0]}) of `{key[1]}` do not state the member block {missing[0]} of this leaf {chain} (decision 0064 item 7)")
                    break


ARR_COPY_CALL_RE = re.compile(rf"^\s*(?P<name>copy_arr_[A-Za-z0-9_$']+)\s*\((?P<args>.*)\)\s*$")


def array_copy_call_problem(src: Source, d: Decl, n: int, t: str, args: list[str]) -> str | None:
    """Decision 0063 item 13: a call `copy_arr_<t>(D, S, N, RD)` is preceded, in its method, by an explicit row for every `requires` of the trusted copy, so
    that no omitted row can let Silicon prove a copy it did not check: `RD` is a local assigned the minimum of the value and the flag permission of the
    source's first slot `S` (`(perm(S.v_t) < perm(S.d_t)) ? perm(S.v_t) : perm(S.d_t)`, the amount the caller holds), `assert none < RD`, the source's
    value and flag permissions at `RD` and its flags over `[0, N)` and the destination's value and flag permissions over `[0, N)` (marked `forall` rows
    over `block_of(S)` and `block_of(D)`), and, immediately before the call, `assert block_of(D) != block_of(S)` (the `internal` row).  The call is
    alone or the only statement of an `if (D != S) {` block (the guard of a copy that may be a self-copy)."""
    if len(args) != 4 or not all(re.fullmatch(r"[A-Za-z_$][\w$']*", a) for a in (args[0], args[1], args[3])) or not re.fullmatch(r"[1-9][0-9]*", args[2]):
        return "its arguments are not three variables and a literal count"
    dst, s_, cnt, rd = args
    body = [(k, norm_viper(src.code[k - 1])) for k in range(d.body_line, n) if src.code[k - 1].strip()]
    texts = {c for _k, c in body}

    def q(blk: str, tail: str) -> str:
        return norm_viper(f"assert forall k: Int :: {{ loc(block_of({blk}), k) }} ((0 <= k) && (k < {cnt})) ==> {tail}")
    cs, cd = f"loc(block_of({s_}), k)", f"loc(block_of({dst}), k)"
    first = norm_viper(f"{rd} := (perm({s_}.v_{t}) < perm({s_}.d_{t})) ? perm({s_}.v_{t}) : perm({s_}.d_{t})")
    want = {
        "the amount `RD` as the minimum over the source's first slot": first,
        "`assert none < RD`": norm_viper(f"assert none < {rd}"),
        "the source's value permission at `RD`": q(s_, f"acc({cs}.v_{t}, {rd})"),
        "the source's flag permission at `RD`": q(s_, f"acc({cs}.d_{t}, {rd})"),
        "the source's flags": q(s_, f"{cs}.d_{t}"),
        "the destination's value permission": q(dst, f"acc({cd}.v_{t})"),
        "the destination's flag permission": q(dst, f"acc({cd}.d_{t})"),
    }
    for what, text in want.items():
        if text not in texts:
            return f"no row for {what} before the call"
    prev = [(k, c) for k, c in body if k < n]
    if not prev or prev[-1][1] != norm_viper(f"assert block_of({dst}) != block_of({s_})"):
        return f"the line before the call is not `assert block_of({dst}) != block_of({s_})` (the internal row)"
    if len(prev) >= 2 and prev[-2][1].startswith("if("):
        if prev[-2][1] != norm_viper(f"if ({dst} != {s_}) {{"):
            return f"the call's guard is not `if ({dst} != {s_}) {{`"
        nxt = [c for k, c in [(k, norm_viper(src.code[k - 1])) for k in range(n + 1, d.end_line + 1) if src.code[k - 1].strip()]][:1]
        if nxt != ["}"]:
            return "the guarded block holds more than the call"
    return None


def lint_array_copy_calls(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """The call sites of the trusted `copy_arr_<t>` (decision 0063 item 13; `array_copy_call_problem`)."""
    pinned = {d.name for d in decls if is_pinned_array_copy(src, d)}
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        for n in range(d.body_line, d.end_line + 1):
            m = ARR_COPY_CALL_RE.match(src.code[n - 1])
            if m is None or m.group("name") not in pinned:
                continue
            args = [a.strip() for a in m.group("args").split(",")]
            why = array_copy_call_problem(src, d, n, m.group("name")[len(ARR_COPY_PREFIX):], args)
            if why is not None:
                add(n, f"`{m.group('name')}` is called without its rows (decision 0063 item 13): {why}")


# ---------------------------------------------------------------------------
# Part E (decision 0064 items 3, 6, 13 and 17): arrays of arrays
# ---------------------------------------------------------------------------
# A matrix `T m[N][M]` is an array of N rows, a row an array object in its own block: element `i` is the slot `loc(B, i)`, its row the block `member(loc(B, i), 0)`, and the
# row's cell `j` is `loc(member(loc(B, i), 0), j)` (decision 0028 item 16).  A LEAF PATH runs through INDEX STEPS, and a quantifier over one has ONE BOUND VARIABLE per index step,
# in order of the steps, each over `0 <= b && b < <literal>` (the first over the range of the array's own slots); the receiver of a row is a chain of `loc(member(<ref>, <literal>), <bound
# variable or 0>)` steps from `loc(block_of(X), <the first bound variable>)` and is the row's trigger.  Two parts stand here: (1) the trusted allocation of an array of rows and its zero
# fill, pinned by their NAME, which spells the cell type and every bound (`alloc_arr_row_int_3`: n rows of `int[3]`; `alloc_arr_row_int_3_4`: n elements `int[3][4]`), so that the clause
# set is generated and compared, nothing in it is read from the clauses themselves; (2) the quantified rows over a leaf with two or three bound variables (`parse_index_row`), judged
# where `lint_quantified_rows` meets them (`index_row_problem`), and tied to the length facts of the blocks their inner binders index (`lint_index_length_facts`) and, over a local matrix,
# to its allocation (`lint_scope_exits`).  The lint admits nothing here that a one-binder rule refuses: a row with a second binder is a new shape, and every other shape of a row keeps its
# old rule.  Depth 4 (four bound variables) is refused: the record rejects it (item 2, M8).
ROW_ALLOC_PREFIX = "alloc_arr_row_"
ROW_ZERO_PREFIX = "zero_arr_row_"
# the trusted allocation of an array of MATRICES `T c[N][R][C]` (decision 0064 item 13, "Three dimensions"): `alloc_arr_mat_<t>_<R>_<C>` and `zero_arr_mat_<t>_<R>_<C>`; the name holds the cell type and
# BOTH inner bounds, and its clause set is the row allocation's of the same bounds except that its length facts are written NESTED (one `forall` over the slots whose body holds the matrix's length and,
# under a second `forall`, each row's length), as `struct_lens` writes a matrix member's
MAT_ALLOC_PREFIX = "alloc_arr_mat_"
MAT_ZERO_PREFIX = "zero_arr_mat_"
ROW_ARRAY_PREFIXES = (ROW_ALLOC_PREFIX, ROW_ZERO_PREFIX, MAT_ALLOC_PREFIX, MAT_ZERO_PREFIX)
MAX_INDEX_BINDERS = 3
_BINDER_LIST_RE = re.compile(rf"^\s*forall\s+(?P<bs>{IDENT}\s*:\s*Int(?:\s*,\s*{IDENT}\s*:\s*Int)*)\s*::")
_INDEX_STEP_RE = re.compile(rf"^loc\(member\((?P<inner>.*),(?P<lit>[0-9]+)\),(?P<idx>{IDENT}|0)\)$")
_INDEX_ROOT_RE = re.compile(rf"^loc\(block_of\((?P<x>{IDENT})\),(?P<idx>{IDENT})\)$")
_ROW_FORMALS = frozenset({"r", "n", "rd", "d", "s"})


def row_array_spelling(name: str, field_types: dict[str, str]) -> tuple[str, list[int]] | str:
    """(the cell suffix `t`, the bounds [b1, ...]) of `alloc_arr_row_<t>_<b1>[_<b2>]` or `zero_arr_row_...`, or why the name spells none.  The split of the trailing numbers into
    the cell suffix and the bounds is resolved against the declared fields (`v_<t>` and `d_<t>`); a name with no split, or more than one, is refused (never guessed)."""
    prefix = next(p for p in ROW_ARRAY_PREFIXES if name.startswith(p))
    tail = name[len(prefix):]
    tokens = tail.split("_")
    numeric = 0
    while numeric < len(tokens) - 1 and re.fullmatch(r"[1-9][0-9]*", tokens[len(tokens) - 1 - numeric]):
        numeric += 1
    if numeric == 0:
        return f"the name `{name}` spells no bound (`<prefix><cell suffix>_<bound>[_<bound>]`)"
    found: list[tuple[str, list[int]]] = []
    for k in range(1, numeric + 1):
        suffix = "_".join(tokens[:len(tokens) - k])
        if suffix and f"v_{suffix}" in field_types and f"d_{suffix}" in field_types:
            found.append((suffix, [int(x) for x in tokens[len(tokens) - k:]]))
    if not found:
        return f"the name `{name}` spells no declared cell suffix (`field v_<t>` and `field d_<t>`) before its bounds"
    if len(found) > 1:
        return f"the name `{name}` is ambiguous: it splits into a cell suffix and bounds in {len(found)} ways ({', '.join(f'`{s}`' for s, _b in found)})"
    suffix, bounds = found[0]
    if prefix in (MAT_ALLOC_PREFIX, MAT_ZERO_PREFIX) and len(bounds) != 2:
        return f"`{name}` spells {len(bounds)} inner bound{'s' if len(bounds) != 1 else ''}: an array of matrices has two (`<prefix><cell suffix>_<R>_<C>`, decision 0064 item 13)"
    if len(bounds) + 1 > MAX_INDEX_BINDERS:
        return f"`{name}` has {len(bounds) + 1} index steps: a leaf path of depth 4 or more is rejected (decision 0064 item 2, M8)"
    return suffix, bounds


def _row_places(bounds: list[int], b: list[str]) -> list[str]:
    places = [f"loc(block_of(r), {b[0]})"]
    for k in range(len(bounds)):
        places.append(f"loc(member({places[-1]}, 0), {b[k + 1]})")
    return places


def _row_quantifier(b: list[str], bounds: list[int], level: int, trigger: str, body: str) -> str:
    ranges = [f"((0 <= {b[0]}) && ({b[0]} < n))"] + [f"((0 <= {b[k]}) && ({b[k]} < {bounds[k - 1]}))" for k in range(1, level + 1)]
    antecedent = ranges[0]
    for r in ranges[1:]:
        antecedent = f"({antecedent} && {r})"  # the emitter's grouping: the ranges nest to the left, one pair per bound variable
    return f"forall {', '.join(f'{x}: Int' for x in b[:level + 1])} :: {{ {trigger} }} {antecedent} ==> {body}"


def row_array_clauses(alloc: bool, t: str, bounds: list[int], zero: str, nested: bool = False) -> list[tuple[str, str]]:
    """The (keyword, text) clauses of `alloc_arr_row_<t>_<bounds>` and of its zero fill (decision 0064 items 3 and 6, S48 (g), (m) and the `zero_arr` fixtures), over the canonical
    binders `#0`, `#1`, `#2`: the length fact of each row level over the binders above it, then per leaf of the element the value permission, the flag permission and `!flag` (the
    zero fill: its `requires` are the two permissions and its `ensures` the same two, the zero value and the flag set), each (receiver, field) once."""
    b = ["#0", "#1", "#2"]
    places = _row_places(bounds, b)
    leaf = places[-1]
    depth = len(bounds)
    out: list[tuple[str, str]] = []
    if alloc:
        out.append(("requires", "1 <= n"))
        out.append(("ensures", "((r != null) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)"))
        if nested:
            # the nested length facts of an array of matrices: the matrix's length, and under the second quantifier each row's
            inner = (f"forall {b[1]}: Int :: {{ {places[1]} }} ((0 <= {b[1]}) && ({b[1]} < {bounds[0]})) ==> (len(member({places[1]}, 0)) == {bounds[1]})")
            out.append(("ensures", f"forall {b[0]}: Int :: {{ {places[0]} }} ((0 <= {b[0]}) && ({b[0]} < n)) ==> ((len(member({places[0]}, 0)) == {bounds[0]}) && ({inner}))"))
        else:
            for lvl in range(depth):
                out.append(("ensures", _row_quantifier(b, bounds, lvl, places[lvl], f"(len(member({places[lvl]}, 0)) == {bounds[lvl]})")))
        out.append(("ensures", "(lvloc(block_of(r)) == loc(block_of(r), (-2))) && acc(lvloc(block_of(r)).lv)"))
        for body in (f"acc({leaf}.v_{t})", f"acc({leaf}.d_{t})", f"(!{leaf}.d_{t})"):
            out.append(("ensures", _row_quantifier(b, bounds, depth, leaf, body)))
    else:
        out.append(("requires", "((1 <= n) && (r == loc(block_of(r), 0))) && (len(block_of(r)) == n)"))
        for body in (f"acc({leaf}.v_{t})", f"acc({leaf}.d_{t})"):
            out.append(("requires", _row_quantifier(b, bounds, depth, leaf, body)))
        for body in (f"acc({leaf}.v_{t})", f"acc({leaf}.d_{t})", f"({leaf}.v_{t} == {zero})", f"{leaf}.d_{t}"):
            out.append(("ensures", _row_quantifier(b, bounds, depth, leaf, body)))
    return out


def canonical_binders(text: str) -> tuple[str | None, str]:
    """(why not, the text with its quantifier's bound variables renamed `#0`, `#1`, ... by position): the binders are distinct and no formal of a trusted method; the rename is by
    whole token (`i` and `l` also occur inside `loc`, `lvloc` and `v_int`).  A text with no quantifier is returned as it is."""
    m = _BINDER_LIST_RE.match(text)
    if m is None:
        return None, text
    names = [x.split(":")[0].strip() for x in m.group("bs").split(",")]
    if len(set(names)) != len(names):
        return f"the bound variables {names} are not distinct", text
    if set(names) & _ROW_FORMALS:
        return f"a bound variable is named like a formal (`{sorted(set(names) & _ROW_FORMALS)[0]}`): the range would not be the one written", text
    place = {name: f"#{i}" for i, name in enumerate(names)}
    renamed = re.sub(IDENT, lambda mm: place.get(mm.group(0), mm.group(0)), text)
    return None, renamed


_INNER_BINDER_RE = re.compile(rf"\(forall\s+(?P<b>{IDENT})\s*:\s*Int\s*::")


def canonical_inner_binder(text: str) -> tuple[str | None, str]:
    """(why not, the text with the bound variable of a quantifier NESTED in the clause's first quantifier renamed `#1`): the inner binder is not one of the outer's (the canonical `#0` already
    stands for it), no formal of a trusted method, and the quantifier stands once; the rename is by whole token and only from the inner quantifier on, so that a name the outer quantifier's
    slot expression holds free is never taken for the inner binder.  A text with no nested quantifier is returned as it is."""
    found = list(_INNER_BINDER_RE.finditer(text))
    if not found:
        return None, text
    if len(found) > 1:
        return "more than one nested quantifier", text
    name = found[0].group("b")
    if name in _ROW_FORMALS or name.startswith("#"):
        return f"the nested bound variable `{name}` is named like a formal or an outer bound variable: the range would not be the one written", text
    head = text[:found[0].start("b")]
    if re.search(rf"(?<![\w$']){re.escape(name)}(?![\w$'])", head):
        return f"the nested bound variable `{name}` is free in the quantifier it stands under", text
    tail = re.sub(IDENT, lambda mm: "#1" if mm.group(0) == name else mm.group(0), text[found[0].start("b"):])
    return None, head + tail


def row_array_problem(src: Source, d: Decl, alloc: bool, field_types: dict[str, str]) -> tuple[str | None, dict[tuple[tuple[int, int], ...], str]]:
    """(why the trusted method `d` (an `alloc_arr_row_...` when `alloc`, else its `zero_arr_row_...`) is not the allocation or zero fill its name spells, or None; the leaf it
    states: the key `((0, b1), (0, b2), ...)` of its index steps -> the cell suffix)."""
    none: dict[tuple[tuple[int, int], ...], str] = {}
    if d.has_body:
        return "it has a body (a trusted method is bodyless)", none
    spelling = row_array_spelling(d.name, field_types)
    if isinstance(spelling, str):
        return spelling, none
    t, bounds = spelling
    lines = [(n, src.code[n - 1]) for n in range(d.line, d.end_line + 1) if src.code[n - 1].strip()]
    header = " ".join(lines[0][1].split())
    want_header = f"method {d.name}(n: Int) returns (r: Ref)" if alloc else f"method {d.name}(r: Ref, n: Int)"
    if header != want_header:
        return f"its header is not `{want_header}`", none
    if " ".join(lines[-1][1].split()) != "decreases _":
        return "it does not end with `decreases _`", none
    nested = d.name.startswith((MAT_ALLOC_PREFIX, MAT_ZERO_PREFIX))
    want = [(kw, _exact(text)) for kw, text in row_array_clauses(alloc, t, bounds, ZERO_LITERAL.get(field_types[f"v_{t}"], "?"), nested)]
    got: list[tuple[str, str]] = []
    for _n, code in lines[1:-1]:
        c = _clause_split(code)
        if c is None:
            return f"a line that is not a `requires` or `ensures` clause: `{' '.join(code.split())}`", none
        kw, _text = c
        raw = re.match(r"^\s*(?:requires|ensures)\s+(.*)$", code).group(1)
        why, renamed = canonical_binders(raw)
        if why is None and nested:
            why, renamed = canonical_inner_binder(renamed)
        if why is not None:
            return f"`{kw} {' '.join(raw.split())}`: {why}", none
        text = _exact(renamed)
        got.append((kw, "1<=n" if text == "n>=1" else text))
    seen: set[tuple[str, str]] = set()
    for c in got:
        if c in seen:
            return f"`{c[0]} {c[1]}` twice (each (receiver, field) is given once, decision 0064 item 6)", none
        seen.add(c)
    extra = [c for c in got if c not in want]
    missing = [c for c in want if c not in got]
    if extra or missing:
        return (f"its clauses are not the ones its name spells (a cell `{t}`, bounds {bounds}, over {len(bounds) + 1} bound variables, decision 0064 items 3 and 6)"
                + (f"; unexpected `{extra[0][0]} {extra[0][1]}`" if extra else "") + (f"; missing `{missing[0][0]} {missing[0][1]}`" if missing else "")), none
    return None, {tuple((0, b) for b in bounds): t}



_INDEX_HEAD_RE = re.compile(rf"^forall\s+(?P<bs>{IDENT}\s*:\s*Int(?:\s*,\s*{IDENT}\s*:\s*Int)*)\s*::\s*\{{\s*(?P<trigger>[^{{}}]*?)\s*\}}\s*(?P<body>.*)$", re.S)


@dataclasses.dataclass
class IndexRow:
    """A quantified row over a leaf with one bound variable per index step (decision 0064 item 17): `binders` in order, `ranges` (lo, hi) normalized, one per binder; `x` the variable
    of `loc(block_of(X), <first binder>)`; `steps` the (member literal, index: a binder name or `0`) of every step after the root slot; `recv` the trigger, which is the row's cell (or
    the place a length fact is about); `extras` the antecedent conjuncts after the ranges, those of a consequent implication included (`R ==> (A ==> B)` is `R && A ==> B`)."""
    binders: list[str]
    ranges: list[tuple[str, str]]
    x: str
    steps: list[tuple[int, str]]
    recv: str
    extras: list[str]
    cons: str


def parse_index_receiver(text: str) -> tuple[str, str, list[tuple[int, str]]] | None:
    """(X, the first binder, the steps) of `loc(member(... loc(block_of(X), b0) ...), idx)`, `text` normalized; None if it is not that chain."""
    steps: list[tuple[int, str]] = []
    cur = text
    while (m := _INDEX_STEP_RE.match(cur)) is not None:
        steps.append((int(m.group("lit")), m.group("idx")))
        cur = m.group("inner")
    root = _INDEX_ROOT_RE.match(cur)
    if root is None or root.group("idx") == "0":
        return None
    steps.reverse()
    return root.group("x"), root.group("idx"), steps


def parse_index_row(text: str) -> IndexRow | None:
    """What follows the keyword of a clause or statement, WITHOUT its guard (`split_guard`): `forall b0: Int, b1: Int ... :: { R } ranges ==> CONSEQUENT` with R the receiver of
    `parse_index_receiver` whose index steps are exactly the bound variables in order, the antecedent `lo <= b0 && b0 < hi` and for each other binder `0 <= b && b < <literal>`, the ranges
    of the first binder reading no heap.  Four or more binders parse too (the verdict refuses them).  None if it is not that shape."""
    head = _INDEX_HEAD_RE.match(text.strip())
    if head is None:
        return None
    binders = [x.split(":")[0].strip() for x in head.group("bs").split(",")]
    recv = norm_viper(head.group("trigger"))
    parsed = parse_index_receiver(recv)
    if parsed is None:
        return None
    x, first, steps = parsed
    index_names = [idx for _lit, idx in steps if idx != "0"]
    if len(set(binders)) != len(binders) or [first] + index_names != binders:
        return None
    parts = _split_top(head.group("body"), "==>")
    if len(parts) < 2:
        return None
    try:
        ante = [norm_viper(c) for c in _flatten_and(parts[0])]
    except ValueError:
        return None
    if len(ante) < 2 * len(binders):
        return None
    ranges: list[tuple[str, str]] = []
    for i, b in enumerate(binders):
        lo = re.fullmatch(r"(?P<lo>.+)<=" + re.escape(b), ante[2 * i])
        hi = re.fullmatch(re.escape(b) + r"<(?P<hi>.+)", ante[2 * i + 1])
        if lo is None or hi is None:
            return None
        ranges.append((lo.group("lo"), hi.group("hi")))
    if not (_heap_free(ranges[0][0]) and _heap_free(ranges[0][1])):
        return None
    extras = ante[2 * len(binders):]
    cons = _strip_wrap("==>".join(parts[1:]))
    while True:
        sides = _split_top(cons, "==>")
        if len(sides) < 2:
            break
        try:
            extras += [norm_viper(c) for c in _flatten_and(sides[0])]
        except ValueError:
            return None
        cons = _strip_wrap("==>".join(sides[1:]))
    return IndexRow(binders, ranges, x, steps, recv, extras, cons)


def index_leaf_key(ir: IndexRow) -> tuple[tuple[int, int], ...]:
    """The key of a row's leaf path as an allocation states it: per step (member literal, the count of its index step's range, 0 for a cell step)."""
    pos = {b: i for i, b in enumerate(ir.binders)}
    key = []
    for lit, idx in ir.steps:
        count = 0
        if idx != "0":
            hi = ir.ranges[pos[idx]][1]
            count = int(hi) if re.fullmatch(r"[0-9]+", hi) else -1
        key.append((lit, count))
    return tuple(key)


def index_acc(ir: IndexRow) -> tuple[str, str | None] | None:
    """(field, amount) of `acc(R.f[, amount])` with R the row's receiver, or None."""
    m = re.fullmatch(rf"acc\({re.escape(ir.recv)}\.(?P<f>[vd]_[\w$']+)(?:,(?P<amt>.*))?\)", norm_viper(ir.cons))
    return None if m is None else (m.group("f"), m.group("amt"))


def index_row_shape(ir: IndexRow) -> tuple[str, str, str] | None:
    """(shape, field suffix or detail, old label) of a row's consequent: `acc` (suffix = the field, `v_t` or `d_t`), `flag` (`R.d_t`), `range` (`R.d_t ==> lo <= R.v_t <= hi`), `range_bare` (`lo <= R.v_t <= hi` alone: a `requires`, `ensures` or `assert` row only, as emitted for a range over rows; a loop invariant's form of it is not admitted until a lowering emits one),
    `kept_flag` (`old(R.d_t) ==> R.d_t`, labelled or not), `kept_value` (`R.v_t == old[L](R.v_t)`) and `lens` (`len(member(R, j)) == M`: detail `j:M`); None for anything else."""
    cell, cons = ir.recv, norm_viper(ir.cons)
    if (acc := index_acc(ir)) is not None:
        return ("acc", acc[0], "") if not ir.extras else None
    if not ir.extras and (m := re.fullmatch(re.escape(cell) + r"\.d_(?P<t>[\w$']+)", cons)) is not None:
        return "flag", m.group("t"), ""
    if len(ir.extras) == 1 and (m := re.fullmatch(re.escape(cell) + r"\.d_(?P<t>[\w$']+)", ir.extras[0])) is not None \
            and _std_type_range(ir.cons, cell, m.group("t")):
        return "range", m.group("t"), ""
    # the type's range ALONE (decision 0064 item 7: per leaf path the permissions, the flags and the type range, each a quantifier of its own; the one-binder rows of 0060 item 16 state it
    # alone as well): the same standard range of the cell's own field, no antecedent beyond the ranges
    if not ir.extras and (m := re.search(re.escape(cell) + r"\.v_(?P<t>[\w$']+)", cons)) is not None and _std_type_range(ir.cons, cell, m.group("t")):
        return "range_bare", m.group("t"), ""
    if len(ir.extras) == 1 and (m := re.fullmatch(r"old(?:\[(?P<l>[\w$']+)\]\(?|\()" + re.escape(cell) + r"\.d_(?P<t>[\w$']+)\)?", ir.extras[0])) is not None \
            and cons == f"{cell}.d_{m.group('t')}":
        return "kept_flag", m.group("t"), m.group("l") or ""
    if not ir.extras and (m := re.fullmatch(re.escape(cell) + r"\.v_(?P<t>[\w$']+)==old\[(?P<l>[\w$']+)\]\(?" + re.escape(cell) + r"\.v_(?P=t)\)?", cons)) is not None:
        return "kept_value", m.group("t"), m.group("l")
    if not ir.extras and (m := re.fullmatch(r"len\(member\(" + re.escape(cell) + r",(?P<j>[0-9]+)\)\)==(?P<m>[1-9][0-9]*)", cons)) is not None:
        return "lens", f"{m.group('j')}:{m.group('m')}", ""
    return None


ROW_KINDS = {
    "assert": {"acc", "flag", "range", "range_bare", "lens"},
    "exhale": {"acc"},
    "invariant": {"acc", "kept_flag", "range", "kept_value"},
    "requires": {"acc", "flag", "range", "range_bare", "lens"},
    "ensures": {"acc", "flag", "range", "range_bare", "lens", "kept_flag"},
}


def row_allocs(src: Source, d: Decl, decls: list[Decl]) -> dict[str, tuple[int, str, list[int], str]]:
    """The local matrices of method `d`: X -> (the line of `X := alloc_arr_row_...(N)`, N as written, the bounds, the cell suffix), of the allocations whose method is pinned
    (`row_array_problem`); a variable assigned twice is no entry."""
    by_name = {e.name: e for e in decls if e.kind == "method"}
    field_types = array_field_types(src)
    out: dict[str, tuple[int, str, list[int], str]] = {}
    seen: dict[str, int] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        m = ALLOC_ARR_CALL_RE.match(src.code[n - 1])
        if m is None:
            continue
        seen[m.group("v")] = seen.get(m.group("v"), 0) + 1
        ad = by_name.get(m.group("alloc"))
        if ad is None or not m.group("alloc").startswith((ROW_ALLOC_PREFIX, MAT_ALLOC_PREFIX)) or row_array_problem(src, ad, True, field_types)[0] is not None:
            continue
        spelling = row_array_spelling(m.group("alloc"), field_types)
        if not isinstance(spelling, str):
            out[m.group("v")] = (n, norm_viper(m.group("n")), spelling[1], spelling[0])
    return {x: v for x, v in out.items() if seen[x] == 1}


def agg_row_allocs(src: Source, d: Decl, decls: list[Decl]) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
    """The local arrays of structures with an ARRAY LEAF in method `d` (decision 0064 items 3, 6 and 17, Part E slice 3c): X -> (the line of `X := alloc_arr_<E>(N)`, N as written, {leaf key: the
    leaf's field suffix}) of the allocations whose method is pinned (`aggregate_array_problem`) and states at least one array leaf; a leaf key is `index_leaf_key`'s: per step (member, 0) for a
    structure or cell step, (member, M) for the array member's index step; a variable assigned twice is no entry."""
    by_name = {e.name: e for e in decls if e.kind == "method"}
    field_types = array_field_types(src)
    out: dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]] = {}
    seen: dict[str, int] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        m = ALLOC_ARR_CALL_RE.match(src.code[n - 1])
        if m is None:
            continue
        seen[m.group("v")] = seen.get(m.group("v"), 0) + 1
        ad = by_name.get(m.group("alloc"))
        if ad is None or m.group("alloc").startswith((ROW_ALLOC_PREFIX, MAT_ALLOC_PREFIX)) or not any("member(" in src.code[k - 1] for k in range(ad.line, ad.end_line + 1)):
            continue
        why, leaves = aggregate_array_problem(src, ad, True, field_types)
        if why is not None:
            continue
        table: dict[tuple[tuple[int, int], ...], str] = {}
        for key, t in leaves.items():
            table[tuple((c, 0) for c in key) if all(isinstance(c, int) for c in key) else key] = t
        if any(len(k) > 0 and k[-1][1] > 0 for k in table):
            out[m.group("v")] = (n, norm_viper(m.group("n")), table)
    return {x: v for x, v in out.items() if seen[x] == 1}


def agg_place_problem(ir: IndexRow, agg: tuple[int, str, dict[tuple[tuple[int, int], ...], str]]) -> tuple[str | None, IndexRow, tuple[int, str, list[int], str] | None]:
    """The tie of a row over the block of a local array of structures with an array leaf to its pinned allocation (decision 0064 items 3, 6 and 17): the row's leaf key (its members and the
    count of every index step) must be a leaf the allocation states, in the allocation's own N.  Returns (why not, or None; the row with its member literals zeroed and the `alloc` tuple
    `index_row_problem` takes for a local matrix: the first range, the counts and the field of the leaf are then judged by its unedited rules)."""
    at, count, leaves = agg
    key = index_leaf_key(ir)
    suffix = leaves.get(key)
    if suffix is None:
        return (f"the receiver of a row over the array of structures `{ir.x}` is not a leaf of its allocation (line {at}) with these members and counts: {key} "
                f"(its leaves: {sorted(leaves)}; decision 0064 items 3 and 6)"), ir, None
    plain = dataclasses.replace(ir, steps=[(0, idx) for _lit, idx in ir.steps])
    return None, plain, (at, count, [c for _lit, c in key], suffix)


def global_matrix_places(src: Source, d: Decl, shapes: dict[str, tuple[int, int, str]],
                         mshapes: dict[tuple[str, int], tuple[int, int, str]] | None = None) -> dict[str, tuple[int, str, list[int], str]]:
    """The array places of global matrices in method `d` (decision 0064 item 9, slice 3a): X -> (the line, N, [M], the cell suffix) of the locals that the body assigns exactly
    once, `X := loc(GB_g(), 0)` of a global matrix `g` of `shapes` (`matrix_global_shapes`).  The rows over `block_of(X)` run over the group's own rows and columns."""
    assigned: dict[str, list[tuple[int, str]]] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        code = src.code[n - 1]
        am = LOCAL_ASSIGN_RE.match(code)
        if am is not None:
            targets = [t.strip() for t in am.group("lhs").split(",")]
            for t in targets:
                assigned.setdefault(t, []).append((n, norm_viper(am.group("rhs")) if len(targets) == 1 else "<multi>"))
            continue
        vm = LOCAL_VAR_INIT_RE.match(code)
        if vm is not None:
            assigned.setdefault(vm.group("x"), []).append((n, norm_viper(vm.group("rhs"))))
    out: dict[str, tuple[int, str, list[int], str]] = {}
    for x, rs in assigned.items():
        gm = re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", rs[0][1]) if len(rs) == 1 else None
        if gm is not None and gm.group(1) in shapes:
            n_rows, cols, t = shapes[gm.group(1)]
            out[x] = (rs[0][0], str(n_rows), [cols], t)
        mg = re.fullmatch(r"loc\(member\(loc\((GB_[\w$']+)\(\),0\),([0-9]+)\),0\)", rs[0][1]) if len(rs) == 1 else None
        if mg is not None and mshapes and (mg.group(1), int(mg.group(2))) in mshapes:
            # a structure global's matrix member (decision 0064 items 9 and 17, slice 3b-3): the same place as a global matrix's, over the member's own counts
            n_rows, cols, t = mshapes[(mg.group(1), int(mg.group(2)))]
            out[x] = (rs[0][0], str(n_rows), [cols], t)
    return out


def matrix_member_shapes(src: Source, decls: list[Decl]) -> dict[str, dict[tuple[int, ...], tuple[int, int, str]]]:
    """The matrix members of the pinned structure allocations of the unit (decision 0064 items 3, 5 and 17, Part E slice 3b): `alloc_struct_<n>_<tag>` -> {member chain (k1, ..., k): (N rows, M
    columns, the cell's field suffix)}, read from the clauses `len(member(<chain>, k)) == N`, the row-length facts with a literal M, and the first of the three two-binder rows
    (`matrix_member_rows` judges them; a structure whose allocation has a problem has no entry).  A chain of one step is a member of the root structure; a longer one runs through by-value
    structure members, whose own slots the pinned allocation states (`struct_allocation_problem`: a nested struct member's block has `len == 1` and nothing else is allowed in its place)."""
    out: dict[str, dict[tuple[int, ...], tuple[int, int, str]]] = {}
    for d in decls:
        if d.kind != "method" or not d.name.startswith(ALLOC_PREFIX) or not STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):]):
            continue
        if struct_allocation_problem(src, d, d.name[len(ALLOC_PREFIX):]) is not None:
            continue
        clauses = [t for kw, _l, t in clause_texts(src, d) if kw == "ensures"]
        for i, c in enumerate(clauses[:-2]):
            m = re.fullmatch(r"len\((?P<m>member\(.*\))\)==(?P<n>[0-9]+)", norm_viper(c))
            key = parse_struct_member(m.group("m")) if m else None
            q1 = parse_block_row(clauses[i + 1]) if key is not None else None
            if q1 is None:
                continue
            lm = re.fullmatch(rf"len\(member\(loc\({re.escape(q1['b'])},{re.escape(q1['k'])}\),0\)\)==(?P<m>[1-9][0-9]*)", q1["cons"])
            if lm is None or i + 2 >= len(clauses):
                continue
            why, renamed = canonical_binders(clauses[i + 2])
            mv = re.fullmatch(r"forall#0:Int,#1:Int::.*==>acc\(loc\(member\(loc\(.*,#0\),0\),#1\)\.v_(?P<t>[\w$']+)\)", norm_viper(renamed)) if why is None else None
            if mv is not None and matrix_member_rows([f"ensures {x}" for x in clauses], i + 2, q1, key, int(m.group("n")), {"v": {mv.group("t")}, "d": {mv.group("t")}}) == (i + 5, mv.group("t")):
                out.setdefault(d.name[len(ALLOC_PREFIX):], {})[key] = (int(m.group("n")), int(lm.group("m")), mv.group("t"))
    return out


def member_matrix_places(src: Source, d: Decl, shapes: dict[str, dict[tuple[int, ...], tuple[int, int, str]]]) -> dict[str, tuple[int, str, list[int], str]]:
    """The array places of matrix MEMBERS of local structures in method `d` (decision 0064 items 5, 6 and 17, Part E slice 3b): X -> (the line, N, [M], the cell suffix) of the locals that the
    body assigns exactly once, `X := loc(<member chain>, 0)` (`member(V, k)`, or `member(loc(member(V, k1), 0), k2)` ... through by-value structure members) with V a local that the body assigns
    exactly once, `V := alloc_struct_<n>_<tag>()` of a pinned allocation whose member chain is a matrix of `shapes`.  The rows over `block_of(X)` run over the member's own rows and columns, as a
    local matrix's over its allocation's."""
    assigned: dict[str, list[tuple[int, str]]] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        code = src.code[n - 1]
        am = LOCAL_ASSIGN_RE.match(code)
        if am is not None:
            targets = [t.strip() for t in am.group("lhs").split(",")]
            for t in targets:
                assigned.setdefault(t, []).append((n, norm_viper(am.group("rhs")) if len(targets) == 1 else "<multi>"))
            continue
        vm = LOCAL_VAR_INIT_RE.match(code)
        if vm is not None:
            assigned.setdefault(vm.group("x"), []).append((n, norm_viper(vm.group("rhs"))))
    structs: dict[str, str] = {}
    for v, rs in assigned.items():
        am = ALLOC_CALL_RE.match(rs[0][1]) if len(rs) == 1 else None
        if am is not None and am.group("name")[len(ALLOC_PREFIX):] in shapes:
            structs[v] = am.group("name")[len(ALLOC_PREFIX):]
    out: dict[str, tuple[int, str, list[int], str]] = {}
    for x, rs in assigned.items():
        mm = re.fullmatch(r"loc\((?P<b>member\(.*\)),0\)", rs[0][1]) if len(rs) == 1 else None
        ch = member_chain(mm.group("b")) if mm is not None else None
        if ch is not None and ch[0] in structs and tuple(ch[1]) in shapes[structs[ch[0]]]:
            n_rows, cols, t = shapes[structs[ch[0]]][tuple(ch[1])]
            out[x] = (rs[0][0], str(n_rows), [cols], t)
    return out


def member_sarr_places(src: Source, d: Decl, decls: list[Decl]) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
    """The array places of the member arrays of structures with an ARRAY LEAF of the structure locals of method `d` (decision 0064 items 3, 6 and 17, Part E slice 3c-4): X -> (the line, N as a literal,
    {leaf key: the leaf's field suffix}) of the locals that the body assigns exactly once, `X := loc(<member chain K>, 0)` (`member(V, k)`, or through by-value structure members) with V a local that the body
    assigns exactly once, `V := alloc_struct_<n>_<tag>()` of a pinned allocation whose member K is an array of structures with an array leaf (`_ELEM_LEAVES`: ITS OWN N, counts and fields).  The leaf keys are
    `agg_row_allocs`' (per step (member, 0) for a cell step, (member, M) for the array leaf's index step), so that `agg_place_problem` judges the rows over `block_of(X)` and `index_row_problem` gets the
    allocation tuple of a local array of structures, unedited."""
    assigned: dict[str, list[tuple[int, str]]] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        code = src.code[n - 1]
        am = LOCAL_ASSIGN_RE.match(code)
        if am is not None:
            targets = [t.strip() for t in am.group("lhs").split(",")]
            for t in targets:
                assigned.setdefault(t, []).append((n, norm_viper(am.group("rhs")) if len(targets) == 1 else "<multi>"))
            continue
        vm = LOCAL_VAR_INIT_RE.match(code)
        if vm is not None:
            assigned.setdefault(vm.group("x"), []).append((n, norm_viper(vm.group("rhs"))))
    structs: dict[str, str] = {}
    for v, rs in assigned.items():
        am = ALLOC_CALL_RE.match(rs[0][1]) if len(rs) == 1 else None
        if am is not None and am.group("name")[len(ALLOC_PREFIX):] in _ELEM_LEAVES:
            structs[v] = am.group("name")[len(ALLOC_PREFIX):]
    out: dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]] = {}
    for x, rs in assigned.items():
        mm = re.fullmatch(r"loc\((?P<b>member\(.*\)),0\)", rs[0][1]) if len(rs) == 1 else None
        ch = member_chain(mm.group("b")) if mm is not None else None
        if ch is None or ch[0] not in structs:
            continue
        entry = _ELEM_LEAVES[structs[ch[0]]].get(tuple(ch[1]))
        if entry is None:
            continue
        n_el, leaves = entry
        out[x] = (rs[0][0], str(n_el), {((leaf[0], c if c != 1 else 0),): t for leaf, (c, t) in leaves.items() if len(leaf) == 1})
    return out


def member_sarr_global_leaves(src: Source, decls: list[Decl]) -> dict[tuple[str, tuple[int, ...]], tuple[int, dict[tuple[tuple[int, int], ...], str]]]:
    """The member arrays of structures with an array leaf of the STRUCTURE GLOBALS of the unit as `program_start`'s groups claim them (Part E slice 3c-4, `member_sarr_global_group`): (`GB_g`, the member's
    key K) -> (N, {leaf key (`agg_row_allocs`': (member, 0) for a cell leaf, (member, M) for the array leaf): the leaf's field suffix}), read from the length facts clause over `member(loc(GB_g(), 0), K...)`; the
    array leaf's counts and field are the unit's own allocation's (`_ELEM_ARRAYS`), a cell leaf's field is that of its value-permission row of the group.  A member with a leaf the table cannot place
    (a nested one, a leaf with no row) is left out."""
    out: dict[tuple[str, tuple[int, ...]], tuple[int, dict[tuple[tuple[int, int], ...], str]]] = {}
    for d in decls:
        if d.kind != "method" or d.name != PROGRAM_START:
            continue
        cl = [(kw, ln, t) for kw, ln, t in clause_texts(src, d) if kw == "ensures"]
        for _kw, _ln, text in cl:
            q = parse_block_row(text) if norm_viper(text).startswith("forall") else None
            if q is None or q["lo"] != "0" or "len(member(" not in q["cons"]:
                continue
            gm = next(((cand, parse_struct_member(q["b"], f"loc({cand}(),0)")) for cand in set(re.findall(r"GB_[\w$']+", q["b"])) if parse_struct_member(q["b"], f"loc({cand}(),0)") is not None), None)
            if gm is None or not _member_sarr_lens(gm[1], q):
                continue
            g, key = gm
            slot = f"loc({q['b']},{q['k']})"
            keys, _why = range_lens_members(q["cons"], slot)
            counts = range_lens_counts(q["cons"], slot)
            table: dict[tuple[tuple[int, int], ...], str] = {}
            for leaf in element_leaves(keys or []):
                if len(leaf) != 1:
                    table = {}
                    break
                if counts.get(leaf, 1) != 1:
                    entry = _ELEM_ARRAYS.get((key, leaf))
                    if entry is None or entry[0] != int(q["hi"]) or entry[1] != counts[leaf]:
                        table = {}
                        break
                    table[((leaf[0], counts[leaf]),)] = entry[2]
                    continue
                cell = leaf_receiver(slot, leaf)
                for _k2, _l2, t2 in cl:
                    q2 = parse_slot_row(t2)
                    mv = re.fullmatch(rf"acc\({re.escape(cell)}\.v_(?P<t>[\w$']+)\)", q2["cons"]) if q2 is not None and q2["trig"] == cell else None
                    if mv is not None:
                        table[((leaf[0], 0),)] = mv.group("t")
                        break
            if table and len(table) == len(element_leaves(keys or [])):
                out[(g, key)] = (int(q["hi"]), table)
    return out


def member_sarr_global_places(src: Source, d: Decl, leaves: dict[tuple[str, tuple[int, ...]], tuple[int, dict[tuple[tuple[int, int], ...], str]]]) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
    """The array places of the member arrays of structures with an array leaf of structure globals in method `d` (slice 3c-4): X -> (the line, N, {leaf key: field}) of the locals the body assigns exactly once,
    `X := loc(member(loc(GB_g(), 0), K...), 0)` with (g, K) a member of `leaves` (`member_sarr_global_leaves`).  A global is never exited."""
    assigned: dict[str, list[tuple[int, str]]] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        code = src.code[n - 1]
        am = LOCAL_ASSIGN_RE.match(code)
        if am is not None:
            targets = [t.strip() for t in am.group("lhs").split(",")]
            for t in targets:
                assigned.setdefault(t, []).append((n, norm_viper(am.group("rhs")) if len(targets) == 1 else "<multi>"))
            continue
        vm = LOCAL_VAR_INIT_RE.match(code)
        if vm is not None:
            assigned.setdefault(vm.group("x"), []).append((n, norm_viper(vm.group("rhs"))))
    out: dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]] = {}
    for x, rs in assigned.items():
        mm = re.fullmatch(r"loc\((?P<b>member\(.*\)),0\)", rs[0][1]) if len(rs) == 1 else None
        ch = member_chain(mm.group("b")) if mm is not None else None
        gm = re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", ch[0]) if ch is not None else None
        if gm is not None and (gm.group(1), tuple(ch[1])) in leaves:
            n_el, table = leaves[(gm.group(1), tuple(ch[1]))]
            out[x] = (rs[0][0], str(n_el), table)
    return out


def index_row_problem(kind: str, guard: str | None, plain: bool, ir: IndexRow, perm_formals: frozenset[str],
                      alloc: tuple[int, str, list[int], str] | None, gplace: tuple[int, str, list[int], str] | None = None,
                      mplace: tuple[int, str, list[int], str] | None = None) -> tuple[str | None, str]:
    """(why the quantified row `ir` of a `kind` clause or statement is not one of the rows over a leaf with a bound variable per index step, or None; the label its `old[...]` reads).
    The shapes (`index_row_shape`) are those of the one-binder rules per kind (`ROW_KINDS`); an `acc` of an `exhale` and a marked `assert` is unguarded with no wrapping and no amount
    (a heap-free one for the `assert`), a loop's or a clause's has no amount or the method's own `Perm` formal; the first range runs `0 <= b0 < N` or over a pointer
    `offset_of(X) <= b0 < offset_of(X) + <count>`, every other `0 <= b < <literal>`; over a local matrix the receiver is its leaf, every count its bounds, every field its cell."""
    if len(ir.binders) > MAX_INDEX_BINDERS:
        return f"{len(ir.binders)} bound variables: a leaf path of depth 4 or more is rejected (decision 0064 item 2, M8)", ""
    if ir.x in ir.binders:
        return f"a bound variable is named like the array `{ir.x}`", ""
    shape = index_row_shape(ir)
    if shape is None:
        return ("the consequent is not `acc(R.f)`, the flag, the type's range, a flag kept, the values kept or a length fact `len(member(R, j)) == M` of the receiver R "
                "(decision 0064 item 17)"), ""
    what, detail, label = shape
    if what not in ROW_KINDS.get(kind, set()):
        return f"a `{what}` row stands in no `{kind}` (decision 0064 item 17)", ""
    lo0, hi0 = ir.ranges[0]
    for b, (lo, hi) in zip(ir.binders[1:], ir.ranges[1:]):
        if lo != "0" or not re.fullmatch(r"[1-9][0-9]*", hi):
            return f"the range of `{b}` is not `0 <= {b} && {b} < <literal>`", ""
    if lo0 == "0":
        if not re.fullmatch(r"[1-9][0-9]*", hi0):
            return f"the first range `0 <= {ir.binders[0]} && {ir.binders[0]} < {hi0}` is not over a literal count", ""
    elif lo0 != f"offset_of({ir.x})" or not hi0.startswith(f"offset_of({ir.x})+") \
            or any(re.search(rf"(?<![\w$']){re.escape(b)}(?![\w$'])", hi0) for b in ir.binders):
        return f"the first range is neither `0 <= {ir.binders[0]} < N` nor `offset_of({ir.x}) <= {ir.binders[0]} < offset_of({ir.x}) + <a count that names no bound variable>`", ""
    if guard is not None:
        if GUARD_BAD_RE.search(guard) or not guard.strip():
            return "the guard holds a permission, a quantifier or a labelled `old`", ""
        if kind == "assert" and not _heap_free(guard) and not _guard_has_only_null_tests(guard):
            return "the guard of an `assert` row reads the heap", ""
    if what == "acc":
        amount = index_acc(ir)[1]
        if kind in ("exhale", "assert") and (guard is not None or not plain):
            return f"a permission row of an `{kind}` is unguarded with no wrapping (a marked row, decision 0059 item 7)", ""
        if kind == "exhale" and amount is not None:
            return "the `exhale` of a row carries no amount", ""
        if kind == "assert" and amount is not None and not _heap_free(amount):
            return "the amount of a marked row reads no heap", ""
        if kind in ("invariant", "requires", "ensures") and amount is not None and not (re.fullmatch(IDENT, amount) and amount in perm_formals):
            return "the amount of an `acc` is a `Perm` formal of the method", ""
    if what in ("kept_flag", "kept_value") and kind == "invariant" and not label:
        return "a loop's kept row reads a labelled `old[L]`", ""
    if what == "kept_flag" and kind == "ensures" and label:
        return "a labelled `old[L]` stands in a loop invariant only", ""
    if gplace is not None and alloc is None and what != "lens":
        # the array place of a global matrix (`X := loc(GB_g(), 0)`): its rows run over the group's own count (a literal first range) or over `offset_of(X) ...` (the pointer form),
        # and every row is over the leaf with the group's column count and its cell (decision 0064 item 9)
        at, count, bounds, suffix = gplace
        if lo0 == "0" and hi0 != count:
            return f"the rows over the global matrix place `{ir.x}` run over `0 <= {ir.binders[0]} && {ir.binders[0]} < {count}`, the group's (line {at})", ""
        if index_leaf_key(ir) != tuple((0, b) for b in bounds):
            return f"the receiver of a row over the global matrix place `{ir.x}` is not its leaf with the counts {bounds} (line {at}, decision 0064 item 9)", ""
        if (detail[2:] if what == "acc" else detail) != suffix:
            return f"the field of a row over the global matrix place `{ir.x}` is not of its cell `{suffix}` (line {at})", ""
        alloc = gplace if lo0 == "0" and kind != "exhale" else None  # a global is never exited: no `exhale` row over its place
    if mplace is not None and alloc is None and gplace is None and what != "lens":
        # the array place of a local structure's matrix member (`X := loc(member(V, k), 0)`, V a local from `alloc_struct_...`): a row over it runs over the member's own count (a literal
        # first range) and is over the leaf with the member's column count and its cell, as a local matrix's over its allocation (decision 0064 items 6 and 17); it is exited like one
        at, count, bounds, suffix = mplace
        if lo0 == "0" and hi0 != count:
            return f"the rows over the matrix member place `{ir.x}` run over `0 <= {ir.binders[0]} && {ir.binders[0]} < {count}`, the member's (line {at})", ""
        if index_leaf_key(ir) != tuple((0, b) for b in bounds):
            return f"the receiver of a row over the matrix member place `{ir.x}` is not its leaf with the counts {bounds} (line {at}, decision 0064 item 17)", ""
        if (detail[2:] if what == "acc" else detail) != suffix:
            return f"the field of a row over the matrix member place `{ir.x}` is not of its cell `{suffix}` (line {at})", ""
        alloc = mplace if lo0 == "0" else None
    if lo0 == "0" and alloc is None and not (kind == "assert" and what == "acc"):
        # a literal first range is a local matrix's (its allocation's count) or a marked `assert` permission row's; the one-binder range rows over any other variable run over
        # `offset_of(X) ...` (`range_atom_row_problem` refuses `0 <= k < N` there unless X is a bound local with the count its block's facts state)
        return (f"a `{what}` row of a `{kind}` over `0 <= {ir.binders[0]} && {ir.binders[0]} < {hi0}` of `{ir.x}`, which is no local matrix of this method: a literal first range is "
                "the allocation's, or a marked `assert` permission row's (decision 0064 item 17)"), ""
    if what == "lens":
        if len(ir.binders) > 2 or any(lit != 0 for lit, _i in ir.steps):
            return "a length fact is over the member 0 block of a place with at most two bound variables", ""
        return None, label
    if alloc is not None:
        at, count, bounds, suffix = alloc
        key = index_leaf_key(ir)
        if lo0 != "0" or hi0 != count:
            return f"the rows over the local matrix `{ir.x}` run over `0 <= {ir.binders[0]} && {ir.binders[0]} < {count}`, the allocation's (line {at})", ""
        if key != tuple((0, b) for b in bounds):
            return f"the receiver of a row over the local matrix `{ir.x}` is not its leaf with the counts {bounds} (the allocation at line {at}, decision 0064 item 6)", ""
        if (detail[2:] if what == "acc" else detail) != suffix:
            return f"the field of a row over the local matrix `{ir.x}` is not of its cell `{suffix}` (the allocation at line {at})", ""
    elif kind == "exhale":
        return f"an `exhale` row over `{ir.x}`, which is no local matrix of this method (no `alloc_arr_row_...` call assigns it once)", ""
    return None, label


def index_groups(src: Source, d: Decl) -> set[tuple[str, str, str, str]]:
    """(keyword, X, first lo, first hi) of every row of method `d` with two or more bound variables: the groups in which a one-binder length fact with a count other than 1 is
    one of the rows (a row of a structure element counts 1, decision 0043 item 8)."""
    out: set[tuple[str, str, str, str]] = set()
    for n in range(d.line, d.end_line + 1):
        m = QUANT_STMT_RE.match(src.code[n - 1])
        if m is None:
            continue
        _g, body = split_guard(m.group("rest"))
        ir = parse_index_row(body) if body is not None else None
        if ir is not None and len(ir.binders) >= 2:
            out.add((m.group("kw"), ir.x, ir.ranges[0][0], ir.ranges[0][1]))
    return out


def _block_key(ir: IndexRow, upto: int, lit: int) -> tuple:
    """The block `member(<receiver of steps[:upto]>, lit)` the index step `upto` goes through, binders by position."""
    pos = {b: i for i, b in enumerate(ir.binders)}
    return (tuple((l, pos.get(i, -1) if i != "0" else 0) for l, i in ir.steps[:upto]), lit)


def lint_index_length_facts(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0064 items 3, 7 and 17 (Part E): in a method's `requires` or `ensures`, the rows over the leaves of the elements of one range of one pointer (the same clause kind, base
    and first range) with a bound variable per index step are tied to the length facts the clause states: each inner bound variable ranges over exactly the count of the block it indexes
    (`len(member(<place>, j)) == M` over the place's own bound variables, a row of the same group), so that no permission is stated for a cell of a block the facts do not give."""
    for d in decls:
        if d.kind != "method" or d.name.startswith((ARR_ALLOC_PREFIX, ARR_ZERO_PREFIX, ARR_COPY_PREFIX, ALLOC_PREFIX)) or d.name == PROGRAM_START:
            continue
        lens: dict[tuple[str, str, str, str], dict[tuple, set[int]]] = {}
        tied: dict[tuple[str, str, str, str], set[tuple]] = {}
        rows: dict[tuple[str, str, str, str], list[tuple[int, IndexRow]]] = {}
        for n in range(d.line, (d.body_line or d.end_line + 1)):
            m = QUANT_STMT_RE.match(src.code[n - 1])
            if m is None or m.group("kw") not in ("requires", "ensures"):
                continue
            _g, body = split_guard(m.group("rest"))
            ir = parse_index_row(body) if body is not None else None
            if ir is None:
                continue
            key = (m.group("kw"), ir.x, ir.ranges[0][0], ir.ranges[0][1])
            shape = index_row_shape(ir)
            if shape is not None and shape[0] == "lens" and (len(ir.binders) >= 2 or int(shape[1].split(":")[1]) != 1):
                j, count = (int(v) for v in shape[1].split(":"))
                lens.setdefault(key, {}).setdefault(_block_key(ir, len(ir.steps), j), set()).add(count)
            if shape is None and len(ir.binders) == 1 and not ir.steps and not ir.extras:
                # the length facts of the elements of one range as ONE conjunction (decision 0064 items 3 and 7; slice 3c-2): `len(member(<slot>, j)) == N` for each member block of the element,
                # accepted by `range_lens_members` (an array member of scalars states the N of the unit's own allocation); a block other than a one-step member of the slot is not read here
                for lkey, lcount in range_lens_counts(ir.cons, f"loc(block_of({ir.x}),{ir.binders[0]})", nested=True).items():
                    if len(lkey) == 1 and lcount != 1:
                        lens.setdefault(key, {}).setdefault(_block_key(ir, 0, lkey[0]), set()).add(lcount)
                        tied.setdefault(key, set()).add(_block_key(ir, 0, lkey[0]))
                # the matrix element's rows are `member(slot, m)` of R rows, each of C cells (slice 2): the block a three-binder row's third bound variable indexes
                for nkey, (nr, nc) in range_lens_nested(ir.cons, f"loc(block_of({ir.x}),{ir.binders[0]})").items():
                    lens.setdefault(key, {}).setdefault(nested_block_key(nkey[0]), set()).add(nc)
                    # the matrix's own row count R, as the two-level fact states it (a count of 1 too: the `lcount != 1` above drops the one-cell array leaf's `len == 1`, and a matrix of ONE
                    # row is no such leaf; audit round C4, finding 3: `int a[][1][3]`)
                    lens.setdefault(key, {}).setdefault(_block_key(ir, 0, nkey[0]), set()).add(nr)
                    tied.setdefault(key, set()).add(_block_key(ir, 0, nkey[0]))
            if len(ir.binders) >= 2 or (shape is not None and shape[0] == "lens"):
                rows.setdefault(key, []).append((n, ir))
        for key, group in rows.items():
            have = lens.get(key, {})
            for n, ir in group:
                pos = {b: i for i, b in enumerate(ir.binders)}
                for p, (lit, idx) in enumerate(ir.steps):
                    if idx == "0":
                        continue
                    want = int(ir.ranges[pos[idx]][1]) if re.fullmatch(r"[0-9]+", ir.ranges[pos[idx]][1]) else -1
                    if want not in have.get(_block_key(ir, p, lit), set()):
                        add(n, f"the row ranges `{idx}` over `0 <= {idx} && {idx} < {ir.ranges[pos[idx]][1]}`, which no length fact of this `{key[0]}` states for the block `member(<place>, {lit})` it indexes "
                               "(decision 0064 item 17: each inner bound variable ranges over exactly the count its block's length fact states)")
                        break
                    if _block_key(ir, p, lit) in tied.get(key, set()) and p == len(ir.steps) - 1:
                        # the block's count came from a range of structures with an array member of scalars (`range_lens_counts`): the row's cell is of the field of that array member in the allocation
                        shape = index_row_shape(ir)
                        want_field = _SCALAR_ARRAY_FIELDS.get((lit,))
                        got_field = re.sub(r"^[vd]_", "", shape[1]) if shape is not None else None
                        if shape is not None and shape[0] != "lens" and got_field != want_field:
                            add(n, f"the row over the array member {lit} of the elements of `{ir.x}` is of the field `{shape[1]}`, not that of the allocation's own array member `{want_field}` "
                                   "(decision 0064 item 17: a row is tied to its allocation's counts, receiver and field)")
                            break


# Part E, slice 3a (decision 0064 items 9 and 17): the rows of a GLOBAL or `static` local MATRIX in `program_start`.  The block is `GB_g()` and a cell is
# `loc(member(loc(GB_g(), k), 0), j)`: a quantifier over it has two bound variables (k over the rows, j over the columns) and the cell as its trigger, as the rows over a local
# matrix (`parse_index_row`) but with a block term at the root.  The group is, in this order, each row its own `ensures`: the length facts of the rows as a clause of their own
# right after the global facts' (`forall k :: { loc(GB_g(), k) } 0 <= k && k < N ==> len(member(loc(GB_g(), k), 0)) == M`, read by `lint_globals` as the pending length facts of an
# array of structures and told from it by the next row's two bound variables); the value permission, the flag permission and the flags over `0 <= k < N` and `0 <= j < M`; the
# values, known: row by row, one conjunct `loc(member(loc(GB_g(), r), 0), c).v_t == v` per listed cell of row r (c from 0, once each), then, when the row's list leaves cells out
# (or reaches the row with none), ONE one-binder quantifier `c <= j < M ==> loc(member(loc(GB_g(), r), 0), j).v_t == 0` for them (a row whose M cells are all listed has none), and last
# ONE two-binder quantifier `r <= k < N && 0 <= j < M ==> ... == 0` for the rows no list reaches; unknown (linkage, escape): the cell type's range as one two-binder quantifier over
# `[0, N) x [0, M)` alone; and last `acc(lvloc(GB_g()).lv)`.
_GB_INDEX_TRIGGER_RE = re.compile(rf"^loc\(member\(loc\((?P<g>GB_[\w$']+)\(\),(?P<x>{IDENT}|[0-9]+)\),0\),(?P<j>{IDENT})\)$")


def parse_gb_index_row(text: str) -> dict | None:
    """What follows the keyword of a clause of `program_start`: `forall k: Int, j: Int :: { loc(member(loc(GB_g(), k), 0), j) } lo <= k && k < N && 0 <= j && j < M ==> CONSEQUENT` (two
    binders; the fields `g`, `binders`, `row` None, `lo`, `hi` of k and `jlo`, `jhi` of j) or `forall j: Int :: { loc(member(loc(GB_g(), r), 0), j) } lo <= j && j < M ==> CONSEQUENT` with a
    literal row r (one binder; `row` = r, `jlo`, `jhi`), plus `cell` (the trigger, normalized) and `cons` (normalized); None for anything else (an extra antecedent, a bound that is
    not a literal, three binders, a trigger that is not the cell of a row of a global)."""
    head = _INDEX_HEAD_RE.match(text.strip())
    if head is None:
        return None
    binders = [x.split(":")[0].strip() for x in head.group("bs").split(",")]
    if len(binders) not in (1, 2) or len(set(binders)) != len(binders):
        return None
    recv = norm_viper(head.group("trigger"))
    m = _GB_INDEX_TRIGGER_RE.match(recv)
    if m is None or m.group("j") != binders[-1] or m.group("j") in ("0",):
        return None
    if len(binders) == 2 and m.group("x") != binders[0]:
        return None
    if len(binders) == 1 and not re.fullmatch(r"[0-9]+", m.group("x")):
        return None
    parts = _split_top(head.group("body"), "==>")
    if len(parts) < 2:
        return None
    try:
        ante = [norm_viper(c) for c in _flatten_and(parts[0])]
    except ValueError:
        return None
    if len(ante) != 2 * len(binders):
        return None
    bounds: list[tuple[str, str]] = []
    for i, b in enumerate(binders):
        lo = re.fullmatch(r"(?P<lo>[0-9]+)<=" + re.escape(b), ante[2 * i])
        hi = re.fullmatch(re.escape(b) + r"<(?P<hi>[1-9][0-9]*)", ante[2 * i + 1])
        if lo is None or hi is None:
            return None
        bounds.append((lo.group("lo"), hi.group("hi")))
    cons = norm_viper(_strip_wrap("==>".join(parts[1:])))
    out: dict = {"g": m.group("g"), "binders": binders, "row": None if len(binders) == 2 else int(m.group("x")), "jlo": bounds[-1][0], "jhi": bounds[-1][1],
                 "cell": recv, "cons": cons}
    if len(binders) == 2:
        out["lo"], out["hi"] = bounds[0]
    return out


def matrix_global_group(clauses: list[tuple[str, int, str]], i: int, end: int, fields: dict[str, str], gbs: dict[str, int],
                        counts: dict[str, dict[tuple[int, ...], int]], lens: tuple[int, dict[str, str]]):
    """The row group of a global (or `static` local) matrix in `program_start` (see the comment above), starting at clause `i` (the value permission); `lens` is (line, `parse_block_row`)
    of the length facts clause that preceded it.  Returns what `array_global_group` returns: (the next clause index, (g, N rows, field suffix, [(line, target)], None, None) or None,
    [(line, why)]); after a problem the rest of the group is skipped (one report)."""
    problems: list[tuple[int, str]] = []
    lens_line, q0 = lens
    m0 = GB_TERM_RE.match(q0["b"])
    g = m0.group(1) if m0 else ""
    first = clauses[i][1]

    def fail(ln: int, why: str, at: int):
        problems.append((ln, f"the row group of a matrix global in `program_start` (decision 0064 item 9): {why}"))
        j = at
        while j < end and norm_viper(clauses[j][2]) != f"acc(lvloc({g}()).lv)":
            j += 1
        return min(j + 1, end), None, problems

    if m0 is None or g not in gbs:
        return fail(lens_line, "the length facts are not over a declared `GB_g`", i)
    n = int(q0["hi"])
    k0 = q0["k"]
    lm = re.fullmatch(rf"len\(member\(loc\({re.escape(q0['b'])},{re.escape(k0)}\),0\)\)==(?P<m>[1-9][0-9]*)", q0["cons"])
    if q0["lo"] != "0" or n < 1 or lm is None:
        return fail(lens_line, "the length facts are `forall k :: { loc(GB_g(), k) } 0 <= k && k < N ==> len(member(loc(GB_g(), k), 0)) == M` with literals N and M >= 1", i)
    cols = int(lm.group("m"))
    t = ""
    for off, what in enumerate(("the value permission", "the flag permission", "the flags (every one true)")):
        if i + off >= end:
            return fail(first, f"the group ends before {what}", i + off)
        q = parse_gb_index_row(clauses[i + off][2])
        if q is None or q["row"] is not None or q["g"] != g or q["lo"] != "0" or q["hi"] != str(n) or q["jlo"] != "0" or q["jhi"] != str(cols):
            return fail(clauses[i + off][1], f"the row after the length facts is not {what} over `0 <= k && k < {n}` and `0 <= j && j < {cols}` with the cell "
                                             f"`loc(member(loc({g}(), k), 0), j)` as trigger", i + off + 1)
        cell = q["cell"]
        if off == 0:
            mv = re.fullmatch(rf"acc\({re.escape(cell)}\.v_(?P<t>[\w$']+)\)", q["cons"])
            if mv is None or mv.group("t") not in fields:
                return fail(clauses[i + off][1], "the first row is not `acc(<cell>.v_t)` of a declared field", i + off + 1)
            t = mv.group("t")
        elif q["cons"] != (f"acc({cell}.d_{t})" if off == 1 else f"{cell}.d_{t}"):
            return fail(clauses[i + off][1], f"the row after the value permission is not {what}", i + off + 1)
    zero = zero_literal(fields, t)
    r = c = 0  # the next listed conjunct is the cell c of row r
    zero_rest = unknown = False
    targets: list[tuple[int, str | None]] = []
    j = i + 3
    while j < end:
        ln, text = clauses[j][1], norm_viper(clauses[j][2])
        if text == f"acc(lvloc({g}()).lv)":
            break
        if zero_rest or unknown:
            return fail(ln, "a row after the quantifier of the rows no list reaches or of the unknown value (the group ends with `acc(lvloc(GB_g()).lv)`)", j + 1)
        q = parse_gb_index_row(clauses[j][2])
        if q is not None:
            if q["g"] != g or q["jhi"] != str(cols):
                return fail(ln, f"a quantifier of the values over another global or past the {cols} columns", j + 1)
            if q["row"] is not None:
                # the cells row r's list leaves out: from the cell after the last listed, to the end of the row (the row has no such quantifier when it lists all of its cells)
                if q["row"] != r or int(q["jlo"]) != c or c >= cols or r >= n:
                    return fail(ln, f"the quantifier of the cells row {q['row']}'s list leaves out is over row {r}, from the cell {c} (where its listed cells end) to the end of the row", j + 1)
                if zero is None or q["cons"] != f"{q['cell']}.v_{t}=={zero}":
                    return fail(ln, f"the quantifier of the cells a row's list leaves out states `{q['cell']}.v_{t} == {zero}`", j + 1)
                r, c = r + 1, 0
                j += 1
                continue
            if c != 0:
                return fail(ln, f"a two-binder quantifier of the values while row {r} has {c} of its {cols} cells listed and no quantifier for the rest", j + 1)
            if q["hi"] != str(n) or q["jlo"] != "0":
                return fail(ln, f"the quantifier of the values over the rows no list reaches runs up to `k < {n}` over `0 <= j < {cols}`", j + 1)
            if zero is not None and q["cons"] == f"{q['cell']}.v_{t}=={zero}":
                if int(q["lo"]) != r:
                    return fail(ln, f"the zero rest starts at the row `{q['lo']}` but {r} rows are reached by the list (it starts where the list ends)", j + 1)
                if r >= n:
                    return fail(ln, "a zero rest although every row is reached", j + 1)
                zero_rest = True
            else:
                good, target = leaf_value(fields, t, q["cell"], q["cons"], counts)
                # the range of an unknown value is the type's own, not any `lo <= v <= hi` (`leaf_value` takes any literal range): the lowering states the type's range, and a narrower
                # one in this trusted row would be an assumption about the cell that no caller or callee gave
                if not good or target is not None or re.fullmatch(rf"{re.escape(q['cell'])}\.v_{re.escape(t)}==[^|&<]+", q["cons"]) \
                        or not _block_type_range(q["cons"], q["cell"], t):
                    return fail(ln, f"the quantifier of the values is neither the zero rest (`{q['cell']}.v_{t} == {zero}`) nor the type's range / `WF` of an unknown value", j + 1)
                if r != 0 or q["lo"] != "0":
                    return fail(ln, "an unknown value's range quantifier stands alone over `0 <= k && k < N` (no cell is listed)", j + 1)
                unknown = True
            j += 1
            continue
        cell = f"loc(member(loc({g}(),{r}),0),{c})"
        em = re.fullmatch(rf"{re.escape(cell)}\.v_{re.escape(t)}==(?P<v>.+)", text)
        if em is None:
            return fail(ln, f"`{text}` is not the listed value `{cell}.v_{t} == c` (the rows are listed from 0 and the cells of a row from 0, once each), a quantifier of the rest or "
                            f"`acc(lvloc({g}()).lv)`", j + 1)
        if r >= n:
            return fail(ln, f"a cell of a row at or past the count {n}", j + 1)
        good, target = leaf_value(fields, t, cell, text, counts)
        if not good or "||" in em.group("v") or "<=" in em.group("v"):
            return fail(ln, f"the listed value `{em.group('v')}` is not a literal of its type, `null` or `loc(GB_h(), 0)` of a declared global", j + 1)
        targets.append((ln, target))
        c += 1
        if c == cols:
            r, c = r + 1, 0
        j += 1
    if j >= end:
        return fail(clauses[min(i, end - 1)][1], f"the group has no final `acc(lvloc({g}()).lv)`", end)
    if c != 0:
        return fail(clauses[j][1], f"row {r} has {c} of its {cols} cells listed and no quantifier for the rest", j + 1)
    if r < n and not zero_rest and not unknown and zero is not None and fields.get(t) != "Bool":
        return fail(clauses[j][1], f"no zero rest and no range of an unknown value: the rows from {r} on have no value row", j + 1)
    if r < n and not zero_rest and not unknown and fields.get(t) == "Bool" and r != 0:
        return fail(clauses[j][1], f"no zero rest for the rows from {r} on", j + 1)
    return j + 1, (g, n, t, targets, None, None), problems


def _pseudo_name(g: str, key: int | tuple[int, ...]) -> str:
    """The pseudo global of the matrix member `key` of the structure global `g`: `GB_g_m<k0>` for a member of the structure, `GB_g_m<k0>_<k1>` through a by-value structure member (decision 0064 item 13)."""
    return f"{g}_m" + "_".join(str(k) for k in ((key,) if isinstance(key, int) else key))


def _pseudo_member_text(text: str, g: str, key: int | tuple[int, ...]) -> str:
    """`text` with the block term of a structure global's matrix member (`member(loc(GB_g(), 0), k0)`, or `member(loc(member(loc(GB_g(), 0), k0), 0), k1)` through a by-value structure member) written as the
    pseudo global block `GB_g_m<k0>()` (`_pseudo_name`), so that the rows of that member read as the rows of a global matrix (`parse_gb_index_row`, `matrix_global_group`)."""
    steps = (key,) if isinstance(key, int) else key
    pattern = rf"loc\(\s*{re.escape(g)}\(\s*\)\s*,\s*0\s*\)"
    for i, k in enumerate(steps):
        pattern = rf"member\(\s*{pattern}\s*,\s*{k}\s*\)"
        if i + 1 < len(steps):
            pattern = rf"loc\(\s*{pattern}\s*,\s*0\s*\)"
    return re.sub(pattern, f"{_pseudo_name(g, key)}()", text)


def matrix_member_global_group(clauses: list[tuple[str, int, str]], i: int, end: int, fields: dict[str, str], gbs: dict[str, int],
                               counts: dict[str, dict[tuple[int, ...], int]], lens: tuple[int, dict[str, str]], g: str, k0: int | tuple[int, ...]):
    """Decision 0064 items 3, 9 and 17 (Part E slice 3b-3): the row group of the MATRIX MEMBER k0 of the structure global `g` in `program_start`, starting at clause `i` (the value permission; `lens`
    is the line and `parse_block_row` of the member's length facts clause that preceded it).  The group is the one of a global matrix (`matrix_global_group`: the value and flag permissions and the
    flags over `N x M`, the listed values, the rows' rests, the type's own range of an unknown value) with the block `member(loc(GB_g(), 0), k0)` for `GB_g()`: it is judged by the same function
    on the clauses with that term written as a pseudo global; its liveness cell is the structure's (the cell row before it), so the group ends at the first clause that is no row of it.  N, M and
    the cell's field must be those of a matrix member k0 of a pinned `alloc_struct_...` of the unit.  Returns what `matrix_global_group` returns, the group's own end in place of its liveness cell."""
    pseudo = _pseudo_name(g, k0)
    key = (k0,) if isinstance(k0, int) else tuple(k0)
    lens_line, q0 = lens
    lens_text = _pseudo_member_text(f"forall {q0['k']}: Int :: {{ loc({q0['b']}, {q0['k']}) }} (0 <= {q0['k']}) && ({q0['k']} < {q0['hi']}) ==> {q0['raw'] if 'raw' in q0 else q0['cons']}", g, k0)
    q0p = parse_block_row(lens_text)
    if q0p is None:
        return i, None, [(lens_line, "the length facts of a structure global's matrix member are not a row `forall k :: { loc(member(...), k) } 0 <= k && k < N ==> len(member(loc(..., k), 0)) == M`")]
    extent: list[tuple[str, int, str]] = []
    j = i
    while j < end:
        kw, ln, text = clauses[j]
        t = _pseudo_member_text(text, g, k0)
        x = parse_gb_index_row(t)
        if (x is not None and x["g"] == pseudo) or re.match(rf"loc\(member\(loc\({re.escape(pseudo)}\(\),", norm_viper(t)):
            extent.append((kw, ln, t))
            j += 1
            continue
        break
    if not extent:
        return i, None, [(lens_line, "the length facts of a structure global's matrix member are not followed by its row group (decision 0064 item 9)")]
    last_ln = extent[-1][1]
    synthetic = [*extent, ("ensures", last_ln, f"acc(lvloc({pseudo}()).lv)")]
    gbs2 = dict(gbs)
    gbs2[pseudo] = 0
    _next, group, problems = matrix_global_group(synthetic, 0, len(synthetic), fields, gbs2, counts, (lens_line, q0p))
    if group is None:
        return i + len(extent), None, problems
    _g, n, t, targets, _a, _b = group
    cols = int(re.search(r"==([1-9][0-9]*)$", q0p["cons"]).group(1)) if re.search(r"==([1-9][0-9]*)$", q0p["cons"]) else 0
    if not (_matrix_pair_ok(key[0], n, cols, t) if len(key) == 1 else (key, n, cols, t) in _MATRIX_CHAIN_PAIRS):
        return i + len(extent), None, [(lens_line, f"the matrix member {key} of `{g}` has {n} rows, {cols} columns and the cell field `{t}`: no matrix member of a pinned `alloc_struct_...` of this unit "
                                                    "has these counts, this index and this cell (decision 0064 items 3 and 17)")]
    return i + len(extent), (g, n, t, targets, key, None), problems


def matrix_global_shapes(src: Source, decls: list[Decl]) -> dict[str, tuple[int, int, str]]:
    """The global matrices of the unit as `program_start`'s groups claim them: `GB_g` -> (N rows, M columns, the cell's field suffix), read from the length facts clause
    `forall k :: { loc(GB_g(), k) } 0 <= k && k < N ==> len(member(loc(GB_g(), k), 0)) == M` followed, in the same method, by the two-binder value permission over `N x M`
    (`matrix_global_group` judges the group; a contract's rows are tied to these counts, so a wrong group is reported there and the shape here is the claimed one)."""
    out: dict[str, tuple[int, int, str]] = {}
    for d in decls:
        if d.kind != "method" or d.name != PROGRAM_START:
            continue
        pending: dict[str, tuple[int, int]] = {}
        for kw, _ln, text in clause_texts(src, d):
            if kw != "ensures":
                continue
            q = parse_block_row(text)
            m0 = GB_TERM_RE.match(q["b"]) if q else None
            if q is not None and m0 is not None and q["lo"] == "0":
                lm = re.fullmatch(rf"len\(member\(loc\({re.escape(q['b'])},{re.escape(q['k'])}\),0\)\)==(?P<m>[1-9][0-9]*)", q["cons"])
                if lm is not None:
                    pending[m0.group(1)] = (int(q["hi"]), int(lm.group("m")))
                continue
            x = parse_gb_index_row(text)
            if x is not None and len(x["binders"]) == 2 and x["g"] in pending and x["lo"] == "0" and (int(x["hi"]), int(x["jhi"])) == pending[x["g"]]:
                mv = re.fullmatch(rf"acc\({re.escape(x['cell'])}\.v_(?P<t>[\w$']+)\)", x["cons"])
                if mv is not None:
                    out.setdefault(x["g"], (int(x["hi"]), int(x["jhi"]), mv.group("t")))
    return out


def matrix_block_named(text: str, shapes: dict[str, tuple[int, int, str]]) -> str | None:
    """The global matrix of `shapes` (`GB_g`) whose block term `GB_g()` stands in `text`, or None."""
    for g in shapes:
        if re.search(rf"(?<![\w$']){re.escape(g)}\s*\(\s*\)", text):
            return g
    return None


def matrix_place_names(src: Source, d: Decl, decls: list[Decl], shapes: dict[str, tuple[int, int, str]],
                       member_shapes: dict[str, dict[tuple[int, ...], tuple[int, int, str]]], mshapes: dict[tuple[str, int], tuple[int, int, str]] | None = None) -> dict[str, str]:
    """Audit finding 5 (round E2a): every variable of method `d` that the body assigns (any number of times) the place of a MATRIX, as a name -> what it is: `X := alloc_arr_row_...(N)`
    (a local matrix), `X := loc(GB_g(), 0)` of a global matrix of `shapes`, `X := loc(member(V, k), 0)` with V a local that the body assigns an `alloc_struct_<n>_<tag>()` whose member k is a
    matrix of `member_shapes`.  A row with ONE bound variable over such a place reads the matrix flat; the places that `row_allocs`, `global_matrix_places` and `member_matrix_places` keep
    are those assigned once, this keeps every assignment (a place bound twice is no place for a two-binder row, and no place for a flat one either)."""
    rhs_of: dict[str, list[str]] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        code = src.code[n - 1]
        am = LOCAL_ASSIGN_RE.match(code)
        if am is not None:
            targets = [t.strip() for t in am.group("lhs").split(",")]
            for t in targets:
                rhs_of.setdefault(t, []).append(norm_viper(am.group("rhs")) if len(targets) == 1 else "<multi>")
            continue
        vm = LOCAL_VAR_INIT_RE.match(code)
        if vm is not None:
            rhs_of.setdefault(vm.group("x"), []).append(norm_viper(vm.group("rhs")))
    structs: dict[str, str] = {}
    for v, rs in rhs_of.items():
        for r in rs:
            cm = ALLOC_CALL_RE.match(r)
            if cm is not None and cm.group("name")[len(ALLOC_PREFIX):] in member_shapes:
                structs[v] = cm.group("name")[len(ALLOC_PREFIX):]
    out: dict[str, str] = {}
    for x, rs in rhs_of.items():
        for r in rs:
            if (cm := re.fullmatch(r"(?P<name>alloc_arr_(?:row|mat)_[A-Za-z0-9_$']+)\(.*\)", r)) is not None:
                out[x] = f"a local matrix (`{cm.group('name')}`)"
            elif (gm := re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", r)) is not None and gm.group(1) in shapes:
                out[x] = f"the place of the global matrix `{gm.group(1)}`"
            elif (mg := re.fullmatch(r"loc\(member\(loc\((GB_[\w$']+)\(\),0\),([0-9]+)\),0\)", r)) is not None and mshapes and (mg.group(1), int(mg.group(2))) in mshapes:
                out[x] = f"the place of the matrix member {mg.group(2)} of the structure global `{mg.group(1)}`"
            elif (mm := re.fullmatch(r"loc\((?P<b>member\(.*\)),0\)", r)) is not None and (ch := member_chain(mm.group("b"))) is not None and ch[0] in structs \
                    and tuple(ch[1]) in member_shapes[structs[ch[0]]]:
                out[x] = f"the place of the matrix member {'.'.join(str(k) for k in ch[1])} of `{ch[0]}`"
    return out


def matrix_member_global_shapes(src: Source, decls: list[Decl]) -> dict[tuple[str, int], tuple[int, int, str]]:
    """The matrix members of the structure globals of the unit as `program_start`'s groups claim them: (`GB_g`, member index k0) -> (N rows, M columns, the cell's field suffix), read from the length
    facts clause over `member(loc(GB_g(), 0), k0)` and the first two-binder permission after it (`matrix_member_global_group` judges the group); only one an allocation's matrix member of the unit
    confirms (`_MATRIX_PAIRS`) is an entry."""
    out: dict[tuple[str, int], tuple[int, int, str]] = {}
    for d in decls:
        if d.kind != "method" or d.name != PROGRAM_START:
            continue
        cl = [(kw, ln, t) for kw, ln, t in clause_texts(src, d) if kw == "ensures"]
        for idx, (_kw, _ln, text) in enumerate(cl):
            q = parse_block_row(text)
            bm = re.fullmatch(r"member\(loc\((GB_[\w$']+)\(\),0\),([0-9]+)\)", q["b"]) if q is not None else None
            lm = re.fullmatch(rf"len\(member\(loc\({re.escape(q['b'])},{re.escape(q['k'])}\),0\)\)==(?P<m>[1-9][0-9]*)", q["cons"]) if bm is not None else None
            if q is None or bm is None or lm is None or q["lo"] != "0" or idx + 1 >= len(cl):
                continue
            g, k0 = bm.group(1), int(bm.group(2))
            x = next((xx for _k2, _l2, t2 in cl[idx + 1:] if (xx := parse_gb_index_row(_pseudo_member_text(t2, g, k0))) is not None), None)  # the structure's cell row may stand between
            if x is None or len(x["binders"]) != 2 or x["g"] != f"{g}_m{k0}" or x["lo"] != "0" or x["hi"] != q["hi"] or x["jlo"] != "0" or x["jhi"] != lm.group("m"):
                continue
            mv = re.fullmatch(rf"acc\({re.escape(x['cell'])}\.v_(?P<t>[\w$']+)\)", x["cons"])
            if mv is not None and _matrix_pair_ok(k0, int(q["hi"]), int(lm.group("m")), mv.group("t")):
                out.setdefault((g, k0), (int(q["hi"]), int(lm.group("m")), mv.group("t")))
    return out


def gb_matrix_row_problem(kind: str, guard: str | None, body: str, shapes: dict[str, tuple[int, int, str]], perm_formals: frozenset[str]) -> str | None:
    """Decision 0064 items 9 and 17 (Part E slice 3a): a quantified row of a method's `requires` or `ensures` over a GLOBAL matrix's block term.  None when `body` is no such
    row (another rule looks at it), "" when it is one, else the reason.  The rows (g a global matrix of `program_start`, N rows, M columns, cell field suffix t, F the cell
    `loc(member(loc(GB_g(), k), 0), j)` as the trigger): the length facts of the rows, `forall k :: { loc(GB_g(), k) } 0 <= k && k < N ==> len(member(loc(GB_g(), k), 0)) == M`
    (the M `program_start` states); over `0 <= k < N` and `0 <= j < M` the permission `acc(F.v_t[, a])` or `acc(F.d_t[, a])` (a a `Perm` formal of the method), the flag `F.d_t`, the
    type's range of `F.v_t` alone or under the flag, and (an `ensures`) `old(F.d_t) ==> F.d_t`.  No count other than the group's, no other field, no part of the matrix."""
    bq = parse_block_row(body)
    if bq is not None and GB_TERM_RE.match(bq["b"]) and "len(member(" in bq["cons"]:
        g = bq["b"][:-2]
        lm = re.fullmatch(rf"len\(member\(loc\({re.escape(bq['b'])},{re.escape(bq['k'])}\),0\)\)==(?P<m>[1-9][0-9]*)", bq["cons"])
        if lm is None:
            return None  # the length facts of an array of structures: the older rule
        if g not in shapes:
            return None if lm.group("m") == "1" else f"`{g}` is no global matrix of `program_start`, and a length fact with {lm.group('m')} columns is a matrix's"
        if guard is not None:
            return "a guard on the length facts of a global matrix"
        if bq["lo"] != "0" or int(bq["hi"]) != shapes[g][0] or int(lm.group("m")) != shapes[g][1]:
            return f"the length facts of `{g}` run over `0 <= k < {shapes[g][0]}` and state {shapes[g][1]} columns, found `{bq['lo']} <= k < {bq['hi']}` and {lm.group('m')}"
        return ""
    x = parse_gb_index_row(body)
    if x is None or len(x["binders"]) != 2:
        flat = matrix_block_named(body, shapes)
        if flat is not None:
            # audit finding 5 (round E2a): a row with one bound variable (or three) over the slots of a matrix's block reads the matrix flat, a row's slot as a cell
            return (f"a quantified row with {len(x['binders']) if x is not None else 'one or three'} bound variables over the block of the global matrix `{flat}` reads the matrix flat, "
                    "a row's slot as a cell: over a matrix's block the only one-binder row is the row-length fact, every other row has a bound variable per index step (decision 0064 items 9 and 17)")
        return None
    g = x["g"]
    if g not in shapes:
        return f"`{g}` is no global matrix of `program_start`"
    n, cols, t = shapes[g]
    if guard is not None and (GUARD_BAD_RE.search(guard) or not guard.strip()):
        return "the guard holds a permission, a quantifier or a labelled `old`"
    if x["lo"] != "0" or int(x["hi"]) != n or x["jlo"] != "0" or int(x["jhi"]) != cols:
        return f"the rows over the global matrix `{g}` run over `0 <= k < {n}` and `0 <= j < {cols}`, the group's (decision 0064 item 9)"
    return _matrix_cons_problem(kind, x["cell"], x["cons"], t, f"`{g}`", perm_formals)


def sarr_global_shapes(src: Source, decls: list[Decl]) -> dict[str, tuple[int, dict[int, tuple[int, str]]]]:
    """The global (or `static` local) arrays of structures with an array member of scalars, as `program_start` states them (Part E slice 3c-3): `GB_g` -> (N elements, {array member a: (M, the element's field suffix)}),
    read from the length-facts clause `forall k :: { loc(GB_g(), k) } 0 <= k && k < N ==> len(member(loc(GB_g(), k), l)) == 1 && ... && len(member(loc(GB_g(), k), a)) == M` that `_is_sarr_lens` accepts: M and the field are
    those of the unit's own allocation (`_SCALAR_ARRAY_COUNTS`, `_SCALAR_ARRAY_FIELDS`).  The group's own rows are judged by `sarr_global_group`."""
    out: dict[str, tuple[int, dict[int, tuple[int, str]]]] = {}
    for d in decls:
        if d.kind != "method" or d.name != PROGRAM_START:
            continue
        for kw, _l, text in clause_texts(src, d):
            q = parse_block_row(text) if kw == "ensures" and norm_viper(text).startswith("forall") else None
            gm = GB_TERM_RE.match(q["b"]) if q is not None else None
            if q is None or gm is None or q["lo"] != "0" or "len(member(" not in q["cons"] or not _is_sarr_lens(q):
                continue
            keys, _why = range_lens_members(q["cons"], f"loc({q['b']},{q['k']})", scalar_arrays=True)
            arrays = {key[0]: (_SCALAR_ARRAY_COUNTS[key], _SCALAR_ARRAY_FIELDS[key]) for key in (keys or []) if len(key) == 1 and key in _SCALAR_ARRAY_COUNTS and key in _SCALAR_ARRAY_FIELDS}
            if arrays:
                out[gm.group(1)] = (int(q["hi"]), arrays)
    return out


def sarr_global_leaves(src: Source, decls: list[Decl]) -> dict[str, tuple[int, dict[tuple[tuple[int, int], ...], str]]]:
    """The leaves of the elements of the global arrays of structures with an array member of scalars (`sarr_global_shapes`), as `agg_place_problem` takes a table: `GB_g` -> (N, {leaf key (`index_leaf_key`'s:
    per step (member, 0) for a cell leaf, (member, M) for an array leaf): the field suffix}).  A cell leaf's field is read from the value permission row of its group in `program_start`; a global whose
    cell leaf has no such row is left out (the group's own rule reports it)."""
    shapes = sarr_global_shapes(src, decls)
    out: dict[str, tuple[int, dict[tuple[tuple[int, int], ...], str]]] = {}
    for d in decls:
        if d.kind != "method" or d.name != PROGRAM_START:
            continue
        clauses = clause_texts(src, d)
        for g, (n, arrays) in shapes.items():
            lens = next((parse_block_row(t) for kw, _l, t in clauses if kw == "ensures" and norm_viper(t).startswith("forall") and parse_block_row(t) is not None
                         and GB_TERM_RE.match(parse_block_row(t)["b"]) and GB_TERM_RE.match(parse_block_row(t)["b"]).group(1) == g and "len(member(" in parse_block_row(t)["cons"]), None)
            if lens is None:
                continue
            slot = f"loc({lens['b']},{lens['k']})"
            keys, _why = range_lens_members(lens["cons"], slot, scalar_arrays=True)
            table: dict[tuple[tuple[int, int], ...], str] = {}
            for leaf in element_leaves(keys or []):
                if len(leaf) == 1 and leaf[0] in arrays:
                    table[((leaf[0], arrays[leaf[0]][0]),)] = arrays[leaf[0]][1]
                    continue
                cell = leaf_receiver(slot, leaf)
                for kw, _l, t in clauses:
                    q = parse_slot_row(t) if kw == "ensures" else None
                    mv = re.fullmatch(rf"acc\({re.escape(cell)}\.v_(?P<t>[\w$']+)\)", q["cons"]) if q is not None and q["trig"] == cell else None
                    if mv is not None:
                        table[tuple((m, 0) for m in leaf)] = mv.group("t")
                        break
            if len(table) == len(element_leaves(keys or [])):
                out[g] = (n, table)
    return out


def sarr_global_places(src: Source, d: Decl, leaves: dict[str, tuple[int, dict[tuple[tuple[int, int], ...], str]]]) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
    """The array places of global arrays of structures with an array member of scalars in method `d` (Part E slice 3c-3): X -> (the line, N, {leaf key: field}) of the locals the body assigns exactly once,
    `X := loc(GB_g(), 0)` of a `g` of `leaves`.  The rows over `block_of(X)` run over the group's own N and are over its leaves, counts and fields (`agg_place_problem`)."""
    assigned: dict[str, list[tuple[int, str]]] = {}
    for n in range(d.body_line or d.line, d.end_line + 1):
        code = src.code[n - 1]
        am = LOCAL_ASSIGN_RE.match(code)
        if am is not None:
            targets = [t.strip() for t in am.group("lhs").split(",")]
            for t in targets:
                assigned.setdefault(t, []).append((n, norm_viper(am.group("rhs")) if len(targets) == 1 else "<multi>"))
            continue
        vm = LOCAL_VAR_INIT_RE.match(code)
        if vm is not None:
            assigned.setdefault(vm.group("x"), []).append((n, norm_viper(vm.group("rhs"))))
    out: dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]] = {}
    for x, rs in assigned.items():
        gm = re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", rs[0][1]) if len(rs) == 1 else None
        if gm is not None and gm.group(1) in leaves:
            n_el, table = leaves[gm.group(1)]
            out[x] = (rs[0][0], str(n_el), table)
    return out


def _sarr_lens_matches(bq: dict, shape: tuple[int, dict[int, tuple[int, str]]]) -> bool:
    """Whether the length-facts row `bq` (`parse_block_row` over a global's block `GB_g()`) states exactly the group's own facts: the group's N elements from 0, and every array member of scalars of the
    shape (`sarr_global_shapes`) with its M, no other count other than 1 (question 375: a count is tied to the group of THIS global, not to any number the unit's table holds)."""
    n, arrays = shape
    if bq["lo"] != "0" or int(bq["hi"]) != n:
        return False
    counts = range_lens_counts(bq["cons"], f"loc({bq['b']},{bq['k']})")
    return {key: c for key, c in counts.items() if c != 1} == {(a,): m for a, (m, _t) in arrays.items()}


def gb_sarr_row_problem(kind: str, guard: str | None, body: str, shapes: dict[str, tuple[int, dict[int, tuple[int, str]]]], perm_formals: frozenset[str]) -> str | None:
    """Decision 0064 items 9 and 17 (Part E slice 3c-3): a quantified row of a method's `requires` or `ensures` over an ARRAY LEAF of the elements of a global array of structures
    (`forall k, j :: { loc(member(loc(GB_g(), k), a), j) } 0 <= k && k < N && 0 <= j && j < M ==> C`).  None when `body` is no such row (another rule looks at it), "" when it is one, else the
    reason.  N is the `program_start` group's, a the array member and M its count and field the unit's own allocation states (`sarr_global_shapes`); the consequent is `_matrix_cons_problem`'s
    (the permission with a `Perm` formal amount, the flag, the type's range alone or under the flag, `old(flag) ==> flag` in an `ensures`)."""
    bq = parse_block_row(body)
    gm = GB_TERM_RE.match(bq["b"]) if bq is not None else None
    if bq is not None and gm is not None and gm.group(1) in shapes and "len(member(" in bq["cons"]:
        # the length facts of the elements of a sarr global: the group's own N and counts (a global that is no sarr global keeps the older reading, which refuses a count other than 1)
        if guard is not None:
            return "a guard on the length facts of a global array of structures"
        return "" if _sarr_lens_matches(bq, shapes[gm.group(1)]) else f"the length facts of `{gm.group(1)}` are not the group's own N and counts (decision 0064 items 3, 9 and 17)"
    for g, (n, arrays) in shapes.items():
        x = parse_sarr_row(body, g)
        if x is None:
            continue
        if x["row"] is not None:
            return f"a one-binder row over the cells of element {x['row']}'s array member of `{g}` is no row of a contract (the rows of an array leaf have a bound variable per index step)"
        if x["member"] not in arrays:
            return f"the member {x['member']} of the elements of `{g}` is no array member of scalars of the unit's allocation (decision 0064 item 17)"
        m, t = arrays[x["member"]]
        if guard is not None and (GUARD_BAD_RE.search(guard) or not guard.strip()):
            return "the guard holds a permission, a quantifier or a labelled `old`"
        if x["lo"] != "0" or int(x["hi"]) != n or x["jlo"] != "0" or int(x["jhi"]) != m:
            return f"the rows over the array member {x['member']} of `{g}` run over `0 <= k < {n}` and `0 <= j < {m}`, the group's and the allocation's (decision 0064 items 9 and 17)"
        return _matrix_cons_problem(kind, x["cell"], x["cons"], t, f"`{g}`", perm_formals)
    return None


def _matrix_cons_problem(kind: str, cell: str, cons: str, t: str, what: str, perm_formals: frozenset[str]) -> str:
    """The consequent of a contract row over the cell `cell` of a matrix whose cells have the field suffix `t` (`what` names the matrix in a message): `acc(F.v_t[, a])` or `acc(F.d_t[, a])` with `a` a
    `Perm` formal of the method, the flag, the type's range of `F.v_t` alone or under the flag, and (an `ensures`) `old(F.d_t) ==> F.d_t`.  "" when it is one of them, else the reason."""
    am = re.fullmatch(rf"acc\({re.escape(cell)}\.(?P<f>[vd]_[\w$']+)(?:,(?P<amt>[^()&|=]+))?\)", cons)
    if am is not None:
        if am.group("f") not in (f"v_{t}", f"d_{t}"):
            return f"the field `{am.group('f')}` is not of the cell `{t}` of {what}"
        if am.group("amt") is not None and not (re.fullmatch(IDENT, am.group("amt")) and am.group("amt") in perm_formals):
            return "the amount of an `acc` is a `Perm` formal of the method"
        return ""
    if cons == f"{cell}.d_{t}":
        return ""
    sides = _split_top(cons, "==>")
    if len(sides) == 1 and re.search(rf"{re.escape(cell)}\.v_{re.escape(t)}(?![\w$'])", cons) and _block_type_range(cons, cell, t):
        return ""
    if len(sides) == 2:
        if sides[0] == f"old({cell}.d_{t})" and sides[1] == f"{cell}.d_{t}":
            return "" if kind == "ensures" else "`old` in a `requires`"
        if sides[0] == f"{cell}.d_{t}" and _block_type_range(sides[1], cell, t):
            return ""
    return f"the consequent is not `acc(F.f)`, the flag, the type's range or a flag implication of the cell `F` of {what}"


_MEMBER_INDEX_TRIGGER_RE = re.compile(rf"^loc\(member\(loc\((?P<blk>member\(.*\)),(?P<x>{IDENT})\),0\),(?P<j>{IDENT})\)$")


def matrix_member_block_flat_problem(body: str, clause_texts_norm: list[str], pairs_ok: Callable[[int, int, int], bool]) -> str | None:
    """Audit round E2a (the measurement of the member's block term): a quantified row with ONE bound variable over the slots of the block `B = member(<chain>, k)` that the clause set states the
    rows of a matrix for (`len(member(loc(B, b), 0)) == M` and a pair (k, N, M) of an allocation) reads the matrix flat, a row's slot as a cell.  None when `body` is no such row."""
    q = parse_block_row(body)
    if q is None or q["lo"] != "0" or "len(member(" in q["cons"]:
        return None
    ch = member_chain(q["b"])
    if ch is None:
        return None
    k, n = ch[1][-1], int(q["hi"])
    for c in clause_texts_norm:
        for mm in re.finditer(rf"len\(member\(loc\({re.escape(norm_viper(q['b']))},{IDENT}\),0\)\)==([0-9]+)(?![0-9])", c):
            if pairs_ok(k, n, int(mm.group(1))):
                return (f"a quantified row with one bound variable over the block `{q['b']}` of a matrix member (the clause set states its row-length fact {mm.group(1)}) reads the matrix flat, "
                        "a row's slot as a cell: its rows have a bound variable per index step (decision 0064 items 3, 9 and 17)")
    return None


def member_matrix_row_problem(kind: str, guard: str | None, body: str, roots: set[str], gbs: set[str], clause_texts_norm: list[str], perm_formals: frozenset[str]) -> str | None:
    """Audit round E2a / decision 0064 items 3, 9 and 17 (Part E, slice 3b-2 and 3b-3): a contract row over the MATRIX MEMBER k0 of the structure a formal or a result `F` points to, or of a
    structure global `loc(GB_g(), 0)`: `forall k, j :: { loc(member(loc(member(ROOT, k0), k), 0), j) } 0 <= k < N && 0 <= j < M ==> CONSEQUENT`.  None when `body` is no such row (another rule
    looks at it), "" when it is one, else the reason.  The tie: N, M and the cell's field suffix are those of a matrix member k0 of a pinned allocation of the unit (`_MATRIX_PAIRS`), the root is
    a formal, a result or a declared global's `loc(GB_g(), 0)`, and the clause set of the method states the lengths the row relies on (`len(member(ROOT, k0)) == N` and the row-length fact
    `len(member(loc(member(ROOT, k0), k), 0)) == M`); the consequent is `_matrix_cons_problem`'s (the amount is the method's own `Perm` formal, unedited)."""
    head = _INDEX_HEAD_RE.match(body.strip())
    if head is None:
        return None
    binders = [x.split(":")[0].strip() for x in head.group("bs").split(",")]
    m = _MEMBER_INDEX_TRIGGER_RE.match(norm_viper(head.group("trigger")))
    if len(binders) != 2 or m is None or m.group("x") != binders[0] or m.group("j") != binders[1] or len(set(binders)) != 2:
        return None
    parts = _split_top(head.group("body"), "==>")
    if len(parts) < 2:
        return None
    try:
        ante = [norm_viper(c) for c in _flatten_and(parts[0])]
    except ValueError:
        return None
    if len(ante) != 4:
        return None
    bounds: list[tuple[str, str]] = []
    for i, b in enumerate(binders):
        lo = re.fullmatch(r"(?P<lo>[0-9]+)<=" + re.escape(b), ante[2 * i])
        hi = re.fullmatch(re.escape(b) + r"<(?P<hi>[1-9][0-9]*)", ante[2 * i + 1])
        if lo is None or hi is None:
            return None
        bounds.append((lo.group("lo"), hi.group("hi")))
    ch = member_chain(m.group("blk"))
    if ch is None:
        return None
    root, steps = ch
    k0 = steps[-1]
    cell = norm_viper(head.group("trigger"))
    cons = norm_viper(_strip_wrap("==>".join(parts[1:])))
    gm = re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", root)
    if (gm is None and root not in roots) or (gm is not None and gm.group(1) not in gbs):
        return f"the root `{root}` of the matrix member is no formal, no result and no declared global's `loc(GB_g(), 0)`"
    if bounds[0][0] != "0" or bounds[1][0] != "0":
        return "the rows over a matrix member start at row 0 and column 0"
    n, mm = int(bounds[0][1]), int(bounds[1][1])
    tm = re.search(rf"{re.escape(cell)}\.[vd]_([\w$']+)", cons)
    t = tm.group(1) if tm else ""
    if not _matrix_pair_ok(k0, n, mm, t):
        return (f"the rows over the member chain {steps} of `{root}` run over {n} rows and {mm} columns with the cell field `{t}`: no matrix member of a pinned `alloc_struct_...` of this unit "
                "has these counts, this index and this cell (decision 0064 items 3 and 17)")
    prefix = chain_prefix_blocks(root, steps)
    blk = prefix[-1]
    for pb in prefix[:-1]:
        if not any(re.search(rf"len\({re.escape(pb)}\)==1(?![0-9])", c) for c in clause_texts_norm):
            return f"the method states no `len({pb}) == 1`: an earlier step of the chain is a by-value structure member whose own length fact the clause set must state (decision 0043 item 4)"
    if not any(re.search(rf"len\({re.escape(blk)}\)=={n}(?![0-9])", c) for c in clause_texts_norm):
        return f"the method states no `len({blk}) == {n}`: the count of a member's rows is the one its facts state"
    if not any(re.search(rf"len\(member\(loc\({re.escape(blk)},{IDENT}\),0\)\)=={mm}(?![0-9])", c) for c in clause_texts_norm):
        return f"the method states no row-length fact `forall k :: ... len(member(loc({blk}, k), 0)) == {mm}`"
    if guard is not None and (GUARD_BAD_RE.search(guard) or not guard.strip()):
        return "the guard holds a permission, a quantifier or a labelled `old`"
    return _matrix_cons_problem(kind, cell, cons, t, f"the matrix member {steps} of `{root}`", perm_formals)


_MEMBER_SARR_TRIGGER_RE = re.compile(rf"^loc\(member\(loc\((?P<blk>member\(.*\)),(?P<x>{IDENT})\),(?P<a>[0-9]+)\),(?P<j>{IDENT})\)$")


def member_sarr_row_problem(kind: str, guard: str | None, body: str, roots: set[str], gbs: set[str], clause_texts_norm: list[str], perm_formals: frozenset[str]) -> str | None:
    """Decision 0064 items 3, 9 and 17 (Part E slice 3c-4): a contract row over an ARRAY LEAF of scalars of the ELEMENTS of the array member K of structures of the structure a formal or a result `F`
    points to, or of a structure global `loc(GB_g(), 0)`: `forall k, j :: { loc(member(loc(member(ROOT, K), k), a), j) } 0 <= k < N && 0 <= j < M ==> CONSEQUENT`.  None when `body` is no such row
    (another rule looks at it, in particular a row whose (K, a) the unit's allocation does not state as an array leaf), "" when it is one, else the reason.  The tie is to the unit's own pinned
    allocation (`_ELEM_ARRAYS`): N, M and the leaf's field suffix are the ones it states for (K, a); the root is a formal, a result or a declared global's `loc(GB_g(), 0)`; the clause set of the method
    states the lengths the row relies on (`len(member(ROOT, K)) == N`, an earlier step's `len(P) == 1` and the length fact `len(member(loc(member(ROOT, K), k), a)) == M`); the consequent, the guard and
    the amount are `member_matrix_row_problem`'s own (`_matrix_cons_problem`: the amount is the method's own `Perm` formal, unedited)."""
    head = _INDEX_HEAD_RE.match(body.strip())
    if head is None:
        return None
    binders = [x.split(":")[0].strip() for x in head.group("bs").split(",")]
    m = _MEMBER_SARR_TRIGGER_RE.match(norm_viper(head.group("trigger")))
    if len(binders) != 2 or m is None or m.group("x") != binders[0] or m.group("j") != binders[1] or len(set(binders)) != 2:
        return None
    ch = member_chain(m.group("blk"))
    if ch is None:
        return None
    root, steps = ch
    leaf = (int(m.group("a")),)
    entry = _ELEM_ARRAYS.get((tuple(steps), leaf))
    if entry is None:
        return None
    parts = _split_top(head.group("body"), "==>")
    if len(parts) < 2:
        return None
    try:
        ante = [norm_viper(c) for c in _flatten_and(parts[0])]
    except ValueError:
        return None
    if len(ante) != 4:
        return None
    bounds: list[tuple[str, str]] = []
    for i, b in enumerate(binders):
        lo = re.fullmatch(r"(?P<lo>[0-9]+)<=" + re.escape(b), ante[2 * i])
        hi = re.fullmatch(re.escape(b) + r"<(?P<hi>[1-9][0-9]*)", ante[2 * i + 1])
        if lo is None or hi is None:
            return None
        bounds.append((lo.group("lo"), hi.group("hi")))
    n_el, cols, t = entry
    cell = norm_viper(head.group("trigger"))
    cons = norm_viper(_strip_wrap("==>".join(parts[1:])))
    gm = re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", root)
    if (gm is None and root not in roots) or (gm is not None and gm.group(1) not in gbs):
        return f"the root `{root}` of the member is no formal, no result and no declared global's `loc(GB_g(), 0)`"
    if bounds[0][0] != "0" or bounds[1][0] != "0" or int(bounds[0][1]) != n_el or int(bounds[1][1]) != cols:
        return (f"the rows over the array leaf {leaf} of the elements of the member {steps} of `{root}` run over `0 <= k < {bounds[0][1]}` and `0 <= j < {bounds[1][1]}`: the pinned allocation states "
                f"{n_el} elements of {cols} cells, from 0 (decision 0064 items 3 and 17)")
    prefix = chain_prefix_blocks(root, steps)
    blk = prefix[-1]
    for pb in prefix[:-1]:
        if not any(re.search(rf"len\({re.escape(pb)}\)==1(?![0-9])", c) for c in clause_texts_norm):
            return f"the method states no `len({pb}) == 1`: an earlier step of the chain is a by-value structure member whose own length fact the clause set must state (decision 0043 item 4)"
    if not any(re.search(rf"len\({re.escape(blk)}\)=={n_el}(?![0-9])", c) for c in clause_texts_norm):
        return f"the method states no `len({blk}) == {n_el}`: the count of a member's elements is the allocation's"
    if not any(re.search(rf"len\(member\(loc\({re.escape(blk)},{IDENT}\),{leaf[0]}\)\)=={cols}(?![0-9])", c) for c in clause_texts_norm):
        return f"the method states no length fact `forall k :: ... len(member(loc({blk}, k), {leaf[0]})) == {cols}`"
    if guard is not None and (GUARD_BAD_RE.search(guard) or not guard.strip()):
        return "the guard holds a permission, a quantifier or a labelled `old`"
    return _matrix_cons_problem(kind, cell, cons, t, f"the array leaf {leaf} of the elements of the member {steps} of `{root}`", perm_formals)


# The quantified rows (decision 0059 items 7 and 8).  Viper refuses `perm` under a quantifier, so a permission check over a
# range is an `assert forall k :: { loc(B, k) } lo <= k && k < hi ==> acc(loc(B, k).f)` row with exactly one field, whose
# `insufficient.permission` is the row's own failure (the map's `assert.failed[insufficient.permission]`); B, lo and hi read no
# heap, so nothing else on the line can produce that reason.  `forall` appears nowhere else but the two trusted contracts
# above, the `exhale` of the same shape, `domain Block`'s axioms and item 8's four loop conjuncts; `old[label]` only in two of those.
# Decision 0060 item 16 adds a range atom's rows in a method's `requires` and `ensures` and their pure `assert` rows
# (`range_atom_row_problem`), a guard `g ==> ` on any of them but a marked row, and the method's `Perm` formal as the amount of a
# permission row or a loop's permission conjunct.
FORALL_RE = re.compile(r"(?<![\w$'])forall(?![\w$'])")
OLD_LABEL_RE = re.compile(r"(?<![\w$'])old\s*\[")
QUANT_STMT_RE = re.compile(r"^\s*(?P<kw>assert|exhale|invariant|requires|ensures)\s+(?P<rest>.*)$")
QUANT_HEAD_RE = re.compile(r"^forall\s+(?P<k>[A-Za-z_$][\w$']*)\s*:\s*Int\s*::\s*\{\s*(?P<trigger>[^{}]*?)\s*\}\s*(?P<body>.*)$", re.S)
HEAP_READ_BASE = r"\.\s*[A-Za-z_$]|(?<![\w$'])(?:perm|acc|old|forperm|forall)(?![\w$'])"
HEAP_READ_RE = re.compile(HEAP_READ_BASE + r"|(?<![\w$'.])p[fg]_[\w$']*\s*\(")  # an application of a `pure` function or of a getter counts as a read (decisions 0062, 0069)
HEAP_READ_NO_APPLICATION_RE = re.compile(HEAP_READ_BASE)
INT_BOUND_RE = re.compile(r"^\(*\s*-?\s*\d+\s*\)*$")


def _squash(text: str) -> str:
    return "".join(text.split())


def _heap_free(text: str) -> bool:
    return HEAP_READ_RE.search(text) is None


def parse_range_quantifier_full(text: str):
    """`forall k: Int :: { loc(block_of(X), k) } lo <= k && k < hi ==> CONSEQUENT` (what follows `assert`, `exhale`, `invariant`,
    `requires` or `ensures`, after a guard): (k, B, antecedent extras, consequent, lo, hi), the extras being the conjuncts after
    the two range conjuncts; None if it is not that shape.  B must be `block_of(X)` for a variable X (decision 0060 item 8, S44
    F-b1: Silicon refuses a trigger `loc(block_of(e), k)` whose `e` holds an operator, so the base of a range is bound to a local
    first), and B, lo and hi read no heap.  The antecedent's `lo <= k && k < hi` are its first two conjuncts."""
    head = QUANT_HEAD_RE.match(text.strip())
    if head is None:
        return None
    k = head.group("k")
    trig = re.match(r"^loc\((?P<b>.+),\s*" + re.escape(k) + r"\s*\)$", head.group("trigger").strip(), re.S)
    if trig is None:
        return None
    b = trig.group("b").strip()
    if BLOCK_BASE_RE.match(_squash(b)) is None:
        return None
    parts = _split_top(head.group("body"), "==>")
    if len(parts) != 2:
        return None
    try:
        ante = [_squash(x) for x in _flatten_and(parts[0])]
    except ValueError:
        return None
    if len(ante) < 2:
        return None
    lo = re.match(r"^(?P<lo>.+)<=" + re.escape(k) + r"$", ante[0])
    hi = re.match(r"^" + re.escape(k) + r"<(?P<hi>.+)$", ante[1])
    if lo is None or hi is None or not (_heap_free(b) and _heap_free(lo.group("lo")) and _heap_free(hi.group("hi"))):
        return None
    return k, b, ante[2:], _strip_wrap(parts[1]), lo.group("lo"), hi.group("hi")


def parse_range_quantifier(text: str):
    """The first four fields of parse_range_quantifier_full: (k, B, antecedent extras, consequent), or None."""
    q = parse_range_quantifier_full(text)
    return None if q is None else q[:4]


def parse_leaf_row(text: str):
    """Decision 0064 item 17: a quantified row over a LEAF of the elements of an array of structures, `forall k: Int :: { R } lo <= k && k < hi ==>
    CONSEQUENT` with R the leaf receiver, the canonical chain `loc(member(<chain>, j), 0)` (decision 0043 item 13's grammar) rooted at the slot
    `loc(block_of(X), k)` of element `k` for a VARIABLE X, with at least one member step: (k, `block_of(X)`, antecedent extras, consequent, lo, hi, R).
    The same fields as `parse_range_quantifier_full` and the receiver as a seventh; the older parser never sees this shape (its callers rebuild the
    cell as `loc(b, k)`), so a leaf row is accepted only where a rule asks for it.  A second binder (a leaf that is an array member, or a row of a
    matrix) is not read: Part E's."""
    head = QUANT_HEAD_RE.match(text.strip())
    if head is None:
        return None
    k = head.group("k")
    trig = norm_viper(head.group("trigger"))
    xs = re.findall(r"(?<![\w$'])block_of\(([A-Za-z_$][\w$']*)\)", trig)
    if len(xs) != 1 or trig.count("block_of(") != 1:
        return None
    if not parse_struct_chain(trig, f"loc(block_of({xs[0]}),{k})"):
        return None
    parts = _split_top(head.group("body"), "==>")
    if len(parts) != 2:
        return None
    try:
        ante = [_squash(x) for x in _flatten_and(parts[0])]
    except ValueError:
        return None
    if len(ante) < 2:
        return None
    lo = re.match(r"^(?P<lo>.+)<=" + re.escape(k) + r"$", ante[0])
    hi = re.match(r"^" + re.escape(k) + r"<(?P<hi>.+)$", ante[1])
    if lo is None or hi is None or not (_heap_free(lo.group("lo")) and _heap_free(hi.group("hi"))):
        return None
    return k, f"block_of({xs[0]})", ante[2:], _strip_wrap(parts[1]), lo.group("lo"), hi.group("hi"), trig


def _row_acc(q) -> tuple[str, str | None] | None:
    """`_range_acc` of a parsed quantified row `q` (a range row, or a leaf row whose cell is its receiver)."""
    return _range_acc(q[3], q[0], q[1], q[6] if len(q) > 6 else None)


def split_guard(rest: str) -> tuple[str | None, str | None]:
    """(guard, quantifier text) of what follows the keyword of a clause or statement: `forall ...`, `(forall ...)`, `g ==> forall ...`
    or `(g) ==> (forall ...)`; the guard is None for an unguarded quantifier, and the quantifier text None when the text is not one
    (decision 0060 item 4: the guard stands outside the quantifier, one conjunct per line)."""
    text = rest.strip()
    inner = _strip_wrap(text)
    if FORALL_RE.match(inner):
        return None, inner
    parts = _split_top(text, "==>")
    if len(parts) < 2:
        return None, None
    body = _strip_wrap(text[len(parts[0]) + len("==>"):])
    if not FORALL_RE.match(body):
        return None, None
    return parts[0].strip(), body


def _std_type_range(cons: str, cell: str, t: str) -> bool:
    """Whether `cons` is the range of the value `cell.v_t`: the standard range of an integer type (8 to 128 bits, signed or
    unsigned: a postcondition of a trusted method is an assumption, so the bounds are not free) or, for a pointer element, WF of
    its value.  As a cell atom's range row is read (`view_problem`): an integer field whose type has a fixed range
    (`VIEW_INT_RANGES`) takes exactly that one, another integer field a standard range, an enumeration's field (`enum_<name>`)
    any `lo <= 0 <= hi` (its own range, decision 0018)."""
    try:
        raw = _flatten_and(cons)
        parts = [_squash(x) for x in raw]
    except ValueError:
        return False
    v = f"{_squash(cell)}.v_{t}"
    if t.startswith("ptr_"):
        if len(parts) == 1:
            return norm_viper(parts[0]) == norm_viper(_view_wf(v))
        # audit round C1, finding 4: the element of a range over `T **` or the leaf of a range over a structure with a `struct S *` member, S a structure:
        # WF followed by the guarded WF_S conjunct `v != null && offset_of(v) < len(block_of(v)) ==> len(member(<chain>, k)) == 1 && ...` (the leaf row of
        # `check_view_wf`, decision 0043 item 8); the guard and the length facts are the ones `struct_wf_lens_problem` accepts.  Audit round C2, finding 1:
        # when S has an array member of structures the facts hold its count and the quantifier over its elements, with a binder the slot does not
        # mention (`struct_lens_conjuncts_problem`, decision 0064 item 3)
        if len(parts) != 2 or norm_viper(parts[0]) != norm_viper(_view_wf(v)):
            return False
        sides = _split_top(_strip_wrap(raw[1]), "==>")
        if len(sides) != 2 or norm_viper(sides[0]) != norm_viper(f"{v} != null && offset_of({v}) < len(block_of({v}))"):
            return False
        try:
            lens = _flatten_and(sides[1])
        except ValueError:
            return False
        return bool(lens) and struct_lens_conjuncts_problem(lens, v) is None
    if len(parts) != 2:
        return False
    lo = re.match(r"^\(*(-?\d+)\)*<=" + re.escape(v) + r"$", parts[0])
    hi = re.match(r"^" + re.escape(v) + r"<=\(*(-?\d+)\)*$", parts[1])
    if lo is None or hi is None:
        return False
    low, high = int(lo.group(1)), int(hi.group(1))
    if t.startswith("enum_"):
        return low <= 0 <= high
    if t in VIEW_INT_RANGES:
        return (low, high) == VIEW_INT_RANGES[t]
    return (low, high) in VIEW_STANDARD_RANGES


# Decision 0064 items 3, 9 and 17 (Part C2): the length facts of an array of structures that a method's `requires` or `ensures` states over a block term
# (`GB_g()` of a global, `member(<chain>, k)` of a structure's array member) are tied to the leaves its permission rows name, as `lint_range_length_facts`
# ties a range over a pointer: a row over a leaf receiver needs the length-facts row of the same range and clause kind to state the member block of the
# leaf and of every nested structure above it, and a leaf with no length-facts row at all is refused.
def lint_block_length_facts(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    sarr_shapes_here = sarr_global_shapes(src, decls)
    for d in decls:
        if d.kind != "method" or d.name.startswith((ARR_ALLOC_PREFIX, ARR_ZERO_PREFIX, ARR_COPY_PREFIX, ALLOC_PREFIX)) or d.name == PROGRAM_START:
            continue
        lens: dict[tuple[str, str, str, str], tuple[int, set[tuple[int, ...]]]] = {}
        leaves: dict[tuple[str, str, str, str], list[tuple[int, tuple[int, ...]]]] = {}
        for kw, n, text in clause_texts(src, d):
            if kw not in ("requires", "ensures"):
                continue
            guard, body = split_guard(text)
            if body is None:
                continue
            ql = parse_block_leaf_row(body)
            if ql is not None:
                chain = parse_struct_chain(ql["recv"], f"loc({ql['b']},{ql['k']})")
                if chain:
                    leaves.setdefault((kw, ql["b"], ql["lo"], ql["hi"]), []).append((n, chain))
                continue
            qb = parse_block_row(body)
            if qb is not None and "len(member(" in qb["cons"]:
                bk = block_member_index(qb["b"])
                gbm = GB_TERM_RE.match(qb["b"])
                sarr_ok = gbm is not None and gbm.group(1) in sarr_shapes_here and _sarr_lens_matches(qb, sarr_shapes_here[gbm.group(1)])
                keys, why = range_lens_members(qb["cons"], f"loc({qb['b']},{qb['k']})", (bk, int(qb["hi"])) if bk is not None else None, sarr_ok)
                if why is None and keys is not None:
                    lens[(kw, qb["b"], qb["lo"], qb["hi"])] = (n, set(keys))
        for key, rows in leaves.items():
            have = lens.get(key)
            if have is None:
                add(rows[0][0], f"the rows over the leaves of the elements of `{key[1]}` in this `{key[0]}` have no length-facts row over the same range "
                                "(decision 0064 items 3 and 9: `len(member(<chain>, j)) == 1` for each member block of the element)")
                continue
            for line, chain in rows:
                need = [chain[:i] for i in range(1, len(chain) + 1)]
                missing = [c for c in need if c not in have[1]]
                if missing:
                    add(line, f"the length facts (line {have[0]}) of `{key[1]}` do not state the member block {missing[0]} of this leaf {chain} (decision 0064 items 3 and 9)")
                    break


# Decision 0064 items 3, 9 and 17 (Part E, slice 3b): the matrix members of the unit's pinned `alloc_struct_<n>_<tag>` allocations, as (member index, N rows, M columns, cell field suffix).  Set by
# `lint_vpr` for the unit it judges, and RESET at the start of every unit (a unit with no such structure is judged with an empty set); consulted ONLY to accept an element length fact with
# M other than 1 and the rows over `member(F, k)` when N, M, the leaf and the cell suffix equal an allocation's own.
_MATRIX_PAIRS: frozenset[tuple[int, int, int, str]] = frozenset()
# The matrix members of the allocations reached THROUGH by-value structure members (a chain of two or more steps, decision 0064 item 13): (the chain, N rows, M columns, the cell's field suffix); reset per unit.
_MATRIX_CHAIN_PAIRS: frozenset[tuple[tuple[int, ...], int, int, str]] = frozenset()

# Decision 0064 items 3 and 17 (Part E, slice 3c-2): the array members of scalars of the unit's pinned `alloc_struct_<n>_<tag>` allocations, {member key: N} (`_SCALAR_ARRAY_FIELDS`: {member key: the element's field suffix}).  Set by `lint_vpr` for the unit it
# judges and RESET at the start of every unit; consulted ONLY to accept an element length fact `len(member(<chain>, k)) == N` with N other than 1 when the allocation's own array member k of
# scalars states the same N (the tie is by number, as the matrix pairs': the lint cannot know a pointer's type).
_SCALAR_ARRAY_COUNTS: dict[tuple[int, ...], int] = {}
_SCALAR_ARRAY_FIELDS: dict[tuple[int, ...], str] = {}

# Decision 0064 items 3, 6 and 17 (Part E, slice 3c-4): the ARRAY LEAVES OF SCALARS of the elements of an array member of structures of the unit's pinned `alloc_struct_<n>_<tag>` allocations
# (`struct T { struct P v[2]; int k; }` with `struct P { int n; int a[3]; }`), as {(the member's key K, the leaf's key L relative to the element): (N elements, M cells, the leaf's field suffix)}.
# The allocation ITSELF is the source (`struct_allocation_problem`'s `shape_out`), never another allocation's count by number; a (K, L) that two allocations state with two triples is left out
# (fail closed).  RESET at the start of every unit by `lint_vpr`; consulted by `range_lens_members` (the count `len(member(slot, L)) == M` of the element at a slot of the member K) and by
# `member_sarr_row_problem` (the rows over such a leaf in a contract).
_ELEM_ARRAYS: dict[tuple[tuple[int, ...], tuple[int, ...]], tuple[int, int, str]] = {}
# The same allocations' element leaves per ALLOCATION (a place knows the allocation its structure local came from): {`struct_<n>_<tag>`: {the member's key: (N, {leaf: (cells, field suffix)})}}; reset per unit.
_ELEM_LEAVES: dict[str, dict[tuple[int, ...], tuple[int, dict[tuple[int, ...], tuple[int, str]]]]] = {}


def element_array_members(src: Source, decls: list[Decl]) -> tuple[dict[tuple[tuple[int, ...], tuple[int, ...]], tuple[int, int, str]],
                                                                    dict[str, dict[tuple[int, ...], tuple[int, dict[tuple[int, ...], tuple[int, str]]]]]]:
    """(`_ELEM_ARRAYS`, `_ELEM_LEAVES`) of the unit: read from every `alloc_struct_<n>_<tag>` that `struct_allocation_problem` accepts; a key of the first stated with two triples is left out."""
    seen: dict[tuple[tuple[int, ...], tuple[int, ...]], set[tuple[int, int, str]]] = {}
    leaves: dict[str, dict[tuple[int, ...], tuple[int, dict[tuple[int, ...], tuple[int, str]]]]] = {}
    chosen: dict[tuple[tuple[int, ...], tuple[int, ...]], set[tuple[int, int, str]]] = {}
    for d in decls:
        if d.kind != "method" or not d.name.startswith(ALLOC_PREFIX) or not STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):]):
            continue
        shape: dict = {}
        if struct_allocation_problem(src, d, d.name[len(ALLOC_PREFIX):], shape) is not None:
            continue
        # `_ELEM_LEAVES` is keyed by the allocation's name (a place knows the allocation it came from) and is always read whole; only the table keyed by NUMBER can collide
        for kl, triple in shape.get("elem_arrays", {}).items():
            seen.setdefault(kl, set()).add(triple)
            if _alloc_selected(d):
                chosen.setdefault(kl, set()).add(triple)
        if shape.get("elem_leaves"):
            leaves[d.name[len(ALLOC_PREFIX):]] = shape["elem_leaves"]
    return {kl: (next(iter(v)) if len(v) == 1 else next(iter(chosen[kl])))
            for kl, v in seen.items() if len(v) == 1 or (_ONLY_ALLOC is not None and len(chosen.get(kl, ())) == 1)}, leaves


def _slot_member_key(slot: str) -> tuple[int, ...] | None:
    """The member key K of the array member whose element is at `slot` = `loc(member(<chain>, ...), idx)` (`member_chain`: the member steps from a Viper variable or `loc(GB_g(), 0)`), else None."""
    m = re.fullmatch(r"loc\((member\(.*\)),(?:[A-Za-z_$][\w$']*|[0-9]+)\)", norm_viper(slot))
    ch = member_chain(m.group(1)) if m else None
    return tuple(ch[1]) if ch else None


def _elem_array_count_ok(slot: str, leaf: tuple[int, ...], count: int) -> bool:
    """Whether the unit's own allocation states, for the elements of the array member at `slot`, an array leaf `leaf` of `count` cells (`_ELEM_ARRAYS`)."""
    key = _slot_member_key(slot)
    return key is not None and (key, leaf) in _ELEM_ARRAYS and _ELEM_ARRAYS[(key, leaf)][1] == count


def _matrix_pair_ok(k: int, n: int, m: int, suffix: str | None = None) -> bool:
    return any(p[0] == k and p[1] == n and p[2] == m and (suffix is None or p[3] == suffix) for p in _MATRIX_PAIRS)


def nested_row_length_fact(part: str, slot: str) -> tuple[int, int, int] | str:
    """(member, R, C) of the TWO-LEVEL length fact of a matrix that is a member of the element at `slot` (decision 0064 item 13, three dimensions, slice 2: a row parameter `int a[][R][C]`), whose rows
    block `member(slot, m)` has R rows and each row `loc(member(slot, m), j)` has C cells: the conjunct `part` (whitespace dropped, the lowering's own parentheses kept) must be exactly
    `forall j :: { loc(member(slot, m), j) } ((0 <= j) && (j < R)) ==> (len(member(loc(member(slot, m), j), 0)) == C)`, m = 0, R and C literals, the binder a name that the slot does not mention.  A regrouped
    or reordered form is a different formula (it may assert `0 <= j` for every `j`) and is refused; the reason, as a string, when `part` is not that."""
    s = _squash(slot)
    m = re.fullmatch(rf"forall(?P<b>{IDENT}):Int::\{{loc\(member\({re.escape(s)},(?P<m>[0-9]+)\),(?P=b)\)\}}\(\(0<=(?P=b)\)&&\((?P=b)<(?P<r>[0-9]+)\)\)==>"
                     rf"\(len\(member\(loc\(member\({re.escape(s)},(?P=m)\),(?P=b)\),0\)\)==(?P<c>[0-9]+)\)", _squash(part))
    if m is None:
        return (f"`{_squash(part)}` is not `forall j :: {{ loc(member(<slot>, 0), j) }} ((0 <= j) && (j < R)) ==> (len(member(loc(member(<slot>, 0), j), 0)) == C)` over the slot `{s}` "
                "(decision 0064 item 13: the two-level length fact of a matrix element)")
    if _mentions_name(s, m.group("b")):
        return f"the bound variable `{m.group('b')}` of the nested length fact occurs in the slot `{s}`"
    if int(m.group("m")) != 0 or int(m.group("r")) < 1 or int(m.group("c")) < 1:
        return f"`{_squash(part)}`: the matrix is the member 0 of the element with R and C literals of at least 1"
    return int(m.group("m")), int(m.group("r")), int(m.group("c"))


def range_lens_members(cons: str, slot: str, matrix: tuple[int, int] | None = None, scalar_arrays: bool = False,
                       arrays_out: dict[tuple[int, ...], int] | None = None,
                       nested_out: dict[tuple[int, ...], tuple[int, int]] | None = None) -> tuple[list[tuple[int, ...]] | None, str | None]:
    """(the member blocks, why not) of the length-facts consequent `cons` (squashed) of a range atom over structures: `len(member(<chain>, j)) == 1`
    for each member block of the element at `slot` (a chain of decision 0043 item 13 rooted at the slot, a literal j each), a member of a member only
    inside a nested structure member, no block twice, and the slot facts `A != B` (decision 0043 item 4) either exactly the pairs of the root or a
    nested slot and a nested slot below it, or none (the range atom's rows state the lengths only: S48 (c2)).  `arrays_out` (a dict the caller owns,
    used only by the allocation `alloc_struct_<n>_<tag>`'s own rule, decision 0064 items 3, 6 and 17): a count N >= 2 is taken at a member block that
    no other member block extends (an ARRAY LEAF of scalars of the element) and recorded in it; the caller ties each such leaf to its own rows.  `nested_out` (a dict the caller owns; decision 0064 item 13,
    three dimensions, slice 2): the element is a matrix `int [R][C]` (a row parameter `int a[][R][C]`): its member 0 states `len(member(slot, 0)) == R` AND the nested quantifier of
    `nested_row_length_fact` over the same member with the same R; a count R other than 1 is admitted at that member only with its nested fact, which is recorded in it as {(0,): (R, C)}."""
    try:
        parts = [_squash(x) for x in _flatten_and(cons)]
    except ValueError:
        return None, "the length facts are not a conjunction"
    plain_counts: dict[tuple[int, ...], int] = {}
    if nested_out is not None:
        rest = []
        for x in parts:
            if x.startswith("forall"):
                got = nested_row_length_fact(x, slot)
                if isinstance(got, str):
                    return None, got
                if (got[0],) in nested_out:
                    return None, f"the nested length fact of the member {got[0]} twice"
                nested_out[(got[0],)] = (got[1], got[2])
            else:
                rest.append(x)
        parts = rest
    members = [x for x in parts if "!=" not in x]
    facts = [x for x in parts if "!=" in x]
    keys: list[tuple[int, ...]] = []
    for part in members:
        m = re.fullmatch(r"len\((?P<m>.*)\)==(?P<n>[0-9]+)", part)
        key = parse_struct_member(m.group("m"), slot) if m else None
        count_ok = m is not None and (int(m.group("n")) == 1 or (matrix is not None and key == (0,) and _matrix_pair_ok(matrix[0], matrix[1], int(m.group("n"))))
                                      or (scalar_arrays and key is not None and _SCALAR_ARRAY_COUNTS.get(key) == int(m.group("n")))
                                      or (arrays_out is not None and key is not None and int(m.group("n")) >= 2)
                                      or (nested_out is not None and key is not None and key in nested_out and nested_out[key][0] == int(m.group("n")))
                                      or (key is not None and int(m.group("n")) >= 2 and _elem_array_count_ok(slot, key, int(m.group("n")))))
        if key is None or not count_ok:
            return None, f"`{part}` is not `len(member(<chain>, <literal>)) == 1` with a chain rooted at the slot `{slot}`"
        if key in keys:
            return None, f"the member block {key} twice"
        keys.append(key)
        plain_counts[key] = int(m.group("n"))
        if arrays_out is not None and int(m.group("n")) != 1:
            arrays_out[key] = int(m.group("n"))
    if not keys:
        return None, "no member block"
    for nkey, (nr, _nc) in (nested_out or {}).items():
        if plain_counts.get(nkey) != nr:
            return None, f"the nested length fact of the member {nkey[0]} has no `len(member({_squash(slot)}, {nkey[0]})) == {nr}` beside it"
    kset = set(keys)
    for key in kset:
        if key[:-1] and key[:-1] not in kset:
            return None, f"the member block {key} is not inside a nested struct member"
    for key in (arrays_out or {}):
        if any(o != key and o[:len(key)] == key for o in kset):
            return None, f"the array leaf {key} has a member block inside it: a count other than 1 is admitted only at a member block that no other extends"
    if facts:
        why = struct_wf_lens_problem(parts, slot, dict(_SCALAR_ARRAY_COUNTS) if scalar_arrays else (dict(arrays_out) if arrays_out else None))
        if why is not None:
            return None, why
    return keys, None


def range_lens_counts(cons: str, slot: str, nested: bool = False) -> dict[tuple[int, ...], int]:
    """{member key: N} of the length facts `cons` of a range atom over structures when `range_lens_members` accepts them (else empty): the N of each `len(member(<chain>, j)) == N`.  `nested`: the
    element may be a matrix with its two-level length fact (`range_lens_members`' `nested_out`; the two sites that tie a row's bound variables to the facts)."""
    keys, why = range_lens_members(cons, slot, scalar_arrays=True, nested_out={} if nested else None)
    if why is not None or keys is None:
        return {}
    out: dict[tuple[int, ...], int] = {}
    for part in _flatten_and(cons):
        m = re.fullmatch(r"len\((?P<m>.*)\)==(?P<n>[0-9]+)", _squash(part))
        key = parse_struct_member(m.group("m"), slot) if m else None
        if key is not None:
            out[key] = int(m.group("n"))
    return out


def range_lens_nested(cons: str, slot: str) -> dict[tuple[int, ...], tuple[int, int]]:
    """{(0,): (R, C)} of the two-level length fact of the matrix element of a range (`range_lens_members`' `nested_out`), empty when `cons` has none or is not accepted."""
    out: dict[tuple[int, ...], tuple[int, int]] = {}
    keys, why = range_lens_members(cons, slot, scalar_arrays=True, nested_out=out)
    return out if why is None and keys is not None else {}


def nested_block_key(member: int) -> tuple:
    """The `_block_key` of the block `member(loc(member(<slot>, member), j), 0)` a three-binder row's third bound variable indexes: the first index step is the row's SECOND binder (position 1)."""
    return (((member, 1),), 0)


def member_chain(b: str) -> tuple[str, list[int]] | None:
    """The block term `b` of a matrix member's rows as (root, member steps): `member(R, k)` or, through by-value structure members, `member(loc(member(R, k1), 0), k2)` ... with R a variable
    or `loc(GB_g(), 0)`; None for anything else."""
    cur = norm_viper(b)
    steps: list[int] = []
    while True:
        m = re.fullmatch(r"member\((.*),([0-9]+)\)", cur)
        if m is None or len(steps) > 4:
            return None
        steps.append(int(m.group(2)))
        inner = m.group(1)
        r = re.fullmatch(r"loc\((member\(.*\)),0\)", inner)
        if r is not None:
            cur = r.group(1)
            continue
        if re.fullmatch(IDENT, inner) or re.fullmatch(r"loc\(GB_[\w$']+\(\),0\)", inner):
            return inner, steps[::-1]
        return None


def chain_prefix_blocks(root: str, steps: list[int]) -> list[str]:
    """The block terms of the chain `steps` from `root`, the last the matrix member's: P1 = `member(root, k1)`, P2 = `member(loc(P1, 0), k2)` ..."""
    out: list[str] = []
    for i, k in enumerate(steps):
        out.append(f"member({root},{k})" if i == 0 else f"member(loc({out[-1]},0),{k})")
    return out


def chain_facts_ok(b: str, has_one: Callable[[str], bool]) -> bool:
    """Whether every EARLIER step of the chain `b` is a by-value structure member whose own length fact `len(P) == 1` the clause set states (`has_one(P)`, the nested slot facts of decision 0043
    item 4 as record 0064 items 3 and 5 extend them); a chain of one step has no earlier step."""
    ch = member_chain(b)
    if ch is None:
        return False
    blocks = chain_prefix_blocks(*ch)
    return all(has_one(p) for p in blocks[:-1])


def block_member_index(b: str) -> int | None:
    """The LAST member step k of the block term `b` when it is a member chain (`member_chain`), else None."""
    ch = member_chain(b)
    return ch[1][-1] if ch else None


def range_lens_problem(cons: str, cell: str, matrix: tuple[int, int] | None = None, scalar_arrays: bool = False, nested: bool = False) -> str | None:
    """Why `cons` is not the length facts of a range atom over structures (`range_lens_members`), or None.  `nested`: the element may be a matrix with its two-level length fact."""
    return range_lens_members(cons, cell, matrix, scalar_arrays, nested_out={} if nested else None)[1]


def _mentions_name(text: str, name: str) -> bool:
    """Whether the identifier `name` occurs in the normalized term `text` (a whole identifier: `k` is not in `k1`)."""
    return re.search(r"(?<![\w$'])" + re.escape(name) + r"(?![\w$'])", text) is not None


def struct_lens_conjuncts_problem(lens: list[str], v: str) -> str | None:
    """The conjuncts `lens` (unsquashed) of the guarded length facts of the pointer value `v` (a variable, or a slot's leaf `loc(block_of(X), k).v_ptr_S`
    of a range or of an element of an array): the structure's own `len(member(v, j)) == 1` and slot facts, and for each array member of structures its
    `len(member(v, j)) == N` and the quantifier over its elements `forall b :: { loc(member(v, j), b) } 0 <= b && b < N ==> <the element's length
    facts>` (decision 0064 items 3 and 17).  **The binder `b` must not occur in `member(v, j)`** (audit round C2, finding 1: `v` under a range's own
    `forall k` mentions `k`, and an inner `forall k` would capture it; the lowering takes the first of k1, k2, ... that the slot does not mention):
    a binder free in the slot expression is refused, and with it a reuse of the outer binder's name.  Returns None when the facts are exactly that,
    else the reason."""
    counts: dict[tuple[int, ...], int] = {}
    others: list[str] = []
    for part in lens:
        if not _strip_wrap(part).startswith("forall"):
            others.append(_squash(part))
            continue
        qb = parse_block_row(part)
        key = parse_struct_member(qb["b"], v) if qb is not None else None
        if qb is None or key is None or qb["lo"] != "0":
            return f"`{_squash(part)}` is not a quantifier over the elements of an array member of `{v}` from 0"
        if _mentions_name(qb["b"], qb["k"]):
            return (f"the binder `{qb['k']}` of the quantifier over the member {key} occurs in its slot expression `{qb['b']}`: an inner quantifier "
                    "that reuses a name its slot mentions captures it (decision 0064 item 3, a length quantifier under another quantifier)")
        # a matrix member: the last step is a matrix member of an allocation, every earlier step a by-value structure member whose own `len(...) == 1` the facts state
        ones = {parse_struct_member(mm.group(1), v) for x in others if (mm := re.fullmatch(r"len\((.*)\)==1", x))}
        chain_ok = all(key[:i] in ones for i in range(1, len(key)))
        keys, why = range_lens_members(qb["cons"], f"loc({qb['b']},{qb['k']})", (key[-1], int(qb["hi"])) if chain_ok else None)
        if why is not None:
            return f"the length facts of the elements of the member {key}: {why}"
        if key in counts:
            return f"the quantifier of the member {key} twice"
        counts[key] = int(qb["hi"])
    # slice 4 (decision 0064 items 3 and 12): the unit's table of arrays of scalars is read here ONLY by a structure that also has a quantified member (a matrix member or a member array of structures: `counts`
    # is not empty), the shape of `struct U { int a; int m[2][2]; int b[2]; int c; }`; a structure with no quantifier stays closed for a count other than 1 (question 374's site, pinned by
    # `test_only_the_range_atoms_sites_read_the_unit_table`)
    why = struct_wf_lens_problem(others, v, counts, dict(_SCALAR_ARRAY_COUNTS) if counts else None)
    if why is not None:
        return why
    stated = {parse_struct_member(m.group(1), v) for x in others if (m := re.fullmatch(r"len\((.*)\)==[0-9]+", x))}
    for key, n in counts.items():
        if key not in stated:
            return f"the member {key} has a quantifier over its {n} elements and no `len(member(<chain>, <literal>)) == {n}`"
    return None


def _is_struct_wf_guarded_lens(text: str, p: str) -> bool:
    """`p != null && offset_of(p) < len(block_of(p)) ==> <the structure's own length facts and the quantifiers of its array members' elements>`: the guarded conjunct of `WF_S(p)`, as a conjunct
    of a cell atom's clause whose own pointer is `p` (`struct_lens_conjuncts_problem` judges the facts; the matrix pairs tie a column count other than 1).  **The guard's root must be the clause's own
    pointer `p`** (question 374, condition 2): a guard and facts about another root would assume the length facts of a pointer the clause does not own (the lint cannot know a pointer's type)."""
    sides = _split_top(_strip_wrap(text), "==>")
    if len(sides) != 2:
        return False
    guard, body = sides
    g = re.fullmatch(r"([A-Za-z_$][\w$']*|loc\(GB_[\w$']+\(\),0\))!=null&&offset_of\(\1\)<len\(block_of\(\1\)\)", norm_viper(guard))
    if g is None or g.group(1) != p:
        return False
    try:
        lens = _flatten_and(body)
    except ValueError:
        return False
    return struct_lens_conjuncts_problem(lens, p) is None


def wf_guarded_rows(src: Source, d: Decl) -> dict[tuple[str, str], set[str]]:
    """{(clause kind, root): {the guarded conjunct, normalized}} of the standalone well-formedness rows `WF(v) && (v != null && offset_of(v) < len(block_of(v)) ==> <lens>)` of the method `d`'s
    `requires` and `ensures` (`struct_wf_member_array_row` says "" for exactly that row): what a cell atom's clause of the same method may repeat (`block_clause_problem`; question 374)."""
    out: dict[tuple[str, str], set[str]] = {}
    for kw, _ln, text in clause_texts(src, d):
        if kw not in ("requires", "ensures") or struct_wf_member_array_row(text) != "":
            continue
        parts = _flatten_and(text)
        head = re.match(r"\(*([A-Za-z_$][\w$']*|loc\(GB_[\w$']+\(\),0\))==null", _squash(parts[0]))
        out.setdefault((kw, head.group(1)), set()).add(norm_viper(_strip_wrap(parts[1])))
    return out


def block_clause_problem(kw: str, rest: str, gbs: set[str], arrays: dict[str, int], roots: set[str], lens: dict[str, set[int]],
                         perm_formals: frozenset[str], wf_rows: dict[tuple[str, str], set[str]] | None = None) -> str | None:
    """Decision 0064 item 15 (heap storage, owners, markers): the `requires` or `ensures` of a method that is one `owns_block` or `owns` site's whole
    part written as a conjunction (not as the rows of one array atom): `P != null && <WF> && offset_of(P) == 0 && acc(loc(block_of(P), -1).tok) && ...`
    under `!(P == null) ==>` (or `!(((P == null) ? 1 : 0) != 0) ==>`, as a parameter's site writes it); `P` a formal, a result, or (a global's cell
    atom `owns(g)`: `loc(GB_g(), 0) != null && ... && acc(loc(GB_g(), 0).v_ptr_<t>) ...`) the global's cell; and, as a conjunct of its own under the
    guard `!(L == null) ==>`, the same shape for the block of a pointer `L` the site's owner closure reaches (a canonical load).  Where a block holds an
    array leaf of scalars its quantified conjuncts are rows over the block TERM of a member of that block's pointer (`member(<chain>, k)` over a
    canonical chain rooted at the pointer, or at one load), each exactly a row `block_row_problem` accepts (`acc` of the value or the flag, the flags
    set, the type's range under the flag or alone), over `0 <= k && k < N` with the N the clause's own length facts state.  Returns None when `rest`
    is not such a clause (another rule looks at it), "" when every quantified conjunct is a row of that grammar, else the reason."""
    text = _strip_wrap(rest.strip())
    sides = _split_top(text, "==>")
    if len(sides) > 2:
        return None
    guard_p = None
    if len(sides) == 2:
        # `!(P == null)`, or as a parameter's site writes it, `!(((P == null) ? 1 : 0) != 0)`; the pointer may be a load
        gm = re.fullmatch(r"!(.+?)==null|!(?:\()?(.+?)==null\?1:0\)?!=0", norm_viper(sides[0]))
        if gm is None:
            return None
        guard_p = gm.group(1) or gm.group(2)
    body = sides[-1]
    try:
        conj = _flatten_and(body)
    except ValueError:
        return None
    pm = re.fullmatch(r"(.+)!=null", norm_viper(conj[0]))
    if pm is None:
        return None
    p = pm.group(1)
    all_roots = roots | {f"loc({g}(),0)" for g in gbs}
    is_load = load_root(p, all_roots) is not None and load_root(p, all_roots)[0] == p
    if p not in all_roots and not is_load:
        return None
    # applicable: a block with its token, or a global's cell (the atom `owns(g)`) holding a pointer
    has_tok = any(norm_viper(c) == f"acc(loc(block_of({p}),-1).tok)" for c in conj)
    has_cell = p.startswith("loc(GB_") and any(norm_viper(c).startswith(f"acc({p}.v_ptr_") for c in conj)
    # an object site `owns(*r)` of a structure with an owning member (decision 0064 item 15, question 293; il-analyst D3): the top-level pointer is no block
    # (no token, no global cell) and its clause holds, as conjuncts of their own, the block clauses of the pointers its closure reaches
    has_nested = any(FORALL_RE.search(c) is not None and len(_split_top(_strip_wrap(c.strip()), "==>")) == 2 for c in conj)
    if not (has_tok or has_cell or has_nested):
        return None
    # question 374 (audit round E3a, finding 6): a clause that is applicable ONLY because it holds the structure's well-formedness conjunct (a guarded quantifier, `has_nested` by it alone) must
    # hold a cell atom of the pointer, a permission to a cell of one of `p`'s own members: `p != null && <the conjunct>` is no site
    only_wf = not (has_tok or has_cell) and all(not (FORALL_RE.search(c) is not None and len(_split_top(_strip_wrap(c.strip()), "==>")) == 2) or _is_struct_wf_guarded_lens(_strip_wrap(c).strip(), p) for c in conj)
    if only_wf and not any(re.match(rf"acc\(loc\(member\({re.escape(norm_viper(p))},[0-9]+\),[0-9]+\)\.[vd]_[\w$']+", norm_viper(_strip_wrap(c).strip())) for c in conj):
        return None
    if guard_p is not None and guard_p != p:
        return "the guard of an `owns_block` clause names another pointer than its block part"
    for c in conj:
        t = _strip_wrap(c).strip()
        if FORALL_RE.match(t):
            bq = parse_block_row(t)
            if bq is None:
                return ("a quantified conjunct of an `owns_block` clause is not a row `forall k: Int :: { loc(B, k) } 0 <= k && k < N ==> ...` over a block "
                        "term B with literal bounds (decision 0064 item 15)")
            bt = block_term(bq["b"], gbs, roots, loads=True)
            if bt is None or bt[0] != "member" or not (bt[1] == p or bt[1].startswith(f"loc(member({p},")):
                return f"the block `{bq['b']}` of a quantified conjunct is not a member block of the clause's own pointer `{p}`"
            why = block_row_problem(kw, None, bq, gbs, arrays, roots, lens, perm_formals)
            if why:
                return why
        elif FORALL_RE.search(t) and _is_struct_wf_guarded_lens(t, p) and re.search(r"len\(member\(loc\(.*\),[0-9]+\)\)==(?!1(?![0-9]))[0-9]+", norm_viper(t)):
            # decision 0064 items 3 and 17 (Part E slice 3b-4; question 374, tightened by audit round E3a, finding 6, question 385): the structure's own well-formedness conjunct inside a cell
            # atom's clause, whose row-length fact has the matrix's column count (slice 3c-4: or the count of an array leaf of the elements, `len(member(loc(...), a)) == M`, any member index a); a count of 1 stays with the older rules.  It is accepted only (1) when it is TEXTUALLY the guarded conjunct
            # of the SAME method's well-formedness row for the same root `p` (`wf_guarded_rows`: a clause that is that row alone), in the same clause kind (an `ensures` of a FORMAL
            # parameter also by the `requires` row: the pointer is unchanged, its well-formedness the same fact), so that it states nothing the method does not state already and a second
            # allocation's other counts cannot enter by number; and (2) in a clause that holds a cell atom of `p` (a permission to a cell of `p`'s own members), not in `p != null && <it>` alone
            known = (wf_rows or {}).get((kw, p), set()) | ((wf_rows or {}).get(("requires", p), set()) if kw == "ensures" and p in roots else set())
            if norm_viper(_strip_wrap(t)) not in known:
                return "the structure's well-formedness conjunct of a cell atom's clause is not textually the guarded conjunct of this method's own well-formedness row for the pointer (decision 0064 items 3 and 17, question 374)"
            if not any(re.match(rf"acc\(loc\(member\({re.escape(norm_viper(p))},[0-9]+\),[0-9]+\)\.[vd]_[\w$']+", norm_viper(_strip_wrap(c).strip())) for c in conj):
                return "the structure's well-formedness conjunct stands in a clause that holds no cell atom of the pointer (decision 0064 items 3 and 17, question 374)"
            continue
        elif FORALL_RE.search(t):
            nested = block_clause_problem(kw, t, gbs, arrays, roots, lens, perm_formals, wf_rows)
            if nested is None:
                return "a conjunct of an `owns_block` clause holds a quantifier that is neither a row nor the block clause of a pointer its closure reaches"
            if nested:
                return nested
    return ""


def struct_wf_member_array_row(rest: str, expect_v: str | None = None) -> str | None:
    """`WF(v) && (v != null && offset_of(v) < len(block_of(v)) ==> <lens>)`, the well-formedness row of a pointer to a structure with an array member
    whose elements are structures (decision 0064 items 3, 7 and 17, as built in Part C2): the length facts the guarded conjunct states are the structure's
    own (`len(member(v, j)) == 1`, `== N` for the array member of N elements) and, for each such array member, the quantifier over its elements
    `forall k :: { loc(member(v, j), k) } 0 <= k && k < N ==> <the element's length facts>` of the same N.  Returns None when `rest` is not that shape (the
    caller looks at it as another row), else "" when it is exactly it, else the reason."""
    try:
        parts = _flatten_and(rest)
    except ValueError:
        return None
    if len(parts) != 2:
        return None
    head = re.match(r"\(*([A-Za-z_$][\w$']*|loc\(GB_[\w$']+\(\),0\))==null", _squash(parts[0]))
    if head is None or norm_viper(parts[0]) != norm_viper(_view_wf(head.group(1))):
        return None
    v = head.group(1)
    sides = _split_top(_strip_wrap(parts[1]), "==>")
    if len(sides) != 2 or "forall" not in sides[1]:
        return None
    if expect_v is not None and v != expect_v:
        return f"the well-formedness row is about `{v}`, not `{expect_v}`"
    if norm_viper(sides[0]) != norm_viper(f"{v} != null && offset_of({v}) < len(block_of({v}))"):
        return "the guard of the structure's length facts is not `v != null && offset_of(v) < len(block_of(v))`"
    try:
        lens = _flatten_and(sides[1])
    except ValueError:
        return "the length facts are not a conjunction"
    why = struct_lens_conjuncts_problem(lens, v)
    return "" if why is None else why


def wf_store_assert_problem(rest: str) -> str | None:
    """`V != null ==> !(!(perm(lvloc(block_of(V)).lv) > none) || !(ROW))`, the check of a pointer value `V` a body stores (an initializer or a store of a
    pointer to a structure with an array member of structures, decision 0043 item 8 with decision 0064 item 3): ROW is the well-formedness row of the
    same V (`struct_wf_member_array_row`, its length quantifier under `struct_lens_conjuncts_problem`).  None when `rest` is not that shape or holds no
    such row, "" when it is exactly it, else the reason (audit round C2, finding 1: the kept Viper of a local array of `struct T *`)."""
    parts = _split_top(rest.strip(), "==>")
    if len(parts) < 2 or "forall" not in rest:
        return None
    g = re.fullmatch(r"([A-Za-z_$][\w$']*)!=null", norm_viper(parts[0]))
    if g is None:
        return None
    v = g.group(1)
    body = _strip_wrap("==>".join(parts[1:]).strip())
    m = re.fullmatch(r"!\((.*)\)", body, re.S)
    if m is None:
        return None
    ors = _split_top(m.group(1), "||")
    if len(ors) != 2 or norm_viper(ors[0]) != norm_viper(f"!(perm(lvloc(block_of({v})).lv) > none)"):
        return None
    neg = re.fullmatch(r"!\((.*)\)", _strip_wrap(ors[1].strip()), re.S)
    if neg is None:
        return None
    why = struct_wf_member_array_row(neg.group(1), v)
    return None if why is None else why


def _is_struct_lens_quantifier(text: str) -> bool:
    """`v != null && offset_of(v) < len(block_of(v)) ==> forall k :: { loc(member(<chain>, j), k) } 0 <= k && k < N ==> <the element's length facts>`: one
    conjunct of the well-formedness of a pointer to a structure with an array member of structures, as an `f__wf` prior holds it (decision 0064 items 3
    and 17); the same quantifier `struct_wf_member_array_row` reads inside the one row."""
    guard, body = split_guard(_strip_wrap(text))
    if guard is None or body is None:
        return False
    g = re.fullmatch(r"([A-Za-z_$][\w$']*|loc\(GB_[\w$']+\(\),0\))!=null&&offset_of\(\1\)<len\(block_of\(\1\)\)", norm_viper(guard))
    qb = parse_block_row(body)
    if g is None or qb is None or qb["lo"] != "0" or parse_struct_member(qb["b"], g.group(1)) is None:
        return False
    key = parse_struct_member(qb["b"], g.group(1))
    # the prior restates the facts a clause set's other conjuncts judge (a nested chain's own `len(...) == 1` is one of them): only the pair is tied here
    return range_lens_members(qb["cons"], f"loc({qb['b']},{qb['k']})", (key[-1], int(qb["hi"]))) [1] is None


def _is_struct_wf_member_array_row(text: str) -> bool:
    return struct_wf_member_array_row(text) == ""


def struct_wf_prior_problem(rest: str) -> str | None:
    """An obligation `assert PRIOR ==> CONCLUSION` of an `f__wf` method whose PRIOR holds the well-formedness row of a pointer to a structure with an
    array member of structures (`struct_wf_member_array_row`) as a conjunct of its own (decision 0064 items 7 and 17, as built in Part C2): None when no
    conjunct of the prior is that row (the line is judged as before), "" when the other conjuncts and the conclusion are heap-free with no quantifier,
    else the reason."""
    text = rest.strip()
    parts = _split_top(text, "==>")
    if len(parts) < 2:
        return None
    prior = parts[0]
    try:
        conjuncts = [_strip_wrap(c) for c in _flatten_and_keeping_quantifiers(prior, _is_struct_wf_member_array_row)]
    except ValueError:
        return None
    if not any(_is_struct_wf_member_array_row(c) or _is_struct_lens_quantifier(c) for c in conjuncts):
        return None
    for c in conjuncts:
        if not (_is_struct_wf_member_array_row(c) or _is_struct_lens_quantifier(c)) and (FORALL_RE.search(c) or not _heap_free(c)):
            return "a conjunct of the prior besides the structure's well-formedness row is a quantifier or reads the heap"
    conclusion = text[len(prior) + len("==>"):]
    if FORALL_RE.search(conclusion) or not _heap_free(conclusion):
        return "the conclusion of an obligation under a structure's well-formedness row is a quantifier or reads the heap"
    return ""


LOAD_CELL_RE = re.compile(r"^(?P<cell>loc\(.+\))\.v_ptr_[\w$']+$")


def _canonical_load(text: str) -> bool:
    """Whether `text` is ONE load of a pointer from a canonical cell chain: `loc(GB_g(), 0).v_ptr_<t>` or `loc(member(<chain>, k), 0).v_ptr_<t>` with the
    chain rooted at one variable (decision 0043 item 13's grammar), and nothing else (no read inside the chain)."""
    c = norm_viper(text)
    m = LOAD_CELL_RE.match(c)
    if m is None or len(LOAD_FIELD_RE.findall(c)) != 1:
        return False
    cell = m.group("cell")
    gb = re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", cell)
    if gb is not None:
        return True
    root = re.search(rf"member\((?:member\()*({IDENT})", cell)
    return root is not None and parse_struct_chain(cell, root.group(1)) is not None


def _canonical_null_test(conjunct: str) -> bool:
    """`!(L == null)`, `L != null`, or the owner member's `!((G ? L : null) == null)` with L a canonical load and G heap-free."""
    c = _strip_wrap(conjunct.strip())
    if c.startswith("!"):
        inner = _strip_wrap(c[1:].strip())
        sides = _split_top(inner, "==")
        if len(sides) != 2 or _sq(sides[1]) != "null":
            return False
        left = _strip_wrap(sides[0].strip())
        if _canonical_load(left):
            return True
        cond = _split_conditional(left)
        return cond is not None and _heap_free(cond[0]) and _canonical_load(_strip_wrap(cond[1])) and _sq(cond[2]) == "null"
    sides = _split_top(c, "!=")
    if len(sides) != 2 or _sq(sides[1]) != "null":
        return False
    left = _strip_wrap(sides[0].strip())
    if _canonical_load(left):
        return True
    cond = _split_conditional(left)
    return cond is not None and _heap_free(cond[0]) and _canonical_load(_strip_wrap(cond[1])) and _sq(cond[2]) == "null"


def _guard_has_only_null_tests(guard: str) -> bool:
    """Whether every conjunct of `guard` that reads the heap is a canonical null test of a canonical load (the rest are heap-free)."""
    try:
        parts = _flatten_and(guard)
    except ValueError:
        return False
    return all(_heap_free(c) or _canonical_null_test(c) for c in parts)


OFFSET_TERM_CHARS_RE = re.compile(r"[\w$'+\-*/%()]+")
# Question 540 (item 1), a K that holds a conditional or a comparison (`(p_b ? 1 : 0)`, `((n > 2) ? 1 : 0)`): the characters of the second grammar.  A K of the
# old characters is read exactly as before; the new grammar admits only what the lowering writes (an Int expression of formals and literals: no heap, no
# call, no quantifier, no `old`, no implication), and a K of it stands in the rows as ONE parenthesised unit.
OFFSET_K_CHARS_RE = re.compile(r"[\w$'+\-*/%()?:<>=!&|]+")
OFFSET_K_FORBIDDEN_RE = re.compile(r"==>|<==>|(?<![\w$'])(?:forall|exists|acc|perm|old|forperm|none|write|wildcard|offset_of|len|block_of|loc|lvloc|null|result|unfolding|let)(?![\w$'])")
OFFSET_K_ATOM_RE = re.compile(rf"(?:{IDENT}|[0-9]+|\(-[0-9]+\))")


def _offset_k_expression(k: str) -> bool:
    """Whether the squashed `k` is a K of the second grammar: an Int expression over names and literals that reads no heap, calls nothing and holds no
    quantifier, `old` or implication (the characters of `OFFSET_K_CHARS_RE`, balanced parentheses, no name followed by a parenthesis)."""
    return (bool(k) and OFFSET_K_CHARS_RE.fullmatch(k) is not None and OFFSET_K_FORBIDDEN_RE.search(k) is None and _heap_free(k)
            and _parens_balanced(k) and re.search(r"[\w$']\s*\(", k) is None)


def _offset_k_substitute(k: str, formals: list[str], args: list[str]) -> str | None:
    """The text of the callee's K (squashed, not wrapped) with the call's actuals put for its formals, or None when K is not of the second grammar, names
    anything but a formal of the callee or `true`/`false`, or an actual is not an atom (a name, a number, a negative number in parentheses).  One pass over
    the name tokens of K: a call whose actuals name the callee's own formals (a recursion) is substituted once, never twice."""
    if not _offset_k_expression(k):
        return None
    bad = False

    def put(m: re.Match[str]) -> str:
        nonlocal bad
        w = m.group(0)
        if w in ("true", "false"):
            return w
        if w not in formals or len(args) != len(formals):
            bad = True
            return w
        a = _squash(args[formals.index(w)])
        if OFFSET_K_ATOM_RE.fullmatch(a) is None:
            bad = True
        return a

    out = re.sub(r"(?<![\w$'])[A-Za-z_$][\w$']*", put, k)
    return None if bad else out


def _parens_balanced(text: str) -> bool:
    depth = 0
    for ch in text:
        depth += (ch == "(") - (ch == ")")
        if depth < 0:
            return False
    return depth == 0


def _offset_range_bounds_problem(x: str, k: str, low: str, high: str) -> str | None:
    """Record 0065 item 8 (Part C): why the bounds of a quantified row over a range atom based at an offset are not the lowering's, or None.
    `low` and `high` are squashed and unwrapped.  The rows run over `(offset_of(X) + K) <= k && k < ((offset_of(X) + K) + N)`: K is
    what the record allows a count (an expression of parameters and constants that reads no memory and does not name the bound variable `k`),
    NOT zero (a zero offset is dropped by the Builder: the zero form's text has no `+ 0`) and not a negative literal; the upper bound
    is the lower bound in a group plus the count N, the very same K text (a bound whose K differs from the lower bound's, or whose offset is
    dropped, is refused: Silicon is no backstop for it, item 8)."""
    off = low[len(f"offset_of({x})+"):]
    inner = _strip_wrap(off)
    if not off or not inner:
        return f"the range's offset after `offset_of({x}) + ` is empty"
    if re.fullmatch(r"-?0+", inner) or re.fullmatch(r"-[0-9]+", inner):
        return f"the range's offset `{off}` is zero or a negative literal: a zero offset is the zero form's text, a negative one is rejected (record 0065 item 8)"
    # a K of the second grammar (a conditional, a comparison) stands as ONE parenthesised unit, as the lowering writes it (question 540, item 1)
    second = (OFFSET_TERM_CHARS_RE.fullmatch(off) is None and off.startswith("(") and _group_end(off, 0) == len(off) - 1 and _offset_k_expression(off))
    if ((OFFSET_TERM_CHARS_RE.fullmatch(off) is None and not second) or not _heap_free(off) or not _parens_balanced(off) or re.search(r"[\w$']\s*\(", off) is not None
            or inner.startswith("-")):
        return (f"the range's offset `{off}` is not an arithmetic expression of parameters and constants that reads no heap "
                "(an application, a function of the block such as `offset_of` or `len`, and a leading minus are not that)")
    if re.search(rf"(?<![\w$']){re.escape(k)}(?![\w$'])", off):
        return f"the range's offset `{off}` names the bound variable {k}"
    prefix = f"({low})+"
    if not high.startswith(prefix):
        return f"the range does not end at `(offset_of({x}) + {off}) + <a count>`: the upper bound's offset is the lower bound's"
    count = high[len(prefix):]
    if not count or re.search(rf"(?<![\w$']){re.escape(k)}(?![\w$'])", count) or not _heap_free(count):
        return f"the range's count after `(offset_of({x}) + {off}) + ` is empty, names {k} or reads the heap"
    return None


def _offset_row_facts(src: Source, md: Decl) -> tuple[list[dict], dict[str, set[tuple[str, str]]]]:
    """Record 0065 item 8 (Part C), the clause reader of the range atoms' offset rules: (the quantified range rows of the method's `requires` and
    `ensures`, the plain clause lines).  A row is {kind, line, x, off, count, guard, recv, field, amount}: `off` is K of the second production
    (`offset_of(X) + K`), "0" for the zero form (`offset_of(X)` alone), None for any other lower bound (a bound local's rows `0 <= k < N`);
    guard is the squashed guard or "".  The plain lines are {kind: {(guard, squashed line)}}, a guard `g ==> line` split at the top."""
    rows: list[dict] = []
    plain: dict[str, set[tuple[str, str]]] = {"requires": set(), "ensures": set()}
    for kw, ln, text in clause_texts(src, md):
        if kw not in ("requires", "ensures"):
            continue
        if not FORALL_RE.search(text):
            parts = _split_top(text.strip(), "==>")
            if len(parts) in (1, 2):
                guard_text, body = ("", parts[0]) if len(parts) == 1 else (_squash(_strip_wrap(parts[0])), parts[1])
                sides = _split_top(_strip_wrap(body), "<=")
                if len(sides) == 2:
                    # `0 <= K` is stored as ("0<=", K), `((offset_of(X) + K) + N) <= len(block_of(X))` as ("<=len", `(offset_of(X)+K)+N`, X): the operands unwrapped, as the rows' bounds are
                    left, right = _squash(_strip_wrap(sides[0])), _squash(_strip_wrap(sides[1]))
                    plain[kw].add((guard_text, "0<=" + right) if left == "0" else (guard_text, f"{left}<=" + right))
            continue
        guard, qt = split_guard(text)
        q = (parse_range_quantifier_full(qt) or parse_leaf_row(qt)) if qt is not None else None  # a leaf row of a range over structures has its receiver as the seventh field
        bm = BLOCK_BASE_RE.match(_squash(q[1])) if q is not None else None
        if q is None or bm is None or q[2]:
            continue
        x = bm.group(1)
        low, high = _squash(_strip_wrap(q[4])), _squash(_strip_wrap(q[5]))
        off: str | None = None
        off_raw = "0"
        count = ""
        if low == f"offset_of({x})" and high.startswith(f"offset_of({x})+"):
            off, count = "0", high[len(f"offset_of({x})+"):]
        elif low.startswith(f"offset_of({x})+") and high.startswith(f"({low})+"):
            off, count = _squash(_strip_wrap(low[len(f"offset_of({x})+"):])), high[len(f"({low})+"):]
            off_raw = low[len(f"offset_of({x})+"):]
        count = _squash(_strip_wrap(count))
        acc = _row_acc(q)
        rows.append({"kind": kw, "line": ln, "x": x, "off": off, "off_raw": off_raw, "count": count, "guard": _squash(_strip_wrap(guard)) if guard else "", "high": high,
                     "recv": _squash(q[6]) if len(q) > 6 and q[6] else "", "field": acc[0] if acc else None, "amount": acc[1] if acc else None})
    return rows, plain


def offset_row_problem(facts: tuple[list[dict], dict[str, set[tuple[str, str]]]], kind: str, lineno: int) -> str | None:
    """Record 0065 item 8 (Part C), the rules over the range rows at an offset, for the `requires` or `ensures` row at `lineno` (its own bounds are
    `range_atom_row_problem`'s second production).  Both read offset text only: a method whose rows over X are all at offset zero is never
    judged here (the zero form's rules are untouched; decision 0064 item 17 and question 505).
    P2, the shape group: the same clause kind (and the same guard) holds the lines `0 <= K`, `0 <= N` and `((offset_of(X) + K) + N) <= len(block_of(X))`
    of this row's K and N, written as the lowering writes them (the offset form always writes `0 <= K`, a literal K included).
    P3, the partners: where X has range rows at an offset in either clause kind and rows in both kinds, every (K, N) of one kind is one of the other's
    (the pair `requires(owns_range(p, n))` and `ensures(owns_range(p + 1, n))` is refused here, as by the lowering: Silicon is no backstop); and
    each permission row's amount (a field of one receiver) equals its partner's."""
    rows, plain = facts
    mine = [r for r in rows if r["line"] == lineno and r["kind"] == kind]
    if not mine:
        return None
    r = mine[0]
    x = r["x"]
    at_offset = any(o["x"] == x and o["off"] not in (None, "0") for o in rows)
    if not at_offset:
        return None
    if r["off"] not in (None, "0"):
        k = r["off"]
        wanted = [(f"0<={k}", f"0 <= {k}"), (f"0<={r['count']}", f"0 <= {r['count']}"), (f"{r['high']}<=len(block_of({x}))", f"({r['high']}) <= len(block_of({x}))")]
        for w, shown in wanted:
            if (r["guard"], w) not in plain[kind]:
                return (f"a range row at an offset needs the shape line `{shown}` in the same `{kind}` (under the same guard), as the lowering writes it "
                        "(record 0065 item 8: the shape line gains `0 <= K`)")
    other = "ensures" if kind == "requires" else "requires"
    theirs = [o for o in rows if o["x"] == x and o["kind"] == other and o["off"] is not None]
    if theirs and r["off"] is not None and (r["off"], r["count"]) not in {(o["off"], o["count"]) for o in theirs}:
        return (f"the range of `{x}` in the `{kind}` (offset `{r['off']}`, count `{r['count']}`) is not the one of its partner in the `{other}`: a pair of range atoms "
                "has the same offset and count (record 0065 item 8: Silicon is no backstop for it)")
    if theirs and r["field"] is not None:
        partners = [o for o in theirs if o["field"] == r["field"] and o["recv"] == r["recv"] and (o["off"], o["count"]) == (r["off"], r["count"])]
        if partners and all(o["amount"] != r["amount"] for o in partners):
            return (f"the permission row of `{x}` in the `{kind}` has the amount `{r['amount']}`, its partner's in the `{other}` is `{partners[0]['amount']}`: "
                    "a pair of range atoms has the same amount (record 0065 item 8)")
    return None


def _offset_callee_ranges(src: Source, callee: Decl, formal_names: list[str]) -> list[tuple[int, str, str]]:
    """Record 0065 item 8 (Part C, the CALLERS' text): [(the position of the formal X, K, N)] of the ranges the callee's `requires` holds at an offset
    (`offset_of(X) + K`, K not zero), K and N squashed.  A callee with none is never the gate of `lint_offset_calls`."""
    rows, _plain = _offset_row_facts(src, callee)
    out: list[tuple[int, str, str]] = []
    for r in rows:
        if r["kind"] == "requires" and r["off"] not in (None, "0") and r["x"] in formal_names:
            item = (formal_names.index(r["x"]), r["off"], r["count"])
            if item not in out:
                out.append(item)
    return out


def _offset_call_shape_re(a: str) -> re.Pattern[str]:
    """The shape row of a call's range at an offset, with the bound locals T and N captured (a range over structures holds the structure type's
    length facts after the well-formedness conjunct: `(wf && (((A != null) && (offset_of(A) < len(block_of(A)))) ==> <len(member(A, j)) == c ...>))`)."""
    wf = f"(({a} == null) || ((({a} == loc(block_of({a}), offset_of({a}))) && (0 <= offset_of({a}))) && (offset_of({a}) <= len(block_of({a})))))"
    group = f"(?:[0-9]+|{IDENT})"
    facts = r"[\w$',()=! &]+?"  # only the characters real facts use (names, numbers, parentheses, commas, `==`, `!=`, `&&`: no `||`, `==>`, `?:`, `<`); the facts are not read by this rule (an admission, pinned), real text has nested members `len(member(loc(member(A, 0), 0), 0)) == 1` and the exclusion `A != loc(member(A, 0), 0)`
    lens = re.escape(f"({wf} && ((({a} != null) && (offset_of({a}) < len(block_of({a})))) ==> ") + f"{facts}" + re.escape("))")
    return re.compile(r"\s*" + re.escape(f"assert (((({a} != null) && ") + "(?:" + re.escape(wf) + "|" + lens + ")" + re.escape(") && (0 <= ") + f"(?P<t>{group})"
                      + re.escape(")) && (0 <= ") + f"(?P<n>{group})" + re.escape(f")) && (((offset_of({a}) + ") + "(?P=t)" + re.escape(") + ") + "(?P=n)"
                      + re.escape(f") <= len(block_of({a})))"))


def lint_offset_calls(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Record 0065 item 8 (Part C of M4.5e2), a CALL of a function whose `requires` holds a range atom at an offset (`owns_range(p + k, n)`):
    the lowering binds the callee's offset K and count N to locals (`T := K[actuals]`, `N := n[actuals]`) beside the base A (the argument), writes
    the shape row `(((A != null && wf(A)) && 0 <= T) && 0 <= N) && ((offset_of(A) + T) + N) <= len(block_of(A))`, and every marked row, the sum forms
    and the separation rows read A's range as `offset_of(A) + T` ... `(offset_of(A) + T) + N`.  The rule engages only for a call whose callee has such a
    row (the zero form's call text is never judged here: the base corpus has no such call) and refuses a group it cannot read.  It checks, per range:
    (S) the shape row of A, T and N, exactly, before the call; (B) T and N are assigned once each, before the shape row, the callee's K and N with the
    call's actuals substituted (K and N are a literal or a formal of the callee: any other expression is refused as not read); (U) between the shape
    row and the call, `offset_of(A)` occurs only as `offset_of(A) + T` (a dropped offset, two bounds on different locals, a bare separation end, a row
    at offset zero are refused) and in the shape row's own well-formedness conjunct; (R) a quantified row over A holds the bounds
    `((offset_of(A) + T) <= k) && (k < ((offset_of(A) + T) + N))`, and the sum form of another range's interval over A's rows holds that range's.
    It does NOT read: the amounts, guards and kept flags (their own rules; the amount of a reads range's first slot is `_range_amount_inner`'s), that
    every row of a group is present, the count N of a separation row's interval end, and where A comes from."""
    by_name = {x.name: x for x in decls if x.kind == "method"}
    callees: dict[str, tuple[list[str], list[tuple[int, str, str]]]] = {}
    for name, c in by_name.items():
        formals = [m.group("name") for f in method_formals(src, c) if (m := re.match(rf"^\s*(?P<name>{IDENT})\s*:", f))]
        ranges = _offset_callee_ranges(src, c, formals) if formals else []
        if ranges:
            callees[name] = (formals, ranges)
    if not callees:
        return
    stmt = CallStatement()
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        assigns: dict[str, list[tuple[int, str]]] = {}
        for n in range(d.body_line, d.end_line + 1):
            code = src.code[n - 1]
            if (m := LOCAL_ASSIGN_RE.match(code)):
                targets = [t.strip() for t in m.group("lhs").split(",")]
                for t in targets:
                    assigns.setdefault(t, []).append((n, _squash(m.group("rhs")) if len(targets) == 1 else "<multi-target>"))
        for n in range(d.body_line, d.end_line + 1):
            m = stmt.match(src.code[n - 1])
            if m is None or m.group("name") not in callees:
                continue
            callee = m.group("name")
            formals, ranges = callees[callee]
            args = [a.strip() for a in parenthesized_list(src.code[n - 1], m.end() - 1)]
            if len(args) != len(formals):
                add(n, f"the call of `{callee}` has {len(args)} arguments for {len(formals)} formals: the range at an offset it passes cannot be read (record 0065 item 8)")
                continue
            found: list[tuple[str, str, str, int]] = []
            for pos, k, cnt in ranges:
                a = args[pos]
                if re.fullmatch(IDENT, a) is None:
                    add(n, f"the call of `{callee}` passes `{a}` as the base of a range at an offset: the lint reads a variable there (record 0065 item 8)")
                    continue
                exps: list[str] = []
                compound_k = False
                for what, text in (("offset", k), ("count", cnt)):
                    if re.fullmatch(r"[0-9]+", text):
                        exps.append(text)
                    elif text in formals:
                        exps.append(_squash(args[formals.index(text)]))
                    elif what == "offset" and (sub := _offset_k_substitute(text, formals, args)) is not None:
                        # question 540, item 1: a K that is an Int expression of the callee's formals and literals (`(b ? 1 : 0)`, `2 - 1`): the bound local's
                        # right side is that expression with the actuals put for the formals, as text (the temporary's-own-value allowance of the one-name K stays
                        # with the one-name K: a K with a name whose actual is a temporary is refused as not read)
                        exps.append(sub)
                        compound_k = True
                    else:
                        add(n, f"the call of `{callee}` passes a range whose {what} `{text}` is not a literal or a formal of the callee: not read (record 0065 item 8)")
                        break
                if len(exps) != 2:
                    continue
                shape_re = _offset_call_shape_re(a)
                shape = None
                for q in range(n - 1, d.body_line, -1):
                    sm = shape_re.fullmatch(" ".join(src.code[q - 1].split()))
                    if sm is not None:
                        shape = (q, sm.group("t"), sm.group("n"))
                        break
                if shape is None:
                    add(n, f"the call of `{callee}` passes `{a}` as a range at an offset and no shape row `0 <= T`, `0 <= N`, "
                           f"`((offset_of({a}) + T) + N) <= len(block_of({a}))` precedes it (record 0065 item 8)")
                    continue
                q, t, cn = shape
                for local, want, what in ((t, exps[0], "offset"), (cn, exps[1], "count")):
                    hits = assigns.get(local, [])
                    if local == want:
                        continue
                    # the actual may itself be a temporary of the call (`t := 2`, passed as `t`): the local holds the temporary's own value expression too
                    wants = {want} | ({assigns[want][0][1]} if len(assigns.get(want, [])) == 1 and not (compound_k and what == "offset") else set())
                    if len(hits) != 1 or hits[0][0] >= q or hits[0][1] not in wants:
                        add(q, f"the range's {what} local `{local}` is not assigned once, before its shape row, the call's `{want}` ({what} of `{callee}`): it is "
                               f"{', '.join(f'`{h[1]}` at line {h[0]}' for h in hits) or 'never assigned'} (record 0065 item 8)")
                found.append((a, t, cn, q))
            seen: set[tuple[str, str, str]] = set()
            for a, t, cn, q in found:
                if (a, t, cn) in seen:
                    continue
                seen.add((a, t, cn))
                bare = re.compile(rf"offset_of\({re.escape(a)}\)(?! \+ {re.escape(t)}(?![\w$']))")
                interval = f"(((offset_of({a}) + {t}) <= k) && (k < ((offset_of({a}) + {t}) + {cn})))"
                wf = f"(({a} == null) || ((({a} == loc(block_of({a}), offset_of({a}))) && (0 <= offset_of({a}))) && (offset_of({a}) <= len(block_of({a})))))"
                for w in range(q, n):
                    line = " ".join(src.code[w - 1].split())
                    if w == q:
                        line = line.replace(wf, "").replace(f"(offset_of({a}) < len(block_of({a})))", "")
                    if bare.search(line):
                        add(w, f"`offset_of({a})` without the call's offset `{t}` between the shape row (line {q}) and the call: every bound, sum, amount and "
                               f"separation row of the range reads `offset_of({a}) + {t}` (record 0065 item 8)")
                    head = line.split("==>")[0]
                    if line.startswith("assert forall") and f"loc(block_of({a}), k)" in head:
                        if interval not in head:
                            add(w, f"a quantified row over `{a}` does not run over `{interval}`: the offset and the count of the call's range (record 0065 item 8)")
                        for b, tb, cb, _qb in found:
                            if b != a and f"block_of({b}) == block_of({a})" in line:
                                wanted = f"((offset_of({b}) + {tb}) <= k)) && (k < ((offset_of({b}) + {tb}) + {cb}))"
                                if wanted not in line:
                                    add(w, f"the sum form of the range of `{b}` over the rows of `{a}` does not hold its interval `{wanted}` (record 0065 item 8)")


def _equalities(line: str) -> list[tuple[str, str, int, int]]:
    """[(S, T, start, end)] of every `(block_of(S) == block_of(T))` of the normalized `line`, T a variable and S any text (a variable or a `loc(...)`
    term); `start` is the index of its `(` and `end` the one after its `)`."""
    out: list[tuple[str, str, int, int]] = []
    pos = 0
    while True:
        i = line.find("(block_of(", pos)
        if i < 0:
            return out
        pos = i + 1
        j = i + len("(block_of(")
        depth = 1
        while j < len(line) and depth:
            depth += {"(": 1, ")": -1}.get(line[j], 0)
            j += 1
        if depth:
            continue
        m = re.match(rf" == block_of\((?P<t>{IDENT})\)\)", line[j:])
        if m is not None:
            out.append((line[i + len("(block_of("):j - 1], m.group("t"), i, j + m.end()))


def _offset_loop_ranges(src: Source, d: Decl) -> dict[str, dict[tuple[str, str], str]]:
    """Record 0065 items 8 and 25 (Part C), the body of a function whose `requires` holds a range atom at an offset: {X: {(K, N)}} for the formals X that
    carry one (the rows `_offset_row_facts` reads: K not zero), K and N squashed and unwrapped, as the rows' bounds are."""
    formals = [m.group("name") for f in method_formals(src, d) if (m := re.match(rf"^\s*(?P<name>{IDENT})\s*:", f))]
    rows, _plain = _offset_row_facts(src, d)
    out: dict[str, dict[tuple[str, str], str]] = {}
    for r in rows:
        if r["kind"] == "requires" and r["off"] not in (None, "0") and r["x"] in formals:
            # (K, N) -> K as the row writes it (squashed, NOT unwrapped): the body's shape lines and tests spell a K that is not one token with its parentheses
            out.setdefault(r["x"], {}).setdefault((r["off"], r["count"]), r["off_raw"])
    return out


def _offset_loop_ranges_text(ranges: dict[tuple[str, str], str] | set[tuple[str, str]]) -> str:
    return ", ".join(f"K = `{k}`, N = `{c}`" for k, c in sorted(ranges))


_APPLICATION_COUNT = r"(?:[0-9]+|[A-Za-z_$][\w$']*)"


def _application_rows_removed(line: str, rest: str, x: str, ranges: dict[tuple[str, str], str]) -> str:
    """Question 540, item 2: `rest` (the text of `line` that L3 and L4 read) without the rows of a `pure` application over X at offset zero, BELOW the
    atom of X (the application's interval `[offset_of(X), offset_of(X) + M)` against the holder's `[offset_of(X) + K, (offset_of(X) + K) + N)`), as the lowering
    writes them and only with the atom's own K and N (the `requires`' text: a changed K or N is not recognised, and the bare `offset_of(X)` stays refused):
    (F) the frame row `(((block_of(X) == block_of(X)) && ((offset_of(X) + K) <= offset_of(X))) && ((offset_of(X) + M) <= ((offset_of(X) + K) + N)))`;
    (S) the application's own shape row `((offset_of(X) + M) <= len(block_of(X)))` when the frame row of the same M follows it (`... ) && FRAME`);
    (C) the same shape row as the CONCLUSION of an `assert PRIOR ==> ((offset_of(X) + M) <= len(block_of(X)))` whose PRIOR holds the atom's own shape row
    `(((offset_of(X) + K) + N) <= len(block_of(X)))` (a shape row that dropped K, stated where the atom's own is not, is refused as before).
    M is a name or a literal."""
    ex = re.escape(x)

    def frame(m: str, e_kr: str, e_c: str) -> str:
        return (rf"\(\(\(block_of\({ex}\) == block_of\({ex}\)\) && \(\(offset_of\({ex}\) \+ {e_kr}\) <= offset_of\({ex}\)\)\) && "
                rf"\(\(offset_of\({ex}\) \+ {m}\) <= \(\(offset_of\({ex}\) \+ {e_kr}\) \+ {e_c}\)\)\)")

    for (_k, c), kr in ranges.items():
        e_kr, e_c = re.escape(kr), re.escape(c)
        shape = rf"\(\(offset_of\({ex}\) \+ (?P<m>{_APPLICATION_COUNT})\) <= len\(block_of\({ex}\)\)\)\) && "
        rest = re.sub(shape + frame("(?P=m)", e_kr, e_c), "", rest)
        rest = re.sub(frame(_APPLICATION_COUNT, e_kr, e_c), "", rest)
    stmt = QUANT_STMT_RE.match(line)
    if stmt is not None and stmt.group("kw") == "assert":
        parts = _split_top(stmt.group("rest"), "==>")
        if len(parts) == 2:
            conclusion = _strip_wrap(parts[1])
            if re.fullmatch(rf"\(offset_of\({ex}\) \+ {_APPLICATION_COUNT}\) <= len\(block_of\({ex}\)\)", conclusion) is not None:
                own = [f"(((offset_of({x}) + {kr}) + {c}) <= len(block_of({x})))" for (_k, c), kr in ranges.items()]
                if any(o in parts[0] for o in own) and rest.rstrip().endswith(parts[1].strip()):
                    rest = rest.rstrip()[:-len(parts[1].strip())]
    return rest


def lint_offset_loops(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Record 0065 items 8 and 25 (Part C of M4.5e2), the BODY of a function whose `requires` holds a range atom at an offset (`owns_range(p + k, n)`,
    `reads_range(p + k, n)`): the entry rows, the loop's invariant conjuncts, its back-edge rows and the rows after the loop all read the range of
    the formal X as `offset_of(X) + K` ... `(offset_of(X) + K) + N`, at its entry values (the formal is never assigned).  The rule engages only for
    such a function (a function whose ranges are all at offset zero is never judged here: the zero form's rules are untouched, question 505) and
    reads, per range (X, K, N) of the `requires`, the lines of the body:
    (L1) every quantified `invariant` or `assert` row over X (guarded; a leaf row of a range over structures too) runs over exactly
    `((offset_of(X) + K) <= k) && (k < ((offset_of(X) + K) + N))`: a bound that dropped the offset, two bounds at different offsets or counts, and
    an entry row and a back-edge row that differ are each refused (the invariant's conjuncts, the marked rows and the rows of the return alike);
    (L2) every test that a pointer lies in X's range (`((block_of(R) == block_of(X)) && (LO <= offset_of(R))) && (offset_of(R) < HI)`: a cell place's
    guard, a read's interval frame) and every sum form of X's interval inside another row's amount (`((block_of(X) == block_of(Y)) && (LO <= k)) &&
    (k < HI)`) holds that interval;
    (L3) a shape line `E <= len(block_of(X))` has `((offset_of(X) + K) + N)` on its left (or is the well-formedness conjunct);
    (L4) `offset_of(X)` stands only in the well-formedness conjuncts of X or as `offset_of(X) + <an expression>` (an access or a bound), never bare.
    L2 reads the function's own `requires`/`ensures` lines too, and the whole body of its `<f>__wf` method (the same formals) reads L1 to L4.
    It does NOT read: amounts, guards and kept flags (their own rules), that every row of a group is there (a dropped row), which loop a row stands
    in, the rows over a pointer that is not a formal of the function (a local's range, a walking pointer: Part D's), nor `requires`/`ensures` (P1 to P3)."""
    ranges_of: dict[str, dict[str, dict[tuple[str, str], str]]] = {}
    for d in decls:
        if d.kind == "method" and d.has_body and (g := _offset_loop_ranges(src, d)):
            ranges_of[d.name] = g
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        # a `<f>__wf` method is the well-formedness check of the contract of `<f>`: its formals are the same, and it states the contract's own rows and tests
        gate = ranges_of.get(d.name) or (ranges_of.get(d.name[:-4]) if d.name.endswith("__wf") else None)
        if not gate:
            continue
        wfs = {x: f"(({x} == null) || ((({x} == loc(block_of({x}), offset_of({x}))) && (0 <= offset_of({x}))) && (offset_of({x}) <= len(block_of({x})))))" for x in gate}
        lens_re = {x: re.compile(rf"\(\({re.escape(x)} != null\) && \(offset_of\({re.escape(x)}\) < len\(block_of\({re.escape(x)}\)\)\)\)") for x in gate}
        # the header's `requires` and `ensures` hold the frames of a read and the sum forms too (their quantified rows and shape lines are P1 to P3's)
        header = range(d.line, d.body_line) if d.name in ranges_of else range(0)
        for n in [*header, *range(d.body_line, d.end_line + 1)]:
            line = " ".join(src.code[n - 1].split())
            if not line or "offset_of(" not in line:
                continue
            in_body = n >= d.body_line
            stmt = QUANT_STMT_RE.match(line)
            # L1: the bounds of a quantified row over a range atom's formal
            if in_body and stmt is not None and stmt.group("kw") in ("assert", "invariant") and FORALL_RE.search(line):
                _guard, qt = split_guard(stmt.group("rest"))
                q = (parse_range_quantifier_full(qt) or parse_leaf_row(qt)) if qt is not None else None
                bm = BLOCK_BASE_RE.match(_squash(q[1])) if q is not None else None
                x = bm.group(1) if bm is not None else None
                if x in gate:
                    low, high = _squash(_strip_wrap(q[4])), _squash(_strip_wrap(q[5]))
                    prefix = f"offset_of({x})+"
                    good = False
                    if low.startswith(prefix) and high.startswith(f"({low})+"):
                        pair = (_squash(_strip_wrap(low[len(prefix):])), _squash(_strip_wrap(high[len(low) + 3:])))
                        good = pair in gate[x]
                    if not good:
                        add(n, f"a quantified row over `{x}` in the body of a function whose range atom is at an offset does not run over "
                               f"`((offset_of({x}) + K) <= k) && (k < ((offset_of({x}) + K) + N))` of the `requires` ({_offset_loop_ranges_text(gate[x])}): "
                               "the loop's place, its entry and back-edge rows and the rows of the return read the atom's own bounds (record 0065 item 8)")
            # L2: a test that a pointer lies in X's range, and a sum form of X's interval
            for s, t, _start, end in _equalities(line):
                tail = _squash(line[end:])
                if t in gate and re.match(rf"^&&\(.*?<=offset_of\({re.escape(_squash(s))}\)\)\)&&\(offset_of\({re.escape(_squash(s))}\)<", tail):
                    ss = _squash(s)
                    if not any(tail.startswith(f"&&((offset_of({t})+{kr})<=offset_of({ss})))&&(offset_of({ss})<((offset_of({t})+{kr})+{c}))") for (k, c), kr in gate[t].items()):
                        add(n, f"the test that `{s}` lies in the range of `{t}` does not hold its interval "
                               f"`((offset_of({t}) + K) <= offset_of(..)) && (offset_of(..) < ((offset_of({t}) + K) + N))` of the `requires` ({_offset_loop_ranges_text(gate[t])}) "
                               "(record 0065 item 8)")
                if s in gate and re.match(r"^&&\(.*?<=k\)\)&&\(k<", tail):
                    if not any(tail.startswith(f"&&((offset_of({s})+{kr})<=k))&&(k<((offset_of({s})+{kr})+{c}))") for (k, c), kr in gate[s].items()):
                        add(n, f"the sum form of the range of `{s}` over the rows of `{t}` does not hold its interval "
                               f"`((offset_of({s}) + K) <= k) && (k < ((offset_of({s}) + K) + N))` of the `requires` ({_offset_loop_ranges_text(gate[s])}) (record 0065 item 8)")
            # L3 and L4: the shape lines and every other occurrence of `offset_of(X)`
            for x, ranges in (gate.items() if in_body else ()):
                rest = _application_rows_removed(line, lens_re[x].sub("", line.replace(wfs[x], "")), x, ranges)
                for m in re.finditer(rf"(?P<pre>[^<>=!]*?)<= len\(block_of\({re.escape(x)}\)\)", rest):
                    pre = _squash(m.group("pre"))
                    if pre.endswith(f"(offset_of({x})"):
                        continue
                    if not any(pre.endswith(f"((offset_of({x})+{kr})+{c})") for (_k, c), kr in ranges.items()):
                        add(n, f"a shape line `... <= len(block_of({x}))` whose left side is not `((offset_of({x}) + K) + N)` of the `requires` "
                               f"({_offset_loop_ranges_text(ranges)}) (record 0065 item 8)")
                # a quantifier's own binder `q<j>` (declared by the line's `forall q<j>`): `(q<j> - offset_of(X))` is the element's index relative to X (the
                # lowering writes it for a quantified clause over `X + c`, question 543's family): an index, not a bound of the atom (audit M4.5e2 session 3)
                for binder in set(re.findall(r"(?<![\w$'])forall\s+(q[0-9]+)\s*:", line)):
                    rest = rest.replace(f"({binder} - offset_of({x}))", "")
                if re.search(rf"offset_of\({re.escape(x)}\)(?! \+ )", rest) is not None:
                    add(n, f"`offset_of({x})` stands bare in the body of a function whose range atom of `{x}` is at an offset: the range is read as "
                           f"`offset_of({x}) + K` (record 0065 item 8)")


def range_atom_row_problem(kw: str, guard: str | None, q, perm_formals: set[str],
                           bound: Callable[[str], tuple[set[int], str] | None] | None = None) -> str | None:
    """Decision 0060 item 16: why the quantified `requires`, `ensures` or pure `assert` row `q` (under `guard`) is not one of the rows
    of a range atom, or None.  The rows (X a variable, F = `loc(block_of(X), k)`, the range `offset_of(X) <= k && k <
    offset_of(X) + n`): `acc(F.f[, a])` with `a` a `Perm` formal of the method (a `requires` or `ensures`; the marked `assert` rows are
    another rule), the flag `F.d_t`, the type's range of `F.v_t`, `F.d_t ==> range`, and `old(F.d_t) ==> F.d_t` (an `ensures` or an
    `assert`).  Nothing else holds a `forall` there."""
    k, b, extra, cons, lo, hi = q[:6]
    recv = q[6] if len(q) > 6 else None  # a leaf row's receiver (decision 0064 item 17), the cell its consequent is about
    x = BLOCK_BASE_RE.match(_squash(b)).group(1)
    if guard is not None:
        if GUARD_BAD_RE.search(guard):
            return "the guard holds a permission, a quantifier or a labelled `old`"
        # a guard of an `assert` row may hold, besides heap-free conjuncts, only the CANONICAL null test of a canonical load (the loaded pointer an owner
        # site's closure tests against null, as a cell atom's guard may: record 0045 item 3, decision 0064 item 15; audit round D1, finding 4): any other
        # use of a pointer read (inside `offset_of`, `block_of`, a comparison with anything but null, arithmetic), a scalar value or a flag stays refused
        if kw == "assert" and not _heap_free(guard) and not _guard_has_only_null_tests(guard):
            return "the guard of an `assert` row reads the heap"
        if not guard.strip():
            return "an empty guard"
    if extra:
        return "an antecedent beyond the range"
    # the emitter parenthesizes every sum under a comparison: `k < (offset_of(p) + n)`
    low, high = _squash(_strip_wrap(lo)), _squash(_strip_wrap(hi))
    info = bound(x) if bound is not None and low == "0" else None
    if info is not None:
        # decision 0063 item 15: the rows over a bound local (`t := loc(GB_g(), 0)`, `t := loc(member(X, k), 0)`) run over `[0, N)`, N the block's length fact
        counts, why = info
        if why:
            return why
        if not re.fullmatch(r"[0-9]+", high) or int(high) not in counts:
            return f"the count {high} of the rows over the bound local `{x}` is not the `len(...) == N` its block's facts state ({', '.join(map(str, sorted(counts)))})"
    elif low.startswith(f"offset_of({x})+"):
        # record 0065 item 8 (Part C): the second production, a range atom based at `p + k`; the zero form's branch below is untouched
        why = _offset_range_bounds_problem(x, k, low, high)
        if why is not None:
            return why
    elif low != f"offset_of({x})":
        return f"the range does not start at `offset_of({x})`"
    else:
        rem = high[len(f"offset_of({x})+"):] if high.startswith(f"offset_of({x})+") else ""
        if not rem or re.search(rf"(?<![\w$']){re.escape(k)}(?![\w$'])", rem):
            return f"the range does not end at `offset_of({x}) + <a count that does not name {k}>`"
    cell = recv if recv is not None else f"loc({_squash(b)},{k})"
    cells = re.escape(cell)
    acc = _range_acc(cons, k, b, recv)
    if acc is not None:
        if kw == "assert":
            return "a permission row (`acc`) is a marked row: unguarded, no wrapping, `assert` only with its own map entry"
        field, amount = acc
        if amount is not None and not (re.fullmatch(IDENT, amount) and amount in perm_formals):
            return "the amount of an `acc` is a `Perm` formal of the method"
        return None
    stripped = _strip_wrap(cons)
    sides = _split_top(stripped, "==>")
    cs = _squash(stripped)
    mp = re.search(cells + r"\.v_(ptr_" + IDENT + ")", cs) if len(sides) == 1 else None
    if mp and _std_type_range(stripped, cell, mp.group(1)):
        return None  # the well-formedness of a pointer element, with its pointee's length facts when it points to a structure (audit round C1, finding 4)
    if recv is None and len(sides) == 1 and "len(member(" in cs:
        # decision 0064 item 7: the length facts of the elements of a range of structures, one quantifier over the slots with the slot as its trigger
        return range_lens_problem(cs, cell, scalar_arrays=True, nested=True)
    if len(sides) == 1:
        if re.fullmatch(cells + r"\.d_" + IDENT, cs):
            return None
        m = re.search(cells + r"\.v_(" + IDENT + ")", cs)
        if m and _std_type_range(stripped, cell, m.group(1)):
            return None
        return "the consequent is not `acc(F.f)`, the flag, the type's range or a flag implication"
    if len(sides) != 2:
        return "the consequent is not `acc(F.f)`, the flag, the type's range or a flag implication"
    ante, cons2 = _squash(_strip_wrap(sides[0])), _strip_wrap(sides[1])
    c2 = _squash(cons2)
    m = re.fullmatch(r"old\(" + cells + r"\.d_(" + IDENT + r")\)", ante)
    if m and c2 == f"{cell}.d_{m.group(1)}":
        return None if kw != "requires" else "`old` in a `requires`"
    m = re.fullmatch(cells + r"\.d_(" + IDENT + ")", ante)
    if m and _std_type_range(cons2, cell, m.group(1)):
        return None
    return "the consequent is not `acc(F.f)`, the flag, the type's range or a flag implication"


def array_global_counts(src: Source, decls: list[Decl]) -> dict[str, int]:
    """The array globals of the unit and their counts N, read from the first quantified row of each group of `program_start` (the group's own rule
    is `array_global_group`; decision 0063 item 9)."""
    out: dict[str, int] = {}
    for d in decls:
        if d.kind != "method" or d.name != PROGRAM_START:
            continue
        for kw, _ln, text in clause_texts(src, d):
            q = parse_block_row(text) if kw == "ensures" else None
            m = GB_TERM_RE.match(q["b"]) if q else None
            if q and m and q["lo"] == "0" and re.fullmatch(rf"acc\(loc\({re.escape(q['b'])},{re.escape(q['k'])}\)\.v_[\w$']+\)", q["cons"]):
                out.setdefault(m.group(1), int(q["hi"]))
            elif q and m and q["lo"] == "0" and "len(member(" in q["cons"]:
                out.setdefault(m.group(1), int(q["hi"]))  # an array of structures: its group starts with the length facts (decision 0064 item 9)
    return out


# Question 373 (a) and (b) (the fourth session's lint step, Task C): the row of an array global's block in a contract was tied to the global's COUNT only (`block_row_problem`: `arrays[g] == N`).
# `_GB_ARRAY_FIELDS[g]` is the field suffix of the global's elements read from the first row of its group in `program_start` (the value permission `acc(loc(GB_g(), k).v_<t>)`), and None for a
# global whose group starts with length facts (an array of structures or a matrix: its cells are reached through leaf receivers, never as `loc(GB_g(), k).f` of a single bound variable).
# Set per unit by `lint_vpr`; consulted ONLY to refuse a one-binder row whose field is not the array's own, or that reads the slots of an aggregate array as cells.  TIGHTENS.
_GB_ARRAY_FIELDS: dict[str, str | None] = {}


def array_global_fields(src: Source, decls: list[Decl]) -> dict[str, str | None]:
    """{array global: the field suffix of its elements, or None for an array of structures or a matrix}, as `array_global_counts` reads the first row of each group of `program_start`."""
    out: dict[str, str | None] = {}
    for d in decls:
        if d.kind != "method" or d.name != PROGRAM_START:
            continue
        for kw, _ln, text in clause_texts(src, d):
            q = parse_block_row(text) if kw == "ensures" else None
            m = GB_TERM_RE.match(q["b"]) if q else None
            if q and m and q["lo"] == "0":
                fm = re.fullmatch(rf"acc\(loc\({re.escape(q['b'])},{re.escape(q['k'])}\)\.v_(?P<t>[\w$']+)\)", q["cons"])
                if fm:
                    out.setdefault(m.group(1), fm.group("t"))
                elif "len(member(" in q["cons"]:
                    out.setdefault(m.group(1), None)
    return out


def method_len_facts(src: Source, d: Decl) -> dict[str, set[int]]:
    """The counts a method's clauses state: block term -> {N} for each `len(B) == N` that stands in a `requires` or an `ensures` (decision 0063
    item 15: a row over a member block's slots has the literal count the facts state)."""
    out: dict[str, set[int]] = {}
    for kw, _ln, text in clause_texts(src, d):
        if kw in ("requires", "ensures"):
            # the block term is balanced (a nested chain has parentheses; a guard `offset_of(p) < len(block_of(p)) ==> len(member(p, 0)) == 4` has an
            # earlier `len(` that is no count)
            for b, n in re.findall(r"len\(((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))+)\)==([0-9]+)", norm_viper(text)):
                out.setdefault(b, set()).add(int(n))
    return out


LOCAL_ASSIGN_RE = re.compile(rf"^\s*(?P<lhs>{IDENT}(?:\s*,\s*{IDENT})*)\s*:=\s*(?P<rhs>.+?)\s*$")
LOCAL_VAR_INIT_RE = re.compile(rf"^\s*var\s+(?P<x>{IDENT})\s*:\s*[A-Za-z]+\s*:=\s*(?P<rhs>.+?)\s*$")
BOUND_RHS_RE = re.compile(r"^loc\((?P<b>.+),(?P<j>-?[0-9]+)\)$")
ALLOC_CALL_RE = re.compile(r"^(?P<name>alloc_struct_[0-9]+_[\w$']+)\(\)$")
ELEMENT_SLOT_RHS_RE = re.compile(rf"^loc\(block_of\((?P<y>{IDENT})\),offset_of\((?P<o>{IDENT})\)\+(?P<e>[0-9]+|{IDENT})\)$")


def member_array_counts(counts: dict[str, dict[tuple[int, ...], int]]) -> dict[tuple[int, ...], set[int]]:
    """Every array member of every structure allocation `alloc_struct_<n>_<tag>`, by member key: key -> {N} (decision 0063 item 15: a member's bound
    local has the literal count of the member at that path and index in ANY allocation of a structure that has an array member there; lowering emits
    the allocation for every such structure, called or not, so the count always has its pinned source)."""
    out: dict[tuple[int, ...], set[int]] = {}
    for per in counts.values():
        for key, n in per.items():
            out.setdefault(key, set()).add(n)
    return out


ELEM_LEAF_INLINE_RE = re.compile(rf"^loc\(member\(loc\((?P<b>member\(.*\)),(?P<e>[0-9]+|{IDENT})\),(?P<a>[0-9]+)\),0\)$")
ELEM_LEAF_SLOT_RE = re.compile(rf"^loc\(member\((?P<s>{IDENT}),(?P<a>[0-9]+)\),0\)$")
ELEM_SLOT_OF_MEMBER_RE = re.compile(rf"^loc\((?P<b>member\(.*\)),(?P<e>[0-9]+|{IDENT})\)$")


def _elem_leaf_block_counts(rhs: str, single: dict[str, str], roots: set[str], gbs: set[str]) -> set[int] | None:
    """`{M}` when `rhs` (the single assignment of a bound local, normalized) is the first cell of the ARRAY LEAF `a` of an element `e` of the member array K of structures of a structure `R` (a root:
    a formal, a result, a structure local from an allocation, a temporary assigned once, or `loc(GB_g(), 0)` of a declared global) and the unit's own allocation states that leaf with M cells
    (`_ELEM_ARRAYS`): `loc(member(loc(member(R, K), e), a), 0)` with the element index a literal or a Viper variable (the element 0 of a literal chain reads like a nested structure's slot), or
    `loc(member(S, a), 0)` with `S := loc(member(R, K), e)` assigned once.  None for any other text (the older rules judge it)."""
    m = ELEM_LEAF_INLINE_RE.match(rhs)
    if m is not None:
        blk, leaf = m.group("b"), int(m.group("a"))
    else:
        sm = ELEM_LEAF_SLOT_RE.match(rhs)
        if sm is None or sm.group("s") not in single:
            return None
        em = ELEM_SLOT_OF_MEMBER_RE.match(single[sm.group("s")])
        if em is None:
            return None
        blk, leaf = em.group("b"), int(sm.group("a"))
    ch = member_chain(blk)
    if ch is None:
        return None
    root, steps = ch
    gm = re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", root)
    if not ((gm is not None and gm.group(1) in gbs) or (gm is None and root in roots)):
        return None
    entry = _ELEM_ARRAYS.get((tuple(steps), (leaf,)))
    return None if entry is None else {entry[1]}


def bound_locals(src: Source, d: Decl, decls: list[Decl], gbs: set[str], arrays: dict[str, int],
                 counts: dict[str, dict[tuple[int, ...], int]] | None = None, flags_only: set[str] | None = None) -> dict[str, tuple[set[int], str]]:
    """Decision 0063 item 15's bound local: the `Ref` locals of method `d` that some statement of its body assigns `loc(B, j)` with B a block term
    (`GB_<g>()` or `member(<chain>, k)`), as {local: (the counts the block's length fact states, why it is no bound local of the grammar or "")}.  A
    bound local is e1a's array local whose rows are `block_of(t)` over `0 <= k < N`: it is assigned exactly `loc(B, 0)` (every assignment the same text)
    with B in the block grammar, and N is, for `GB_g()`, the count of the global's row group in `program_start`, and for `member(<chain>, k)` the literal
    count of the member at that path and index in an `alloc_struct_*` of the unit (`member_array_counts`).  The chain is rooted at a Viper VARIABLE only
    (never an expression): a formal, a result, a local assigned an `alloc_struct_*` call, or any other local that the body assigns exactly once (a
    call-row temporary bound from the argument first, a pointer a call returned, a load for 0045's places), and `loc(GB_<g>(), 0)` of a declared
    global.  `flags_only` (a set the caller owns, `lint_copy_source_rows`): receives the locals that are bound by an ELEMENT COPY's roots only (an element slot's member block, or the array leaf of an element of a
    member array, decision 0064 item 12): the only row over such a block is the source's flags row."""
    assigns: dict[str, list[str]] = {}
    for n in range(d.line + 1, d.end_line + 1):
        line = src.code[n - 1]
        m = LOCAL_ASSIGN_RE.match(line)
        if m:
            targets = [t.strip() for t in m.group("lhs").split(",")]
            for t in targets:
                # a multi-target call (`a, b := m(...)`) assigns each target something that is no `loc(B, 0)`
                assigns.setdefault(t, []).append(norm_viper(m.group("rhs")) if len(targets) == 1 else f"<multi-target {norm_viper(m.group('rhs'))}>")
        elif (m := LOCAL_VAR_INIT_RE.match(line)):
            assigns.setdefault(m.group("x"), []).append(norm_viper(m.group("rhs")))
    by_name = {e.name: e for e in decls if e.kind == "method"}
    formals = {*_formal_names(src, d), *(n for n, _t in method_results(src, d))}
    all_counts = counts if counts is not None else struct_array_counts(src, decls)
    member_counts = member_array_counts(all_counts)

    roots = set(formals)
    single = {x: rhss[0] for x, rhss in assigns.items() if len(rhss) == 1}
    # record 0064 item 17 (the type witness; question 405's shape in a bound local, Part W): the count of a local bound to a member of a chain whose root HAS a type witness entry (a formal or a
    # result of an `f_*`/`pf_*` head, a global of `program_start`'s head, or a local that is exactly a copy of such a formal) is the one `alloc_<that type>` states at that member path and
    # index, never any other allocation's.  Every other root keeps the union (`member_array_counts`)
    gb_types = witness_global_types(src, decls)
    alloc_types = struct_alloc_types(decls)

    def witnessed_type(root: str) -> str | None:
        seen: set[str] = set()
        while root not in seen:
            seen.add(root)
            if (gm := re.fullmatch(r"loc\((GB_[\w$']+)\(\),0\)", root)) is not None:
                return gb_types.get(gm.group(1))
            if root in formals:
                return witness_type_of(src, decls, gb_types, d.name, root) if d.name.startswith(_WITNESS_METHOD_PREFIXES) else None
            if single.get(root) in formals:
                root = single[root]
                continue
            return None
        return None

    for x, rhs in single.items():
        am = ALLOC_CALL_RE.match(rhs)
        if (am and am.group("name") in by_name) or not rhs.startswith("loc("):
            roots.add(x)  # a structure local from an allocation; a temporary bound from the argument, a call's result, a load
    # decision 0064 items 3, 12 and 17 (Part E, the element copy `v[i] = v[j]` of an element with an array member): an ELEMENT SLOT local, `t := loc(block_of(Y), offset_of(Y) + <a
    # literal or a Viper variable>)`, assigned once, with Y a root (a formal, a result, a structure local from an allocation or a temporary assigned once), is a root for chains
    # (`t_k := loc(member(t, k), 0)`, the copied leaf's block): the copy's source-flags row is judged over that member, whose count is the allocation's own (`member_counts`)
    slot_roots: set[str] = set()
    # (audit round L3, finding 3: question 390's shape 1, an element copy whose source is an element of a GLOBAL array of structures, was admitted here by rooting the decay local `ga_g := loc(GB_g(), 0)`;
    # that admission made kept-flag-shaped rows clean beyond the one row it was for, so it is TAKEN BACK WHOLE: the shape is an accepted program whose Viper the lint refuses, listed)
    for x, rhs in list(single.items()):
        sm = ELEMENT_SLOT_RHS_RE.match(rhs)
        if x not in roots and sm is not None and sm.group("y") == sm.group("o") and sm.group("y") in roots:
            roots.add(x)
            slot_roots.add(x)
    pending = {x: BOUND_RHS_RE.match(rhs) for x, rhs in single.items() if x not in roots and rhs.startswith("loc(")}
    changed = True
    while changed:
        changed = False
        for x, m in pending.items():
            if x in roots or m is None:
                continue
            bt = block_term(m.group("b"), gbs, roots)
            # a pointer to a slot that is no array (`&s.t`, the address of a scalar or structure global) is a root for chains
            if bt is not None and (bt[1] not in arrays if bt[0] == "gb" else bt[2] not in member_counts):
                roots.add(x)
                changed = True
    out: dict[str, tuple[set[int], str]] = {}
    for x, rhss in assigns.items():
        if x in formals or not any(r.startswith("loc(") for r in rhss):
            continue
        ms = [BOUND_RHS_RE.match(r) for r in rhss]
        if any(m is None for m in ms) or len(set(rhss)) != 1:
            out[x] = (set(), f"the local `{x}` is not assigned one `loc(B, 0)` (it is assigned {', '.join(f'`{r}`' for r in sorted(set(rhss)))})")
            continue
        m = ms[0]
        b = m.group("b")
        bt = block_term(b, gbs, roots - {x})
        # decision 0064 items 3, 12 and 17 (Part E slice 3c-4, the element copy `t.v[i] = t.v[j]` of an element with an array leaf): the block of the array leaf of an element of a member array of
        # structures, whose count is the unit's own allocation's for that member and leaf (`_ELEM_ARRAYS`).  It is read ONLY where the older reading has no answer (a block that is no canonical chain, or a
        # chain whose member no allocation states as an array): `loc(member(loc(member(R, 0), 0), 1), 0)` is also a nested by-value array member's block, which keeps its `member_counts`
        leaf_counts = None
        if len(rhss) == 1 and m.group("j") == "0" and (bt is None or (bt[0] == "member" and not member_counts.get(bt[2]))):
            leaf_counts = _elem_leaf_block_counts(rhss[0], single, roots - {x}, gbs)
        if leaf_counts is not None:
            out[x] = (leaf_counts, "")
            if flags_only is not None:
                flags_only.add(x)
        elif m.group("j") != "0":
            out[x] = (set(), f"the local `{x}` is bound to slot {m.group('j')} of `{b}`, not the first slot of an array")
        elif bt is None:
            out[x] = (set(), f"the local `{x}` is bound to `loc({b}, 0)`, whose block is neither `GB_g()` of a declared array global nor `member(<chain>, k)` over "
                             "the canonical chain rooted at a Viper variable (a formal, a result, a structure local from an `alloc_struct_*` call or a "
                             "temporary assigned once; decision 0043 item 13)")
        elif bt[0] == "gb":
            if bt[1] in arrays:
                out[x] = ({arrays[bt[1]]}, "")
            else:
                out[x] = (set(), f"`{bt[1]}` is not an array global (no row group of it in `program_start`)")
        elif member_counts.get(bt[2]):
            wt = witnessed_type(bt[1])
            if wt is None:
                out[x] = (member_counts[bt[2]], "")  # a root no entry types (a local from an allocation, a call's result, a load, a formal with no entry): the union of the unit's counts, as before
            elif wt not in alloc_types:
                out[x] = (set(), f"`{bt[1]}` is typed `{wt}` by its type witness entry, and no `alloc_{wt}` method of the file declares it: the count of the rows of `{x}` has no allocation to be read from "
                                 "(record 0064 item 17)")
            elif bt[2] not in all_counts.get(wt, {}):
                out[x] = (set(), f"no array member at {bt[2]} in `alloc_{wt}`, the type `{bt[1]}`'s type witness entry names: the count of the rows of `{x}` is the literal that allocation states "
                                 "(record 0064 item 17)")
            else:
                out[x] = ({all_counts[wt][bt[2]]}, "")  # the count of the member in the ROOT'S OWN type's allocation (question 405's shape in a bound local)
            if flags_only is not None and len(rhss) == 1 and (cm := re.fullmatch(rf"loc\(member\((?P<s>{IDENT}),[0-9]+\),0\)", rhss[0])) is not None and cm.group("s") in slot_roots:
                flags_only.add(x)
        else:
            out[x] = (set(), f"no `alloc_struct_*` of the unit has an array member at {bt[2]} (`len({b}) == N`): the count of a member's rows is the literal "
                             "the allocation of its structure states (decision 0063 item 15)")
    return out


def lint_copy_source_rows(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Audit round E3a (the ruling on instance 8's element-slot root): a local bound by an ELEMENT COPY's roots only (`bound_locals`' `flags_only`: the member block of an element slot, `t := loc(member(s, k), 0)`
    with `s := loc(block_of(Y), offset_of(Y) + e)`, and the array leaf of an element of a member array, `t := loc(member(loc(member(R, K), e), a), 0)`) has ONE row over its block in real text, the source's flags
    row `assert forall k :: { loc(block_of(t), k) } 0 <= k && k < M ==> loc(block_of(t), k).d_<t>` among the rows that start at 0 (the copy's amount rows are `array_copy_call_problem`'s and are `acc` rows; the
    pointer-form rows `offset_of(t) <= k < offset_of(t) + n` that a call hands over do not depend on the bound count and keep the older rules; real text has both over such a local).  Any other row from 0 that is no
    `acc` (the type's range, `old(F.d) ==> F.d`, a flag under a guard or an amount) is refused: the root makes a place known for that row form only."""
    gbs = {m.group("name") for l in src.code if (m := GB_DECL_RE.match(l))}
    array_counts = array_global_counts(src, decls)
    struct_counts = struct_array_counts(src, decls)
    for d in decls:
        if d.kind != "method" or not d.has_body:
            continue
        flags: set[str] = set()
        bound_locals(src, d, decls, gbs, array_counts, struct_counts, flags)
        if not flags:
            continue
        for n in range(d.body_line or d.line, d.end_line + 1):
            m = QUANT_STMT_RE.match(src.code[n - 1])
            if m is None:
                continue
            guard, body = split_guard(m.group("rest"))
            q = parse_range_quantifier_full(body) if body is not None else None
            xm = BLOCK_BASE_RE.match(_squash(q[1])) if q is not None else None
            if xm is None or xm.group(1) not in flags or q[3].startswith("acc(") or _row_acc(q) is not None or q[4] != "0":
                continue  # (a pointer-form row, `offset_of(t) <= k < offset_of(t) + n`, a call's rows over the same pointer, does not depend on the bound count and is the older rules')
            x = xm.group(1)
            flag = re.fullmatch(rf"loc\({re.escape(_squash(q[1]))},{re.escape(q[0])}\)\.d_[\w$']+", _squash(q[3]))
            if m.group("kw") != "assert" or guard is not None or q[2] or flag is None:
                add(n, f"a row over the block of `{x}`, which an element copy's roots bind (the array leaf of an element, decision 0064 items 3, 12 and 17), is not the source's flags row "
                       "`assert forall k :: { loc(block_of(t), k) } 0 <= k && k < M ==> loc(block_of(t), k).d_<t>`: the root makes a place known for that row form only")


def _block_type_range(cons: str, cell: str, t: str) -> bool:
    """`_std_type_range` for a row of `parse_block_row` (whose text has lost its grouping parentheses, so an `||` inside a conjunction no longer
    parses): an integer, boolean or enumeration range as before; the range of a pointer element `ptr_<t>` (an array member of pointers under `owns(*p)`)
    is `WF` of its value, compared in the same normal form (audit round 4 S1)."""
    if t.startswith("ptr_"):
        # WF of the value, or WF with the guarded length facts of the pointee structure (audit round C2, finding 1: the leaf of an element of an array
        # member that is a `struct S *`, S holding an array member of structures: the recursive type)
        return norm_viper(cons) == norm_viper(_view_wf(f"{cell}.v_{t}")) or _std_type_range(cons, cell, t)
    return _std_type_range(cons, cell, t)


def block_row_problem(kw: str, guard: str | None, q: dict[str, str], gbs: set[str], arrays: dict[str, int], roots: set[str],
                      lens: dict[str, set[int]], perm_formals: frozenset[str]) -> str | None:
    """Decision 0063 item 15: why the quantified `requires` or `ensures` row `q` (under `guard`) over a block TERM is not one of an array atom's
    rows, or None.  The block is `GB_g()` of a declared array global, or `member(<chain>, k)` with the canonical chain rooted at a formal, a
    result or `loc(GB_g(), 0)`; the range is `0 <= k && k < N` with N the count the facts state (`len(GB_g()) == N`, or a `len(member(...)) == N`
    of the method's own clauses); the consequent is `acc(F.f[, a])` (a a `Perm` formal), the flag `F.d_t`, the type's range of `F.v_t`,
    `F.d_t ==> range` or (an `ensures`) `old(F.d_t) ==> F.d_t`, with F = `loc(B, k)`."""
    if guard is not None:
        if GUARD_BAD_RE.search(guard):
            return "the guard holds a permission, a quantifier or a labelled `old`"
        if not guard.strip():
            return "an empty guard"
    bt = block_term(q["b"], gbs, roots, loads=True)
    if bt is None:
        return (f"the block `{q['b']}` is neither `GB_g()` of a declared global nor `member(<chain>, k)` over the canonical chain rooted at a formal, "
                "a result or `loc(GB_g(), 0)` (decision 0043 item 13)")
    if bt[0] == "member" and LOAD_FIELD_RE.search(bt[1]) and "old(" in q["cons"]:
        return ("a kept flag (`old(F.d_t) ==> F.d_t`) over a block reached through a heap read has no rule yet: it needs the tie of the loaded pointer "
                "(decision 0058 item 4, audit B1), which `lint_marked_kept_rows` reads only in the cell form")
    if q["lo"] != "0":
        return f"the range starts at {q['lo']}, not 0 (a part of an array is M8's, record 0065 item 1)"
    n = int(q["hi"])
    if bt[0] == "gb":
        if bt[1] not in arrays:
            return f"`{bt[1]}` is not an array global (no row group of it in `program_start`)"
        if arrays[bt[1]] != n:
            return f"the count {n} is not the `len({bt[1]}()) == {arrays[bt[1]]}` of the facts"
    elif n not in lens.get(q["b"], set()):
        return f"the method states no `len({q['b']}) == {n}`: the count of a member's rows is the one its facts state"
    cell = q.get("recv") or f"loc({q['b']},{q['k']})"  # a leaf row's receiver (decision 0064 items 9 and 17), else the slot
    cons = q["cons"]
    if bt[0] == "gb" and "recv" not in q and bt[1] in _GB_ARRAY_FIELDS:
        # question 373 (a), (b): the cell of a one-binder row over an array global's block is of the array's own field, and an array of structures or a matrix has no such cell
        own = _GB_ARRAY_FIELDS[bt[1]]
        for f in re.findall(rf"{re.escape(cell)}\.[vd]_({IDENT})", cons):
            if own is None:
                return (f"`{bt[1]}` is an array of structures or a matrix: a one-binder row over its slots as cells has no rule (question 373 (a): its cells are the leaves of the "
                        "elements, rows with a leaf receiver or a bound variable per index step)")
            if f != own:
                return f"the row's field is `_{f}`, not `_{own}`, the field of the elements of `{bt[1]}` in `program_start` (question 373 (b))"
    pm = re.search(rf"{re.escape(cell)}\.v_(ptr_[\w$']+)", cons)
    if pm and q.get("raw") and _std_type_range(q["raw"], cell, pm.group(1)):
        return None  # the leaf of a pointer to a structure: WF and the guarded length facts, possibly with a quantifier (finding 1)
    if "recv" not in q and "len(member(" in cons:
        # the length facts of the elements of an array of structures, one quantifier over the slots (decision 0064 item 3)
        bk = block_member_index(q["b"]) if chain_facts_ok(q["b"], lambda p: 1 in lens.get(p, set())) else None
        return range_lens_problem(cons, cell, (bk, n) if bk is not None else None)
    m = re.fullmatch(rf"acc\({re.escape(cell)}\.(?P<f>[vd]_[\w$']+)(?:,(?P<amt>[^()&|=]+))?\)", cons)
    if m:
        if m.group("amt") is not None and not (re.fullmatch(IDENT, m.group("amt")) and m.group("amt") in perm_formals):
            return "the amount of an `acc` is a `Perm` formal of the method"
        return None
    if re.fullmatch(rf"{re.escape(cell)}\.d_[\w$']+", cons):
        return None
    sides = _split_top(cons, "==>")
    if len(sides) == 1:
        rm = re.search(rf"{re.escape(cell)}\.v_({IDENT})", cons)
        if rm and _block_type_range(cons, cell, rm.group(1)):
            return None
    elif len(sides) == 2:
        am = re.fullmatch(rf"old\({re.escape(cell)}\.d_({IDENT})\)", sides[0])
        if am and sides[1] == f"{cell}.d_{am.group(1)}":
            return None if kw == "ensures" else "`old` in a `requires`"
        am = re.fullmatch(rf"{re.escape(cell)}\.d_({IDENT})", sides[0])
        if am and _block_type_range(sides[1], cell, am.group(1)):
            return None
    return "the consequent is not `acc(F.f)`, the flag, the type's range or a flag implication"


def _range_acc(consequent: str, k: str, b: str, cell: str | None = None) -> tuple[str, str | None] | None:
    """(field, amount) of `acc(loc(B, k).f[, amount])`, or None; with `cell` (a leaf row's receiver, normalized) of `acc(<cell>.f[, amount])`."""
    if cell is not None:
        lm = re.match(r"^acc\(" + re.escape(cell) + r"\.(?P<f>[vd]_[\w$']+)(?:,(?P<amt>.*))?\)$", _squash(consequent))
        return None if lm is None else (lm.group("f"), lm.group("amt"))
    m = re.match(r"^acc\(\s*loc\(\s*" + re.escape(b) + r"\s*,\s*" + re.escape(k) + r"\s*\)\s*\.(?P<f>[vd]_[\w$']+)\s*(?:,(?P<amt>.*))?\)$",
                 consequent.strip(), re.S)
    if m is None:
        return None
    amount = m.group("amt")
    return m.group("f"), (amount.strip() if amount is not None else None)


def marked_row_shape(code: str) -> bool:
    """Whether `code` is an `assert` of decision 0059 item 7's shape (one field, a heap-free amount if any)."""
    m = QUANT_STMT_RE.match(code)
    if m is None or m.group("kw") != "assert":
        return False
    q = parse_range_quantifier_full(m.group("rest")) or parse_leaf_row(m.group("rest"))
    if q is None and (ir := parse_index_row(m.group("rest"))) is not None and len(ir.binders) >= 2:
        # a row over a leaf with a bound variable per index step (decision 0064 item 17)
        acc_i = index_acc(ir)
        return acc_i is not None and not ir.extras and (acc_i[1] is None or _heap_free(acc_i[1]))
    if q is None:
        # decision 0064 item 15, step B: a row of a written part over `member(X, j)`, the `acc` of one field with no amount (`lint_quantified_rows` ties it)
        wq = parse_block_row(m.group("rest"))
        if wq is not None and wq["b"].startswith("member("):
            shape = written_part_shape(wq)
            return shape is not None and shape[0] == "acc"
    if q is None or q[2]:
        return user_wildcard_row(code)
    acc = _row_acc(q)
    return acc is not None and (acc[1] is None or _heap_free(acc[1]))


SNAPSHOT_RHS_RE = re.compile(rf"^perm\(\s*(?P<x>{IDENT})\s*\.\s*(?P<f>[vd]_[\w$']+)\s*\)$")
HELD_ANTECEDENT_RE = re.compile(rf"^(?P<n>{IDENT})>none$")
BELOW_WRITE_RE = re.compile(rf"^(?P<n>{IDENT})<write$")
ASSIGNMENT_RE = re.compile(r"(?<![\w$'.])(?P<n>[A-Za-z_$][\w$']*)\s*:=")


def amount_snapshots(src: Source, d: Decl) -> dict[str, tuple[str, str]]:
    """Decision 0064 item 15 (Part D, a heap block's array part as a loop place): the `Perm` locals of the method `d` that are assigned exactly ONCE
    and then `perm(X.f)` for a variable X and a field `v_<t>` or `d_<t>` (the first slot's permissions at the loop's entry, S48 (k)'s ghost
    amounts), as {local: (X, f)}.  A local assigned twice, or from anything but that one snapshot, is not here: it is no amount of this rule."""
    out: dict[str, tuple[str, str]] = {}
    if not d.has_body:
        return out
    names = perm_local_names(src, d)
    rhs: dict[str, list[str]] = {}
    for n in range(d.body_line, d.end_line + 1):
        code = src.code[n - 1]
        for m in ASSIGNMENT_RE.finditer(code):
            if m.group("n") in names:
                rhs.setdefault(m.group("n"), []).append(_statement_rhs(code, m.end()))
    for name, rights in rhs.items():
        if len(rights) == 1 and (sm := SNAPSHOT_RHS_RE.match(rights[0])) is not None:
            out[name] = (sm.group("x"), sm.group("f"))
    return out


def _held_prefix(extra: list[str], amounts: dict[str, tuple[str, str]]) -> tuple[list[tuple[str, str]], list[str]]:
    """The antecedent conjuncts `K > none` (and, right after one, `K < write`) of a heap array part's flag, range and value conjuncts, K a snapshot
    local of `amounts`: ([(K, `>`|`<`) ...], the conjuncts after them)."""
    held: list[tuple[str, str]] = []
    i = 0
    while i < len(extra):
        m, w = HELD_ANTECEDENT_RE.match(extra[i]), BELOW_WRITE_RE.match(extra[i])
        if m is not None and m.group("n") in amounts and not (held and held[-1][1] == "<"):
            held.append((m.group("n"), ">"))
        elif w is not None and w.group("n") in amounts and held and held[-1] == (w.group("n"), ">"):
            held.append((w.group("n"), "<"))
        else:
            break
        i += 1
    return held, extra[i:]


def _own_first_slot_range(q, amounts: dict[str, tuple[str, str]]) -> str | None:
    """The base variable X of a heap array part's quantifier `forall k :: { loc(block_of(X), k) } offset_of(X) <= k && k < offset_of(X) + N ==> ...`
    (the range runs over the N slots from X's own offset, X the part's bound local), or None."""
    x = BLOCK_BASE_RE.match(_squash(q[1]))
    if x is None or len(q) > 6:
        return None
    X = x.group(1)
    if _sq(q[4]) != f"offset_of({X})" or re.fullmatch(rf"offset_of\({re.escape(X)}\)\+\d+", _sq(q[5])) is None:
        return None
    return X


def leaf_is_none(q) -> bool:
    """Whether the parsed row `q` is a plain range row (no leaf receiver, the older parser's shape)."""
    return len(q) <= 6


def _loop_conjunct(q, perm_formals: frozenset[str] = frozenset(), amounts: dict[str, tuple[str, str]] | None = None,
                   guarded: bool = True) -> tuple[str, list[str]] | None:
    """(kind, labels read by old[...]) of item 8's four quantified loop conjuncts, or None.  The kinds: `acc` (full permission over
    the range), `flags` (`... && old[L](E.d_t) ==> E.d_t`), `range` (`... && E.d_t ==> lo_T <= E.v_t && E.v_t <= hi_T`) and
    `values` (`... ==> E.v_t == old[L](E.v_t)`).  The `acc` of a range place of a `reads_range` parameter carries the function's own
    amount (decision 0060 item 11): a `Perm` formal of the method (`perm_formals`), never a local or an expression.  The `range` of a pointer element `ptr_<t>` is `WF` of its value (S43 `s43_c_ptr_elem`); a pointer to a structure's extra `WF_S` conjunct is not accepted yet."""
    k, b, extra, cons = q[:4]
    if amounts and leaf_is_none(q):
        # decision 0064 item 15 (Part D): a heap block's array part as a loop place.  Its permission conjunct is at the amount of the part's FIRST slot
        # at the loop's entry, a `Perm` local that the method assigns once `perm(X.f)` (`amount_snapshots`), X the base of the quantifier and f its
        # field, over the range from X's own offset; its flag, range and value conjuncts carry the antecedents `K > none` of the amounts they read (and
        # `K < write` where a write can reach the field), K the snapshots of the same X and the same fields.  All of it under a guard `g ==> `, the one
        # under which the snapshots are read (an unguarded one would read amounts of a part the method never bound).
        X = _own_first_slot_range(q, amounts)
        acc = _range_acc(_squash(cons), k, b, None) if not extra else None
        if acc is not None and acc[1] is not None and acc[1] in amounts and acc[1] not in perm_formals:
            return ("acc", []) if (X is not None and guarded and amounts[acc[1]] == (X, acc[0])) else None
        held, rest = _held_prefix([_squash(x) for x in extra], amounts)
        if held:
            if X is None or not guarded:
                return None
            res = _loop_conjunct((k, b, rest, cons) + tuple(q[4:]), perm_formals)
            cell0 = rf"loc\({re.escape(_squash(b))},{re.escape(k)}\)"
            names = [n for n, _op in held]
            if res is None:
                return None
            if res[0] == "flags":
                m = re.match(rf"^{cell0}\.d_([\w$']+)$", _squash(cons))
                ok = m is not None and held == [(names[0], ">")] and amounts[names[0]] == (X, f"d_{m.group(1)}")
            elif res[0] == "range":
                m = re.match(rf"^{cell0}\.d_([\w$']+)$", rest[0])
                ok = m is not None and [op for _n, op in held] == [">", ">"] and \
                    amounts[names[0]] == (X, f"v_{m.group(1)}") and amounts[names[1]] == (X, f"d_{m.group(1)}")
            elif res[0] == "values":
                m = re.match(rf"^{cell0}\.v_([\w$']+)==old\[", _squash(cons))
                ok = m is not None and [op for _n, op in held] in ([">"], [">", "<"]) and len(set(names)) == 1 and \
                    amounts[names[0]] == (X, f"v_{m.group(1)}")
            else:
                ok = False
            return res if ok else None
    raw_cons = cons
    leaf = q[6] if len(q) > 6 else None  # a leaf row's receiver (decision 0064 item 17)
    cell = rf"loc\({re.escape(_squash(b))},{re.escape(k)}\)" if leaf is None else re.escape(leaf)
    cons = _squash(cons)
    if not extra:
        acc = _range_acc(cons, k, b, leaf)
        if acc is not None and (acc[1] is None or (re.fullmatch(IDENT, acc[1]) and acc[1] in perm_formals)):
            return "acc", []
        m = re.match(rf"^({cell}\.v_[\w$']+)==old\[([\w$']+)\]\(?({cell}\.v_[\w$']+)\)?$", cons)
        if m and m.group(1) == m.group(3):
            return "values", [m.group(2)]
        return None
    if len(extra) != 1:
        return None
    m = re.match(rf"^old\[([\w$']+)\]\(?({cell}\.d_[\w$']+)\)?$", extra[0])
    if m and cons == m.group(2):
        return "flags", [m.group(1)]
    m = re.match(rf"^({cell})\.d_([\w$']+)$", extra[0])
    if m:
        try:
            lows = [_squash(x) for x in _flatten_and(cons)]
        except ValueError:
            return None
        v = rf"{cell}\.v_{re.escape(m.group(2))}"
        if len(lows) == 2 and re.match(rf"^\(*-?\d+\)*<={v}$", lows[0]) and re.match(rf"^{v}<=\(*-?\d+\)*$", lows[1]):
            return "range", []
        # a pointer element: the range of its value is `WF` (null, or the pointer's own block with 0 <= offset <= len), the same
        # text as a view's, over the element read under the quantifier (S43 `s43_c_ptr_elem`); a pointer to a structure adds
        # the guarded `WF_S` conjunct (decision 0043 item 8), which is not accepted here yet
        element = f"loc({_squash(b)},{k}).v_{m.group(2)}" if leaf is None else f"{leaf}.v_{m.group(2)}"
        if len(lows) == 1 and m.group(2).startswith("ptr_") and norm_viper(lows[0]) == norm_viper(_view_wf(element)):
            return "range", []
        # audit round C2, finding 1: WF with the guarded length facts of the pointee, which may hold the quantifier over an array member of structures
        if m.group(2).startswith("ptr_") and len(lows) >= 2 and _std_type_range(raw_cons, f"loc({_squash(b)},{k})" if leaf is None else leaf, m.group(2)):
            return "range", []
    return None


# ---------------------------------------------------------------------------
# Record 0061 item 11: user quantifiers, the marked `wildcard` row, and the heap-free `f__wf` of a quantified contract
# ---------------------------------------------------------------------------
# A user quantifier (a `forall` of `cerastes_forall(f, ...)`) binds `q0`, `q1`, ... (all `Int`) with ONE trigger set holding one term per
# binder, `loc(block_of(X), q<j>)` with X a variable (S44 F-b1), and a body (antecedent and consequent) with no `acc`, `perm`, `forperm`,
# `inhale` or `forall`.  It stands alone in a clause or an `assert` of a method (a conjunct of its own line, under at most a guard `g ==> `),
# in `requires`, `ensures`, `invariant` and `assert`.  The one permission it may hold is the marked row of item 10
# (`assert forall q0: Int :: { loc(block_of(X), q0) } reach ==> acc(loc(block_of(X), q0).f, wildcard)`, an unguarded `assert`, whose
# map entry carries `assert.failed[insufficient.permission]`): `wildcard` stands nowhere else.
# In a `<f>__wf` method (variant M of item 7) the heap does not exist: a read under a binder is a ghost function `hvq_<method>__<p>_pre` or `_post`
# of ONE domain tagged `// cerastes:domain-ok 0061` (bodiless functions of `Int`/`Block` arguments and an `Int` result, no axiom, no body,
# no contract), used by that method alone.  The method's assumed facts (`requires` with a ghost function or a user binder) have four shapes
# (a) the type's range of an application, one trigger set holding the application; (b) an application at a scalar ghost's slot,
# `G(offset_of(X) + c) == ghost`, or two parameters' applications on one block, `block_of(X) == block_of(Y) ==> forall s :: { Gx(s) } { Gy(s) }
# Gx(s) == Gy(s)` (one trigger set per application the fact relates); (c) a reads place keeps its value, `[g ==>] forall s :: { post(s) } { pre(s) }
# offset_of(X) <= s && s < offset_of(X) + n ==> post(s) == pre(s)`; and its `assert` rows are `[PRIOR ==>] (forall q<j> :: { G(q<j>) ... } ...)`
# with every quantifier of the prior a conjunct of its own and none inside a body (the prior stands outside the binder).
USER_QUANT_RE = re.compile(r"(?<![\w$'])forall\s+q[0-9]+\s*[:,]")
WF_QUANT_RE = re.compile(r"(?<![\w$'])forall\s+(?:q[0-9]+|s[0-9]*)\s*[:,]")
USER_BINDER_RE = re.compile(r"^q[0-9]+$")
WF_BINDER_RE = re.compile(r"^(?:q[0-9]+|s[0-9]*)$")
QUANT_FORBIDDEN_RE = re.compile(r"(?<![\w$'])(?:forall|acc|perm|forperm|inhale|assume)(?![\w$'])")
BINDERS_RE = re.compile(r"^forall\s+(?P<binders>" + r"[A-Za-z_$][\w$']*\s*:\s*[A-Za-z_$][\w$']*"
                        r"(?:\s*,\s*[A-Za-z_$][\w$']*\s*:\s*[A-Za-z_$][\w$']*)*)\s*::\s*", re.S)
GHOST_DOMAIN_RE = re.compile(rf"^\s*domain\s+{IDENT}\s*\{{\s*$")
GHOST_FUNCTION_RE = re.compile(rf"^\s*function\s+(?P<name>{IDENT})\s*\((?P<params>[^()]*)\)\s*:\s*(?P<ret>Int|Bool|Ref)\s*$")
GHOST_PARAM_RE = re.compile(rf"^\s*{IDENT}\s*:\s*(?:Int|Block)\s*$")
HVA_PARAM_RE = re.compile(rf"^\s*{IDENT}\s*:\s*(?:Int|Bool|Ref)\s*$")  # decision 0062 item 8: one parameter per C parameter
HVQ_TAIL_RE = re.compile(r"^(?P<p>.+)_(?P<state>pre|post)$")
HV_NAME_RE = re.compile(r"^hv_.+_(?P<state>pre|post)$")
GHOST_DOMAIN_RECORD = "0061"
Q11 = "`forall` outside decision 0061 item 11"


def _split_commas(text: str) -> list[str]:
    parts, depth, cur = [], 0, []
    for ch in text:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        if ch == "," and depth == 0:
            parts.append("".join(cur))
            cur = []
        else:
            cur.append(ch)
    parts.append("".join(cur))
    return [p.strip() for p in parts if p.strip()]


def parse_quantifier(text: str):
    """`forall b1: T1, b2: T2 :: { t1, t2 } { t3 } BODY` as (binders [(name, type)], trigger sets [[term]], body), or None."""
    text = text.strip()
    m = BINDERS_RE.match(text)
    if m is None:
        return None
    binders = []
    for part in m.group("binders").split(","):
        name, typ = part.split(":")
        binders.append((name.strip(), typ.strip()))
    rest = text[m.end():].lstrip()
    triggers: list[list[str]] = []
    while rest.startswith("{"):
        depth = 0
        end = -1
        for i, ch in enumerate(rest):
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    end = i
                    break
        if end < 0:
            return None
        triggers.append(_split_commas(rest[1:end]))
        rest = rest[end + 1:].lstrip()
    return binders, triggers, rest.strip()


def quantifier_problem(q, ghosts: frozenset[str] | None) -> str | None:
    """Why the parsed quantifier `q` is not a user quantifier of item 11, or None.  `ghosts` None: a method's own clauses (the
    trigger terms are heap cells); a set of names: the quantifier of an `f__wf` method (the terms are applications of those ghost
    functions, the binders may also be `s`, `s0`, ... as the assumed facts and the prior's clauses write them, and the body reads no heap)."""
    binders, triggers, body = q
    names = [n for n, _ in binders]
    pattern = USER_BINDER_RE if ghosts is None else WF_BINDER_RE
    for name, typ in binders:
        if not pattern.match(name):
            return f"the binder `{name}` is not named `q<j>`" if ghosts is None else f"the binder `{name}` is not named `q<j>` or `s<j>`"
        if typ != "Int":
            return f"the binder `{name}` is `{typ}`, not `Int`"
    if len(set(names)) != len(names):
        return "a binder is named twice"
    if ghosts is None and len(triggers) != 1:
        return f"a user quantifier has exactly one trigger set, found {len(triggers)}"
    if not triggers:
        return "a user quantifier has a trigger set"
    parsed: list[dict[str, str]] = []  # per set: binder -> the function (or the heap cell's base) of its term
    for tset in triggers:
        by_binder: dict[str, str] = {}
        for term in tset:
            if ghosts is None:
                m = re.fullmatch(rf"loc\(\s*block_of\(\s*({IDENT})\s*\)\s*,\s*({IDENT})\s*\)", term)
                if m is None or m.group(2) not in names:
                    return f"the trigger term `{term}` is not `loc(block_of(X), q<j>)` with X a variable and `q<j>` a binder"
            else:
                m = re.fullmatch(rf"({IDENT})\(\s*({IDENT})\s*\)", term)
                if m is None or m.group(1) not in ghosts or m.group(2) not in names:
                    return f"the trigger term `{term}` is not an application of a ghost function of the `domain-ok 0061` domain to a binder (no heap term in `f__wf`)"
            if m.group(2) in by_binder:
                return f"a trigger set holds two terms for the binder `{m.group(2)}`"
            by_binder[m.group(2)] = m.group(1)
        if sorted(by_binder) != sorted(names):
            return "each trigger set holds one term per binder (every class's term)"
        parsed.append(by_binder)
    if len(parsed) > 1:
        # question 257 (`f__wf` only): a class read in both states gets one set per state, the sets differing only in the `_pre`/`_post` of a class's function
        state = re.compile(r"_(?:pre|post)$")
        for by_binder in parsed[1:]:
            for b in names:
                if state.sub("", by_binder[b]) != state.sub("", parsed[0][b]):
                    return f"the trigger sets differ only in the state (`_pre`/`_post`) of a class's ghost function, not in its formal or method (`{parsed[0][b]}` against `{by_binder[b]}`)"
        if any(parsed[a] == parsed[b] for a in range(len(parsed)) for b in range(a)):
            return "two trigger sets are the same"
    if QUANT_FORBIDDEN_RE.search(body):
        return "the body holds `acc`, `perm`, `forperm`, `inhale` or `forall`"
    if ghosts is not None and not _heap_free(body):
        return "the body of a row of `f__wf` reads the heap"
    if not carries_type_range(body, names):
        return ("the antecedent does not hold the type's range of the bound variable "
                "(`lo_T <= (q0 - offset_of(X)) && (q0 - offset_of(X)) <= hi_T`; without it the quantifier ranges over values no `i` has)")
    if computed_loc_problem(body, names, ghosts or frozenset()):
        return "the body holds a computed `loc` term over a binder (`loc(block_of(X), q0 + 1)`: T1's form, whose instances never end; use a binder per class)"
    return quantifier_tie_problem(binders, triggers, body, ghosts)


def quantifier_tie_problem(binders: list[tuple[str, str]], triggers: list[list[str]], body: str, ghosts: frozenset[str] | None) -> str | None:
    """Record 0065 items 10 and 25 (M4.5e2's Part C, P5): the first binder's index expression and the tie of the other classes' slots to it.  Read from the text of a quantifier
    of a method's own clauses (`forall q0[, q1 ...] :: { loc(block_of(X0), q0)[, loc(block_of(X1), q1)] } ANTECEDENT ==> BODY`):
    * the INDEX `E` of the first binder is the subject of the antecedent's type range (`lo <= E && E <= hi`) and is `(q0 - offset_of(X0))`, or `((q0 - offset_of(X0)) - c)` / `+ c`
      (c a literal), over the root X0 of the binder's own trigger term; no other spelling of `q0 - offset_of(X)` stands in the clause (the bounds and the tie hold `E` itself: a bound
      that lost or changed the constant leaves a bare `(q0 - offset_of(X))` behind);
    * each other binder `qj` has exactly ONE tie in the antecedent, `qj == offset_of(Xj) + E` with an optional `+ c`, Xj the root of ITS trigger term.
    What no clause can state: the constant `c` of a class or its argument's offset (it stands in no other place of the clause), and `E` changed the same way everywhere (the user's
    `a[i + c]`); a tie whose constant is changed with the index kept is not read (`test_listed_admission_*`)."""
    names = [n for n, _ in binders]
    roots: dict[str, list[str]] = {}
    for tset in triggers:
        for term in tset:
            m = re.fullmatch(rf"loc\(\s*block_of\(\s*({IDENT})\s*\)\s*,\s*({IDENT})\s*\)", term) if ghosts is None else re.fullmatch(rf"({IDENT})\(\s*({IDENT})\s*\)", term)
            if m is not None:
                roots.setdefault(m.group(2), []).append(m.group(1))

    def over(name: str, x: str) -> bool:
        """Whether `x` is the root of the binder's own trigger term: the variable of `loc(block_of(X), q)`, or, in an `f__wf` method, the formal a ghost function `hvq_<method>__<X>_<state>` of the term names."""
        if ghosts is None:
            return roots[name][0] == x
        return any(g.endswith(f"__{x}_pre") or g.endswith(f"__{x}_post") for g in roots[name])

    if len(roots) != len(names):
        return None
    b0 = names[0]
    parts = _split_top(body, "==>")
    if len(parts) < 2:
        return None
    try:
        conj = [_squash(c) for c in _flatten_and(parts[0])]
    except ValueError:
        return None
    index_re = rf"\(\({re.escape(b0)}-offset_of\(({IDENT})\)\)[-+][0-9]+\)|\({re.escape(b0)}-offset_of\(({IDENT})\)\)"
    iv = None
    for lo_text, hi_text in zip(conj, conj[1:]):
        lo = re.fullmatch(r"\(?(-?[0-9]+)\)?<=(.+)", lo_text)
        hi = re.fullmatch(r"(.+)<=\(?(-?[0-9]+)\)?", hi_text)
        if lo and hi and lo.group(2) == hi.group(1) and (int(lo.group(1)), int(hi.group(2))) in VIEW_STANDARD_RANGES \
                and re.search(rf"(?<![\w$']){re.escape(b0)}(?![\w$'])", lo.group(2)):
            iv = lo.group(2)
            break
    m = None if iv is None else re.fullmatch(index_re, iv)
    if m is None:
        return None  # the subject of the type range is not an index of this binder: not judged (a loop view's rows over another expression)
    root = m.group(1) or m.group(2)
    if not over(b0, root):
        return f"the index `{iv}` is over `{root}`, which is not the root of the trigger term of `{b0}` (`{roots[b0][0]}`; record 0065 item 10)"
    outside = _squash(body).replace(iv, "")
    if re.search(rf"(?<![\w$']){re.escape(b0)}-offset_of\(", outside) is not None:
        return (f"the index of `{b0}` is `{iv}` in the type range and `{b0} - offset_of(...)` stands in the clause in another spelling (the offset of the base and the class's constant are "
                f"the same text in the type range, the bounds and the tie; record 0065 item 10)")
    for name in names[1:]:
        ties = [c for c in conj if re.match(rf"\(*{re.escape(name)}==", c)]
        if len(ties) != 1:
            return (f"`{name}` has {len(ties)} ties in the antecedent: each class after the first is tied to the first by exactly one `{name} == offset_of(X) + <index of {b0}>[ + c]` "
                    f"(without it the clause ranges over slots no index names; record 0065 item 10)")
        rhs = ties[0].split("==", 1)[1]
        while rhs.startswith("(") and _strip_wrap(rhs) != rhs:
            rhs = _strip_wrap(rhs)
        const = r"(?:-?[0-9]+|\(-?[0-9]+\))"
        ivx = re.escape(iv)
        tm = re.fullmatch(rf"offset_of\(({IDENT})\)\+{ivx}(?:\+{const})?", rhs) or re.fullmatch(rf"\(offset_of\(({IDENT})\)\+{ivx}\)\+{const}", rhs)
        if tm is None:
            return (f"the tie of `{name}` is `{name} == {rhs}`: expected `offset_of(X) + {iv}` with an optional `+ c` (the first class's index `{iv}` as the type range spells it; "
                    f"record 0065 item 10)")
        if not over(name, tm.group(1)):
            return f"the tie of `{name}` is over `{tm.group(1)}`, which is not the root of the trigger term of `{name}` (`{roots[name][0]}`; record 0065 item 10)"
    return None


def carries_type_range(body: str, names: list[str]) -> bool:
    """Whether the antecedent (before the first top-level `==>`) holds, as two adjacent conjuncts, the range of an integer type over an
    expression of a binder (a prior inside the binder may stand before it)."""
    parts = _split_top(body, "==>")
    if len(parts) < 2:
        return False
    try:
        conj = [norm_viper(x) for x in _flatten_and(parts[0])]
    except ValueError:
        return False
    for lo_text, hi_text in zip(conj, conj[1:]):
        lo = re.fullmatch(r"(-?[0-9]+)<=(.+)", lo_text)
        hi = re.fullmatch(r"(.+)<=(-?[0-9]+)", hi_text)
        if lo and hi and lo.group(2) == hi.group(1) and (int(lo.group(1)), int(hi.group(2))) in VIEW_STANDARD_RANGES \
                and any(re.search(rf"(?<![\w$']){re.escape(n)}(?![\w$'])", lo.group(2)) for n in names):
            return True
    return False


def computed_loc_problem(text: str, names: list[str], ghosts: frozenset[str] = frozenset()) -> bool:
    """Whether `text` holds a `loc(B, e)` (or an application `G(e)` of a ghost function) whose index `e` is an expression over a binder rather
    than the binder itself: T1's form, whose instances never end (S45 (b))."""
    mentions = lambda index: index not in names and any(  # noqa: E731
        re.search(rf"(?<![\w$']){re.escape(n)}(?![\w$'])", index) for n in names)
    for m in re.finditer(r"(?<![\w$'])loc\(", text):
        depth, i = 1, m.end()
        while i < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        args = _split_commas(text[m.end():i - 1])
        if len(args) == 2 and mentions(args[1].strip()):
            return True
    if ghosts:
        for m in re.finditer(r"(?<![\w$'])(?:" + "|".join(map(re.escape, sorted(ghosts))) + r")\(", text):
            depth, i = 1, m.end()
            while i < len(text) and depth:
                depth += {"(": 1, ")": -1}.get(text[i], 0)
                i += 1
            if mentions(text[m.end():i - 1].strip()):
                return True
    return False


def wildcard_row_problem(q) -> str | None:
    """None if the parsed quantifier is item 10's marked row `forall q<j> :: { loc(block_of(X), q<j>) } reach ==> acc(loc(block_of(X), q<j>).f,
    wildcard)` (one binder, one term, a reach that reads no heap and holds no permission or quantifier), else why not."""
    binders, triggers, body = q
    if len(binders) != 1 or not USER_BINDER_RE.match(binders[0][0]) or binders[0][1] != "Int":
        return "one binder `q<j>: Int`"
    k = binders[0][0]
    if len(triggers) != 1 or len(triggers[0]) != 1:
        return "one trigger set holding `loc(block_of(X), q<j>)`"
    m = re.fullmatch(rf"loc\(\s*block_of\(\s*({IDENT})\s*\)\s*,\s*{re.escape(k)}\s*\)", triggers[0][0])
    if m is None:
        return "the trigger `loc(block_of(X), q<j>)` with X a variable"
    parts = _split_top(body, "==>")
    if len(parts) != 2:
        return "`reach ==> acc(...)`"
    acc = _range_acc(_strip_wrap(parts[1]), k, f"block_of({m.group(1)})")
    if acc is None or acc[1] is None or acc[1].strip() != "wildcard" or not acc[0].startswith(("v_", "d_")):
        return f"the consequent `acc(loc(block_of({m.group(1)}), {k}).f, wildcard)` of the same base"
    if QUANT_FORBIDDEN_RE.search(parts[0]) or not _heap_free(parts[0]):
        return "a reach that reads no heap and holds no permission or quantifier"
    if not carries_type_range(body, [k]):
        return "an antecedent that holds the type's range of the bound variable"
    return None


def _guard_problem(kind: str, guard: str | None) -> str | None:
    if guard is None:
        return None
    if not guard.strip():
        return "an empty guard"
    if GUARD_BAD_RE.search(guard):
        return "the guard holds a permission, a quantifier or a labelled `old`"
    if kind == "assert" and not _heap_free(guard):
        return "the guard of an `assert` reads the heap"
    return None


def loop_prior_verdict(kind: str, rest: str, loop_clauses: frozenset[str]) -> tuple[bool, str, bool] | None:
    """Decision 0061 item 9 (question 258): a loop's obligation `invariant` line and its framing `assert` (entry and back edge) are `PRIOR ==> CONCLUSION`
    where the PRIOR holds the EARLIER invariant clauses of the loop as quantifier conjuncts (0037 item 7's evaluation-order prior: they are checked
    invariants of their own).  None if `rest` has no quantifier conjunct before its first `==>`; else the verdict: every quantifier conjunct is a user
    quantifier of item 11's shape that is the quantifier of an `invariant` line of THIS loop that `loop_clause_scopes` allows here (`loop_clauses`), the other conjuncts are plain conditions
    (an `assert`'s read no heap), and the conclusion is a user quantifier or a plain condition."""
    text = rest.strip()
    if FORALL_RE.match(_strip_wrap(text)):
        return None
    parts = _split_top(text, "==>")
    if len(parts) < 2:
        return None
    prior = parts[0]
    try:
        conjuncts = [_strip_wrap(c) for c in _flatten_and_keeping_quantifiers(prior)]
    except ValueError:
        return None
    if not any(FORALL_RE.match(c) for c in conjuncts):
        return None
    refused = lambda why: (False, f"{Q11}: {why}", False)  # noqa: E731
    if kind not in ("invariant", "assert"):
        return refused("a quantifier in the prior of a clause is admitted only in a loop's obligation `invariant` line and its framing `assert`")
    for c in conjuncts:
        if FORALL_RE.match(c):
            q = parse_quantifier(c)
            why = None if q is None else quantifier_problem(q, None)
            if q is None or why or OLD_LABEL_RE.search(c):
                return refused(f"a quantifier of the prior: {why or ('a labelled `old`' if q is not None else 'not a user quantifier')}")
            if norm_viper(c) not in loop_clauses:
                return refused("a quantifier of the prior is not an earlier `invariant` clause of the loop this line belongs to (an obligation line names the earlier clauses of its own loop, a framing `assert` the clauses of the loop it frames; no other line has a quantifier in its prior)")
        else:
            if GUARD_BAD_RE.search(c) or QUANT_FORBIDDEN_RE.search(c):
                return refused("a condition of the prior holds a permission, a quantifier or a labelled `old`")
            if kind == "assert" and not _heap_free(c):
                return refused("a condition of the prior of an `assert` reads the heap")
    conclusion = _strip_wrap(text[len(prior) + len("==>"):])
    if FORALL_RE.match(conclusion):
        q = parse_quantifier(conclusion)
        why = None if q is None else quantifier_problem(q, None)
        return refused(f"the conclusion: {why or 'not a user quantifier'}") if (q is None or why) else (True, "", False)
    if FORALL_RE.search(conclusion) or QUANT_FORBIDDEN_RE.search(conclusion):
        return refused("the conclusion is a user quantifier or a plain condition")
    return (True, "", False)


def contract_line_verdict(kind: str, rest: str, loop_clauses: frozenset[str] = frozenset()) -> tuple[bool, str, bool]:
    """(ok, why, marked) for a line of a method's own clauses or body that holds a user quantifier (`forall q<j>`)."""
    prior_form = loop_prior_verdict(kind, rest, loop_clauses)
    if prior_form is not None:
        return prior_form
    guard, body = split_guard(rest)
    if body is None:
        return False, f"{Q11}: a user quantifier is a clause of its own (`forall q<j>: Int :: {{ ... }} ...`, under at most a guard `g ==> `)", False
    q = parse_quantifier(body)
    if q is None:
        return False, f"{Q11}: not `forall q<j>: Int[, ...] :: {{ loc(block_of(X), q<j>), ... }} body`", False
    wild = re.search(r"(?<![\w$'.])wildcard(?![\w$'])", body) is not None
    if wild:
        why = None if kind == "assert" else "`wildcard` stands only in an `assert`"
        if why is None and guard is not None or why is None and not FORALL_RE.match(rest.strip()):
            why = "the marked `wildcard` row is unguarded and unwrapped"
        if why is None:
            why = wildcard_row_problem(q)
            if why is not None:
                why = f"the marked `wildcard` row is {why}"
        return (why is None), ("" if why is None else f"{Q11}: {why}"), why is None
    why = quantifier_problem(q, None) or _guard_problem(kind, guard)
    return (why is None), ("" if why is None else f"{Q11}: {why}"), False


def _plain_condition_problem(text: str) -> str | None:
    if not _heap_free(text) or QUANT_FORBIDDEN_RE.search(text):
        return "a plain condition (no heap, permission or quantifier)"
    return None


@dataclasses.dataclass(frozen=True)
class RangeAtom:
    """A `requires` or `ensures` row of the method an `f__wf` belongs to that names a place of a formal: `acc(loc(block_of(X), k).v_T[, amt])`
    over `offset_of(X) <= k < offset_of(X) + count` (`kind` range), or `acc(X.v_T, amt)` (`cell`).  `amount` is a `Perm` formal (a `reads`
    atom) or None (an `owns` atom); `guard` is the clause's guard as written, normalized."""
    clause: str  # requires or ensures
    kind: str  # range or cell
    formal: str
    field: str  # v_<t>
    amount: str | None
    count: str | None  # normalized count of a range
    guard: str | None
    offset: str = "0"  # K of a range based at `offset_of(X) + K` (squashed, as the row writes it), "0" for the zero form (the only form in `WfContext.atoms`)


@dataclasses.dataclass(frozen=True)
class PfInfo:
    """What the lint knows of one `pf_` function of the file (decision 0062 item 12): its formals, its result type and the conjuncts of its
    `requires` and `ensures` that read no memory (the facts (ii) of an `f__wf` method are exactly these, at the arguments)."""
    name: str
    params: tuple[tuple[str, str], ...]
    ret: str
    requires: tuple[str, ...]
    ensures: tuple[str, ...]
    opaque_requires: bool = False  # a `requires` conjunct applies a `pure` function: it is no conjunct of a guard V the lint can compare
    quantified: tuple[str, ...] = ()  # the user quantifiers (`forall q<j>`) of its `requires`: fact (ii)'s guard V holds each over the `hvq` ghosts (B1)
    atoms: tuple[tuple[str, str, str], ...] = ()  # its range atoms: (pointer parameter, count, field `v_<t>`), read from the `acc(..., wildcard)` lines (S1)
    result_tag: tuple[int, int] | None = None  # the `// cerastes:result <lo> <hi>` tag of its signature line (S2)
    cells: tuple[tuple[str, str], ...] = ()  # its cell atoms: (pointer parameter, field `v_<t>`), read from the `acc(p.v_<t>, wildcard)` lines (R3-S1)


@dataclasses.dataclass
class WfContext:
    """What the facts of an `f__wf` method are checked against (record 0061 item 11): the ghost functions (name -> Viper result type), the
    method's formals, and the atoms of the method it belongs to (`f` of `f__wf`)."""
    ghosts: dict[str, str]
    formals: frozenset[str]
    atoms: list[RangeAtom]
    method: str = ""  # the `__wf` method's own name without `__wf`: ghost functions are named `hvq_<method>__<formal>_<state>`
    pfs: dict[str, PfInfo] = dataclasses.field(default_factory=dict)  # the `pf_` functions of the file (decision 0062 item 12)
    offset_atoms: list[RangeAtom] = dataclasses.field(default_factory=list)  # the range atoms of the method at an offset (record 0065 item 8): read ONLY by the two keep-fact rules

    @property
    def names(self) -> frozenset[str]:
        return frozenset(self.ghosts)

    def hvq(self, name: str):
        """The match (groups `p` the Viper formal, `state`) of a ghost function named `hvq_<method>__<formal>_<pre|post>` after THIS method, else None
        (Viper names are program-wide: an unqualified name collides between two functions)."""
        prefix = f"hvq_{self.method}__"
        return HVQ_TAIL_RE.match(name[len(prefix):]) if self.method and name.startswith(prefix) else None


def _formal_names(src: Source, d: Decl) -> list[str]:
    out = []
    for f in method_formals(src, d):
        m = re.match(rf"^\s*({IDENT})\s*:", f)
        if m:
            out.append(m.group(1))
    return out


def method_atoms(src: Source, d: Decl) -> list[RangeAtom]:
    """The place atoms of the clauses of method `d`: item 16's range rows of the value field (`acc(F.v_T[, amt])` under `offset_of(X) <= k <
    offset_of(X) + count`) and the cell rows `acc(X.v_T, amt)` of a `reads` atom, each with its clause's guard."""
    perm_formals = {m.group("name") for f in method_formals(src, d) if (m := PERM_FORMAL_RE.match(f))}
    out: list[RangeAtom] = []
    for lineno in range(d.line, d.end_line + 1):
        m = QUANT_STMT_RE.match(src.code[lineno - 1])
        if m is None or m.group("kw") not in ("requires", "ensures"):
            continue
        clause, rest = m.group("kw"), m.group("rest")
        # a formal with no atom of its own (an alias `q == p` framed by p's atom) is read under a binder through `loc(block_of(q), q0).v_T`: that read
        # names its element field (audit round 2, issue 1)
        for read in re.finditer(rf"loc\(\s*block_of\(\s*({IDENT})\s*\)\s*,[^()]*\)\s*\.(v_[\w$']+)", rest):
            out.append(RangeAtom(clause, "read", read.group(1), read.group(2), None, None, None))
        guard, body = split_guard(rest)
        q = parse_range_quantifier_full(body) if body is not None else None
        if q is not None and not q[2]:
            k, b, _extra, cons, lo, hi = q
            acc = _range_acc(cons, k, b)
            x = BLOCK_BASE_RE.match(_squash(b)).group(1)
            high = norm_viper(hi)
            if acc is not None and acc[0].startswith("v_") and norm_viper(lo) == f"offset_of({x})" and high.startswith(f"offset_of({x})+"):
                amount = acc[1].strip() if acc[1] is not None else None
                if amount is None or amount in perm_formals or (d.kind == "function" and amount == "wildcard"):
                    out.append(RangeAtom(clause, "range", x, acc[0], amount, high[len(f"offset_of({x})+"):],
                                         None if guard is None else norm_viper(guard)))
            continue
        cell_re = rf"acc\(\s*({IDENT})\.(v_[\w$']+)\s*(?:,\s*({IDENT})\s*)?\)"
        if len(_split_top(rest.strip(), "==>")) > 1 or not re.search(cell_re, rest):
            pieces = [(rest, rest)]
        else:
            # a clause that is one conjunction: each conjunct `guard ==> atoms` is a guarded atom of its own (a `reads` atom under a condition on memory)
            try:
                pieces = [(piece, piece) for piece in _flatten_and(rest)]
            except ValueError:
                pieces = [(rest, rest)]
        for piece, _ in pieces:
            parts = _split_top(piece.strip(), "==>")
            for cell in re.finditer(cell_re, piece):
                if cell.group(3) is None or cell.group(3) in perm_formals or (d.kind == "function" and cell.group(3) == "wildcard"):  # an owns(*p) atom has no amount
                    out.append(RangeAtom(clause, "cell", cell.group(1), cell.group(2), cell.group(3), None,
                                         norm_viper(parts[0]) if len(parts) > 1 else None))
    return out


def method_offset_atoms(src: Source, d: Decl) -> list[RangeAtom]:
    """The range atoms of method `d` based at an offset (record 0065 item 8): `acc(loc(block_of(X), k).v_T[, amt])` over `(offset_of(X) + K) <= k < ((offset_of(X) + K) + N)`
    with K and N as `_offset_range_bounds_problem` reads them.  They are NOT in `method_atoms`'s list: no rule but the two keep-fact rules (`hva_fact_problem` (iii) and
    `wf_fact_verdict` (d)) knows an atom at an offset, so no other rule is widened by them."""
    perm_formals = {m.group("name") for f in method_formals(src, d) if (m := PERM_FORMAL_RE.match(f))}
    out: list[RangeAtom] = []
    for lineno in range(d.line, d.end_line + 1):
        m = QUANT_STMT_RE.match(src.code[lineno - 1])
        if m is None or m.group("kw") not in ("requires", "ensures"):
            continue
        guard, body = split_guard(m.group("rest"))
        q = parse_range_quantifier_full(body) if body is not None else None
        if q is None or q[2]:
            continue
        k, b, _extra, cons, lo, hi = q
        acc = _range_acc(cons, k, b)
        bm = BLOCK_BASE_RE.match(_squash(b))
        if acc is None or bm is None or not acc[0].startswith("v_"):
            continue
        x = bm.group(1)
        low, high = _squash(_strip_wrap(lo)), _squash(_strip_wrap(hi))
        if not low.startswith(f"offset_of({x})+") or _offset_range_bounds_problem(x, k, low, high) is not None:
            continue
        amount = acc[1].strip() if acc[1] is not None else None
        if amount is None or amount in perm_formals or (d.kind == "function" and amount == "wildcard"):
            out.append(RangeAtom(m.group("kw"), "range", x, acc[0], amount, high[len(f"({low})+"):], None if guard is None else norm_viper(guard), low[len(f"offset_of({x})+"):]))
    return out


def _guard_conjuncts(guard: str | None) -> list[str] | None:
    """The sorted normalized conjuncts of a guard (`[]` for none), None if it is not a parenthesized conjunction."""
    if guard is None:
        return []
    try:
        return sorted(norm_viper(x) for x in _flatten_and(guard))
    except ValueError:
        return None


def _expected_guard(*atoms: RangeAtom) -> list[str]:
    out: list[str] = []
    for a in atoms:
        if a.guard is not None:
            out += sorted(norm_viper(x) for x in _flatten_and(a.guard))
    return sorted(out)


def _keep_atom_guard(atom: RangeAtom, state: str) -> set[str]:
    """The conjuncts a keep fact's guard holds for the guard of `atom` (state `pre` for the `requires` atom, `post` for its partner): a conjunct that
    reads no memory verbatim; a condition on memory (a read of a cell) as the same condition over the read ghosts of that state, each read `X.v_<t>`
    standing as `@h` (`pre:`/`post:` marks the ghost's state)."""
    if atom.guard is None:
        return set()
    out: set[str] = set()
    for c in _flatten_and(atom.guard):
        n = norm_viper(c)
        if _heap_free(c):
            out.add(n)
        else:
            out.add(f"{state}:" + re.sub(r"(?<![\w$'.])[A-Za-z_$][\w$']*\.v_[\w$']+", "@h", n))
    return out


def _type_range_problem(field: str, ret: str, ghost: str, s: str, qbody: str) -> str | None:
    """None if `qbody` is the type range of the element type of `field` over the application `ghost(s)` (and `ret` is that type's Viper type)."""
    t = field[len("v_"):]
    want = "Ref" if t.startswith("ptr_") else "Bool" if t == "bool" else "Int"
    if ret != want:
        return f"the ghost function `{ghost}` returns `{ret}`, but the element type `{t}` is `{want}`"
    app = f"{ghost}({s})"
    if want == "Bool":
        return "a `Bool` element has no type range (nothing to assume)"
    if want == "Ref":
        return None if norm_viper(qbody) == norm_viper(_view_wf(app)) else "the range of a pointer element is its well-formedness (as today's scalar ghost has it)"
    try:
        parts = [norm_viper(x) for x in _flatten_and(qbody)]
    except ValueError:
        return "the type's range of the application"
    if len(parts) == 2:
        lo = re.fullmatch(rf"(-?[0-9]+)<={re.escape(app)}", parts[0])
        hi = re.fullmatch(rf"{re.escape(app)}<=(-?[0-9]+)", parts[1])
        if lo and hi:
            low, high = int(lo.group(1)), int(hi.group(1))
            if t in VIEW_INT_RANGES:
                ok = (low, high) == VIEW_INT_RANGES[t]
            elif t.startswith("enum_"):
                ok = low <= 0 <= high
            else:
                ok = (low, high) in VIEW_STANDARD_RANGES
            if ok:
                return None
    return f"the range of the element type `{t}` of the application (not another type's, not a narrower one)"


def _keep_offset_interval(p: str, s: str, antecedent: str) -> tuple[str, str] | None:
    """(K, N) of a keep fact's antecedent `(offset_of(p) + K) <= s && s < ((offset_of(p) + K) + N)` (record 0065 item 8) with K and N as the range rows' bounds
    read them (`_offset_range_bounds_problem`: K not zero, not negative, over parameters and constants; the upper bound repeats K), else None."""
    try:
        conj = [_squash(_strip_wrap(x)) for x in _flatten_and(antecedent)]
    except ValueError:
        return None
    if len(conj) != 2:
        return None
    lo = _split_top(conj[0], "<=")
    hi = _split_top(conj[1], "<")
    if len(lo) != 2 or len(hi) != 2 or _squash(_strip_wrap(lo[1])) != s or _squash(_strip_wrap(hi[0])) != s:
        return None
    low, high = _squash(_strip_wrap(lo[0])), _squash(_strip_wrap(hi[1]))
    if not low.startswith(f"offset_of({p})+") or _offset_range_bounds_problem(p, s, low, high) is not None:
        return None
    return low[len(f"offset_of({p})+"):], high[len(f"({low})+"):]


def wf_fact_verdict(rest: str, ctx: WfContext) -> str | None:
    """Why the `requires` of an `f__wf` method that holds a ghost application or a user binder is none of item 7's assumed facts, or None.
    Each fact is checked against the method's own atoms (record 0061 item 11, audit round 1 B2): a false fact is a vacuous prior or a wrong pass."""
    ghosts = ctx.ghosts
    text = rest.strip()
    inner = _strip_wrap(text)
    atoms_of = lambda p: [a for a in ctx.atoms if a.formal == p]  # noqa: E731
    fields_of = lambda p: {a.field for a in ctx.atoms if a.formal == p}  # noqa: E731  (range and cell atoms: reads(*p) and owns(*p) too)
    flat = _squash(inner)

    # the ground forms (no quantifier): (d) of `reads(*p)`, optionally under the two atoms' guards, and (b) the scalar tie
    if not FORALL_RE.search(text):
        parts = _split_top(text, "==>")
        gtext, body = (parts[0], _strip_wrap(text[len(parts[0]) + len("==>"):])) if len(parts) == 2 else (None, inner)
        flat = _squash(body)
        m = re.fullmatch(rf"({IDENT})\((.+)\)==({IDENT})\((.+)\)", flat)
        if m and m.group(1) in ghosts and m.group(3) in ghosts:
            h1, h2 = ctx.hvq(m.group(1)), ctx.hvq(m.group(3))
            if h1 is None or h2 is None or h1.group("p") != h2.group("p") or {h1.group("state"), h2.group("state")} != {"pre", "post"} \
                    or m.group(2) != m.group(4) or h1.group("state") != "post":
                return "the ground form of a kept `reads(*p)` place is `hvq_p_post(offset_of(p)) == hvq_p_pre(offset_of(p))` of one base"
            p = h1.group("p")
            if m.group(2) not in (f"offset_of({p})", f"offset_of({p})+0"):
                return f"the slot of a `reads(*{p})` place is `offset_of({p})`"
            reads = [a for a in atoms_of(p) if a.kind == "cell" and a.clause == "requires" and a.amount is not None]
            partners = [a for a in atoms_of(p) if a.kind == "cell" and a.clause == "ensures" and a.amount is not None]
            for r in reads:
                for e in partners:
                    if r.field == e.field and r.amount == e.amount and _guard_conjuncts(gtext) == _expected_guard(r, e):
                        return None
            return (f"a kept `reads(*{p})` place needs a `requires` atom of `{p}` with an `ensures` partner (same field and amount) and exactly the "
                    "conjunction of their two guards")
        m = re.fullmatch(rf"({IDENT})\((.+)\)==({IDENT})", flat)
        if m and m.group(1) in ghosts and gtext is None:
            h = ctx.hvq(m.group(1))
            if h is None:
                return "the ghost functions of a fact are named `hvq_<method>__<formal>_pre` and `_post` after this `__wf` method"
            p, st = h.group("p"), h.group("state")
            if not atoms_of(p):
                return f"`{p}` has no place atom in the method's contract: a read of `{p}` under a binder needs one"
            idx = m.group(2)
            if idx != f"offset_of({p})":
                # the slot below the pointer is `offset_of(p) - e` on purpose (record 0065 item 7: the element read `*(p - i)` is
                # never a negated index); the rest of the branch reads `e` as before
                if not idx.startswith((f"offset_of({p})+", f"offset_of({p})-")):
                    return f"an application at a scalar ghost's slot is `hvq_{p}_{st}(offset_of({p}) + e)` or `(offset_of({p}) - e)`"
                e = idx[len(f"offset_of({p})+"):]
                if not _heap_free(e) or QUANT_FORBIDDEN_RE.search(e) or any(w not in ctx.formals for w in re.findall(rf"(?<![\w$']){IDENT}", e)
                                                                           if not w[0].isdigit()):
                    return "the index of a scalar tie is an expression over the method's formals (no heap, permission or quantifier)"
            hv = HV_NAME_RE.match(m.group(3))
            if hv is None or m.group(3) not in ctx.formals:
                return "the scalar ghost of a tie is a formal of the method named `hv_<id>_pre` or `hv_<id>_post`"
            if hv.group("state") != st:
                return (f"a tie joins the ghost function and the scalar ghost of ONE state (`hvq_{p}_{st}` against `{m.group(3)}`): "
                        "a state-crossing tie makes the prior vacuous (audit round 1, B2)")
            return None
        return "none of item 7's facts: a type range, an application at a scalar ghost's slot, `reads` keeps its value, two parameters on one block"

    guard, body = None, None
    if FORALL_RE.match(inner):
        body = inner
    else:
        parts = _split_top(text, "==>")
        if len(parts) >= 2:
            guard = parts[0]
            body = _strip_wrap(text[len(parts[0]) + len("==>"):])
    if body is None or not FORALL_RE.match(body):
        return "none of item 7's facts: a type range, an application at a scalar ghost's slot, `reads` keeps its value, two parameters on one block"
    q = parse_quantifier(body)
    if q is None:
        return "not `forall s: Int :: { ... } ...`"
    binders, triggers, qbody = q
    if len(binders) != 1 or not WF_BINDER_RE.match(binders[0][0]) or binders[0][1] != "Int":
        return "an assumed fact binds one `Int` binder (`s`)"
    s = binders[0][0]
    if QUANT_FORBIDDEN_RE.search(qbody) or not _heap_free(qbody):
        return "the body of an assumed fact holds `acc`, `perm`, `forperm`, `inhale`, `forall`, `old` or a heap read"
    sets = []
    for t in triggers:
        if len(t) != 1:
            return "an assumed fact has one trigger set per application it relates, each holding that application alone"
        mt = re.fullmatch(rf"({IDENT})\(\s*{re.escape(s)}\s*\)", t[0])
        if mt is None or mt.group(1) not in ghosts:
            return f"the trigger term `{t[0]}` is not an application of a ghost function to the binder"
        sets.append(mt.group(1))
    if guard is not None and _plain_condition_problem(guard):
        return f"the guard of an assumed fact is {_plain_condition_problem(guard)}"
    # (a) the type's range of one application (no guard)
    if len(sets) == 1:
        g = sets[0]
        if len({a for a in re.findall(rf"(?<![\w$'])({IDENT})\(\s*{re.escape(s)}\s*\)", qbody) if a in ghosts}) > 1:
            return "a fact that relates two applications has one trigger set per application it relates (a set holding the one term lets the other never trigger)"
        if guard is not None:
            return "the type range of an application is unguarded"
        h = ctx.hvq(g)
        if h is None:
            return "the ghost functions of a fact are named `hvq_<method>__<formal>_pre` and `_post` after this `__wf` method"
        fields = fields_of(h.group("p"))
        if len(fields) != 1:
            return f"`{h.group('p')}` has no (or no single) element field in the method's atoms: its type range is the element type's"
        return _type_range_problem(next(iter(fields)), ghosts[g], g, s, qbody)
    if len(sets) != 2 or sets[0] == sets[1]:
        return "an assumed fact relates one or two applications: one trigger set each"
    hv = [ctx.hvq(g) for g in sets]
    if None in hv:
        return "the ghost functions of a fact are named `hvq_<method>__<formal>_pre` and `_post` after this `__wf` method"
    a, b = sets
    # (d) a reads place keeps its value: tied to a `reads_range` atom with its partner, the atoms' bounds and the conjunction of their guards
    if hv[0].group("p") == hv[1].group("p") and {hv[0].group("state"), hv[1].group("state")} == {"pre", "post"}:
        p = hv[0].group("p")
        post, pre = (a, b) if hv[0].group("state") == "post" else (b, a)
        parts = _split_top(qbody, "==>")
        if len(parts) != 2 or norm_viper(_strip_wrap(parts[1])) != f"{post}({s})=={pre}({s})":
            return "`forall s :: { post(s) } { pre(s) } offset_of(p) <= s && s < offset_of(p) + n ==> post(s) == pre(s)` of one base"
        try:
            ante = [norm_viper(x) for x in _flatten_and(parts[0])]
        except ValueError:
            return "the antecedent is `offset_of(p) <= s && s < offset_of(p) + n`"
        interval = _keep_offset_interval(p, s, parts[0]) if len(ante) == 2 and ante[0] != f"offset_of({p})<={s}" else None
        if interval is None and (len(ante) != 2 or ante[0] != f"offset_of({p})<={s}" or not ante[1].startswith(f"{s}<offset_of({p})+")):
            return "the antecedent is `offset_of(p) <= s && s < offset_of(p) + n`"
        # the zero form reads `offset_of(p) <= s < offset_of(p) + n` of an atom with no offset; a fact at an offset reads `(offset_of(p) + K) <= s < ((offset_of(p) + K) + n)`
        # of an atom at THAT K and that n (record 0065 item 8)
        offset, count = ("0", ante[1][len(f"{s}<offset_of({p})+"):]) if interval is None else interval
        reads = [x for x in [*ctx.atoms, *ctx.offset_atoms] if x.formal == p and x.kind == "range" and x.clause == "requires" and x.amount is not None and x.offset == offset]
        partners = [x for x in [*ctx.atoms, *ctx.offset_atoms] if x.formal == p and x.kind == "range" and x.clause == "ensures" and x.amount is not None and x.offset == offset]
        for r in reads:
            for e in partners:
                if (r.field, r.amount, r.count) == (e.field, e.amount, e.count) and count == r.count \
                        and _guard_conjuncts(guard) == _expected_guard(r, e):
                    return None
        return (f"a keep-its-value fact is tied to a `reads_range({p}, n)` atom of the method's `requires` with its `ensures` partner: its count is the "
                "atoms', its guard exactly the conjunction of the two atoms' guards (an unguarded or wider fact lets a wrong contract's `__wf` verify, "
                "S45 `unsound_evidence_unguarded_keep`)")
    # (c) two parameters on one block, only between parameters whose pointees have the same cell field
    if hv[0].group("state") == hv[1].group("state") and hv[0].group("p") != hv[1].group("p"):
        x, y = hv[0].group("p"), hv[1].group("p")
        if guard is None or norm_viper(guard) not in (f"block_of({x})==block_of({y})", f"block_of({y})==block_of({x})") \
                or nb_not_equal(qbody, a, b, s):
            return "`block_of(X) == block_of(Y) ==> forall s :: { Gx(s) } { Gy(s) } Gx(s) == Gy(s)` of two parameters in one state"
        fx, fy = fields_of(x), fields_of(y)
        if not fx or fx != fy or len(fx) != 1:
            return f"two parameters on one block are related only when their pointees have the same cell field (`{x}`: {sorted(fx)}, `{y}`: {sorted(fy)}; 0028 item 1)"
        return None
    return "none of item 7's facts: a type range, an application at a scalar ghost's slot, `reads` keeps its value, two parameters on one block"


def nb_not_equal(qbody: str, a: str, b: str, s: str) -> bool:
    return norm_viper(qbody) not in (f"{a}({s})=={b}({s})", f"{b}({s})=={a}({s})")


def _flatten_and_keeping_quantifiers(text: str, whole: Callable[[str], bool] | None = None) -> list[str]:
    """`_flatten_and`, but a conjunct that is a quantifier (or a guard over one) is not split at the `&&` of its own antecedent; a conjunct for which
    `whole` holds stays one (the well-formedness row of a pointer to a structure with an array member of structures, `struct_wf_member_array_row`)."""
    text = _strip_wrap(text)
    if FORALL_RE.match(text) or (FORALL_RE.search(text) and split_guard(text)[1] is not None) or (whole is not None and whole(text)):
        return [text]
    parts = _split_top(text, "&&")
    if len(parts) == 1:
        return [text]
    if len(_split_top(text, "||")) > 1 or len(_split_top(text, "==>")) > 1:
        raise ValueError("an unparenthesized mix of `&&` with `||` or `==>`")
    out: list[str] = []
    for part in parts:
        out += _flatten_and_keeping_quantifiers(part, whole)
    return out


def wf_assert_verdict(rest: str, ghosts: frozenset[str]) -> str | None:
    """Why the `assert` of an `f__wf` method that holds a user binder is not `[PRIOR ==>] (forall q<j> :: { G(q<j>), ... } ...)`
    (the prior's quantifiers conjuncts of their own, the conclusion a quantifier or a pure condition), or None."""
    text = rest.strip()
    inner = _strip_wrap(text)

    def quantifier(t: str) -> str | None:
        q = parse_quantifier(t)
        if q is None:
            return "not `forall q<j>: Int :: { G(q<j>), ... } ...`"
        return quantifier_problem(q, ghosts)

    if FORALL_RE.match(inner):
        return quantifier(inner)
    parts = _split_top(text, "==>")
    if len(parts) < 2:
        return "a quantifier of an obligation row stands as the conclusion `PRIOR ==> forall ...`, or alone"
    prior = parts[0]
    conclusion = _strip_wrap(text[len(prior) + len("==>"):])
    try:
        conjuncts = [_strip_wrap(c) for c in _flatten_and_keeping_quantifiers(prior, _is_struct_wf_member_array_row)]
    except ValueError:
        return "the prior is a parenthesized conjunction"
    def guarded(t: str, what: str) -> str | None:
        """A quantifier under at most a plain guard `g ==> `."""
        guard, body = split_guard(t)
        if body is None:
            return f"{what} is a quantifier under at most a guard `g ==> `"
        if guard is not None and (not guard.strip() or _plain_condition_problem(guard)):
            return f"the guard of {what} is a plain condition (no heap, permission or quantifier)"
        why = quantifier(body)
        return f"{what}: {why}" if why else None

    for c in conjuncts:
        if _is_struct_wf_member_array_row(c) or _is_struct_lens_quantifier(c):
            continue
        if FORALL_RE.match(c) or (FORALL_RE.search(c) and split_guard(c)[1] is not None):
            why = guarded(c, "a quantifier of the prior")
            if why:
                return why
        elif FORALL_RE.search(c) or not _heap_free(c):
            return "the prior's quantifiers are conjuncts of their own (stand outside the binder) and its conditions read no heap"
    if FORALL_RE.match(conclusion) or (FORALL_RE.search(conclusion) and split_guard(conclusion)[1] is not None):
        return guarded(conclusion, "the conclusion")
    if FORALL_RE.search(conclusion) or not _heap_free(conclusion):
        return "the conclusion is a quantifier or a pure heap-free condition"
    return None


def ghost_domains(src: Source, decls: list[Decl]) -> dict[str, Decl]:
    """The domains tagged `// cerastes:domain-ok 0061` right above them, by name."""
    out: dict[str, Decl] = {}
    for d in decls:
        if d.kind == "domain" and d.name != "Block":
            tag = tag_above(src, d.line, DOMAIN_TAG_RE)
            if tag is not None and tag.group("record") == GHOST_DOMAIN_RECORD:
                out[d.name] = d
    return out


def ghost_domain_functions(src: Source, d: Decl) -> list[tuple[int, str]]:
    """(line, name) of each ghost function declaration inside the domain `d`."""
    out = []
    for lineno in range(d.line + 1, block_close_line(src, d) + 1):
        m = GHOST_FUNCTION_RE.match(src.code[lineno - 1])
        if m:
            out.append((lineno, m.group("name")))
    return out


def ghost_function_types(src: Source, decls: list[Decl]) -> dict[str, str]:
    """name -> Viper result type of every ghost function of the `domain-ok 0061` domains."""
    out: dict[str, str] = {}
    for d in ghost_domains(src, decls).values():
        for lineno in range(d.line + 1, block_close_line(src, d) + 1):
            m = GHOST_FUNCTION_RE.match(src.code[lineno - 1])
            if m:
                out[m.group("name")] = m.group("ret")
    return out


def lint_ghost_domain(src: Source, d: Decl, add: Callable[[int, str], None]) -> None:
    """A domain tagged `domain-ok 0061` holds bodiless ghost functions and nothing else (no axiom, no body, no contract)."""
    what = f"`domain {d.name}` (decision 0061 item 11)"
    if not record_exists(GHOST_DOMAIN_RECORD):
        add(d.line, f"{what}: `// cerastes:domain-ok {GHOST_DOMAIN_RECORD}` needs internal/decisions/{GHOST_DOMAIN_RECORD}-*.md")
    close = block_close_line(src, d)
    if not d.has_body or not GHOST_DOMAIN_RE.match(src.code[d.line - 1]):
        add(d.line, f"{what}: `domain <name> {{` on a line of its own")
    count = 0
    for lineno in range(d.line + 1, close):
        line = src.code[lineno - 1]
        if not line.strip():
            continue
        m = GHOST_FUNCTION_RE.match(line)
        if m and m.group("name").startswith("hva_"):
            # decision 0062 item 8: an application of a `pure` function: `Int`, `Bool` or `Ref` parameters (none allowed: a `pure` function
            # without parameters); its result is its callee's (`Int` or `Bool`: a `pure` function returns an integer, an enumeration or `bool`),
            # which `lint_ghost_domain_use` compares with the callee's signature
            if not all(HVA_PARAM_RE.match(p) for p in m.group("params").split(",") if p.strip()):
                add(lineno, f"{what}: the ghost function `{m.group('name')}` of an application (decision 0062 item 8) has `Int`, `Bool` or `Ref` "
                            "parameters")
            count += 1
        elif m and all(GHOST_PARAM_RE.match(p) for p in m.group("params").split(",") if p.strip()) and m.group("params").strip():
            count += 1
        else:
            add(lineno, f"{what}: a ghost domain holds bodiless `function <name>(<arg>: Int|Block, ...): Int` declarations and nothing "
                        "else (no axiom, no body, no contract, no other type)")
    if src.code[close - 1].strip() != "}" or close == d.line:
        add(close, f"{what}: the closing `}}` stands on a line of its own")
    if count == 0:
        add(d.line, f"{what}: no ghost function")


def ghost_signature(src: Source, lineno: int) -> tuple[list[str], str]:
    """(parameter types, result type) of the ghost function declared on `lineno`."""
    m = GHOST_FUNCTION_RE.match(src.code[lineno - 1])
    params = [p.split(":")[1].strip() for p in m.group("params").split(",") if p.strip()] if m else []
    return params, m.group("ret") if m else ""


def hva_callee(fn: str, method: str, pfs: dict[str, PfInfo]) -> tuple[str, str] | None:
    """(callee, state) of the ghost function `hva_<method>__<callee>_<pre|post>` when `callee` is a `pf_` function of the file."""
    prefix = f"hva_{method}__"
    if not fn.startswith(prefix):
        return None
    m = HVQ_TAIL_RE.match(fn[len(prefix):])
    if m is None or m.group("p") not in pfs:
        return None
    return m.group("p"), m.group("state")


def hva_function_problem(src: Source, fn: str, method: str, signature: tuple[list[str], str], pfs: dict[str, PfInfo]) -> str | None:
    """Why the ghost function `fn` is not an application ghost of `method`'s `__wf` (named `hva_<method>__<callee>_<pre|post>` after a `pf_` function
    of the file, with that function's parameter types and result type), or None."""
    found = hva_callee(fn, method, pfs)
    if found is None:
        return (f"it is not named `hva_{method}__<callee>_<pre|post>` with `<callee>` a `pf_<name>__<id>` function of this file (Viper names are "
                "program-wide: the method's name qualifies the function)")
    info = pfs[found[0]]
    want_params, want_ret = [t for _n, t in info.params], info.ret
    if signature != (want_params, want_ret):
        return (f"its signature ({', '.join(signature[0])}): {signature[1]} is not its callee `{found[0]}`'s "
                f"({', '.join(want_params)}): {want_ret}")
    return None


def lint_ghost_domain_use(src: Source, decls: list[Decl], domains: dict[str, Decl], add: Callable[[int, str], None]) -> None:
    """One domain per `f__wf` method: a ghost function is used only in a `__wf` method, each domain by one method, each method with one domain."""
    pfs = pf_infos(src, decls)
    method_of: dict[int, Decl] = {}
    for d in decls:
        if d.kind == "method":
            for n in range(d.line, d.end_line + 1):
                method_of[n] = d
    inside = {n for d in domains.values() for n in range(d.line, block_close_line(src, d) + 1)}
    users: dict[str, set[str]] = {}
    domains_of: dict[str, set[str]] = {}
    for name, d in domains.items():
        fns = [f for _l, f in ghost_domain_functions(src, d)]
        if not fns:
            continue
        word = re.compile(r"(?<![\w$'])(?:" + "|".join(map(re.escape, fns)) + r")\s*\(")
        users[name] = set()
        for lineno, code in enumerate(src.code, start=1):
            if lineno in inside or not word.search(code):
                continue
            owner = method_of.get(lineno)
            if owner is None or not owner.name.endswith("__wf"):
                add(lineno, f"a ghost function of `domain {name}` outside a `__wf` method (decision 0061 item 11: the heap-free `f__wf` alone reads them)")
                continue
            users[name].add(owner.name)
            domains_of.setdefault(owner.name, set()).add(name)
        for lineno, fn in ghost_domain_functions(src, d):
            for owner in sorted(users[name]):
                base = owner[:-len('__wf')]
                if fn.startswith("hva_"):
                    why = hva_function_problem(src, fn, base, ghost_signature(src, lineno), pfs)
                    if why:
                        add(lineno, f"the ghost function `{fn}` of `domain {name}` (decision 0062 item 8): {why}")
                elif not fn.startswith(f"hvq_{base}__"):
                    add(lineno, f"the ghost function `{fn}` of `domain {name}` is not named `hvq_<method>__<formal>_<pre|post>` after the method `{owner[:-len('__wf')]}` "
                                "that uses its domain (Viper names are program-wide: the method's name qualifies the function, decision 0061 item 7)")
        if not users[name]:
            add(d.line, f"`domain {name}` (decision 0061 item 11): no `__wf` method uses its ghost functions")
        elif len(users[name]) > 1:
            add(d.line, f"`domain {name}` (decision 0061 item 11): one domain per function, but {', '.join(sorted(users[name]))} use its ghost functions")
    for method, names in sorted(domains_of.items()):
        if len(names) > 1:
            add(next(d.line for d in decls if d.kind == "method" and d.name == method),
                f"`method {method}` (decision 0061 item 11): one domain per function, but it uses the ghost functions of {', '.join(sorted(names))}")


@dataclasses.dataclass
class QuantifiedLines:
    """The verdict of item 11's rules on the lines they own: line -> (ok, why, marked wildcard row)."""
    verdicts: dict[int, tuple[bool, str, bool]] = dataclasses.field(default_factory=dict)

    @property
    def wildcard_rows(self) -> frozenset[int]:
        return frozenset(n for n, (ok, _w, marked) in self.verdicts.items() if ok and marked)


def _brace_net(code: str) -> int:
    return code.count("{") - code.count("}")


def loop_clause_scopes(src: Source, d: Decl) -> dict[int, frozenset[str]]:
    """Decision 0061 item 9 (question 258), scoped to the loop (audit round 3, issue 3): for every line of method `d` that may hold a quantifier in its
    prior, the normalized quantifiers it may name.
      * an `invariant` line of a `while` loop: the user quantifiers of the EARLIER `invariant` lines of that same loop (a later clause, or another
        loop's clause, is not a prior of it);
      * a framing `assert`: the user quantifiers of all `invariant` lines of the loop it frames.  An entry `assert` is in the run of `assert`, `label`,
        `var` and assignment lines that ends at the loop's `while`; a back-edge `assert` is in the run of `assert` lines that ends the loop's body.
        (The run cannot say which clause an assert checks, so every clause of that loop is admitted there.)
    Every other line, an `assert` elsewhere included, has no entry: no quantifier may stand in its prior."""
    out: dict[int, frozenset[str]] = {}
    first, last = d.line, d.end_line
    lineno = first
    while lineno <= last:
        code = src.code[lineno - 1]
        if re.match(r"^\s*while\b", code) is None:
            lineno += 1
            continue
        header = lineno
        clauses: list[tuple[int, str]] = []
        invariants: list[int] = []
        j = header + 1
        while j <= last:
            m = QUANT_STMT_RE.match(src.code[j - 1])
            if m is not None and m.group("kw") == "invariant":
                invariants.append(j)
                guard, body = split_guard(m.group("rest"))
                if body is not None and USER_QUANT_RE.match(body):
                    clauses.append((j, norm_viper(_strip_wrap(body))))
            elif _brace_net(src.code[j - 1]) > 0:
                break
            j += 1
        for n in invariants:
            out[n] = frozenset(text for (c, text) in clauses if c < n)
        all_clauses = frozenset(text for (_c, text) in clauses)
        # the entry run: lines of asserts, labels, declarations and assignments before the `while`
        n = header - 1
        while n >= first:
            c = src.code[n - 1]
            kw = QUANT_STMT_RE.match(c)
            if kw is not None and kw.group("kw") == "assert":
                out[n] = out.get(n, frozenset()) | all_clauses
            elif not (c.strip() == "" or re.match(r"^\s*(?:label|var)\b", c) or ":=" in c):
                break
            n -= 1
        # the body: from the first line after the invariants (it opens the braces) to the line that closes them
        depth = 0
        close = None
        k = j
        while k <= last:
            depth += _brace_net(src.code[k - 1])
            if depth <= 0:
                close = k
                break
            k += 1
        if close is not None:
            n = close - 1
            while n > j:
                kw = QUANT_STMT_RE.match(src.code[n - 1])
                if kw is None or kw.group("kw") != "assert":
                    break
                out[n] = out.get(n, frozenset()) | all_clauses
                n -= 1
        lineno = header + 1
    return out


def _reads_as_markers(norm_text: str, accept: Callable[[str, str], bool], cross: bool = False, exprs: bool = False) -> str:
    """The normalized text with each read `(membership ? loc(block_of(p), q<j>).v_<t> : 0)` whose membership is an interval `[r, r + count)` that
    `accept(r, count)` allows replaced by the marker `@rd(p,q<j>)`.  `r` is `p` in a contract (the read pointer's own interval); with `cross`, as in a
    loop's `invariant` line, it may be another pointer (a site atom's, the method's formal `p_a` while the read names the loop's variable `v_a`):
    the membership test is about the cell's block and offset, so the read is of a cell that atom holds either way.  With `exprs` (a call's `assert` row, whose
    membership names the callee's atom at the call's actual arguments: question 543's second-pointer family) the interval's pointer may also be the address
    `loc(block_of(X), offset_of(X) + K)` of an argument, written out."""
    def site(m: re.Match) -> str:
        return f"@rd({m.group(1)},{m.group(2)})" if accept(m.group(3), norm_viper(m.group(4))) and (cross or m.group(1) == m.group(3)) else m.group(0)

    member = rf"{IDENT}|loc\(block_of\({IDENT}\),offset_of\({IDENT}\)\+[0-9]+\)" if exprs else IDENT
    return re.sub(rf"block_of\(loc\(block_of\(({IDENT})\),(q[0-9]+)\)\)==block_of\(({member})\)&&offset_of\(\3\)<=offset_of\(loc\(block_of\(\1\),\2\)\)"
                  rf"&&offset_of\(loc\(block_of\(\1\),\2\)\)<offset_of\(\3\)\+([^?]+?)\?loc\(block_of\(\1\),\2\)\.v_[\w$']+:0", site, norm_text)


def app_guard_quantifier_problem(code: str, scope: str, pfs: dict[str, PfInfo], site_counts: dict[str, set[str]], cross: bool = False,
                                 exprs: bool = False) -> str | None:
    """Decision 0062 items 7 and 12 (cut 2): a line holds a user quantifier (`forall q<j>`) only as a parenthesized conjunct of the guard of an application
    (in a `pf_` body, a method's `requires` or `ensures`, a call's or a return's `assert` row, a loop's `invariant` line: with `cross`, whose
    reads may name another pointer than the site atom whose interval is their membership), and then it is the quantified `requires` clause of an applied
    callee at that application's arguments.  `scope` is the text that holds the applications (the line; a `pf_` function's whole body), `site_counts` the
    counts of the atoms of the site (a method's or function's own atoms, by pointer) whose interval the element reads' membership may be, besides the
    callee's own interval at the arguments.  The reads are compared as markers.  None when each quantifier of the line is one of those; else why not."""
    expected: set[str] = set()
    allowed = {k: set(v) for k, v in site_counts.items()}
    pending: list[tuple[PfInfo, dict[str, str]]] = []
    for m in PF_ANY_RE.finditer(scope):
        info = pfs.get(m.group("name"))
        if info is None or not info.quantified:
            continue
        args = parenthesized_list(scope, m.end() - 1)
        if len(args) != len(info.params):
            continue
        mapping = {pname: f"({a.strip()})" for (pname, _t), a in zip(info.params, args)}
        for pname, cnt, _f in info.atoms:
            arg = _strip_wrap(mapping.get(pname, ""))
            allowed.setdefault(arg, set()).add(norm_viper(_substitute(cnt, mapping)))
        pending.append((info, mapping))
    for info, mapping in pending:
        counts = {pname: cnt for pname, cnt, _f in info.atoms}
        expected |= {norm_viper(_substitute(_reads_as_markers(norm_viper(q), lambda p, c: counts.get(p) == c), mapping)) for q in info.quantified}
    for m in re.finditer(r"(?<![\w$'])forall\s+q[0-9]+\s*:", code):
        before = code[:m.start()].rstrip()
        if not before.endswith("("):
            return "a quantifier of an application's guard stands parenthesized, as a conjunct"
        depth, end = 1, -1
        for i in range(m.start(), len(code)):
            depth += (code[i] == "(") - (code[i] == ")")
            if depth == 0:
                end = i
                break
        if end < 0:
            return "a quantifier of an application's guard is not closed on its line"
        got = _reads_as_markers(norm_viper(code[m.start():end]), lambda p, c: c in allowed.get(p, set()), cross, exprs)
        if got not in expected:
            return ("a quantifier of a line is the quantified clause of the `requires` of a function applied there, at that application's "
                    "arguments, its element reads over the interval of the callee at the arguments or of an atom of the site (the guard of the "
                    "application, cut 2)")
    return None


def pf_body_quantifier_problem(src: Source, d: Decl, pfs: dict[str, PfInfo], code: str) -> str | None:
    """A body line of a `pf_` function (decision 0062 item 12): `app_guard_quantifier_problem` over the whole body, the function's own atoms the site's."""
    body = "\n".join(src.code[max(d.body_line, 1) - 1:d.end_line])
    own = pfs.get(d.name)
    site: dict[str, set[str]] = {}
    for pname, cnt, _f in (own.atoms if own is not None else ()):
        site.setdefault(pname, set()).add(cnt)
    return app_guard_quantifier_problem(code, body, pfs, site)


def call_row_site_counts(src: Source, d: Decl, lineno: int, decls: list[Decl]) -> dict[str, set[str]]:
    """The atoms of the CALLEE of the next call statement after the `assert` row at `lineno` in the body of `d`, at the call's actual arguments: by the
    pointer's text (an argument's single assignment from the body, `t__4 := loc(block_of(v_a__0), offset_of(v_a__0) + 0)`, put for the temporary) the counts
    of the callee's `requires` range atoms of that formal, each count with the actuals put for the formals (a temporary's single assignment, `t__5 := 4`).
    The row restates the callee's `requires` at the arguments' own expressions, so a read it makes is of the callee's atom there (the zero form's
    `block_of(p_p__0)` membership of a method's own atom is the site's; this is the same at a call).  Empty when no method is called after the row."""
    methods = {x.name: x for x in decls if x.kind == "method"}
    stmt = CallStatement()
    for n in range(lineno + 1, d.end_line + 1):
        m = stmt.match(src.code[n - 1])
        if m is None or m.group("name") not in methods:
            continue
        callee = methods[m.group("name")]
        formals = [fm.group("name") for f in method_formals(src, callee) if (fm := re.match(rf"^\s*(?P<name>{IDENT})\s*:", f))]
        args = [a.strip() for a in parenthesized_list(src.code[n - 1], m.end() - 1)]
        if len(args) != len(formals):
            return {}
        defs: dict[str, list[str]] = {}
        for k in range(d.body_line, n):
            am = LOCAL_ASSIGN_RE.match(src.code[k - 1])
            if am is not None:
                for t in am.group("lhs").split(","):
                    defs.setdefault(t.strip(), []).append(am.group("rhs") if "," not in am.group("lhs") else "<multi-target>")
        mapping: dict[str, str] = {}
        for f, a in zip(formals, args):
            if a in defs and len(defs[a]) == 1 and defs[a][0] != "<multi-target>":
                a = defs[a][0]
            mapping[f] = f"({a.strip()})"
        out: dict[str, set[str]] = {}
        for atom in method_atoms(src, callee):
            if atom.kind == "range" and atom.clause == "requires" and atom.count is not None and atom.formal in mapping:
                out.setdefault(norm_viper(_strip_wrap(mapping[atom.formal])), set()).add(norm_viper(_substitute(atom.count, mapping)))
        return out
    return {}


def classify_quantified_lines(src: Source, decls: list[Decl]) -> QuantifiedLines:
    """Item 11's lines: a clause or statement of a method that holds a user quantifier (`forall q<j>`), and in an `f__wf` method every one
    that holds a user binder (`q<j>`, `s<j>`) or a ghost application.  Lines of the older shapes (`forall k`) are not here."""
    out = QuantifiedLines()
    domain_lines: set[int] = set()
    for d in decls:
        if d.kind == "domain":
            domain_lines.update(range(d.line, d.end_line + 1))
    ghost_types = ghost_function_types(src, decls)
    ghosts = frozenset(ghost_types)
    ghost_re = re.compile(r"(?<![\w$'])(?:" + "|".join(map(re.escape, sorted(ghosts))) + r")\s*\(") if ghosts else None
    pfs = pf_infos(src, decls)
    hva_re = re.compile(r"(?<![\w$'])(?:" + "|".join(map(re.escape, sorted(g for g in ghosts if g.startswith("hva_")))) + r")\s*\(") \
        if any(g.startswith("hva_") for g in ghosts) else None
    for d in decls:
        pure_function = d.kind == "function" and PF_NAME_RE.match(d.name) is not None
        if d.kind != "method" and not pure_function:
            continue
        wf = d.name.endswith("__wf") and not pure_function
        loop_scopes = None
        ctx = None
        if wf:
            # the definition check of a `pf_` function (decision 0062 item 9) reads its atoms from the function's own `requires` lines
            base = next((b for b in decls if b.name == d.name[:-len("__wf")] and (b.kind == "method" or PF_NAME_RE.match(b.name))), None)
            ctx = WfContext(ghost_types, frozenset(_formal_names(src, d)), method_atoms(src, base) if base is not None else [], d.name[:-len("__wf")], pfs,
                            method_offset_atoms(src, base) if base is not None else [])
        for lineno in range(d.line, d.end_line + 1):
            if lineno in domain_lines:
                continue
            code = src.code[lineno - 1]
            m = QUANT_STMT_RE.match(code)
            if m is None:
                if pure_function and lineno > d.body_line > 0 and USER_QUANT_RE.search(code):
                    why = pf_body_quantifier_problem(src, d, pfs, code)
                    out.verdicts[lineno] = (why is None, "" if why is None else f"{Q11}: {why}", False)
                continue
            kind, rest = m.group("kw"), m.group("rest")
            if pure_function:
                # decision 0062 item 12: a user quantifier of 0061's shape stands in a `pf_` function's `requires` and `ensures` (its body and
                # measure hold none: the fallback refuses them)
                if USER_QUANT_RE.search(code):
                    out.verdicts[lineno] = contract_line_verdict(kind, rest) if kind in ("requires", "ensures") else \
                        (False, f"{Q11}: a `pf_` function holds a user quantifier in a `requires` or an `ensures` (decision 0062 item 12), not in a `{kind}`", False)
                continue
            if wf:
                has_user = WF_QUANT_RE.search(code) is not None
                has_ghost = ghost_re is not None and ghost_re.search(code) is not None
                has_hva = hva_re is not None and hva_re.search(code) is not None
                if has_hva:
                    why = hva_line_problem(kind, rest, code, ctx, ghosts)
                    out.verdicts[lineno] = (why is None, "" if why is None else f"a line of an `f__wf` method over an application ghost (decision 0062 item 8): {why}", False)
                    continue
                if not (has_user or (has_ghost and kind in ("requires", "ensures", "invariant"))):
                    continue
                if kind == "requires":
                    why = wf_fact_verdict(rest, ctx)
                elif kind == "assert":
                    why = wf_assert_verdict(rest, ghosts)
                else:
                    why = f"a `{kind}` of an `f__wf` method holds no quantifier and no ghost application (item 7's facts are `requires`, its rows `assert`)"
                out.verdicts[lineno] = (why is None, "" if why is None else f"{Q11}: in an `f__wf` method: {why}", False)
            elif USER_QUANT_RE.search(code) and PF_ANY_RE.search(code) and kind in ("requires", "ensures", "assert", "invariant"):
                # the quantified clause of an applied callee, a conjunct of the application's guard (decision 0062 item 7, cut 2); in a
                # loop's `invariant` line (the user's conjunct, whose value is `(G ? pf : 0)`) and the lines that restate it under `prior ==>`
                # (the obligation lines of item 9's form), whatever else the line holds (the quantifier check reads only its quantifiers)
                site: dict[str, set[str]] = {}
                for atom in method_atoms(src, d):
                    if atom.kind == "range" and atom.count is not None:
                        site.setdefault(atom.formal, set()).add(atom.count)
                call_site = call_row_site_counts(src, d, lineno, decls) if kind == "assert" else {}
                for ptr, counts in call_site.items():
                    site.setdefault(ptr, set()).update(counts)
                why = app_guard_quantifier_problem(code, code, pfs, site, kind in ("invariant", "requires") or bool(call_site), bool(call_site))
                out.verdicts[lineno] = (why is None, "" if why is None else f"{Q11}: {why}", False)
            elif USER_QUANT_RE.search(code):
                if kind not in ("requires", "ensures", "invariant", "assert"):
                    out.verdicts[lineno] = (False, f"{Q11}: a user quantifier stands in a `requires`, `ensures`, `invariant` or `assert`, not an `{kind}`", False)
                else:
                    if loop_scopes is None:
                        loop_scopes = loop_clause_scopes(src, d)
                    out.verdicts[lineno] = contract_line_verdict(kind, rest, loop_scopes.get(lineno, frozenset()))
    return out


def user_wildcard_row(code: str) -> bool:
    """Whether `code` is item 10's marked `wildcard` row (an unguarded `assert`)."""
    m = QUANT_STMT_RE.match(code)
    if m is None or m.group("kw") != "assert" or not FORALL_RE.match(m.group("rest").strip()):
        return False
    q = parse_quantifier(m.group("rest"))
    return q is not None and wildcard_row_problem(q) is None and "wildcard" in m.group("rest")


WEA_ASSIGN_RE = re.compile(rf"^\s*(?P<n>wea_[\w$']*)\s*:=\s*(?P<f>.+?)\s*$")
WEA_NAME_RE = re.compile(r"(?<![\w$'])wea_[\w$']*")
IF_NOT_RE = re.compile(r"^\s*if\s*\(\s*!\s*\((?P<x>.+)\)\s*\)\s*\{\s*$")
REF_LOCAL_RE = re.compile(rf"^\s*var\s+(?P<n>{IDENT})\s*:\s*Ref\s*$")
BOOL_LOCAL_RE = re.compile(rf"^\s*var\s+(?P<n>{IDENT})\s*:\s*Bool\s*$")
LEN_FACT_RE = re.compile(r"len\(((?:[^()]|\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\))+)\)==([0-9]+)")


def method_locals(src: Source, d: Decl, regex: re.Pattern[str]) -> set[str]:
    """The names of the locals of kind `regex` (`var x: Ref`, `var x: Bool`) of the method `d`."""
    out: set[str] = set()
    if d.has_body:
        for n in range(d.body_line, d.end_line + 1):
            if (m := regex.match(src.code[n - 1])) is not None:
                out.add(m.group("n"))
    return out


def method_all_len_facts(src: Source, d: Decl) -> dict[str, set[int]]:
    """`method_len_facts` over EVERY line of the method (its loop invariants hold the counts of a carrier's block: `len(member(P, j)) == N`)."""
    out = dict(method_len_facts(src, d))
    aliases: list[tuple[str, str]] = []
    for n in range(d.line, d.end_line + 1):
        line = norm_viper(src.code[n - 1])
        for b, k in LEN_FACT_RE.findall(line):
            out.setdefault(b, set()).add(int(k))
        # the pure conjunct of a ghost pointer, `invariant G ==> E == abp_<i>`: the ghost IS the loaded pointer E, so E's member counts are its own
        am = re.match(rf"^invariant.*==>\(*(?P<e>.+)==(?P<a>abp_[\w$']*)\)*$", line)
        if am is not None:
            aliases.append((am.group("e"), am.group("a")))
    for e, a in aliases:
        for b, counts in list(out.items()):
            if b.startswith(f"member({e},"):
                out.setdefault(f"member({a},{b[len(f'member({e},'):]}", set()).update(counts)
    return out


def wea_snapshots(src: Source, d: Decl) -> tuple[dict[str, tuple[str, int]], list[tuple[int, str]]]:
    """Decision 0064 item 15 (Part D, a written site's or an owner's array part in a loop): the `wea_<...>` Bool locals of `d` are assigned `true` and, once,
    `forall k :: { loc(B, k) } 0 <= k && k < N ==> loc(B, k).d_t` (the flags of the part's block B at the loop's entry): ({name: (B, N)}, problems as
    (line, text)).  A `wea_` local that is not a declared Bool, is assigned anything else, or has no or several flag assignments is a problem."""
    info: dict[str, tuple[str, int]] = {}
    problems: list[tuple[int, str]] = []
    if not d.has_body:
        return info, problems
    bools = method_locals(src, d, BOOL_LOCAL_RE)
    for n in range(d.body_line, d.end_line + 1):
        m = WEA_ASSIGN_RE.match(src.code[n - 1])
        if m is None:
            continue
        name, rhs = m.group("n"), m.group("f")
        if name not in bools:
            problems.append((n, f"`{name}` is assigned but is no declared `Bool` local"))
        elif rhs.strip() == "true":
            continue
        elif FORALL_RE.match(rhs):
            q = parse_block_row(rhs)
            fl = None if q is None else re.fullmatch(rf"loc\({re.escape(q['b'])},{re.escape(q['k'])}\)\.d_[\w$']+", q["cons"])
            if q is None or fl is None or q["lo"] != "0":
                problems.append((n, f"a `wea_` snapshot is `true` or `forall k: Int :: {{ loc(B, k) }} 0 <= k && k < N ==> loc(B, k).d_t` (the flags of one block part)"))
            elif name in info:
                problems.append((n, f"`{name}` is assigned a flag quantifier twice"))
            else:
                info[name] = (q["b"], int(q["hi"]))
        else:
            problems.append((n, f"a `wea_` snapshot is `true` or a quantifier over the flags of one block part, not `{rhs}`"))
    return info, problems


def bound_block_of(src: Source, d: Decl, local: str) -> str | None:
    """The block term B of a local assigned exactly once `loc(B, 0)` (the bound local of a part's rows), normalized, else None."""
    rights: list[str] = []
    for n in range(d.body_line, d.end_line + 1):
        for m in ASSIGNMENT_RE.finditer(src.code[n - 1]):
            if m.group("n") == local:
                rights.append(_statement_rhs(src.code[n - 1], m.end()))
    if len(rights) != 1:
        return None
    bm = re.fullmatch(r"loc\((?P<b>.+),\s*0\s*\)", rights[0].strip(), re.S)
    return None if bm is None else norm_viper(bm.group("b"))


def wea_tie_problem(guard: str | None, b: str, n: int, cons_is_flag: bool, info: dict[str, tuple[str, int]]) -> str | None:
    """The `wea_<...>` names in the guard of a flag row of block B (count N): at most one; it must be a snapshot of B's own flags with the same count, and the
    row's consequent the flag (a `wea` guards the flags kept, never another row)."""
    names = WEA_NAME_RE.findall(guard or "")
    if not names:
        return None
    if len(set(names)) != 1:
        return "a guard that names several `wea_` snapshots"
    if names[0] not in info:
        return f"`{names[0]}` is no flag snapshot of the method"
    if not cons_is_flag:
        return f"the row under the flag snapshot `{names[0]}` is not the flag"
    if info[names[0]] != (b, n):
        return f"the flag snapshot `{names[0]}` is of `{info[names[0]][0]}` with count {info[names[0]][1]}, the row's block is `{b}` with count {n}"
    return None


# A heap read inside a carrier row's block term (`member(loc(member(v_p, 1), 0).v_ptr_struct_0_S, 0)`): no loop invariant or row of the emitter has one.
CARRIER_HEAP_READ_RE = re.compile(r"\.v_ptr_")


def carrier_row_problem(kw: str, guard: str | None, q: dict[str, str], gbs: set[str], arrays: dict[str, int], roots: set[str],
                        lens: dict[str, set[int]], info: dict[str, tuple[str, int]]) -> str | None:
    """Decision 0064 item 15 (Part D): an `invariant` of a written site's or an owner's array part in a loop, `G ==> forall k :: { loc(member(X, j), k) } 0 <= k &&
    k < N ==> C`, X a variable (the site's pointer, the owner's variable, a ghost pointer `abp_...`): a row `block_row_problem` accepts at FULL permission
    (`acc(F.v_t)`, `acc(F.d_t)`, no amount), the flag, the type's range under the flag, over the block `member(X, j)` with the count N some `len(member(X, j)) ==
    N` of the method states; the guard reads the heap only by a canonical null test of a canonical load, and a `wea_` name in it is the flag snapshot of this
    very block."""
    if guard is not None and not _heap_free(guard) and not _guard_has_only_null_tests(guard):
        return "the guard of a carrier row reads the heap other than by a canonical null test of a canonical load"
    if CARRIER_HEAP_READ_RE.search(q["b"]):
        return ("the block of a carrier row (an invariant, a marked or an ending row, the values kept) is `member(X, j)` with X a variable: a block reached "
                "through a heap read stands in a contract clause only (`block_row_problem`), never in a loop's invariant or rows (decision 0064 item 15)")
    why = block_row_problem(kw, guard, q, gbs, arrays, roots, lens, frozenset())
    if why:
        return why
    cell = f"loc({q['b']},{q['k']})"
    return wea_tie_problem(guard, q["b"], int(q["hi"]), re.fullmatch(rf"{re.escape(cell)}\.d_[\w$']+", q["cons"]) is not None, info)


def enclosing_conditions(src: Source, d: Decl, lineno: int) -> list[str | None]:
    """The blocks that enclose line `lineno` of the method `d`, outermost first: the squashed condition `C` of an `if (C) {`, None for any other block (a loop body,
    an `else`).  Read from the lines' own braces (the emitter writes every `{` at a line's end and every `}` alone or as `} else {`)."""
    stack: list[str | None] = []
    for n in range(max(d.body_line, 1) + 1, lineno):
        code = src.code[n - 1].strip()
        if code.startswith("}"):
            if stack:
                stack.pop()
            if code.endswith("{"):
                stack.append(None)
        elif code.endswith("{") and not code.endswith("{ }"):
            im = re.match(r"^if\s*\((?P<c>.*)\)\s*\{$", code)
            stack.append(_sq(im.group("c")) if im is not None else None)
    return stack


def array_view_suffixes(src: Source, decls: list[Decl]) -> set[str]:
    """The element suffixes of the array views of the unit that `array_view_problem` accepts (`f_free__<n>` of the array family, `f_malloc__<n>` counted)."""
    declared = {"v": set(), "d": set()}
    for line in src.code:
        m = FIELD_ANY_RE.match(line)
        if m:
            declared[m.group("kind")].add(m.group("suffix"))
    out: set[str] = set()
    has_globals = any(e.kind == "method" and e.name == PROGRAM_START for e in decls)
    for d in decls:
        if d.kind != "method" or d.has_body or (vm := VIEW_NAME_RE.match(d.name)) is None or vm.group("routine") not in ("malloc", "free"):
            continue
        if array_view_candidate(src, d, vm.group("routine")) and array_view_problem(src, d, vm.group("routine"), declared, has_globals) is None:
            sm = re.search(r"\.v_(" + "|".join(ARRAY_VIEW_SUFFIXES) + r")\)", "".join(src.code[d.line - 1:d.end_line]).replace(" ", ""))
            if sm:
                out.add(sm.group(1))
    return out


def null_guarded_source(src: Source, d: Decl, x: str) -> str | None:
    """`E` when the local `x` is assigned exactly once, `x := E`, with `E` heap-free, under an `if (!(E == null))` (the lowering's binding of a `free`'s argument
    before the rows over its block: the argument is any pointer expression, `p`, `&p[1]`, a call's result), else None."""
    sites = [n for n in range(d.body_line, d.end_line + 1) for m in ASSIGNMENT_RE.finditer(src.code[n - 1]) if m.group("n") == x]
    if len(sites) != 1:
        return None
    am = re.match(rf"^\s*{re.escape(x)}\s*:=\s*(?P<e>.+?)\s*$", src.code[sites[0] - 1])
    if am is None or not _heap_free(am.group("e")):
        return None
    needed = [c for c in enclosing_conditions(src, d, sites[0]) if c is not None]
    if not needed or needed[-1] != _sq(f"!({am.group('e')} == null)"):
        return None
    return am.group("e")


def whole_block_row_x(q) -> str | None:
    """`x` when the quantifier `q` (`parse_range_quantifier_full`) runs over the whole block of the variable `x`, `0 <= k < len(block_of(x))` (record 0065 item 17's
    rows of a `free` of an array-allocated type), else None."""
    bm = BLOCK_BASE_RE.match(_squash(q[1]))
    if bm is None:
        return None
    x = bm.group(1)
    if _squash(_strip_wrap(q[4])) == "0" and _squash(_strip_wrap(q[5])) == f"len(block_of({x}))":
        return x
    return None


def whole_block_row_problem(src: Source, d: Decl, kw: str, guard: str | None, q, lineno: int, marked: bool, suffixes: set[str]) -> str | None:
    """Record 0065 item 17 (Part H1): the rows `free` of an array-allocated block asserts over the whole block, `0 <= k < len(block_of(x))`, where the local `x`
    is a call-row temporary the method assigns exactly once, `x := Y`, from the variable `Y` the `free` is given, under an `if (!(Y == null))` (a `free(NULL)` does
    nothing), and every row stands under that same test.  Exactly two shapes, both of one field suffix `T` of the array views of the unit
    (`ARRAY_VIEW_SUFFIXES`, `array_view_suffixes`): the MARKED row `if (!(Y == null)) { assert forall k: Int :: { loc(block_of(x), k) } 0 <= k && k < len(block_of(x))
    ==> acc(loc(block_of(x), k).v_T) }` (and `.d_T`; no amount: the whole of the permission), whose map entry carries `insufficient.permission`, and the pure row
    `assert !(Y == null) ==> (forall ... ==> (loc(block_of(x), k).d_T ==> (lo <= loc(block_of(x), k).v_T && loc(block_of(x), k).v_T <= hi)))` with `T`'s own range."""
    bm = BLOCK_BASE_RE.match(_squash(q[1]))
    if bm is None:
        return "the block of the row is not `block_of(x)` for a variable `x`"
    x = bm.group(1)
    if whole_block_row_x(q) is None:
        return (f"the range of a row over `block_of({x})`, a copy of a pointer variable, is `0 <= k < len(block_of({x}))`: a call's rows of an array-allocated block "
                "run over the whole block")
    if kw != "assert":
        return f"a row over the whole block `block_of({x})` is an `assert` (a call's row), never a `{kw}`"
    k, _b, extra, cons, _lo, _hi = q[:6]
    if len(q) > 6:
        return "a row over the whole block of an array-allocated type has no leaf receiver"
    if extra:
        return "an antecedent beyond the range `0 <= k < len(block_of(x))`"
    sites = [n for n in range(d.body_line, d.end_line + 1) for m in ASSIGNMENT_RE.finditer(src.code[n - 1]) if m.group("n") == x]
    if len(sites) != 1:
        return f"`{x}` is not a local assigned exactly once"
    am = re.match(rf"^\s*{re.escape(x)}\s*:=\s*(?P<e>.+?)\s*$", src.code[sites[0] - 1])
    if am is None or not _heap_free(am.group("e")):
        return f"`{x}` is not assigned a heap-free pointer expression (`{x} := E`): the rows over the whole block name the block of the pointer `free` is given"
    y = am.group("e")
    test = _sq(f"!({y} == null)")
    needed = [c for c in enclosing_conditions(src, d, sites[0]) if c is not None]
    if not needed or needed[-1] != test:
        return f"`{x} := {y}` does not stand under `if (!({y} == null))`: a `free(NULL)` does nothing, and no row may read the block of a null pointer"
    cell = f"loc(block_of({x}),{k})"
    acc = _row_acc(q)
    if marked:
        if guard is not None:
            return "a marked row over the whole block is not guarded by `g ==>` (the `if` that binds the local holds the test)"
        if acc is None or acc[1] is not None or re.fullmatch(rf"[vd]_(?:{'|'.join(ARRAY_VIEW_SUFFIXES)})", acc[0]) is None:
            return (f"a marked row over the whole block is `acc(loc(block_of({x}), k).v_T)` or `.d_T` with no amount and `T` one of "
                    f"{', '.join(ARRAY_VIEW_SUFFIXES)}")
        field = acc[0]
        if field[2:] not in suffixes:
            return f"the field `{field}` of a row over the whole block has no array view in the unit (a counted `malloc` or a `free` over `[0, len(block_of(p)))` of the suffix `{field[2:]}`)"
        if f"acc({cell}.{field})" != _squash(_strip_wrap(cons)):
            return f"the consequent of a marked row over the whole block is `acc(loc(block_of({x}), {k}).{field})` alone"
        return None  # the row stands under the `if` that binds `x`: `bound_row_guard_problem`, called by the marked-row rule
    if guard is None or _sq(guard) != test:
        return f"a pure row over the whole block is guarded by exactly `!({y} == null)`, the test `{x}` is bound under"
    cs = _squash(_strip_wrap(cons))
    tm = re.fullmatch(re.escape(cell) + r"\.d_(" + "|".join(ARRAY_VIEW_SUFFIXES) + r")==>(?P<r>.*)", cs)
    if tm is None:
        return f"the pure row over the whole block is `loc(block_of({x}), {k}).d_T ==> the range of T`"
    t = tm.group(1)
    if t not in suffixes:
        return f"the suffix `{t}` of a row over the whole block has no array view in the unit"
    lo_t, hi_t = VIEW_INT_RANGES[t]
    want = _squash(f"{lo_t} <= {cell}.v_{t} && {cell}.v_{t} <= {hi_t}")
    if _squash(norm_viper(tm.group("r"))) != norm_viper(want):
        return f"the range under the flag of a row over the whole block is `{lo_t} <= loc(block_of({x}), {k}).v_{t} && ... <= {hi_t}`, the range of `{t}`"
    return None


def bound_row_guard_problem(src: Source, d: Decl, local: str, lineno: int) -> str | None:
    """A marked row over the bound local `local` (a slot `local := loc(B, 0)` that the method assigns once) stands under the `if (G) {` that encloses that
    assignment, when the assignment stands under one: the local holds no block where G fails, so a row outside G reads a block nobody bound (decision 0064
    item 15, a carrier's entry and back-edge rows)."""
    sites = [n for n in range(d.body_line, d.end_line + 1) for m in ASSIGNMENT_RE.finditer(src.code[n - 1]) if m.group("n") == local]
    if len(sites) != 1:
        return None
    needed = [c for c in enclosing_conditions(src, d, sites[0]) if c is not None]
    if not needed:
        return None
    have = enclosing_conditions(src, d, lineno)
    if needed[-1] not in have:
        return f"the row over `{local}` stands outside the `if ({needed[-1]})` under which `{local}` is bound"
    return None


# ---------------------------------------------------------------------------
# Record 0065 item 19 (Part H1, step C): the loop place of a pointer local over the whole block
# ---------------------------------------------------------------------------
# A pointer local `B` (a variable) of an array-allocated element type, used by a loop, takes ONE place over `[0, len(block_of(B)))` of the block it holds at
# the loop's entry.  The method states, before the loop, two kinds of ghost locals (each assigned exactly ONCE, before the `while` of every loop that names it, and
# never inside the body of a loop that names it: the loop head would havoc it):
#   `tk_<tag>` (`Bool`): `tk := perm(loc(block_of(B), (-1)).tok) > none`, whether the function holds the block's token at the entry (a pointer into a local array,
#       a global or a range parameter holds none, and its place is off);
#   the amounts `kav_<tag>`, `kad_<tag>` (`Perm`): `K := perm(loc(block_of(B), 0).v_T)` (and `.d_T`), the permission the function holds on the FIRST slot.
# The loop's four conjunct kinds (ASSUMED at every iteration's start: a G rule) are, over `forall k: Int :: { loc(block_of(B), k) } 0 <= k && k < len(block_of(B)) ==>`
# and under the guard `GT && tk [&& D...] ==>`, with GT the very guard of the token invariant `GT ==> acc(loc(block_of(B), (-1)).tok, ...)` of the same loop and
# each D a disjointness term over `B` (`block_of(X) != block_of(B)`, `!(block_of(X) == block_of(B))`; only strengthening the guard):
#   `acc(loc(block_of(B), k).v_T, kav)` and `acc(loc(block_of(B), k).d_T, kad)` (permission at the entry amount, never `write`);
#   `kad > none && old[L](cell.d_T) ==> cell.d_T` (the flags kept); `kav > none && kad > none && cell.d_T ==> the range of T` (the range under the flag);
#   `kav > none && kav < write ==> cell.v_T == old[L](cell.v_T)` (the values kept where no write reaches);
# `L` the label of the loop (`label L` directly before its `while`), `T` an element suffix of an array view of the unit.  The entry rows and the back-edge rows
# (a MARKED `assert` of the first conjunct kind, R rows) stand under `if (G) {`, G exactly the guard of the loop's invariant of the same field and amount.
LOOP_AMOUNT_RE = re.compile(r"^perm\(loc\(block_of\((?P<b>" + IDENT + r")\),0\)\.(?P<f>[vd]_[A-Za-z]+)\)$")
LOOP_TOKEN_RE = re.compile(r"^perm\(loc\(block_of\((?P<b>" + IDENT + r")\),-1\)\.tok\)>none$")
LOOP_TK_NAME_RE = re.compile(r"^tk_[\w$']+$")
LOOP_DISJOINT_RE = re.compile(rf"^(?:block_of\((?P<a>{IDENT})\)!=block_of\((?P<b>{IDENT})\)|!\(block_of\((?P<c>{IDENT})\)==block_of\((?P<d>{IDENT})\)\))$")
# the disjointness conjunct of a place over an array-allocated block, null-safe on the other root (audit H1, issue 1; lower.cpp `loop_places`):
# `(O != null) ==> block_of(X) != block_of(B)`, O the other root (not the place's own variable B), one of the pair
LOOP_DISJOINT_NULLSAFE_RE = re.compile(rf"^\((?P<o>{IDENT})!=null\)==>\((?P<body>block_of\({IDENT}\)!=block_of\({IDENT}\))\)$")
LOOP_TOKEN_INVARIANT_RE = re.compile(r"^acc\(loc\(block_of\((?P<b>" + IDENT + r")\),-1\)\.tok,[\w$']+\)$")


@dataclasses.dataclass
class ViperLoop:
    head: int  # line of `while`
    label: str | None  # the `label L` on the line before it
    invariants: list[tuple[int, str]]  # (line, the text after `invariant`)
    open: int  # line of the `{` that opens the body
    close: int  # line of the `}` that closes it


def viper_loops(src: Source, d: Decl) -> list[ViperLoop]:
    """The `while` loops of the method `d` in the order of their heads, read by lines (the emitter writes the `while`, one `invariant` or `decreases` per line, a `{` of
    its own, and the closing `}` alone)."""
    out: list[ViperLoop] = []
    if not d.has_body:
        return out
    for n in range(d.body_line + 1, d.end_line + 1):
        code = src.code[n - 1].strip()
        if not re.match(r"^while\s*\(", code):
            continue
        invs: list[tuple[int, str]] = []
        m = n + 1
        while m <= d.end_line and re.match(r"^\s*(?:invariant|decreases)\b", src.code[m - 1]):
            im = INV_LINE_RE.match(src.code[m - 1])
            if im is not None:
                invs.append((m, im.group("rest")))
            m += 1
        if m > d.end_line or src.code[m - 1].strip() != "{":
            continue
        depth = 1
        close = m
        for j in range(m + 1, d.end_line + 1):
            c = src.code[j - 1].strip()
            if c.startswith("}"):
                depth -= 1
            if c.endswith("{") and not c.endswith("{ }"):
                depth += 1
            if depth == 0:
                close = j
                break
        lm = re.match(r"^label\s+([\w$']+)\s*$", src.code[n - 2].strip()) if n >= 2 else None
        out.append(ViperLoop(n, lm.group(1) if lm else None, invs, m, close))
    return out


def loop_place_ghosts(src: Source, d: Decl) -> dict[str, tuple[str, str, str | None, int]]:
    """{local: (`tk` | `amount`, B, field or None, line of its assignment)} of the locals of the method `d` that are assigned exactly ONCE, to exactly
    `perm(loc(block_of(B), (-1)).tok) > none` (`tk`) or `perm(loc(block_of(B), 0).v_T)` / `.d_T` (`amount`), B a variable."""
    sites: dict[str, list[tuple[int, str]]] = {}
    for n in range(d.body_line, d.end_line + 1):
        code = src.code[n - 1]
        for m in ASSIGNMENT_RE.finditer(code):
            sites.setdefault(m.group("n"), []).append((n, norm_viper(_statement_rhs(code, m.end()))))
        mt = re.match(rf"^\s*(?P<ts>{IDENT}(?:\s*,\s*{IDENT})+)\s*:=", code)  # a multi-target call assigns every target: a second site
        if mt is not None:
            for t in (x.strip() for x in mt.group("ts").split(",")):
                sites.setdefault(t, []).append((n, "<call>"))
    out: dict[str, tuple[str, str, str | None, int]] = {}
    for name, lst in sites.items():
        if len(lst) != 1:
            continue
        n, rhs = lst[0]
        if (m := LOOP_TOKEN_RE.match(rhs)) is not None and LOOP_TK_NAME_RE.match(name):
            out[name] = ("tk", m.group("b"), None, n)
        elif (m := LOOP_AMOUNT_RE.match(rhs)) is not None:
            out[name] = ("amount", m.group("b"), m.group("f"), n)
    return out


LOOP_PART_BOUND_RE = re.compile(rf"^loc\((?:member\()+(?P<root>{IDENT})(?:,[0-9]+\))+,[0-9]+\)$")


def loop_part_bounds(src: Source, d: Decl) -> dict[str, list[tuple[int, str | None]]]:
    """{local: [(line, root)]} of every assignment of a local of the method `d`: `root` is R when the assignment is exactly `loc(member(R, i), j)` (the bound
    snapshot of the first element of a structure's array part, R the structure pointer: a chain of members is the same), else None."""
    out: dict[str, list[tuple[int, str | None]]] = {}
    for n in range(d.body_line, d.end_line + 1):
        code = src.code[n - 1]
        for m in ASSIGNMENT_RE.finditer(code):
            pm = LOOP_PART_BOUND_RE.match(norm_viper(_statement_rhs(code, m.end())))
            out.setdefault(m.group("n"), []).append((n, pm.group("root") if pm is not None else None))
        mt = re.match(rf"^\s*(?P<ts>{IDENT}(?:\s*,\s*{IDENT})+)\s*:=", code)
        if mt is not None:
            for t in (x.strip() for x in mt.group("ts").split(",")):
                out.setdefault(t, []).append((n, None))
    return out


def loop_place_guard_problem(guard: str, b: str, loop: ViperLoop, loops: list[ViperLoop], ghosts: dict[str, tuple[str, str, str | None, int]],
                             bounds: dict[str, list[tuple[int, str | None]]] | None = None) -> str | None:
    """Why the guard of a loop place's invariant over the block of the variable `b` is not `GT && tk [&& D...]` (see the section's text), else None."""
    gt: list[str] | None = None
    for _n, rest in loop.invariants:
        parts = _split_top(rest.strip(), "==>")
        if len(parts) == 2 and (tm := LOOP_TOKEN_INVARIANT_RE.match(norm_viper(parts[1]))) is not None and tm.group("b") == b:
            try:
                gt = [_sq(x) for x in _flatten_and(parts[0])]
            except ValueError:
                return "the guard of a loop place is a plain `&&` chain"
            break
    if gt is None:
        return f"the loop of the place has no token invariant `G ==> acc(loc(block_of({b}), (-1)).tok, ...)` whose guard G the place's guard extends"
    try:
        have = [_sq(x) for x in _flatten_and(guard)]
    except ValueError:
        return "the guard of a loop place is a plain `&&` chain"
    if not gt or gt[0] != f"{b}!=null":
        return f"the token invariant's guard of `{b}` starts with `{b} != null`"
    if have[:len(gt)] != gt or len(have) <= len(gt):
        return (f"the guard of a loop place over the block of `{b}` is the token invariant's guard `{' && '.join(gt)}` followed by the token ghost `tk_...` "
                "and no other prefix")
    tk = have[len(gt)]
    info = ghosts.get(tk)
    if info is None or info[0] != "tk" or info[1] != b:
        return (f"`{tk}` is not a token ghost of `{b}`: a `Bool` local assigned exactly once, `{tk} := perm(loc(block_of({b}), (-1)).tok) > none`, "
                "whether the function holds the block's token at the loop's entry")
    for e in have[len(gt) + 1:]:
        nm = LOOP_DISJOINT_NULLSAFE_RE.match(e)
        dm = LOOP_DISJOINT_RE.match(nm.group("body") if nm is not None else e)
        if dm is not None and nm is not None and nm.group("o") != b and nm.group("o") not in (dm.group("a"), dm.group("b")):
            # the pairwise guard against the ARRAY PART of a structure: `(R != null) ==> block_of(X) != block_of(T)`, R the structure pointer (the root whose null test
            # guards the part's places) and T the part's bound, assigned from R (`T := loc(member(R, i), j)`) and from nothing else, before the loop
            other = dm.group("b") if dm.group("a") == b else dm.group("a")
            assigned = (bounds or {}).get(other, [])
            if dm.group("a") == b or dm.group("b") == b:
                if assigned and all(root == nm.group("o") and line < loop.head for line, root in assigned):
                    continue
        if dm is not None and nm is not None and any(root is not None for _l, root in (bounds or {}).get(nm.group("o"), [])):
            return f"the guard conjunct `{e}` tests `{nm.group('o')}`, the bound snapshot of a structure's part, for null: the test names the root of the part"
        if dm is not None and nm is not None and (nm.group("o") == b or nm.group("o") not in (dm.group("a"), dm.group("b"))):
            return f"the guard conjunct `{e}` tests `{nm.group('o')}` for null, which is neither the other root of `block_of(X) != block_of({b})` nor the root of the part whose bound is X"
        if dm is None or b not in (dm.group("a"), dm.group("b"), dm.group("c"), dm.group("d")):
            return f"the guard conjunct `{e}` after the token ghost is neither `block_of(X) != block_of({b})` nor its negated equality"
    if not _ghost_before_loops(info[3], tk, loop, loops):
        return (f"`{tk}` is assigned at or after the `while` of the loop that names it, or inside a loop whose invariant names it: the loop head would havoc it "
                "(record 0065 item 19)")
    return None


def _ghost_before_loops(line: int, name: str, loop: ViperLoop, loops: list[ViperLoop]) -> bool:
    """The ghost `name` assigned at `line` is assigned before `loop`'s `while`, and not inside the body of any loop whose invariants name it."""
    if line >= loop.head:
        return False
    word = re.compile(r"(?<![\w$'.])" + re.escape(name) + r"(?![\w$'])")
    for other in loops:
        if any(word.search(rest) for _n, rest in other.invariants) and other.open < line < other.close:
            return False
    return True


def _loop_of_invariant(loops: list[ViperLoop], lineno: int) -> ViperLoop | None:
    for lp in loops:
        if any(n == lineno for n, _r in lp.invariants):
            return lp
    return None


def loop_place_conjunct_problem(src: Source, d: Decl, guard: str | None, q, lineno: int, suffixes: set[str]) -> tuple[str | None, list[str]]:
    """Record 0065 item 19 (a G rule): the invariant `guard ==> forall k ... ` of a loop place over the whole block of a variable, one of the four conjunct kinds of the
    section's text.  (the reason or None, the labels its `old[...]` reads)."""
    bm = BLOCK_BASE_RE.match(_squash(q[1]))
    b = bm.group(1) if bm is not None else None
    if b is None or len(q) > 6:
        return "the quantifier is not over `0 <= k < len(block_of(B))` of a variable", []
    if whole_block_row_x(q) != b:
        return f"a conjunct of a loop place runs over exactly `0 <= k < len(block_of({b}))`, the whole block of `{b}`", []
    loops = viper_loops(src, d)
    loop = _loop_of_invariant(loops, lineno)
    if loop is None:
        return "an invariant line outside a loop", []
    if guard is None:
        return (f"a loop place's invariant over the whole block of `{b}` stands under the guard `({b} != null) && tk_...` (the function may hold no token of the block)"), []
    ghosts = loop_place_ghosts(src, d)
    why = loop_place_guard_problem(guard, b, loop, loops, ghosts, loop_part_bounds(src, d))
    if why:
        return why, []
    k, _blk, extra, cons = q[:4]
    cell = f"loc(block_of({b}),{k})"
    cs = _squash(_strip_wrap(cons))

    def amount(name: str, field: str) -> str | None:
        info = ghosts.get(name)
        if info is None or info[0] != "amount" or info[1] != b or info[2] != field:
            return (f"`{name}` is not the entry amount of `{field}` of the first slot: a `Perm` local assigned exactly once, `{name} := perm(loc(block_of({b}), 0).{field})`")
        if not _ghost_before_loops(info[3], name, loop, loops):
            return f"`{name}` is assigned at or after the `while` of the loop that names it (the entry amount is taken before the loop)"
        return None

    def suffix_ok(t: str) -> str | None:
        if t not in suffixes:
            return f"the field suffix `{t}` has no array view in the unit"
        return None

    acc = _row_acc(q)
    if not extra:
        if acc is not None:
            field, amt = acc
            if amt is None or re.fullmatch(IDENT, amt) is None:
                return (f"the permission conjunct of a loop place is at the entry amount `kav_...` or `kad_...` (record 0065 item 19), never the whole of the permission or an "
                        "expression"), []
            if re.fullmatch(r"[vd]_[A-Za-z]+", field) is None:
                return f"the field `{field}` of a loop place is `v_T` or `d_T`", []
            why = suffix_ok(field[2:]) or amount(amt, field)
            return why, []
        return "the invariant is none of the four conjunct kinds of a loop place", []
    if len(extra) in (1, 2) and (m := re.fullmatch(r"([\w$']+)>none", extra[0])) is not None and \
            (len(extra) == 1 or ((w := re.fullmatch(r"([\w$']+)<write", extra[1])) is not None and w.group(1) == m.group(1))):
        # the values kept: `kav > none ==> cell.v_T == old[L](cell.v_T)` (no write reaches the field) or `kav > none && kav < write ==> ...` (a write may reach it)
        vm = re.fullmatch(rf"{re.escape(cell)}\.v_([A-Za-z]+)==old\[([\w$']+)\]\({re.escape(cell)}\.v_\1\)", cs)
        if vm is None:
            return "the values kept of a loop place are `kav > none [&& kav < write] ==> cell.v_T == old[L](cell.v_T)`", []
        why = suffix_ok(vm.group(1)) or amount(m.group(1), f"v_{vm.group(1)}")
        if why:
            return why, []
        if vm.group(2) != loop.label:
            return f"`old[{vm.group(2)}]` names a label other than the loop's own (the `label` directly before its `while`)", []
        return None, [vm.group(2)]
    if len(extra) == 2 and (m := re.fullmatch(r"([\w$']+)>none", extra[0])) is not None and \
            (om := re.fullmatch(rf"old\[([\w$']+)\]\(({re.escape(cell)}\.d_([A-Za-z]+))\)", extra[1])) is not None:
        # the flags kept: `kad > none && old[L](cell.d_T) ==> cell.d_T`
        if cs != om.group(2):
            return "the flags kept of a loop place are `kad > none && old[L](cell.d_T) ==> cell.d_T`", []
        why = suffix_ok(om.group(3)) or amount(m.group(1), f"d_{om.group(3)}")
        if why:
            return why, []
        if om.group(1) != loop.label:
            return f"`old[{om.group(1)}]` names a label other than the loop's own (the `label` directly before its `while`)", []
        return None, [om.group(1)]
    if len(extra) == 3 and (m1 := re.fullmatch(r"([\w$']+)>none", extra[0])) is not None and (m2 := re.fullmatch(r"([\w$']+)>none", extra[1])) is not None \
            and (fm := re.fullmatch(rf"{re.escape(cell)}\.d_([A-Za-z]+)", extra[2])) is not None:
        # the range under the flag: `kav > none && kad > none && cell.d_T ==> lo <= cell.v_T && cell.v_T <= hi`
        t = fm.group(1)
        why = suffix_ok(t) or amount(m1.group(1), f"v_{t}") or amount(m2.group(1), f"d_{t}")
        if why:
            return why, []
        lo_t, hi_t = VIEW_INT_RANGES[t]
        want = _squash(f"{lo_t} <= {cell}.v_{t} && {cell}.v_{t} <= {hi_t}")
        if _squash(norm_viper(cons)) != norm_viper(want):
            return f"the range under the flag of a loop place is `{lo_t} <= {cell}.v_{t} && ... <= {hi_t}`, the range of `{t}`", []
        return None, []
    return "the invariant is none of the four conjunct kinds of a loop place", []


def loop_place_row_problem(src: Source, d: Decl, kw: str, guard: str | None, q, lineno: int, suffixes: set[str]) -> str | None:
    """Record 0065 item 19 (an R row): a marked row `assert forall k ... acc(loc(block_of(B), k).f, K)` over the whole block of a variable at an amount, the entry row of a loop
    place (before the `while`) or its back-edge row (in the body), under `if (G) {` with G exactly the guard of an invariant of that loop with the same field and amount."""
    bm = BLOCK_BASE_RE.match(_squash(q[1]))
    b = bm.group(1) if bm is not None else None
    acc = _row_acc(q)
    if b is None or acc is None or acc[1] is None:
        return "not a row of a loop place"
    if whole_block_row_x(q) != b:
        return f"a row of a loop place runs over exactly `0 <= k < len(block_of({b}))`, the whole block of `{b}`"
    if kw != "assert" or guard is not None or len(q) > 6 or q[2]:
        return "a row of a loop place is an unguarded `assert` with no antecedent beyond the range"
    field, amt = acc
    if re.fullmatch(r"[vd]_[A-Za-z]+", field) is None or field[2:] not in suffixes:
        return f"the field `{field}` of a loop place's row has no array view in the unit"
    info = loop_place_ghosts(src, d).get(amt)
    if info is None or info[0] != "amount" or info[1] != b or info[2] != field:
        return f"`{amt}` is not the entry amount of `{field}` of the first slot of `{b}` (`{amt} := perm(loc(block_of({b}), 0).{field})`, assigned once)"
    conds = enclosing_conditions(src, d, lineno)
    if not conds or conds[-1] is None:
        return "the row stands outside an `if (G) {` block: a loop place's rows stand under the guard of its invariants"
    loops = viper_loops(src, d)
    enclosing = [lp for lp in loops if lp.open < lineno < lp.close]
    following = [lp for lp in loops if lp.head > lineno]
    candidates = ([max(enclosing, key=lambda lp: lp.open)] if enclosing else []) + ([min(following, key=lambda lp: lp.head)] if following else [])
    for lp in candidates:
        for _n, rest in lp.invariants:
            g2, body2 = split_guard(rest)
            if g2 is None or body2 is None:
                continue
            q2 = parse_range_quantifier_full(body2)
            if q2 is None or len(q2) > 6 or q2[2] or whole_block_row_x(q2) != b or _row_acc(q2) != acc:
                continue
            if _sq(g2) == conds[-1]:
                return None
    return (f"no invariant of the loop that this row enters or ends has the guard `{conds[-1]}` over `{b}` with `acc(..., {field}, {amt})`: the rows of a loop place stand "
            "under exactly the guard of its invariants")


def _block_equality(conjunct: str) -> bool:
    """`block_of(A) == block_of(B)`, the test inside a place's disjointness term."""
    sides = _split_top(_strip_wrap(conjunct.strip()), "==")
    return len(sides) == 2 and all(_strip_wrap(x.strip()).startswith("block_of(") for x in sides)


def _na_conjunct(conjunct: str) -> bool:
    """Whether a conjunct of a written part's guard is one of the disjointness terms that `wblock_part_distinct` and the place tests write (decision 0064
    item 15, step B): `!(<guard> && <range test>)` with a `block_of(A) == block_of(B)` test inside it, `X ==> block_of(A) != block_of(B)` or a bare
    `block_of(A) != block_of(B)`; any other conjunct (a `!`-led null test included) is the atom's own guard."""
    c = _strip_wrap(conjunct.strip())
    if c.startswith("!"):
        try:
            return any(_block_equality(x) for x in _flatten_and(_strip_wrap(c[1:].strip())))
        except ValueError:
            return False
    sides = _split_top(c, "==>")
    last = _strip_wrap(sides[-1].strip())
    if len(sides) > 2:
        return False
    parts = _split_top(last, "!=")
    return len(parts) == 2 and all(_strip_wrap(x.strip()).startswith("block_of(") for x in parts)


def _row_block_guard(src: Source, lineno: int) -> str | None:
    """The condition C of the `if (C) {` block that holds line `lineno` and nothing but quantified `assert` rows (the entry and back-edge rows of a guarded
    atom: `if (g) { assert forall ... acc(F.v_t)  assert forall ... acc(F.d_t) }`), else None: a block with any other statement is a branch of the program."""
    def is_row(i: int) -> bool:
        return src.code[i - 1].strip().startswith("assert forall")
    top, bottom = lineno, lineno
    while top > 1 and is_row(top - 1):
        top -= 1
    while bottom < len(src.code) and is_row(bottom + 1):
        bottom += 1
    im = re.match(r"^if\s*\((?P<c>.*)\)\s*\{$", src.code[top - 2].strip()) if top >= 2 else None
    closes = bottom < len(src.code) and src.code[bottom].strip() == "}"
    return im.group("c") if im is not None and closes else None


def _guard_set(guard: str | None, skip_na: bool) -> frozenset[str] | None:
    """The normalized conjuncts of `guard` (the disjointness terms left out when `skip_na`), or None when the guard does not split into conjuncts."""
    if guard is None:
        return frozenset()
    try:
        parts = _flatten_and(guard)
    except ValueError:
        return None
    return frozenset(norm_viper(c) for c in parts if not (skip_na and _na_conjunct(c)))


def written_part_shape(q: dict[str, str]) -> tuple[str, ...] | None:
    """What a quantified row `q` (`parse_block_row`) over `member(X, j)` says of its slot F = `loc(B, k)`, as a key the rows and the invariants of a written part
    share: ("acc", f) for `acc(F.f)` with no amount, ("flag", t) for `F.d_t`, ("range", t, R) for the type's range R of `F.v_t` (alone, or under the flag
    in an invariant), else None."""
    cell = f"loc({q['b']},{q['k']})"
    cons = q["cons"]
    m = re.fullmatch(rf"acc\({re.escape(cell)}\.(?P<f>[vd]_[\w$']+)\)", cons)
    if m is not None:
        return ("acc", m.group("f"))
    m = re.fullmatch(rf"{re.escape(cell)}\.d_(?P<t>[\w$']+)", cons)
    if m is not None:
        return ("flag", m.group("t"))
    sides = _split_top(cons, "==>")
    if len(sides) == 2:
        am = re.fullmatch(rf"{re.escape(cell)}\.d_(?P<t>[\w$']+)", sides[0])
        if am is not None and _block_type_range(sides[1], cell, am.group("t")):
            return ("range", am.group("t"), sides[1])
    elif len(sides) == 1:
        rm = re.search(rf"{re.escape(cell)}\.v_(?P<t>{IDENT})", cons)
        if rm is not None and _block_type_range(cons, cell, rm.group("t")):
            return ("range", rm.group("t"), cons)
    return None


def written_part_partners(src: Source, d: Decl, gbs: set[str], arrays: dict[str, int], roots: set[str], lens: dict[str, set[int]],
                          info: dict[str, tuple[str, int]]) -> set[tuple[str, int, tuple[str, ...], frozenset[str]]]:
    """Decision 0064 item 15, step B (a written `owns(*p)` or `owns(p->a)` in a loop invariant): the loop invariants of method `d` over a member block, each
    one `carrier_row_problem` accepts, as (block, count, `written_part_shape`, the atom's own guard: the guard's conjuncts without the disjointness terms)."""
    out: set[tuple[str, int, tuple[str, ...], frozenset[str]]] = set()
    if not d.has_body:
        return out
    for n in range(d.body_line, d.end_line + 1):
        m = QUANT_STMT_RE.match(src.code[n - 1])
        if m is None or m.group("kw") != "invariant":
            continue
        guard, body = split_guard(m.group("rest"))
        cq = parse_block_row(body) if body is not None else None
        if cq is None or not cq["b"].startswith("member(") or carrier_row_problem("invariant", guard, cq, gbs, arrays, roots, lens, info) is not None:
            continue
        shape = written_part_shape(cq)
        own = _guard_set(guard, True)
        if shape is not None and own is not None:
            out.add((cq["b"], int(cq["hi"]), shape, own))
    return out


def written_part_kept(q: dict[str, str]) -> tuple[str, str] | None:
    """(the type t, the label) of a values-kept conjunct of a written part (decision 0064 item 15, step B): `F.v_t == old[L](F.v_t)` over one slot F = `loc(B, k)`
    of the block (the consequent of `parse_block_row`: no grouping parentheses survive, so the call of `old[L]` reads `old[L]F.v_t`), else None."""
    cell = re.escape(f"loc({q['b']},{q['k']})")
    m = re.fullmatch(rf"{cell}\.v_(?P<t>[\w$']+)==old\[(?P<l>[^\]]+)\]{cell}\.v_(?P=t)", q["cons"])
    return None if m is None else (m.group("t"), m.group("l"))


def written_part_kept_problem(guard: str | None, q: dict[str, str], kept: tuple[str, str], gbs: set[str], arrays: dict[str, int], roots: set[str],
                              lens: dict[str, set[int]], info: dict[str, tuple[str, int]],
                              partners: set[tuple[str, int, tuple[str, ...], frozenset[str]]]) -> str | None:
    """Decision 0064 item 15, step B: why the invariant `G ==> forall k :: { loc(member(X, j), k) } 0 <= k && k < N ==> F.v_t == old[L](F.v_t)` (the values of a
    written part kept) is not one, or None.  The block, the count and the guard are those of a row `carrier_row_problem` accepts (judged on the flag of the same
    slot, no flag snapshot in the guard), and the block, the count and the atom's own guard are those of an `acc` of that very field among the invariants of the
    method: the values a part keeps are the values of a part the loop holds."""
    flag = dict(q, cons=f"loc({q['b']},{q['k']}).d_{kept[0]}")
    if WEA_NAME_RE.search(guard or ""):
        return "a values-kept conjunct stands under no flag snapshot"
    why = carrier_row_problem("invariant", guard, flag, gbs, arrays, roots, lens, info)
    if why:
        return why
    own = _guard_set(guard, True)
    if own is None:
        return "a guard that is not a conjunction of conditions"
    if not any(p[0] == q["b"] and p[1] == int(q["hi"]) and p[2] == ("acc", f"v_{kept[0]}") and p[3] == own for p in partners):
        return (f"no loop invariant of the method holds `acc` of `v_{kept[0]}` over `{q['b']}` with count {q['hi']} under the same guard: the values a loop "
                "keeps are those of a part it holds")
    return None


def written_part_row_problem(src: Source, d: Decl, lineno: int, ending: bool, guard: str | None, q: dict[str, str], gbs: set[str], arrays: dict[str, int],
                             roots: set[str], lens: dict[str, set[int]], info: dict[str, tuple[str, int]],
                             partners: set[tuple[str, int, tuple[str, ...], frozenset[str]]]) -> str | None:
    """Decision 0064 item 15, step B: why the quantified `assert` row `q` over `member(X, j)` (line `lineno` of `d`; `ending`: the `if (!(G ==> forall ...)) {
    assert false }` row of the flags or the range, else a marked permission row) is no entry or back-edge row of a written `owns` part of a loop, or None.  The
    row is a row `carrier_row_problem` accepts at full permission (no amount, one field, the count a length fact of the method, a guard that reads the heap only
    by canonical null tests); a marked row is the `acc` row, an ending row the flag or the range; the block, the count, the field and the atom's own guard are
    those of a loop invariant of the same method (`written_part_partners`): the row stands under that guard, as the `if (G) {` block of nothing but the part's
    marked rows (a marked row) or as `G ==> ` (an ending row), and under no disjointness term (a row the part's invariant switches off is still checked)."""
    shape = written_part_shape(q)
    if shape is None:
        if re.fullmatch(rf"acc\(loc\({re.escape(q['b'])},{re.escape(q['k'])}\)\.[vd]_[\w$']+,.+\)", q["cons"]):
            return "the row of a written part has an amount: the part is held at full permission, with no amount term"
        return "the consequent is not `acc(F.f)`, the flag or the type's range of one slot of the part"
    if ending == (shape[0] == "acc"):
        return ("an ending row (`if (!(...)) { assert false }`) is the flag or the range, never an `acc`" if ending
                else "a marked row is an `acc` of one field, not the flag or the range (those are ending rows)")
    effective = guard
    if not ending:
        if guard is not None:
            return "a marked row stands under the `if (G) {` block of the part's rows, never as `G ==> forall`"
        effective = _row_block_guard(src, lineno)
    why = carrier_row_problem("assert", effective, q, gbs, arrays, roots, lens, info)
    if why:
        return why
    row_guard = _guard_set(effective, False)
    if row_guard is None:
        return "a guard that is not a conjunction of conditions"
    if any(_na_conjunct(c) for c in (_flatten_and(effective) if effective is not None else [])):
        return "the row stands under one of the part's disjointness terms: the part's invariant is switched off there, its entry and back-edge rows are not"
    matching = [p for p in partners if p[0] == q["b"] and p[1] == int(q["hi"]) and p[2] == shape]
    if not matching:
        return (f"no loop invariant of the method states `{shape[0]}` of `{q['b']}` with count {q['hi']} and the same field: a row of a written part has the "
                "invariant it carries")
    if all(p[3] != row_guard for p in matching):
        return (f"the row's guard {sorted(row_guard) if row_guard else 'none'} is not the atom's own guard of its invariant "
                f"({'; '.join(str(sorted(p[3])) for p in matching)})")
    return None


def lint_quantified_rows(src: Source, decls: list[Decl], entries: list[MapEntry] | None, add: Callable[[int, str], None],
                         map_name: str = "", user: QuantifiedLines | None = None, view_lines: set[int] | frozenset[int] = frozenset()) -> None:
    """Decision 0059 items 7, 8 and 12: where `forall` and `old[label]` may stand, the shape of a marked row, and the marks.  `view_lines`: the lines of
    the typed views that `lint_views` accepted (decision 0064 item 15: their quantified rows are pinned there, as `alloc_arr_<t>`'s are)."""
    skip: set[int] = set(pf_requires_problems(src, decls)) | set(view_lines)  # decision 0062 item 6: reported by `lint_pf_requires`
    for d in decls:
        if d.kind == "domain" or (d.kind == "method" and (d.name.startswith((ARR_ALLOC_PREFIX, ARR_ZERO_PREFIX)) or is_pinned_array_copy(src, d))):
            skip.update(range(d.line, d.end_line + 1))
        elif d.kind == "method" and (d.name == PROGRAM_START or (d.name.startswith(ALLOC_PREFIX) and STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):]))):
            skip.update(range(d.line, d.end_line + 1))  # trusted rows with their own rules (`array_global_group`, `struct_allocation_problem`)
    gb_names = {m.group("name") for l in src.code if (m := GB_DECL_RE.match(l))}
    array_counts = array_global_counts(src, decls)
    matrix_shapes = matrix_global_shapes(src, decls)
    sarr_shapes = sarr_global_shapes(src, decls)
    sarr_leaves = sarr_global_leaves(src, decls)
    sgplace_cache: dict[int, dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]] = {}

    def sgplaces_of(md: Decl) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
        if md.line not in sgplace_cache:
            sgplace_cache[md.line] = sarr_global_places(src, md, sarr_leaves)
        return sgplace_cache[md.line]

    mg_shapes = matrix_member_global_shapes(src, decls)
    struct_counts = struct_array_counts(src, decls)
    block_ctx: dict[int, tuple[set[str], dict[str, set[int]]]] = {}

    def block_ctx_of(md: Decl) -> tuple[set[str], dict[str, set[int]]]:
        if md.line not in block_ctx:
            block_ctx[md.line] = ({*_formal_names(src, md), *(n for n, _t in method_results(src, md))}, method_len_facts(src, md))
        return block_ctx[md.line]

    wf_ctx: dict[int, dict[tuple[str, str], set[str]]] = {}

    def wf_rows_of(md: Decl) -> dict[tuple[str, str], set[str]]:
        if md.line not in wf_ctx:
            wf_ctx[md.line] = wf_guarded_rows(src, md)
        return wf_ctx[md.line]

    bound_ctx: dict[int, dict[str, tuple[set[int], str]]] = {}
    offset_ctx: dict[int, tuple[list[dict], dict[str, set[tuple[str, str]]]]] = {}
    labels_before: dict[int, set[str]] = {}
    for d in decls:
        if d.kind != "method":
            continue
        seen: set[str] = set()
        for n in range(d.line, d.end_line + 1):
            labels_before[n] = set(seen)
            lm = re.match(r"^\s*label\s+([\w$']+)\s*$", src.code[n - 1])
            if lm:
                seen.add(lm.group(1))
    marked_lines: set[int] = set()
    wb_suffixes: list[set[str] | None] = [None]  # the element suffixes of the unit's array views, read on first use (`array_view_suffixes`)
    method_of: dict[int, Decl] = {}
    for d in decls:
        if d.kind == "method":
            for n in range(d.line, d.end_line + 1):
                method_of[n] = d
    formals_of: dict[int, frozenset[str]] = {}

    def perm_formals(lineno: int) -> frozenset[str]:
        d = method_of.get(lineno)
        if d is None:
            return frozenset()
        if d.line not in formals_of:
            formals_of[d.line] = frozenset(m.group("name") for f in method_formals(src, d) if (m := PERM_FORMAL_RE.match(f)))
        return formals_of[d.line]

    amounts_of_method: dict[int, dict[str, tuple[str, str]]] = {}

    def amounts_at(lineno: int) -> dict[str, tuple[str, str]]:
        d = method_of.get(lineno)
        if d is None:
            return {}
        if d.line not in amounts_of_method:
            amounts_of_method[d.line] = amount_snapshots(src, d)
        return amounts_of_method[d.line]

    wea_of_method: dict[int, tuple[dict[str, tuple[str, int]], list[tuple[int, str]]]] = {}

    def wea_info_at(lineno: int):
        d = method_of.get(lineno)
        if d is None:
            return {}, []
        if d.line not in wea_of_method:
            wea_of_method[d.line] = wea_snapshots(src, d)
        return wea_of_method[d.line]

    row_alloc_cache: dict[int, dict[str, tuple[int, str, list[int], str]]] = {}
    index_group_cache: dict[int, set[tuple[str, str, str, str]]] = {}

    agg_alloc_cache: dict[int, dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]] = {}

    def agg_allocs_of(md: Decl) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
        if md.line not in agg_alloc_cache:
            agg_alloc_cache[md.line] = agg_row_allocs(src, md, decls)
        return agg_alloc_cache[md.line]

    msplace_cache: dict[int, dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]] = {}
    mgplace_cache: dict[int, dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]] = {}
    mg_leaves = member_sarr_global_leaves(src, decls)

    def mgplaces_of(md: Decl) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
        if md.line not in mgplace_cache:
            mgplace_cache[md.line] = member_sarr_global_places(src, md, mg_leaves)
        return mgplace_cache[md.line]

    def msplaces_of(md: Decl) -> dict[str, tuple[int, str, dict[tuple[tuple[int, int], ...], str]]]:
        if md.line not in msplace_cache:
            msplace_cache[md.line] = member_sarr_places(src, md, decls)
        return msplace_cache[md.line]

    def row_allocs_of(md: Decl) -> dict[str, tuple[int, str, list[int], str]]:
        if md.line not in row_alloc_cache:
            row_alloc_cache[md.line] = row_allocs(src, md, decls)
        return row_alloc_cache[md.line]

    gplace_cache: dict[int, dict[str, tuple[int, str, list[int], str]]] = {}

    def gplaces_of(md: Decl) -> dict[str, tuple[int, str, list[int], str]]:
        if md.line not in gplace_cache:
            gplace_cache[md.line] = global_matrix_places(src, md, matrix_shapes, mg_shapes)
        return gplace_cache[md.line]

    mm_shapes = matrix_member_shapes(src, decls)
    mplace_cache: dict[int, dict[str, tuple[int, str, list[int], str]]] = {}

    def mplaces_of(md: Decl) -> dict[str, tuple[int, str, list[int], str]]:
        if md.line not in mplace_cache:
            mplace_cache[md.line] = member_matrix_places(src, md, mm_shapes)
        return mplace_cache[md.line]

    cn_cache: dict[int, list[str]] = {}

    def clause_norms_of(md: Decl) -> list[str]:
        if md.line not in cn_cache:
            cn_cache[md.line] = [norm_viper(t) for kw, _l, t in clause_texts(src, md) if kw in ("requires", "ensures")]
        return cn_cache[md.line]

    mpn_cache: dict[int, dict[str, str]] = {}

    def mplace_names_of(md: Decl) -> dict[str, str]:
        if md.line not in mpn_cache:
            mpn_cache[md.line] = matrix_place_names(src, md, decls, matrix_shapes, mm_shapes, mg_shapes)
        return mpn_cache[md.line]

    def index_groups_of(md: Decl) -> set[tuple[str, str, str, str]]:
        if md.line not in index_group_cache:
            index_group_cache[md.line] = index_groups(src, md)
        return index_group_cache[md.line]

    lp_ghosts: dict[int, dict[str, tuple[str, str, str | None, int]]] = {}

    def loop_place_bound(q, lineno: int) -> bool:
        """Whether the row `q` is over the block of a variable that a loop place of the method names (a token ghost `tk_...` or an entry amount of its first slot, `loop_place_ghosts`):
        the rows and conjuncts of such a variable's whole-block place are the loop place's rules, whatever their bounds (a wrong bound is refused there)."""
        md = method_of.get(lineno)
        bm = BLOCK_BASE_RE.match(_squash(q[1]))
        if md is None or bm is None:
            return False
        if md.line not in lp_ghosts:
            lp_ghosts[md.line] = loop_place_ghosts(src, md)
        return any(info[1] == bm.group(1) for info in lp_ghosts[md.line].values())

    carrier_ctx: dict[int, tuple[set[str], dict[str, set[int]]]] = {}
    wp_ctx: dict[int, tuple[set[str], dict[str, set[int]], dict[str, tuple[str, int]], set]] = {}

    def carrier_ctx_of(md: Decl) -> tuple[set[str], dict[str, set[int]]]:
        if md.line not in carrier_ctx:
            carrier_ctx[md.line] = ({*block_ctx_of(md)[0], *method_locals(src, md, REF_LOCAL_RE)}, method_all_len_facts(src, md))
        return carrier_ctx[md.line]

    if user is None:
        user = classify_quantified_lines(src, decls)
    for lineno, code in enumerate(src.code, start=1):
        has_q, has_old = FORALL_RE.search(code), OLD_LABEL_RE.search(code)
        verdict = user.verdicts.get(lineno)
        if verdict is not None and lineno not in skip:
            # decision 0061 item 11: a user quantifier, a marked `wildcard` row, a row or fact of an `f__wf` method
            ok_u, why_u, marked_u = verdict
            if marked_u and ok_u:
                marked_lines.add(lineno)
            if not ok_u:
                add(lineno, why_u)
            if has_old:
                add(lineno, "`old[label]` outside item 8's loop conjuncts of decision 0059 (the flags kept, the values kept)")
            continue
        if not (has_q or has_old) or lineno in skip:
            continue
        if (wm := WEA_ASSIGN_RE.match(code)) is not None and FORALL_RE.search(code):
            # a flag snapshot of a carrier (`wea_snapshots` reads and judges every such assignment)
            md_w = method_of.get(lineno)
            if md_w is not None and any(n == lineno for n, _w in wea_info_at(lineno)[1]):
                add(lineno, next(w for n, w in wea_info_at(lineno)[1] if n == lineno))
            elif md_w is None:
                add(lineno, "a `wea_` snapshot outside a method")
            continue
        code_stmt = code
        ending_row = False
        if (im := IF_NOT_RE.match(code)) is not None and FORALL_RE.search(code) and lineno in method_of:
            # the ENDING row of a carrier's flag or range conjunct, `if (!(G ==> (forall ...))) { assert false }` (decision 0038 item 4's shape for the
            # rows that end their path): judged as the `assert` of the same text, and its next line must be `assert false`
            code_stmt = "assert " + im.group("x")
            ending_row = True
            nxt = src.code[lineno] if lineno < len(src.code) else ""
            if nxt.strip() != "assert false":
                add(lineno, "the ending row of a carrier holds `assert false` on the next line (decision 0038 item 4)")
        m = QUANT_STMT_RE.match(code_stmt)
        kind = m.group("kw") if m else ""
        guard, body = split_guard(m.group("rest")) if m else (None, None)
        plain = bool(m and FORALL_RE.match(m.group("rest").strip()))  # no guard, no wrapping: the older rows' text
        starts_q = body is not None
        q = parse_range_quantifier_full(body) if starts_q else None
        if q is None and starts_q:
            q = parse_leaf_row(body)  # decision 0064 item 17: a row over a leaf of an array of structures (a seventh field, its receiver)
        leaf_row = q is not None and len(q) > 6
        old_labels: list[str] = []
        kept_row = False
        ok = False
        why = ""
        ir = parse_index_row(body) if (starts_q and m is not None and lineno in method_of) else None
        if ir is not None and len(ir.binders) < 2:
            # a one-binder row is the older rules', except a length fact with a count other than 1 in a group that has rows with a second bound variable (an array of rows):
            # the structure rows' count of 1 and their refusals stay as they were (decision 0064 item 17)
            ish = index_row_shape(ir)
            lens_count = int(ish[1].split(":")[1]) if ish is not None and ish[0] == "lens" else 1
            if lens_count == 1 or (kind, ir.x, ir.ranges[0][0], ir.ranges[0][1]) not in index_groups_of(method_of[lineno]):
                ir = None
        wp_row = parse_block_row(body) if (starts_q and q is None and kind == "assert" and m is not None and lineno in method_of) else None
        if wp_row is not None and wp_row["b"].startswith("member("):
            wmd = method_of[lineno]
            if wmd.line not in wp_ctx:
                wroots, wlens = carrier_ctx_of(wmd)
                wp_ctx[wmd.line] = (wroots, wlens, wea_info_at(lineno)[0],
                                    written_part_partners(src, wmd, gb_names, array_counts, wroots, wlens, wea_info_at(lineno)[0]))
            if not wp_ctx[wmd.line][3]:
                wp_row = None  # a method with no loop over a written part: the older rule's refusal stands
        flat_place: str | None = None
        if q is not None and lineno in method_of and re.fullmatch(r"len\(member\(.*\)\)==[0-9]+", _squash(q[3])) is None and (fb := BLOCK_BASE_RE.match(_squash(q[1]))) is not None:
            # audit finding 5 (round E2a): a row with ONE bound variable over the place of a matrix (a local matrix, a global's place, a matrix member's place) reads it flat
            flat_place = mplace_names_of(method_of[lineno]).get(fb.group(1))
        if flat_place is None and starts_q and kind in ("invariant", "assert", "exhale") and lineno in method_of and (gbm := matrix_block_named(body, matrix_shapes)) is not None:
            # audit round E2a (finding 5, the measurement of the block term itself): the rows of a loop, an `assert` and an `exhale` run over a PLACE of a matrix, never over its `GB_g()` term
            why = (f"a `{kind}` row over the block term of the global matrix `{gbm}` itself: over a matrix the rows of a loop or a marked row run over its place with a bound variable per "
                   "index step (decision 0064 items 9 and 17)")
            ok = False
        elif flat_place is not None:
            why = (f"a `{kind}` row with one bound variable over `{_squash(q[1])}`, {flat_place}, reads the matrix flat, a row's slot as a cell: over a matrix's place the only one-binder "
                   "row is the row-length fact, every other row has a bound variable per index step (decision 0064 items 6, 9 and 17)")
            ok = False
        elif ir is not None:
            # decision 0064 item 17 (Part E): a row over a leaf with a bound variable per index step
            imd = method_of[lineno]
            ir_in, ralloc = ir, row_allocs_of(imd).get(ir.x)
            agg = agg_allocs_of(imd).get(ir.x) if ralloc is None else None
            agg_why = None
            if agg is None and ralloc is None and ir.x in sgplaces_of(imd):
                # the place of a global array of structures with an array leaf (slice 3c-3): tied to the `program_start` group's own leaves, counts and fields; a global is never exited
                if kind == "exhale":
                    agg_why = f"an `exhale` row over `{ir.x}`, the place of a global: a global is never exited (decision 0064 item 9)"
                else:
                    agg_why, ir_in, ralloc = agg_place_problem(ir, sgplaces_of(imd)[ir.x])
                    if ir.ranges[0][0] != "0":
                        ralloc = None  # the pointer form (`offset_of(X) <= k < offset_of(X) + <count>`, a call's rows): the leaf is tied above, the first range is the pointer rules' (as a global matrix's place)
            elif agg is None and ralloc is None and ir.x in mgplaces_of(imd):
                # the place of a STRUCTURE GLOBAL's member array of structures with an array leaf (slice 3c-4: `X := loc(member(loc(GB_g(), 0), k), 0)`): tied to the `program_start` group's own leaves, counts and
                # fields (`member_sarr_global_leaves`, `agg_place_problem`); a global is never exited, the pointer form keeps the pointer rules'
                if kind == "exhale":
                    agg_why = f"an `exhale` row over `{ir.x}`, the place of a global: a global is never exited (decision 0064 item 9)"
                else:
                    agg_why, ir_in, ralloc = agg_place_problem(ir, mgplaces_of(imd)[ir.x])
                    if ir.ranges[0][0] != "0":
                        ralloc = None
            elif agg is None and ralloc is None and ir.x in msplaces_of(imd):
                # the place of a structure local's member array of structures with an array leaf (slice 3c-4: `X := loc(member(V, k), 0)`, V from `alloc_struct_...`): tied to the pinned allocation's own
                # leaves, counts and fields (`member_sarr_places`, `agg_place_problem`); the scope exit's `exhale` rows run over its N, the pointer form (`offset_of(X) <= k < ...`, a call's rows) keeps the pointer rules'
                agg_why, ir_in, ralloc = agg_place_problem(ir, msplaces_of(imd)[ir.x])
                if ir.ranges[0][0] != "0":
                    ralloc = None
            elif agg is not None:
                # a local array of structures with an array leaf: the row is tied to its pinned allocation's own leaves (`agg_place_problem`), the rest is the matrix rules'
                agg_why, ir_in, ralloc = agg_place_problem(ir, agg)
            why, ilabel = ((agg_why, "") if agg_why is not None else
                           index_row_problem(kind, guard, plain, ir_in, perm_formals(lineno), ralloc, gplaces_of(imd).get(ir.x), mplaces_of(imd).get(ir.x)))
            ok = not why
            if ok and kind == "assert" and (ish := index_row_shape(ir)) is not None and ish[0] == "acc":
                marked_lines.add(lineno)
                if (gw := bound_row_guard_problem(src, imd, ir.x, lineno)) is not None:
                    add(lineno, gw)
            if ok and ilabel:
                old_labels = [ilabel]
                kept_row = True
        elif wp_row is not None and wp_row["b"].startswith("member("):
            # decision 0064 item 15, step B: an entry or back-edge row of a written part (a quantified `assert` over `member(X, j)`)
            wroots, wlens, winfo, wpartners = wp_ctx[wmd.line]
            why = written_part_row_problem(src, wmd, lineno, ending_row, guard, wp_row, gb_names, array_counts, wroots, wlens, winfo, wpartners) or ""
            ok = not why
            if ok and not ending_row:
                marked_lines.add(lineno)
        elif starts_q and plain and kind in ("assert", "exhale") and (q is None or _row_acc(q) is not None):
            # decision 0059 item 7's marked row (an `acc` of one field) or the range `exhale`
            acc = _row_acc(q) if q is not None else None
            shaped = (q is not None and not q[2] and acc is not None and (acc[1] is None or _heap_free(acc[1]))
                      and (kind == "assert" or acc[1] is None))
            if shaped and kind == "assert":
                marked_lines.add(lineno)
                if lineno in method_of and (xg := BLOCK_BASE_RE.match(_squash(q[1]))) is not None \
                        and (gw := bound_row_guard_problem(src, method_of[lineno], xg.group(1), lineno)) is not None:
                    add(lineno, gw)
            if shaped and acc is not None and acc[1] is not None and acc[1] in amounts_at(lineno) and acc[1] not in perm_formals(lineno):
                # decision 0064 item 15 (Part D): the entry and back-edge rows of a heap array part at its snapshot amount: the amount is the
                # snapshot of the row's OWN first slot and field (`amount_snapshots`), over the range from that slot's offset
                x_own = _own_first_slot_range(q, amounts_at(lineno))
                if x_own is None or amounts_at(lineno)[acc[1]] != (x_own, acc[0]):
                    add(lineno, f"a marked range row at the amount `{acc[1]}`, a snapshot `perm(...)` of another place or another field than the first slot of the "
                                f"row's own range (decision 0064 item 15): the amount of `{acc[0]}` over `{_squash(q[1])}` is the one `perm(X.{acc[0]})` of that range's base X")
            if shaped and q is not None and lineno in method_of and acc is not None and acc[1] is not None and loop_place_bound(q, lineno):
                # record 0065 item 19 (Part H1, step C): the entry or back-edge row of a loop place over the whole block, at the entry amount
                if wb_suffixes[0] is None:
                    wb_suffixes[0] = array_view_suffixes(src, decls)
                why_l = loop_place_row_problem(src, method_of[lineno], kind, guard, q, lineno, wb_suffixes[0])
                if why_l:
                    add(lineno, f"a marked row over the whole block of a loop place (record 0065 item 19): {why_l}")
            elif shaped and q is not None and lineno in method_of and (whole_block_row_x(q) is not None or (
                    (xb := BLOCK_BASE_RE.match(_squash(q[1]))) is not None and null_guarded_source(src, method_of[lineno], xb.group(1)) is not None
                    and not _squash(_strip_wrap(q[4])).startswith(f"offset_of({xb.group(1)})"))):
                # (a row over a copy of a pointer whose range does not start at the pointer's own offset is read as a whole-block row: the older rows over a copy
                # `t := p` are the range atoms' call rows, `offset_of(t) + K <= k`; a lower limit of `0`, `1` or `-1` over a copy is this rule's)
                # record 0065 item 17 (Part H1): the marked rows of a `free` of an array-allocated block, over `0 <= k < len(block_of(x))`: tied to the bound pointer and the unit's views
                if wb_suffixes[0] is None:
                    wb_suffixes[0] = array_view_suffixes(src, decls)
                why_w = whole_block_row_problem(src, method_of[lineno], kind, guard, q, lineno, True, wb_suffixes[0])
                if why_w:
                    add(lineno, f"a marked row over the whole block of a pointer (record 0065 item 17): {why_w}")
            if not shaped:
                add(lineno, f"a quantified `{kind}` that is not a marked range row of decision 0059 item 7: "
                            f"`{kind} forall k: Int :: {{ loc(block_of(X), k) }} lo <= k && k < hi ==> acc(loc(block_of(X), k).f)` "
                            "with one field (an `assert` row may carry an amount) and X a variable, B, lo, hi and the amount reading no heap")
            ok = True  # reported above
        elif q is not None and kind == "invariant" and not leaf_row and lineno in method_of and loop_place_bound(q, lineno):
            # record 0065 item 19 (Part H1, step C): a conjunct of a loop place over the whole block of a pointer local (`loop_place_conjunct_problem`)
            if wb_suffixes[0] is None:
                wb_suffixes[0] = array_view_suffixes(src, decls)
            why, old_labels = loop_place_conjunct_problem(src, method_of[lineno], guard, q, lineno, wb_suffixes[0])
            ok = not why
            if not ok:
                old_labels = []
        elif q is not None and kind == "invariant":
            c = _loop_conjunct(q, perm_formals(lineno), amounts_at(lineno), guard is not None)
            ok = c is not None and (guard is None or not GUARD_BAD_RE.search(guard))
            if not ok:
                add(lineno, "a quantified loop `invariant` that is not one of decision 0059 item 8's four conjuncts "
                            "(permission over the range with no amount or the method's own `Perm` formal, the flags kept, the type's "
                            "range, the values kept), alone or under a guard `g ==> `")
                ok = True  # reported above
                old_labels = []
            else:
                old_labels = c[1]
        elif q is not None and not leaf_row and kind == "assert" and m is not None and lineno in method_of and whole_block_row_x(q) is not None:
            # record 0065 item 17 (Part H1): the pure row of a `free` of an array-allocated block, the type's range under the flag over `0 <= k < len(block_of(x))`
            if wb_suffixes[0] is None:
                wb_suffixes[0] = array_view_suffixes(src, decls)
            why = whole_block_row_problem(src, method_of[lineno], kind, guard, q, lineno, False, wb_suffixes[0]) or ""
            ok = not why
        elif leaf_row and not (kind in ("requires", "ensures", "assert") and m is not None and lineno in method_of):
            # a leaf row other than a marked row, a range `exhale` or a loop conjunct, outside a method's clauses and a method's pure rows
            why = "a row over a leaf of an array of structures is a marked `assert`, a range `exhale` or a loop conjunct here"
        elif q is not None and kind in ("requires", "ensures", "assert") and m is not None and lineno in method_of:
            # decision 0060 item 16: a range atom's quantifiers in a method's clauses and its pure rows; decision 0064 items 7 and 17: the same rows per
            # leaf path of the element (the receiver, a chain of member steps below the slot, is the trigger and the cell) and the length facts
            md0 = method_of[lineno]
            if md0.line not in bound_ctx:
                bound_ctx[md0.line] = bound_locals(src, md0, decls, gb_names, array_counts, struct_counts)
            why = range_atom_row_problem(kind, guard, q, perm_formals(lineno), bound_ctx[md0.line].get) or ""
            if not why and kind in ("requires", "ensures"):
                if md0.line not in offset_ctx:
                    offset_ctx[md0.line] = _offset_row_facts(src, md0)
                why = offset_row_problem(offset_ctx[md0.line], kind, lineno) or ""
            if not why and WEA_NAME_RE.search(guard or ""):
                # decision 0064 item 15 (Part D): the ending row under a flag snapshot `wea_<...>`: the bound local's block and the count are the snapshot's own
                xw = BLOCK_BASE_RE.match(_squash(q[1])).group(1)
                nw = re.fullmatch(rf"offset_of\({re.escape(xw)}\)\+([0-9]+)", _sq(q[5]))
                flag_w = re.fullmatch(rf"loc\({re.escape(_squash(q[1]))},{re.escape(q[0])}\)\.d_[\w$']+", _squash(q[3])) is not None
                why = wea_tie_problem(guard, bound_block_of(src, md0, xw) or "", int(nw.group(1)) if nw else -1, flag_w, wea_info_at(lineno)[0]) or ""
            if why and leaf_row:
                why = "a row over a leaf of an array of structures: " + why
            ok = not why
        elif q is None and not starts_q and kind == "assert" and m is not None and (wsa := wf_store_assert_problem(m.group("rest"))) is not None:
            # the check of a pointer value a body stores: its well-formedness row under the liveness guard (decision 0043 item 8, 0064 item 3)
            why = wsa
            ok = not why
        elif q is None and not starts_q and kind in ("requires", "ensures", "assert") and m is not None and lineno in method_of \
                and (swf := struct_wf_member_array_row(m.group("rest"))) is not None:
            # decision 0064 items 3 and 17: the well-formedness row of a pointer to a structure with an array member of structures
            why = swf
            ok = not why
        elif q is None and not starts_q and kind == "assert" and m is not None and lineno in method_of \
                and (swp := struct_wf_prior_problem(m.group("rest"))) is not None:
            # the same row as a conjunct of the prior of an `f__wf` method's obligation
            why = swp
            ok = not why
        elif q is None and not starts_q and kind in ("requires", "ensures") and m is not None and lineno in method_of \
                and (bcl := block_clause_problem(kind, m.group("rest"), gb_names, array_counts, *block_ctx_of(method_of[lineno]), perm_formals(lineno), wf_rows_of(method_of[lineno]))) is not None:
            # decision 0064 item 15: an `owns_block` site's whole block part as one conjunction, its array leaves' quantified conjuncts rows over a member block
            why = bcl
            ok = not why
        elif q is None and starts_q and kind == "invariant" and m is not None and lineno in method_of \
                and (mfi := matrix_member_block_flat_problem(body, clause_norms_of(method_of[lineno]), _matrix_pair_ok)) is not None:
            # audit round E2a (advisor): a loop's one-binder row over a matrix member's block term of a pointer, the clause set stating the matrix's row-length fact
            why = mfi
            ok = False
        elif q is None and starts_q and kind == "invariant" and m is not None and lineno in method_of \
                and (cq := parse_block_row(body)) is not None:
            # decision 0064 item 15 (Part D): a carrier's rows over `member(X, j)` in a loop's invariants (`carrier_row_problem`)
            cmd = method_of[lineno]
            roots_c, lens_c = carrier_ctx_of(cmd)
            kept_w = written_part_kept(cq) if cq["b"].startswith("member(") else None
            if kept_w is None:
                why = carrier_row_problem(kind, guard, cq, gb_names, array_counts, roots_c, lens_c, wea_info_at(lineno)[0]) or ""
            else:
                # decision 0064 item 15, step B: the values of a written part kept (`F.v_t == old[L](F.v_t)`)
                if cmd.line not in wp_ctx:
                    wp_ctx[cmd.line] = (roots_c, lens_c, wea_info_at(lineno)[0],
                                        written_part_partners(src, cmd, gb_names, array_counts, roots_c, lens_c, wea_info_at(lineno)[0]))
                why = written_part_kept_problem(guard, cq, kept_w, gb_names, array_counts, roots_c, lens_c, wea_info_at(lineno)[0], wp_ctx[cmd.line][3]) or ""
                if not why:
                    old_labels = [kept_w[1]]
                    kept_row = True
            ok = not why
        elif q is None and starts_q and kind in ("requires", "ensures") and m is not None and lineno in method_of \
                and (mfl := matrix_member_block_flat_problem(body, clause_norms_of(method_of[lineno]), _matrix_pair_ok)) is not None:
            why = mfl
            ok = False
        elif q is None and starts_q and kind in ("requires", "ensures") and m is not None and lineno in method_of \
                and (msr := member_sarr_row_problem(kind, guard, body, block_ctx_of(method_of[lineno])[0], gb_names, clause_norms_of(method_of[lineno]), perm_formals(lineno))) is not None:
            # (BEFORE the matrix member's rule: an array leaf at member 0 of the element, `struct W { int a[4]; int n; }`, has the text of a matrix member's rows; the table decides, a row whose (K, a) the allocation does not state falls through) decision 0064 items 3, 9 and 17 (Part E slice 3c-4): a row over an ARRAY LEAF of scalars of the elements of a member array of structures of a pointed-to or global structure
            why = msr
            ok = not why
        elif q is None and starts_q and kind in ("requires", "ensures") and m is not None and lineno in method_of \
                and (mmr := member_matrix_row_problem(kind, guard, body, block_ctx_of(method_of[lineno])[0], gb_names, clause_norms_of(method_of[lineno]), perm_formals(lineno))) is not None:
            # decision 0064 items 3, 9 and 17 (Part E slice 3b-2, 3b-3): a row over a matrix MEMBER of a pointed-to or global structure (`member_matrix_row_problem`)
            why = mmr
            ok = not why
        elif q is None and starts_q and kind in ("requires", "ensures") and m is not None and lineno in method_of \
                and (gsr := gb_sarr_row_problem(kind, guard, body, sarr_shapes, perm_formals(lineno))) is not None:
            # decision 0064 items 9 and 17 (Part E slice 3c-3): a row over an ARRAY LEAF of the elements of a global array of structures, two bound variables (`gb_sarr_row_problem`)
            why = gsr
            ok = not why
        elif q is None and starts_q and kind in ("requires", "ensures") and m is not None and lineno in method_of \
                and (gmr := gb_matrix_row_problem(kind, guard, body, matrix_shapes, perm_formals(lineno))) is not None:
            # decision 0064 items 9 and 17 (Part E slice 3a): a row over a GLOBAL matrix's block term, the cell with two bound variables (or the length facts of its rows)
            why = gmr
            ok = not why
        elif q is None and starts_q and kind in ("requires", "ensures") and m is not None and lineno in method_of \
                and (bq := parse_block_row(body) or parse_block_leaf_row(body)) is not None:
            # decision 0063 item 15: a row over a block TERM in a line that has no Viper local (a method's contract)
            md = method_of[lineno]
            if md.line not in block_ctx:
                block_ctx[md.line] = ({*_formal_names(src, md), *(n for n, _t in method_results(src, md))}, method_len_facts(src, md))
            roots, lens = block_ctx[md.line]
            why = block_row_problem(kind, guard, bq, gb_names, array_counts, roots, lens, perm_formals(lineno)) or ""
            ok = not why
        if not ok:
            if has_q:
                add(lineno, "`forall` outside the shapes of decision 0059: the `alloc_arr_<t>` and `zero_arr_<t>` contracts, "
                            "a marked range row (`assert`), the range `exhale` and item 8's loop conjuncts (and `domain Block`'s axioms) "
                            "and decision 0060 item 16's range-atom rows (the quantifiers of a method's `requires` and `ensures` and "
                            "their pure `assert` rows)" + (f": {why}" if why else ""))
        if has_old:
            found = re.findall(r"(?<![\w$'])old\s*\[\s*([^\]]*?)\s*\]", code)
            if not (ok and (q is not None or kept_row) and kind == "invariant" and old_labels and len(found) == len(old_labels)):
                add(lineno, "`old[label]` outside item 8's loop conjuncts of decision 0059 (the flags kept, the values kept)")
            else:
                for lab in found:
                    if lab not in labels_before.get(lineno, set()):
                        add(lineno, f"`old[{lab}]` names a label that no earlier `label {lab}` of the method defines (decision 0059 item 8)")
    if entries is None:
        return
    mname = map_name
    for e in entries:
        if not e.expected_reason:
            if e.vpr_line in marked_lines:
                add(e.vpr_line, f"a marked range row (decision 0059 item 7) whose map entry (`{mname}:{e.map_line}`) has no "
                                f"expected reason: it must be `{MAP_MARKED_ID}[insufficient.permission]`, or the driver treats "
                                "its `insufficient.permission` as an internal error")
            continue
        if e.vpr_line > len(src.code) or not marked_row_shape(src.code[e.vpr_line - 1]):
            add(e.vpr_line, f"the map entry `{mname}:{e.map_line}` carries the expected reason `{e.expected_reason}` but its line is "
                            "not an `assert` of decision 0059 item 7's shape (`assert forall k: Int :: { loc(B, k) } lo <= k && "
                            "k < hi ==> acc(loc(B, k).f)`, one field, B, lo, hi and the amount reading no heap)")


# ---------------------------------------------------------------------------
# Pure functions (decision 0062 item 12)
# ---------------------------------------------------------------------------

PF_FORBIDDEN_RE = re.compile(r"(?<![\w$'.])(?:acc|perm|old|forperm|inhale|assume)(?![\w$'])")
HVA_APP_START_RE = re.compile(r"(?<![\w$'.])hva_[\w$']*\s*\(")
FUNCTION_SIGNATURE_RE = re.compile(r"^\s*(?P<params>.*?)\)\s*:\s*(?P<ret>Int|Bool|Ref|Perm)\b", re.S)


def pf_signature(src: Source, d: Decl) -> tuple[tuple[tuple[str, str], ...], str]:
    """((formal, type) ..., result type) of the function `d`, from its header; ("", ...) parts are empty when it does not parse."""
    text = method_header_text(src, d)
    start = text.find("(", text.find(d.name) + len(d.name))
    if start < 0:
        return (), ""
    params: list[tuple[str, str]] = []
    for part in parenthesized_list(text, start):
        m = re.match(rf"^\s*({IDENT})\s*:\s*([A-Za-z]+)\s*$", part)
        if m is None:
            return (), ""
        params.append((m.group(1), m.group(2)))
    after = text[start:]
    depth, end = 0, -1
    for i, ch in enumerate(after):
        depth += (ch == "(") - (ch == ")")
        if depth == 0:
            end = i
            break
    rm = re.match(r"\s*:\s*([A-Za-z]+)", after[end + 1:]) if end >= 0 else None
    return tuple(params), rm.group(1) if rm else ""


def _memory_free_conjuncts(text: str) -> list[str]:
    """The conjuncts of the clause `text` that read no memory (no heap read, permission, quantifier or application of a `pure` function)."""
    try:
        parts = _flatten_and(text)
    except ValueError:
        parts = [text.strip()]
    return [p for p in parts if _heap_free(p) and not FORALL_RE.search(p) and not PF_ANY_RE.search(p)]


PF_RESULT_TAG_RE = re.compile(r"//\s*cerastes:result\s+(-?[0-9]+)\s+(-?[0-9]+)\s*$")


def _pf_atom(text: str, params: dict[str, str]) -> tuple[str, str, str] | None:
    """(pointer parameter, count, field) of an `acc(loc(block_of(p), k).v_<t>, wildcard)` range line of a `pf_` function, else None."""
    if not WILDCARD_RE.search(text):
        return None
    q = parse_range_quantifier_full(text)
    if q is None or q[2]:
        return None
    k, b, _extra, cons, lo, hi = q
    m = BLOCK_BASE_RE.match(_squash(b))
    if m is None:
        return None
    x = m.group(1)
    acc = _range_acc(cons, k, b)
    high = _squash(_strip_wrap(hi))
    n = high[len(f"offset_of({x})+"):] if high.startswith(f"offset_of({x})+") else ""
    if params.get(x) != "Ref" or acc is None or not acc[0].startswith("v_") or acc[1] is None or acc[1].strip() != "wildcard" \
            or _squash(_strip_wrap(lo)) != f"offset_of({x})" or not n:
        return None
    return (x, n, acc[0])


def pf_infos(src: Source, decls: list[Decl]) -> dict[str, PfInfo]:
    """The `pf_` functions of the file with their signatures, the memory-free conjuncts of their `requires` and `ensures`, their user quantifiers and
    range atoms, and the result tag of the signature line."""
    out: dict[str, PfInfo] = {}
    for d in decls:
        if d.kind != "function" or PFG_NAME_RE.match(d.name) is None:
            continue
        params, ret = pf_signature(src, d)
        requires: list[str] = []
        ensures: list[str] = []
        quantified: list[str] = []
        atoms: list[tuple[str, str, str]] = []
        cells: list[tuple[str, str]] = []
        opaque = False
        for kw, _line, text in clause_texts(src, d):
            if kw == "requires":
                requires += _memory_free_conjuncts(text)
                opaque = opaque or PF_ANY_RE.search(text) is not None
                try:
                    parts = _flatten_and(text)
                except ValueError:
                    parts = [text.strip()]
                for part in parts:
                    if USER_QUANT_RE.search(part):
                        quantified.append(part.strip())
                    else:
                        atom = _pf_atom(part, dict(params))
                        if atom is not None:
                            atoms.append(atom)
                        cell = re.fullmatch(rf"acc\(({IDENT})\.(v_[\w$']+),wildcard\)", norm_viper(part))
                        if cell is not None and dict(params).get(cell.group(1)) == "Ref":
                            cells.append((cell.group(1), cell.group(2)))
            elif kw == "ensures":
                ensures += _memory_free_conjuncts(text)
        tag = None
        m = PF_RESULT_TAG_RE.search(src.comments[d.line - 1]) if d.line - 1 < len(src.comments) else None
        if m is not None:
            tag = (int(m.group(1)), int(m.group(2)))
        out[d.name] = PfInfo(d.name, params, ret, tuple(requires), tuple(ensures), opaque, tuple(quantified), tuple(atoms), tag, tuple(cells))
    return out


def decreases_line_set(src: Source) -> set[int]:
    """Every line of a `decreases` clause (its keyword line and the lines that continue it, as `decreases_measures` reads it)."""
    out: set[int] = set()
    for lineno, code in enumerate(src.code, start=1):
        if not DECREASES_LINE_RE.match(code):
            continue
        out.add(lineno)
        for k, more in enumerate(src.code[lineno:], start=lineno + 1):
            if more.strip() and CLAUSE_END_RE.match(more):
                break
            out.add(k)
    return out


def _pf_applications(text: str) -> list[tuple[str, int, int]]:
    """(callee, start, end) of every application of a `pf_` name in `text` (end: just after the closing parenthesis)."""
    out = []
    for m in PF_ANY_RE.finditer(text):
        end = _group_end(text, m.end() - 1)
        out.append((m.group("name"), m.start(), end + 1 if end >= 0 else len(text)))
    return out


def _pf_body_text(src: Source, d: Decl) -> list[tuple[int, str]]:
    """(line, text) of the body of the function `d`; on the line of the opening brace, what follows it."""
    out = []
    for n in range(d.body_line, d.end_line + 1):
        code = src.code[n - 1]
        if n == d.body_line:
            code = code.split("{", 1)[1] if "{" in code else code
        out.append((n, code))
    return out


PRELUDE_SIMPLE = frozenset({"c_pow2", "c_shr", "c_div", "c_rem", "c_udiv", "c_urem"})


def prelude_function_name(name: str) -> bool:
    """A name the prelude emits (src/viper/prelude.cpp): the powers of two, the shift, the divisions and remainders, the bitwise functions and the
    `^` constant-mask functions."""
    return name in PRELUDE_SIMPLE or BIT_FUNCTION_RE.match(name) is not None or xor_mask_function_ok(name)


def lint_inert_functions(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0062 item 12 (the owner's H', question 273): a top-level `function` that is neither a prelude function nor `pf_<name>__<id>` applies
    only prelude functions, so it can neither recurse nor reach a `pf_` function (the cycle rules and the `decreases` lines are those of `pf_`
    functions alone)."""
    functions = {d.name for d in decls if d.kind == "function"}
    for d in decls:
        if d.kind != "function" or prelude_function_name(d.name) or PF_NAME_RE.match(d.name):
            continue
        for n in range(d.line, d.end_line + 1):
            code = src.code[n - 1]
            for m in re.finditer(r"(?<![\w$'.])([A-Za-z_$][\w$']*)\s*\(", code):
                name = m.group(1)
                if name == d.name and code[:m.start()].rstrip().endswith("function"):
                    continue
                if name in functions and not prelude_function_name(name):
                    add(n, f"`function {d.name}` is neither a prelude function nor `pf_<name>__<id>`, so it applies only prelude functions: "
                           f"it applies `{name}` (decision 0062 item 12)")


def lint_pf_wf_methods(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0062 item 9 (S3): every `pf_<name>__<id>` function has its definition-check method `pf_<name>__<id>__wf` (a function whose `__wf` is
    missing is a function whose body and contract no row checked, and facts (i) and (ii) about its applications rest on those rows)."""
    methods = {d.name for d in decls if d.kind == "method"}
    for d in decls:
        if d.kind == "function" and PFG_NAME_RE.match(d.name) and d.name + "__wf" not in methods:
            add(d.line, f"`function {d.name}` has no definition-check method `{d.name}__wf`: its body and contract would be checked by no row "
                        "(decision 0062 item 9)")


def lint_pf_result_tags(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0062 item 12 (S2): the `// cerastes:result <lo> <hi>` tag of a `pf_` signature line is a standard C integer range (fact (i)'s range is
    compared with it)."""
    for d in decls:
        if d.kind == "function" and PFG_NAME_RE.match(d.name):
            m = PF_RESULT_TAG_RE.search(src.comments[d.line - 1]) if d.line - 1 < len(src.comments) else None
            if m is not None and (int(m.group(1)), int(m.group(2))) not in VIEW_STANDARD_RANGES:
                add(d.line, f"`function {d.name}`: the result tag `{m.group(1)} {m.group(2)}` is no standard C integer range (decision 0062 item 12)")


def lint_prelude_closure(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0062 item 12 (N9): a prelude function applies only prelude functions, and the application graph of the prelude functions has no cycle
    (H' rests on it: a `pf_` function that applies a prelude function reaches no `pf_` function through it and no recursion that the `decreases`
    lines would miss)."""
    functions = {d.name for d in decls if d.kind == "function"}
    prelude = {d.name for d in decls if d.kind == "function" and prelude_function_name(d.name)}
    edges: dict[str, set[str]] = {n: set() for n in prelude}
    for d in decls:
        if d.name not in prelude or d.kind != "function":
            continue
        for n in range(d.line, d.end_line + 1):
            code = src.code[n - 1]
            for m in re.finditer(r"(?<![\w$'.])([A-Za-z_$][\w$']*)\s*\(", code):
                name = m.group(1)
                if name == d.name and code[:m.start()].rstrip().endswith("function"):
                    continue
                if name in functions:
                    if name not in prelude:
                        add(n, f"the prelude `function {d.name}` applies `{name}`, which is no prelude function (decision 0062 item 12)")
                    else:
                        edges[d.name].add(name)
    state: dict[str, int] = {}

    def visit(node: str) -> bool:
        state[node] = 1
        for nxt in sorted(edges[node]):
            if state.get(nxt) == 1 or (nxt not in state and visit(nxt)):
                return True
        state[node] = 2
        return False

    for d in decls:
        if d.kind == "function" and d.name in prelude and d.name not in state and visit(d.name):
            add(d.line, f"the prelude functions apply each other in a cycle through `{d.name}` (decision 0062 item 12: the prelude has no recursion)")
            break


def lint_prelude_decreases(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0062 item 12: lowering prints an empty `decreases` line on every prelude function of a program that holds a `pf_` function, and only
    there (Silicon's termination check of a `pf_` function that applies a prelude function would otherwise fail, S46 (a)); in any other program an
    empty `decreases` on a prelude function is refused.  (A prelude function's measure is refused by the position-map rule: it has no entry.)"""
    if any(d.kind == "function" and PFG_NAME_RE.match(d.name) for d in decls):
        return
    measures = decreases_measures(src)
    for d in decls:
        if d.kind == "function" and prelude_function_name(d.name):
            for kw, line, _text in clause_texts(src, d):
                if kw == "decreases" and measures.get(line) == "":
                    add(line, f"`function {d.name}`: an empty `decreases` on a prelude function only stands in a program that holds a `pf_` function or a `pg_` function "
                              "(decision 0062 item 12, record 0069 item 12)")


def pf_requires_problems(src: Source, decls: list[Decl]) -> dict[int, tuple[str | None, bool]]:
    """Decision 0062 item 6, form Min (S46 (a), `tests/viper-smoke/memory/s46_a_min.vpr`): line -> (why not, whether it is an admitted `acc(..., wildcard)`
    line) for each `requires` line of a `pf_` function that holds no user quantifier (`forall q<j>`: item 11's, read by `classify_quantified_lines`).
    The lines, one conjunct each (`push_clauses` splits them): a parameter's type range (an integer's bounds, a pointer's well-formedness
    `p == null || WF`); a value clause (no memory, permission, quantifier or flag; it may apply another `pure` function); for a range atom on a
    pointer parameter `p` with count `n` the pure lines `p != null`, the well-formedness of `p`, `0 <= n`, `offset_of(p) + n <= len(block_of(p))` (the
    combined line is read too), then `forall k: Int :: { loc(block_of(p), k) } offset_of(p) <= k && k < offset_of(p) + n ==> acc(loc(block_of(p), k).v_<t>,
    wildcard)`, then the element range (the type's bounds of `loc(block_of(p), k).v_<t>`, none for `bool`: a `bool` element has no such line, so it is
    not required); for a cell atom the same of one slot (`offset_of(p) < len(block_of(p))`, `acc(p.v_<t>, wildcard)`, the bounds of `p.v_<t>`).  No
    `d_<t>` line, no `lv` line, no flag line (form Full is not admitted), and `wildcard` stands only in the `acc` line."""
    out: dict[int, tuple[str | None, bool]] = {}
    for d in decls:
        if d.kind != "function" or PFG_NAME_RE.match(d.name) is None or not d.has_body:
            continue
        params = dict(pf_signature(src, d)[0])
        refs = [n for n, t in params.items() if t == "Ref"]
        notnull: set[str] = set()
        wf: set[str] = set()
        nonneg: set[str] = set()
        bound: set[tuple[str, str]] = set()
        cell_bound: set[str] = set()
        acc_rows: dict[tuple[str, str, str], int] = {}  # (pointer, count or "", field) -> its line
        elements: set[tuple[str, str, str]] = set()  # the atoms whose element-range line was read
        for kw, line, text in clause_texts(src, d):
            if kw != "requires" or USER_QUANT_RE.search(text):
                continue
            if d.name.startswith("pg_") and PG_INSTANCE_RE.match(f"requires {text.strip()}") is not None:
                out[line] = (None, True)  # a getter's instance line `acc(P(x), wildcard)`: `lint_getters` reads it (shape, predicate, formal)
                continue
            flat = norm_viper(text)
            why: str | None = None
            wild = False
            if re.search(r"(?<![\w$'])(?:lvloc|lv)(?![\w$'])|\.\s*d_|(?<![\w$'])d_", text):
                why = "a flag or a liveness line (`d_<t>`, `lv`) is no line of form Min: every flag and the liveness are rows at the application"
            elif WILDCARD_RE.search(text):
                q = parse_range_quantifier_full(text)
                cell = re.fullmatch(rf"acc\(({IDENT})\.(v_[\w$']+),wildcard\)", flat)
                if cell and params.get(cell.group(1)) == "Ref":
                    x = cell.group(1)
                    acc_rows[(x, "", cell.group(2))] = line
                    if not (x in notnull and x in wf and x in cell_bound):
                        why = f"the cell atom of `{x}` needs its pure lines first: `{x} != null`, the well-formedness of `{x}` and `offset_of({x}) < len(block_of({x}))`"
                    wild = why is None
                elif q is not None and not q[2]:
                    k, b, _extra, cons, lo, hi = q
                    x = BLOCK_BASE_RE.match(_squash(b)).group(1)
                    acc = _range_acc(cons, k, b)
                    high = _squash(_strip_wrap(hi))
                    n = high[len(f"offset_of({x})+"):] if high.startswith(f"offset_of({x})+") else ""
                    if x not in refs or acc is None or not acc[0].startswith("v_") or acc[1] is None or acc[1].strip() != "wildcard" \
                            or _squash(_strip_wrap(lo)) != f"offset_of({x})" or not n:
                        why = ("`wildcard` stands only in `forall k: Int :: { loc(block_of(p), k) } offset_of(p) <= k && k < offset_of(p) + n ==> "
                               "acc(loc(block_of(p), k).v_<t>, wildcard)` of a pointer parameter `p`")
                    else:
                        acc_rows[(x, n, acc[0])] = line
                        if not (x in notnull and x in wf and norm_viper(n) in nonneg and (x, norm_viper(n)) in bound):
                            why = (f"the range atom of `{x}` needs its pure lines first: `{x} != null`, the well-formedness of `{x}`, `0 <= n` and "
                                   f"`offset_of({x}) + n <= len(block_of({x}))`")
                        wild = why is None
                else:
                    why = "`wildcard` stands only in the `acc` line of an atom's `forall` or cell (form Min)"
            elif FORALL_RE.search(text):
                q = parse_range_quantifier_full(text)
                if q is None or q[2]:
                    why = "a quantified `requires` of a `pure` function is the range atom's `acc` or element-range line, or item 11's user quantifier"
                else:
                    k, b, _extra, cons, lo, hi = q
                    x = BLOCK_BASE_RE.match(_squash(b)).group(1)
                    high = _squash(_strip_wrap(hi))
                    n = high[len(f"offset_of({x})+"):] if high.startswith(f"offset_of({x})+") else ""
                    cell = f"loc({_squash(b)},{k})"
                    fields = [f for (px, pn, f) in acc_rows if px == x and pn == n]
                    m = re.search(re.escape(cell) + r"\.v_(" + IDENT + ")", _squash(cons))
                    if x not in refs or not n or _squash(_strip_wrap(lo)) != f"offset_of({x})" or m is None:
                        why = ("the element-range line of a range atom: `forall k: Int :: { loc(block_of(p), k) } offset_of(p) <= k && k < offset_of(p) + n "
                               "==> <the type's bounds of loc(block_of(p), k).v_<t>>`")
                    elif f"v_{m.group(1)}" not in fields:
                        why = f"the element range of `{x}`'s `v_{m.group(1)}` comes after its `acc(..., wildcard)` line (form Min)"
                    elif not _std_type_range(_strip_wrap(cons), cell, m.group(1)):
                        why = f"the consequent is not the type's range of `v_{m.group(1)}`"
                    else:
                        elements.add((x, n, f"v_{m.group(1)}"))
            elif (cell_read := next((x for x in refs if re.search(rf"(?<![\w$'.]){re.escape(x)}\.v_", flat)), None)) is not None \
                    and not PF_FORBIDDEN_RE.search(text) and "acc(" not in flat:
                # the element range of a cell atom: the type's bounds of `p.v_<t>`, after the atom's `acc(p.v_<t>, wildcard)`
                t = re.search(rf"{re.escape(cell_read)}\.v_({IDENT})", flat).group(1)
                if not _std_type_range(text.strip(), cell_read, t):
                    why = f"the consequent is not the type's range of `{cell_read}.v_{t}`"
                elif (cell_read, "", f"v_{t}") not in acc_rows:
                    why = f"the element range of `{cell_read}.v_{t}` comes after its `acc({cell_read}.v_{t}, wildcard)` line (form Min)"
                else:
                    elements.add((cell_read, "", f"v_{t}"))
            elif HEAP_READ_NO_APPLICATION_RE.search(text) or PF_FORBIDDEN_RE.search(text) or "acc(" in flat:
                why = ("a `requires` of a `pure` function is a value clause (no heap read, permission, `old`), a type range or an atom's line "
                       "(`owns`, `live`, guards over atoms and markers are not read, M4.5f1)")
            else:
                # a plain line: it may be a pure line of an atom (collected for the `acc` lines after it) or a cell atom's element range
                for pn in refs:
                    if flat == f"{pn}!=null":
                        notnull.add(pn)
                    elif flat == norm_viper(_view_wf(pn)):
                        wf.add(pn)
                    elif (m := re.fullmatch(rf"offset_of\({re.escape(pn)}\)\+(.+)<=len\(block_of\({re.escape(pn)}\)\)", flat)):
                        bound.add((pn, m.group(1)))
                    elif flat in (f"offset_of({pn})<len(block_of({pn}))", f"offset_of({pn})+1<=len(block_of({pn}))"):
                        cell_bound.add(pn)
                    elif (m := re.fullmatch(rf"{re.escape(pn)}!=null&&{re.escape(pn)}==loc\(block_of\({re.escape(pn)}\),offset_of\({re.escape(pn)}\)\)&&"
                                            rf"0<=offset_of\({re.escape(pn)}\)&&offset_of\({re.escape(pn)}\)<=len\(block_of\({re.escape(pn)}\)\)&&"
                                            rf"0<=(.+)&&offset_of\({re.escape(pn)}\)\+\1<=len\(block_of\({re.escape(pn)}\)\)", flat)):
                        notnull.add(pn)
                        wf.add(pn)
                        nonneg.add(m.group(1))
                        bound.add((pn, m.group(1)))
                m = re.fullmatch(r"0<=(.+)", flat)
                if m:
                    nonneg.add(m.group(1))
            out[line] = (why, wild)
        for key, line in acc_rows.items():
            if key not in elements and key[2] != "v_bool" and out.get(line, (None, False))[0] is None:
                out[line] = (f"the atom of `{key[0]}` needs its element-range line (the type's bounds of its `{key[2]}`) after its `acc(..., wildcard)` line (form Min)", False)
    return out


def lint_pf_requires(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> dict[int, tuple[str | None, bool]]:
    """Report `pf_requires_problems`; returns them for the rules that exempt those lines (`wildcard`, the older quantifier rules)."""
    verdicts = pf_requires_problems(src, decls)
    for line, (why, _wild) in sorted(verdicts.items()):
        if why is not None:
            add(line, f"`requires` of a `pure` function (decision 0062 item 6, form Min): {why}")
    return verdicts


def lint_pure_functions(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0062 item 12: a `pf_<name>__<id>` function is bodied, with exactly one `decreases` line (a measure, or empty for a function that does
    not apply itself; `_` and `*` are refused by the termination rules for every function); its `ensures` lines hold no `acc`, `perm`, `old`,
    `inhale` or `assume`, nor its body; every application of the function itself in its body begins a line (the position map is keyed by line); a
    function that applies itself has a measure; the only cycle is such a self-application of the body (no mutual recursion, no cycle through a
    `requires`, an `ensures` or a `decreases`).  A name that starts `pf_` is a `pf_<name>__<id>`."""
    pfs = {d.name: d for d in decls if d.kind == "function" and PF_NAME_RE.match(d.name)}
    for d in decls:
        if d.kind == "function" and d.name.startswith("pf_") and d.name not in pfs:
            add(d.line, f"`function {d.name}`: a function whose name starts `pf_` is a `pf_<name>__<id>` (decision 0062 item 12)")
    measures = decreases_measures(src)
    body_edges: dict[str, set[str]] = {}
    contract_edges: dict[str, set[str]] = {}
    for name, d in pfs.items():
        what = f"`function {name}` (decision 0062 item 12)"
        clauses = clause_texts(src, d)
        decreases = [c for c in clauses if c[0] == "decreases"]
        if len(decreases) != 1:
            add(d.line, f"{what}: exactly one `decreases` line, a measure or empty (Silicon checks the termination of a function only where one is "
                        f"present), found {len(decreases)}")
        for kw, line, text in clauses:
            if kw == "ensures" and PF_FORBIDDEN_RE.search(text):
                add(line, f"{what}: an `ensures` of a `pure` function reads no permission: no `acc`, `perm`, `old`, `forperm`, `inhale` or `assume`")
        body_edges[name], contract_edges[name] = set(), set()
        for kw, line, text in clauses:
            contract_edges[name] |= {a for a, _s, _e in _pf_applications(text)}
        if not d.has_body:
            continue
        for n, code in _pf_body_text(src, d):
            if PF_FORBIDDEN_RE.search(code):
                add(n, f"{what}: the body of a `pure` function holds no `acc`, `perm`, `old`, `forperm`, `inhale` or `assume`")
            apps = _pf_applications(code)
            body_edges[name] |= {a for a, _s, _e in apps}
            own = [(s, e) for a, s, e in apps if a == name]
            if own and (len(own) > 1 or code[:own[0][0]].replace("(", "").strip()):
                add(n, f"{what}: an application of `{name}` in its own body begins a line of its own (the position map is keyed by line: "
                       "each such application has its own `termination.failed` entry)")
        if name in body_edges[name]:
            if decreases and measures.get(decreases[0][1], "") in ("", "_"):
                add(decreases[0][1], f"{what}: it applies itself, so its `decreases` has a measure (an empty one would not check its termination)")
    # the graph of applications: the only cycle is a function applying itself in its own body
    nodes = list(pfs)
    edges = {n: {a for a in body_edges.get(n, set()) | contract_edges.get(n, set()) if a in pfs} for n in nodes}
    index: dict[str, int] = {}
    low: dict[str, int] = {}
    stack: list[str] = []
    on: set[str] = set()
    components: list[list[str]] = []
    counter = [0]

    def connect(v: str) -> None:
        index[v] = low[v] = counter[0]
        counter[0] += 1
        stack.append(v)
        on.add(v)
        for w in sorted(edges[v]):
            if w not in index:
                connect(w)
                low[v] = min(low[v], low[w])
            elif w in on:
                low[v] = min(low[v], index[w])
        if low[v] == index[v]:
            comp = []
            while True:
                w = stack.pop()
                on.discard(w)
                comp.append(w)
                if w == v:
                    break
            components.append(comp)

    for n in nodes:
        if n not in index:
            connect(n)
    for comp in components:
        if len(comp) > 1:
            for n in sorted(comp):
                add(pfs[n].line, f"`function {n}` (decision 0062 item 12): it is part of a cycle of `pure` functions ({', '.join(sorted(comp))}): "
                                 "the only cycle is a function applying itself in its own body")
        elif comp[0] in contract_edges[comp[0]]:
            add(pfs[comp[0]].line, f"`function {comp[0]}` (decision 0062 item 12): it applies itself in a `requires`, an `ensures` or a `decreases`: "
                                   "the only cycle is a function applying itself in its own body")


def lint_pf_applications(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0062 item 12: an application of a `pf_` function stands in a `pf_` function (never in its `decreases`), in a method's `requires`,
    `ensures`, `invariant` or `assert` (on the line of its keyword) and never in a `__wf` method, a prelude or other function, or a `decreases`;
    its callee is a `pf_` function of the file."""
    funcs = {d.name for d in decls if d.kind == "function"}
    decreases_lines = decreases_line_set(src)
    owner_of: dict[int, Decl] = {}
    for d in decls:
        for n in range(d.line, d.end_line + 1):
            owner_of[n] = d
    for lineno, code in enumerate(src.code, start=1):
        for m in PF_ANY_RE.finditer(code):
            name = m.group("name")
            if code[:m.start()].rstrip().endswith(("function", "method")):
                continue  # the declaration of the function itself, or of the `__wf` method of one (`pf_<name>__<id>__wf`)
            owner = owner_of.get(lineno)
            where = f"an application of `{name}` (decision 0062 item 12)"
            if PF_NAME_RE.match(name) is None or name not in funcs:
                add(lineno, f"{where}: the callee is a `pf_<name>__<id>` function of this file")
            if owner is None or owner.kind not in ("method", "function"):
                add(lineno, f"{where}: stands in a `pf_` function or a method's clause")
            elif lineno in decreases_lines:
                add(lineno, f"{where}: stands in no `decreases` (a measure calls nothing)")
            elif owner.kind == "function":
                if PF_NAME_RE.match(owner.name) is None:
                    add(lineno, f"{where}: stands in a `pf_` function, not in `function {owner.name}`")
            elif owner.name.endswith("__wf"):
                add(lineno, f"{where}: stands in no `__wf` method (variant M's method applies the ghost functions `hva_<method>__<callee>_<pre|post>`)")
            elif not re.match(r"^\s*(?:requires|ensures|invariant|assert)\b", code):
                add(lineno, f"{where}: stands in a method's `requires`, `ensures`, `invariant` or `assert`, on the line of its keyword")


def _split_args(text: str) -> list[str]:
    return [a.strip() for a in _split_commas(text)]


def _hva_applications(text: str) -> list[tuple[str, list[str], str]]:
    """(name, arguments, text) of every application of an `hva_` ghost function in `text`."""
    out = []
    for m in HVA_APP_START_RE.finditer(text):
        end = _group_end(text, m.end() - 1)
        if end < 0:
            out.append((m.group().rstrip("( \t"), [], text[m.start():]))
            continue
        name = m.group().rstrip("( \t")
        out.append((name, _split_args(text[m.end():end]), text[m.start():end + 1]))
    return out


def _substitute(text: str, mapping: dict[str, str]) -> str:
    if not mapping:
        return text
    pattern = re.compile(r"(?<![\w$'.])(" + "|".join(map(re.escape, sorted(mapping, key=len, reverse=True))) + r")(?![\w$'])")
    return pattern.sub(lambda m: mapping[m.group(1)], text)


def _conjunct_set(text: str) -> list[str]:
    try:
        parts = _flatten_and(text)
    except ValueError:
        parts = [text.strip()]
    return sorted(norm_viper(p) for p in parts)


def _callee_quantifier(qtext: str, info: PfInfo, args_raw: list[str], ctx: WfContext, state: str) -> str | None:
    """The user quantifier `qtext` of a `pf_` callee's `requires` as fact (ii)'s guard V holds it: the callee's quantified clause at the arguments over the
    `hvq_<method>__<formal>_<state>` ghost of the method's pointer formal that the argument of the pointer parameter `p` is.  The callee's own text reads
    an element as `(site membership ? loc(block_of(p), q<j>).v_<t> : 0)` (its contract form, the membership being `p`'s atom's interval, which the
    quantifier's antecedent makes true) or as `loc(block_of(p), q<j>).v_<t>`; both become the ghost; the trigger too; the other parameters become the
    arguments; normalized.  None when an argument it reads through is no formal of the method with such a ghost, or a membership is not the callee's
    own atom's interval."""
    amap = {pname: _strip_wrap(a.strip()) for (pname, _t), a in zip(info.params, args_raw)}
    counts = {pname: cnt for pname, cnt, _field in info.atoms}
    failed = False

    def ghost(pointer: str) -> str:
        nonlocal failed
        arg = amap.get(pointer, "")
        name = f"hvq_{ctx.method}__{arg}_{state}"
        if re.fullmatch(IDENT, arg) is None or arg not in ctx.formals or name not in ctx.ghosts:
            failed = True
        return name

    def site(m: re.Match) -> str:
        nonlocal failed
        if counts.get(m.group(1)) != norm_viper(m.group(3)):
            failed = True
        return f"{ghost(m.group(1))}({m.group(2)})"

    text = norm_viper(qtext)
    text = re.sub(rf"block_of\(loc\(block_of\(({IDENT})\),(q[0-9]+)\)\)==block_of\(\1\)&&offset_of\(\1\)<=offset_of\(loc\(block_of\(\1\),\2\)\)"
                  rf"&&offset_of\(loc\(block_of\(\1\),\2\)\)<offset_of\(\1\)\+([^?]+?)\?loc\(block_of\(\1\),\2\)\.v_[\w$']+:0", site, text)
    text = re.sub(rf"loc\(block_of\(({IDENT})\),(q[0-9]+)\)\.v_[\w$']+", lambda m: f"{ghost(m.group(1))}({m.group(2)})", text)
    text = re.sub(rf"\{{loc\(block_of\(({IDENT})\),(q[0-9]+)\)\}}", lambda m: f"{{{ghost(m.group(1))}({m.group(2)})}}", text)
    if failed:
        return None
    return norm_viper(_substitute(text, {pname: f"({a})" for pname, a in amap.items()}))


def hva_fact_problem(rest: str, ctx: WfContext) -> str | None:
    """Why the `requires` of an `f__wf` method that holds an application ghost `hva_<method>__<callee>_<pre|post>` is none of decision 0062 item 8's
    facts, or None: (i) the type range of an application (an integer type's bounds, unguarded); (ii) the callee's `ensures` at the arguments, under
    exactly the callee's `requires` that read no memory at those arguments (no guard when it has none); (iii) the keep fact
    `G ==> post(args) == pre(args)` under the guards of a `reads_range` atom of the method and its `ensures` partner and the interval inclusion."""
    text = rest.strip()
    parts = _split_top(text, "==>")
    if len(parts) > 2:
        return "a fact has at most one guard `G ==> `"
    guard = parts[0].strip() if len(parts) == 2 else None
    body = _strip_wrap(text[len(parts[0]) + len("==>"):]) if len(parts) == 2 else _strip_wrap(text)
    quant_conj: list[str] = []
    if guard is not None:
        if not guard:
            return "the guard of a fact is a plain condition (no heap read, permission or quantifier)"
        try:
            gparts = _flatten_and(guard)
        except ValueError:
            gparts = [guard.strip()]
        quant_conj = [g for g in gparts if FORALL_RE.search(g)]
        plain = " && ".join(g for g in gparts if not FORALL_RE.search(g))
        if re.search(r"(?<![\w$'])hvq_", plain):
            return "a line applies both an `hvq_` and an `hva_` ghost function (only fact (ii)'s guard V holds `hvq_` ghosts, inside the callee's quantified clauses)"
        if plain and (not _heap_free(plain) or QUANT_FORBIDDEN_RE.search(plain)):
            return ("the guard of a fact is a plain condition (no heap read, permission or quantifier; fact (ii)'s guard V also holds the callee's "
                    "quantified clauses over the method's `hvq` ghosts, decision 0062 item 8)")
    if FORALL_RE.search(body):
        return "a quantified fact over application ghosts (decision 0062 item 7, cut 2) is not one of the facts (i) to (iii)"
    if re.search(r"(?<![\w$'])hvq_", body):
        return "a line applies both an `hvq_` and an `hva_` ghost function (only fact (ii)'s guard V holds `hvq_` ghosts, inside the callee's quantified clauses)"
    apps = _hva_applications(body)
    if not apps or not _heap_free(body) or QUANT_FORBIDDEN_RE.search(body):
        return "the body of a fact reads no heap and holds no permission or quantifier"
    keys = set()
    for name, args, full in apps:
        found = hva_callee(name, ctx.method, ctx.pfs)
        if found is None or name not in ctx.ghosts:
            return f"`{name}` is not an application ghost `hva_{ctx.method}__<callee>_<pre|post>` of this method's domain with a `pf_` callee of this file"
        info = ctx.pfs[found[0]]
        if len(args) != len(info.params):
            return f"`{name}` takes {len(info.params)} arguments, found {len(args)}"
        if not all(_heap_free(a) and not QUANT_FORBIDDEN_RE.search(a) for a in args):
            return "the arguments of an application in a fact read no heap"
        keys.add((found[0], tuple(norm_viper(a) for a in args)))
    if len(keys) != 1:
        return "a fact is about one application (one callee, one list of arguments)"
    callee, args_n = next(iter(keys))
    info = ctx.pfs[callee]
    args_raw = apps[0][1]
    flat = norm_viper(body)
    if callee.startswith("pg_"):
        return hva_getter_fact_problem(body, guard, apps, callee, info)
    # (iii) the keep fact
    keep = re.fullmatch(rf"({IDENT})\((.*)\)==({IDENT})\((.*)\)", flat)
    if keep and len(apps) == 2 and keep.group(1) in ctx.ghosts and keep.group(3) in ctx.ghosts:
        (n1, _a1, _t1), (n2, _a2, _t2) = apps
        s1, s2 = hva_callee(n1, ctx.method, ctx.pfs)[1], hva_callee(n2, ctx.method, ctx.pfs)[1]
        if (s1, s2) != ("post", "pre") or flat != norm_viper(f"{n1}({', '.join(_a1)}) == {n2}({', '.join(_a2)})"):
            return "the keep fact is `post(args) == pre(args)` of one callee at the same arguments (the post-state application on the left)"
        if guard is None:
            return ("the keep fact is guarded by the guards of a `reads_range` atom of the method and its `ensures` partner and the interval inclusion "
                    "(an unguarded fact lets a wrong contract's `__wf` verify: it holds on every path, even where an `owns_range` alias may change the "
                    "place)")
        if quant_conj:
            return "the keep fact's guard holds no quantifier"
        have = set(_conjunct_set(guard))
        if not info.atoms and not info.cells:
            return (f"the keep fact is about a callee that names memory: `{callee}` has no range or cell atom in its `requires`, so its value does not depend "
                    "on a place the method's `reads_range` or `reads` atom keeps")
        if info.atoms and info.cells:
            return f"`{callee}` holds a range atom and a cell atom: the keep fact is not written for it (a false alarm, fail closed)"
        amap = {pname: a.strip() for (pname, _t), a in zip(info.params, args_raw)}
        cmap = {pname: f"({a})" for pname, a in amap.items()}
        kind = "range" if info.atoms else "cell"
        mine = {}
        for c in have:
            pre, post = re.search(r"(?<![\w$'])hv_[\w$']*_pre(?![\w$'])", c), re.search(r"(?<![\w$'])hv_[\w$']*_post(?![\w$'])", c)
            if pre and post:
                mine[c] = "?" + c
            elif pre or post:
                mine[c] = ("pre:" if pre else "post:") + re.sub(r"(?<![\w$'])hv_[\w$']*_(?:pre|post)(?![\w$'])", "@h", c)
        for r in [*ctx.atoms, *ctx.offset_atoms]:
            if r.kind != kind or r.clause != "requires" or r.amount is None:
                continue
            for e in [*ctx.atoms, *ctx.offset_atoms]:
                if (e.kind, e.clause, e.formal, e.field, e.amount, e.count, e.offset) == (kind, "ensures", r.formal, r.field, r.amount, r.count, r.offset):
                    need = _keep_atom_guard(r, "pre") | _keep_atom_guard(e, "post")
                    ok = True
                    callee_atoms = [(pname, cnt, field) for pname, cnt, field in info.atoms] if kind == "range" else [(pname, "1", field) for pname, field in info.cells]
                    for pname, cnt, field in callee_atoms:
                        arg = _strip_wrap(amap.get(pname, ""))
                        if field != r.field or re.fullmatch(IDENT, arg) is None:
                            ok = False
                            break
                        need.add(norm_viper(f"(block_of({arg}) == block_of({r.formal}))"))
                        # the method's atom at an offset K (record 0065 item 8): its interval is `[offset_of(p) + K, (offset_of(p) + K) + n)`; the zero form's text is unchanged
                        low = f"offset_of({r.formal})" if r.offset == "0" else f"(offset_of({r.formal}) + {r.offset})"
                        need.add(norm_viper(f"({low} <= offset_of({arg}))"))
                        count = _substitute(cnt, cmap) if kind == "range" else "1"
                        need.add(norm_viper(f"((offset_of({arg}) + {count}) <= ({low} + {r.count if kind == 'range' else '1'}))"))
                    got = {mine.get(c, c) for c in have}
                    if ok and got == need:
                        return None
        return ("the keep fact is guarded by exactly the guards of a `reads_range(p, n)` or `reads(*p)` `requires` atom of the method (a condition on memory "
                "over the entry state's read ghosts `hv_<k>_pre`) and of its `ensures` partner (over `hv_<k>_post`; same field, amount and count), the same "
                "block, and for every atom of the callee its interval at the arguments inside the method's atom's interval (`offset_of(p) <= offset_of(arg)` "
                "and `offset_of(arg) + count <= offset_of(p) + n`; one slot for a cell), read from the callee's own atoms (decision 0062 item 12)")
    # (i) the type range of an application
    app_text = norm_viper(apps[0][2])
    rng = [norm_viper(x) for x in (_flatten_and(body) if "&&" in body else [body])]
    if len(rng) == 2 and all(app_text in r for r in rng) and len(apps) == 2:
        lo = re.fullmatch(rf"(-?[0-9]+)<={re.escape(app_text)}", rng[0])
        hi = re.fullmatch(rf"{re.escape(app_text)}<=(-?[0-9]+)", rng[1])
        if lo and hi and guard is None:
            # an unguarded range is the type's (item 8 (i)); any other unguarded bound would be an `ensures` fact (ii) without its guard
            if info.ret != "Int":
                return f"`{callee}` returns `{info.ret}`: a `Bool` result has no type range to assume"
            got_range = (int(lo.group(1)), int(hi.group(1)))
            if info.result_tag is None:
                if got_range in VIEW_STANDARD_RANGES:
                    return (f"fact (i) is about `{callee}`, whose signature line carries no `// cerastes:result <lo> <hi>` tag (an integer, non-enumeration "
                            "result always has one): its range is checked against the tag")
            else:
                if got_range in VIEW_STANDARD_RANGES and got_range != info.result_tag:
                    return (f"fact (i)'s range {list(got_range)} is not the result type's of `{callee}`, whose signature line tags "
                            f"`// cerastes:result {info.result_tag[0]} {info.result_tag[1]}`")
                if got_range == info.result_tag and got_range in VIEW_STANDARD_RANGES:
                    return None
            # any other bound is read as fact (ii): the callee's `ensures`, guarded by the callee's `requires` unless it has none
    # (ii) the callee's ensures at the arguments, under the callee's value requires and pure lines
    if info.opaque_requires:
        return (f"`{callee}`'s `requires` applies a `pure` function: its value clauses are not comparable, so fact (ii) is not assumed for it "
                "(a false alarm, never a proof)")
    mapping = {pname: f"({a})" for (pname, _t), a in zip(info.params, args_raw)}
    full_app = apps[0][2]
    mapping["result"] = full_app
    if any(a[2] != full_app and norm_viper(a[2]) != norm_viper(full_app) for a in apps):
        return "a fact (ii) is about one application"
    want = {norm_viper(_substitute(c, mapping)) for c in info.ensures}
    got = _conjunct_set(body)
    if not got or not all(g in want for g in got):
        return (f"the body of a fact (ii) is conjuncts of `{callee}`'s `ensures` that read no memory, at the arguments, `result` being the application "
                "(a clause that reads memory, holds a quantifier or an application is left out)")
    need_v = {norm_viper(_substitute(c, {k: v for k, v in mapping.items() if k != "result"})) for c in info.requires}
    state = hva_callee(apps[0][0], ctx.method, ctx.pfs)[1]
    for qtext in info.quantified:
        expected = _callee_quantifier(qtext, info, args_raw, ctx, state)
        if expected is None:
            return (f"`{callee}`'s `requires` holds a quantified clause that fact (ii)'s guard V must hold over the `hvq_{ctx.method}__<formal>_{state}` "
                    "ghosts of the method's own pointer formals at the arguments: an argument is no formal of this method, or it has no such ghost")
        need_v.add(expected)
    if guard is None:
        if need_v:
            return (f"fact (ii) is guarded by `{callee}`'s `requires` that read no memory, at the arguments: the `ensures` of a function may be false "
                    "where its `requires` does not hold, and an unguarded fact would make every row of the method vacuous there")
        return None
    if set(_conjunct_set(guard)) != need_v:
        return (f"the guard of fact (ii) is exactly `{callee}`'s `requires` that read no memory (its parameters' ranges, its pure lines and value clauses) "
                "and its quantified clauses over the method's `hvq` ghosts, at the arguments (decision 0062 item 8: a V without the quantified clause "
                "proves what the callee never promised)")
    return None


def hva_getter_fact_problem(body: str, guard: str | None, apps: list[tuple[str, list[str], str]], callee: str, info: PfInfo) -> str | None:
    """Record 0069 item 8, `f__wf`: an application of a getter has fact (i) alone, the type range of its result (an integer type's bounds, unguarded, the result tag of the getter's
    signature line): no fact (ii) (its guard would not show that the instance can be held) and no keep fact (an instance is held in full); a `Bool` result has no range."""
    if guard is not None:
        return f"`{callee}` is a getter: its only fact is (i), unguarded (no fact (ii), no keep fact: record 0069 item 8)"
    if info.ret != "Int":
        return f"`{callee}` is a getter that returns `{info.ret}`: a `Bool` result has no type range to assume, and a getter has no other fact"
    if len(apps) != 2 or any(a[2] != apps[0][2] and norm_viper(a[2]) != norm_viper(apps[0][2]) for a in apps):
        return f"a fact (i) of the getter `{callee}` is about one application"
    app_text = norm_viper(apps[0][2])
    rng = [norm_viper(x) for x in _flatten_and(body)]
    lo = re.fullmatch(rf"(-?[0-9]+)<={re.escape(app_text)}", rng[0]) if len(rng) == 2 else None
    hi = re.fullmatch(rf"{re.escape(app_text)}<=(-?[0-9]+)", rng[1]) if len(rng) == 2 else None
    if lo is None or hi is None:
        return f"the only fact of an application of the getter `{callee}` is (i) `lo <= app && app <= hi`, the range of its result type (record 0069 item 8: no fact (ii), no keep fact)"
    got = (int(lo.group(1)), int(hi.group(1)))
    if info.result_tag is None or got != info.result_tag or got not in VIEW_STANDARD_RANGES:
        return (f"fact (i)'s range {list(got)} is not the `// cerastes:result <lo> <hi>` tag of the getter `{callee}`'s signature line ({list(info.result_tag) if info.result_tag else 'none'}), "
                "a standard C integer range")
    return None


def hva_line_problem(kind: str, rest: str, code: str, ctx: WfContext, ghosts: frozenset[str]) -> str | None:
    """Why a line of an `f__wf` method that applies an `hva_` ghost is not one of decision 0062 item 8's: its `requires` are the facts (i) to (iii)
    (never mixed with an `hvq_` ghost), a plain `assert` row reads no heap, a quantified one is item 11's."""
    if kind == "requires":
        return hva_fact_problem(rest, ctx)
    if kind != "assert" and any(g.startswith("hvq_") and re.search(rf"(?<![\w$']){re.escape(g)}\s*\(", code) for g in ghosts):
        return "a line applies both an `hvq_` and an `hva_` ghost function"
    if kind == "assert":
        if WF_QUANT_RE.search(code):
            return wf_assert_verdict(rest, ghosts)
        if not _heap_free(rest) or QUANT_FORBIDDEN_RE.search(rest):
            return "a row of an `f__wf` method reads no heap and holds no permission"
        return None
    return f"a `{kind}` of an `f__wf` method holds no application ghost (the facts are `requires`, its rows `assert`)"


def lint_pf_rows(src: Source, decls: list[Decl], by_line: dict[int, list[MapEntry]], add: Callable[[int, str], None], map_name: str) -> None:
    """Decision 0062 item 12, the map rows of a `pf_` function: each `requires` line `not.wellformed` (`internal`); each `ensures` line
    `postcondition.violated` (`postcondition`) and `not.wellformed` (`internal`); its `decreases` line with a measure `termination.failed`
    (`termination`); each body line that begins with an application of the function itself `termination.failed` (`termination`) and no other line
    of the body any entry."""
    measures = decreases_measures(src)

    def problem(e: MapEntry, why: str) -> None:
        add(e.vpr_line, f"the map entry `{map_name}:{e.map_line}`: {why}")

    for d in decls:
        if d.kind != "function" or PFG_NAME_RE.match(d.name) is None or not d.has_body:
            continue
        for kw, line, _text in clause_texts(src, d):
            ids = {e.error_id: e for e in by_line.get(line, [])}
            if kw == "requires":
                for e in by_line.get(line, []):
                    if e.category != "internal":
                        problem(e, f"a `requires` of a `pure` function is checked for well-formedness only: its entry is `internal`, found `{e.category}`")
            elif kw == "ensures":
                need = {"postcondition.violated": "postcondition", "not.wellformed": "internal"}
                for error_id, category in need.items():
                    if error_id not in ids:
                        add(line, f"an `ensures` of `function {d.name}` needs a position-map entry with the Viper error id `{error_id}` "
                                  f"(category `{category}`, decision 0062 item 12)")
                    elif ids[error_id].category != category:
                        problem(ids[error_id], f"its category is `{category}`, found `{ids[error_id].category}` (decision 0062 item 12)")
            elif kw == "decreases" and measures.get(line, "") not in ("", "_"):
                for e in by_line.get(line, []):
                    if e.category != "termination":
                        problem(e, f"the entry of a `decreases` measure is `termination`, found `{e.category}`")
        for n, code in _pf_body_text(src, d):
            own = [m for m in PF_APP_RE.finditer(code) if m.group("name") == d.name]
            starts = bool(own) and not code[:own[0].start()].replace("(", "").strip()
            for e in by_line.get(n, []):
                if not (starts and e.error_id == "termination.failed" and e.category == "termination"):
                    problem(e, "a body line of a `pure` function has an entry only when it begins an application of the function itself, "
                               "and then `termination.failed` (`termination`)")
            if starts and not any(e.error_id == "termination.failed" for e in by_line.get(n, [])):
                add(n, f"a body line of `function {d.name}` that begins an application of itself needs the `termination.failed` entry of that call")


# Question 380 (the fourth session's lint step, Task C): an UNQUANTIFIED length fact `len(member(<term>, k)) == N` of a contract, an `assert` or a loop invariant was not inspected by any rule (the
# rules read the quantified conjuncts and the guarded well-formedness row as one text); a count of an array member that no allocation of the unit states passed (measured: `== 4` -> `== 5` and
# `== 1` -> `== 2` on `scripts/testdata/part_d/load_array_read.vpr`).  The count is tied to the unit's own pinned allocations: a fact other than `== 1` must be one that a trusted allocation
# (`alloc_*`, `zero_arr_*`) states for the same member index `k`.  The lint cannot know a formal's type, so the tie is by (k, N) over every allocation of the unit, as the matrix pairs' tie is by
# number (listed as weaker than the table keyed by type: a count of another structure at the same member index passes).  TIGHTENS: it refuses lines that no rule refused, and admits nothing.
_LEN_MEMBER_RE = re.compile(r"len\(member\(")
_ALLOC_LIKE_PREFIXES = (ALLOC_PREFIX, ARR_ZERO_PREFIX)


def _count_source_decl(d: Decl) -> bool:
    """A method whose own clauses the rule does not read: a trusted allocation (`alloc_*`, `zero_arr_*`: the source of the counts) and `program_start` (its groups have their own rules)."""
    return d.kind == "method" and (d.name.startswith(_ALLOC_LIKE_PREFIXES) or d.name == "program_start")


def _len_member_facts(norm: str, everywhere: bool = False) -> list[tuple[int, int]]:
    """(k, N) for each `len(member(<term>, k)) == N` with literal k and N in the normalized text `norm`, that stands before the line's first `forall` (a fact under a quantifier is the length
    fact of a range's or a block's elements, which `range_lens_members` and `lint_index_length_facts` tie to their own sources)."""
    return [(k, n) for k, n, _term in _len_member_fact_terms(norm, everywhere)]


def _len_member_fact_terms(norm: str, everywhere: bool = False) -> list[tuple[int, int, str]]:
    """`_len_member_facts` with the `<term>` of each fact (the first argument of its `member(`), so that a fact is read at the counts of ITS OWN term's structure type."""
    out: list[tuple[int, int, str]] = []
    cut = -1 if everywhere else norm.find("forall")
    for m in _LEN_MEMBER_RE.finditer(norm):
        if 0 <= cut < m.start():
            continue
        depth = 0
        comma = -1
        first = -1
        j = m.end()
        while j < len(norm):
            c = norm[j]
            if c == "(":
                depth += 1
            elif c == ")":
                if depth == 0:
                    break
                depth -= 1
            elif c == "," and depth == 0:
                comma = j
            j += 1
        else:
            continue
        k = norm[comma + 1:j] if comma >= 0 else ""
        tail = re.match(r"\)\)==([0-9]+)(?![0-9\w$'])", norm[j:])
        if k.isdigit() and tail is not None:
            out.append((int(k), int(tail.group(1)), norm[m.end():comma] if comma >= 0 else ""))
    return out


def lint_contract_length_counts(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Question 380: every `len(member(<term>, k)) == N` with N other than 1 outside the unit's allocations is a (k, N) that some `alloc_*` or `zero_arr_*` method of the unit states (under a quantifier too: the allocations state them for their elements).  A fact under a quantifier of the line itself is not read."""
    pinned: set[tuple[int, int]] = set()
    by_type: dict[str, set[tuple[int, int]]] = {}  # the facts of each structure type's own allocation
    for d in decls:
        if d.kind == "method" and d.name.startswith(_ALLOC_LIKE_PREFIXES):
            for ln in range(d.line, (d.end_line or d.line) + 1):
                facts = _len_member_facts(norm_viper(src.code[ln - 1]), True)
                pinned.update(facts)
                if d.name.startswith(ALLOC_PREFIX) and STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):]):
                    by_type.setdefault(d.name[len(ALLOC_PREFIX):], set()).update(facts)
    if not pinned:
        return  # the encoder emits an allocation stating the member lengths for every structure type of the unit (decision 0063 item 15), so real text with such a fact has its source; a hand-built text of one contract has none to tie to
    gb_types = witness_global_types(src, decls)
    # the facts of the allocations that are NOT a structure's own (arrays, rows, copies): a row over a root with a witness entry reads those and its own type's, never another structure's
    others = set(pinned)
    for t, facts in by_type.items():
        others -= facts
    for d in decls:
        if d.kind != "method" or _count_source_decl(d):
            continue
        witnessed = d.name.startswith(_WITNESS_METHOD_PREFIXES)
        for ln in range(d.line, (d.end_line or d.line) + 1):
            code = norm_viper(src.code[ln - 1])
            for k, n, term in _len_member_fact_terms(code):
                allowed, t = pinned, None
                if witnessed:
                    # record 0064 item 17 (the type witness; question 405): the fact is read at the counts of the structure type of ITS OWN term, never of the line: a loaded pointer's type from its
                    # field's suffix (the last load of the term), else the witnessed root's (a formal or result of this head, a global of `program_start`'s).  A term whose type no entry or field
                    # gives (a local, a ghost `hv_...` formal, a root with no entry) keeps the union of the unit's counts, as before
                    loads = re.findall(r"\.v_ptr_(struct_[0-9]+_[A-Za-z0-9_]+)", term)
                    t = loads[-1] if loads else witness_type_of(src, decls, gb_types, d.name, _receiver_of_line(f"member({term}, 0)"))
                    if t is not None and t in by_type:
                        allowed = by_type[t] | others
                    else:
                        t = None
                if n != 1 and (k, n) not in allowed:
                    add(ln, f"`len(member(<term>, {k})) == {n}`: no allocation of the unit states {n} elements for a member {k}" +
                        (f" of the type `{t}` its term's type witness names" if t is not None else "") +
                        " (question 380: a length fact of a contract is one of the unit's pinned allocations' own counts)")


def lint_body_index_rows(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Question 379 (the fourth session's lint step, Task C): the rows with a bound variable per index step of a loop invariant and of the marked `assert` and `exhale` rows of a body, over the range of
    a pointer the method's own `requires` or `ensures` give length facts for (the same base and first range), are tied to those facts the way `lint_index_length_facts` ties the clauses' own rows:
    each inner bound variable ranges over exactly the count that the block it indexes has in the facts (a row over `j < 4` for a row of three cells was accepted).  A row whose base and first
    range no clause of the method gives facts for is not read here (a local's rows are tied to its allocation).  TIGHTENS: the facts are read as `lint_index_length_facts` reads them and nothing
    is admitted."""
    for d in decls:
        if d.kind != "method" or not d.has_body or d.name.startswith((ARR_ALLOC_PREFIX, ARR_ZERO_PREFIX, ARR_COPY_PREFIX, ALLOC_PREFIX)) or d.name == PROGRAM_START:
            continue
        have: dict[tuple[str, str, str], dict[tuple, set[int]]] = {}
        for n in range(d.line, d.body_line):
            m = QUANT_STMT_RE.match(src.code[n - 1])
            if m is None or m.group("kw") not in ("requires", "ensures"):
                continue
            _g, body = split_guard(m.group("rest"))
            ir = parse_index_row(body) if body is not None else None
            if ir is None:
                continue
            key = (ir.x, ir.ranges[0][0], ir.ranges[0][1])
            shape = index_row_shape(ir)
            if shape is not None and shape[0] == "lens" and (len(ir.binders) >= 2 or int(shape[1].split(":")[1]) != 1):
                j, count = (int(v) for v in shape[1].split(":"))
                have.setdefault(key, {}).setdefault(_block_key(ir, len(ir.steps), j), set()).add(count)
            if shape is None and len(ir.binders) == 1 and not ir.steps and not ir.extras:
                for lkey, lcount in range_lens_counts(ir.cons, f"loc(block_of({ir.x}),{ir.binders[0]})", nested=True).items():
                    if len(lkey) == 1 and lcount != 1:
                        have.setdefault(key, {}).setdefault(_block_key(ir, 0, lkey[0]), set()).add(lcount)
                for nkey, (nr, nc) in range_lens_nested(ir.cons, f"loc(block_of({ir.x}),{ir.binders[0]})").items():
                    have.setdefault(key, {}).setdefault(nested_block_key(nkey[0]), set()).add(nc)
                    have.setdefault(key, {}).setdefault(_block_key(ir, 0, nkey[0]), set()).add(nr)
        if not have:
            continue
        for n in range(d.body_line + 1, d.end_line + 1):
            m = QUANT_STMT_RE.match(src.code[n - 1])
            if m is None or m.group("kw") not in ("assert", "exhale", "invariant"):
                continue
            _g, body = split_guard(m.group("rest"))
            ir = parse_index_row(body) if body is not None else None
            if ir is None or len(ir.binders) < 2:
                continue
            facts = have.get((ir.x, ir.ranges[0][0], ir.ranges[0][1]))
            if facts is None:
                continue
            pos = {b: i for i, b in enumerate(ir.binders)}
            for p, (lit, idx) in enumerate(ir.steps):
                if idx == "0":
                    continue
                want = int(ir.ranges[pos[idx]][1]) if re.fullmatch(r"[0-9]+", ir.ranges[pos[idx]][1]) else -1
                if want not in facts.get(_block_key(ir, p, lit), set()):
                    add(n, f"the row ranges `{idx}` over `0 <= {idx} && {idx} < {ir.ranges[pos[idx]][1]}`, which no length fact of this method's `requires` or `ensures` states for the block `member(<place>, {lit})` "
                           f"it indexes (question 379: the rows of a loop invariant and of the body's marked rows are tied to the range's length facts)")
                    break


_GA_DECAY_RE = re.compile(rf"^\s*(?P<y>{IDENT})\s*:=\s*loc\(\s*(?P<g>GB_[\w$']+)\(\)\s*,\s*0\s*\)\s*$")


def lint_body_global_cells(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Question 373 (a), (b) for the body (the fourth session's lint step; audit round A1's finding 5 read: the row over the block of the decay local `ga_g := loc(GB_g(), 0)` in a loop invariant, an
    `assert` or an `exhale`): a cell `loc(block_of(ga_g), <index>).v_t` or `.d_t` of an array global is of the array's own field `t` (`_GB_ARRAY_FIELDS`), and the slots of an array of structures or of a
    matrix are no cells at all.  TIGHTENS: nothing is admitted."""
    for d in decls:
        if d.kind != "method" or not d.has_body or d.name == PROGRAM_START or d.name.startswith(_ALLOC_LIKE_PREFIXES):
            continue
        decay: dict[str, str] = {}
        for n in range(d.body_line + 1, d.end_line + 1):
            m = _GA_DECAY_RE.match(src.code[n - 1])
            if m is not None and m.group("g") in _GB_ARRAY_FIELDS:
                decay[m.group("y")] = m.group("g")
        if not decay:
            continue
        for n in range(d.body_line + 1, d.end_line + 1):
            code = norm_viper(src.code[n - 1])
            for y, g in decay.items():
                for m in re.finditer(rf"loc\(block_of\({re.escape(y)}\),(?:[^()]|\([^()]*\))*\)\.[vd]_({IDENT})", code):
                    own = _GB_ARRAY_FIELDS[g]
                    if own is None:
                        add(n, f"`{g}` is an array of structures or a matrix: a cell `loc(block_of({y}), <index>).{m.group(0).rsplit('.', 1)[1]}` over its slots has no rule (question 373 (a), in the body)")
                    elif m.group(1) != own:
                        add(n, f"the cell of `{y}` is of the field `_{m.group(1)}`, not `_{own}`, the field of the elements of `{g}` in `program_start` (question 373 (b), in the body)")


_RANGE_ROW_RE = re.compile(r"(?P<lo>-?[0-9]+)<=(?P<c>[^<>=&|]+?\.v_(?P<t>[A-Za-z_$][\w$']*))&&(?P=c)<=(?P<hi>-?[0-9]+)")


def lint_integer_range_consistency(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Audit round A1, finding 4 (lint item 2's residue; the fourth session's Task C): an integer field that has no fixed range of its own in `VIEW_INT_RANGES` (an enumeration's `enum_<n>_<name>`, whose
    own range the Viper does not state in one place) is stated with ONE range across the unit: the witness is the unit's other rows of the same field (`G1.cpp`'s enumeration is stated in `program_start`
    for a scalar global, an array and a structure leaf).  A row whose range differs from the unit's most common one for that field (the first in line order on a tie) is refused.  A field stated once has
    no witness and stays as `_own_int_range` reads it (an enumeration: `lo <= 0 <= hi`).  TIGHTENS: nothing is admitted."""
    seen: dict[str, dict[tuple[int, int], list[int]]] = {}
    for n, code in enumerate(src.code, start=1):
        if ".v_" not in code:
            continue
        for m in _RANGE_ROW_RE.finditer(norm_viper(code)):
            t = m.group("t")
            if t in VIEW_INT_RANGES or t.startswith("ptr_") or t == "bool":
                continue
            seen.setdefault(t, {}).setdefault((int(m.group("lo")), int(m.group("hi"))), []).append(n)
    for t, ranges in seen.items():
        if len(ranges) < 2:
            continue
        keep = max(ranges, key=lambda r: (len(ranges[r]), -min(ranges[r])))
        for r, lines in ranges.items():
            if r != keep:
                for n in lines:
                    add(n, f"the range `{r[0]} <= v_{t} <= {r[1]}` is not the `{keep[0]} <= v_{t} <= {keep[1]}` that the rest of the unit states for this field (audit round A1, finding 4)")


def lint_duplicate_quantified_clauses(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Question 373 (c) (the fourth session's lint step, Task C): a method states each quantified permission or fact row of its `requires` (and of its `ensures`) once.  The contract rows of an array
    were judged one by one, so a doubled field (`acc(F.d_int)` twice and no `acc(F.v_int)`: the auditor's mutant A5) lints clean; two clauses of one kind that are the same normalized quantified row
    are refused (a row with a length fact is not read: it is stated again by a second atom of one global).  The allocations and `program_start` (own group rules) are not read.  TIGHTENS: it refuses text no rule refused and admits nothing."""
    for d in decls:
        if d.kind != "method" or _count_source_decl(d) or d.name.startswith((ARR_COPY_PREFIX, ROW_ALLOC_PREFIX, ROW_ZERO_PREFIX)):
            continue
        seen: dict[tuple[str, str], int] = {}
        for kw, n, text in clause_texts(src, d):
            if kw not in ("requires", "ensures") or not text.lstrip().startswith("forall") or "len(" in text:
                continue  # the length facts of a range are stated again by a contract read's `f__wf` framing and by a second atom of the same global: measured on the regeneration
            key = (kw, norm_viper(text))
            if key in seen:
                add(n, f"this quantified `{kw}` row of `{d.name}` is the same row as the one at line {seen[key]}: a method states each quantified row of a kind once (question 373 (c): a doubled field)")
            else:
                seen[key] = n


_TYPE_TABLE_NAMES = ("_MATRIX_PAIRS", "_MATRIX_CHAIN_PAIRS", "_SCALAR_ARRAY_COUNTS", "_SCALAR_ARRAY_FIELDS", "_ELEM_ARRAYS", "_ELEM_LEAVES")
_GB_TABLE_TYPES: dict[str, str] = {}  # global (`GB_x`) -> the structure type its `program_start` head names (the type witness)
_DEFAULT_TABLES: dict[str, object] = {}  # the tables of this run (`_ONLY_ALLOC`), restored after a group is read under another type's


def _load_tables(src: Source, decls: list[Decl]) -> None:
    """Read the unit's type-keyed tables under the filter `_ONLY_ALLOC` into the module's variables (every unit starts from empty ones)."""
    global _MATRIX_PAIRS, _MATRIX_CHAIN_PAIRS, _SCALAR_ARRAY_COUNTS, _SCALAR_ARRAY_FIELDS, _GB_ARRAY_FIELDS, _ELEM_ARRAYS, _ELEM_LEAVES
    _MATRIX_PAIRS = frozenset()  # the empty set first: the unit's own pairs are computed without the previous unit's
    _shapes = matrix_member_shapes(src, decls)  # a set of pairs: the union over the allocations, no collision (the table keyed by type is `_ONLY_ALLOC`'s, for the two readers that drop a collided key)
    _MATRIX_PAIRS = frozenset((k[0], n, m, t) for per in _shapes.values() for k, (n, m, t) in per.items() if len(k) == 1)  # reset for every unit
    _MATRIX_CHAIN_PAIRS = frozenset((k, n, m, t) for per in _shapes.values() for k, (n, m, t) in per.items() if len(k) > 1)  # reset for every unit
    _SCALAR_ARRAY_COUNTS, _SCALAR_ARRAY_FIELDS = {}, {}
    _scalar_members = scalar_array_members(src, decls)  # reset for every unit
    _SCALAR_ARRAY_COUNTS = {k: v[0] for k, v in _scalar_members.items()}
    _SCALAR_ARRAY_FIELDS = {k: v[1] for k, v in _scalar_members.items()}
    _GB_ARRAY_FIELDS = array_global_fields(src, decls)  # reset for every unit
    _ELEM_ARRAYS, _ELEM_LEAVES = {}, {}
    _ELEM_ARRAYS, _ELEM_LEAVES = element_array_members(src, decls)  # reset for every unit


def _table_snapshot() -> dict[str, object]:
    return {n: globals()[n] for n in _TYPE_TABLE_NAMES}


def _restore_tables(snapshot: dict[str, object]) -> None:
    globals().update(snapshot)


def _table_state() -> dict[str, object]:
    """Every module-level table a run of the lint leaves behind (the type-keyed tables, the global array fields, the witness's maps)."""
    names = (*_TYPE_TABLE_NAMES, "_GB_ARRAY_FIELDS", "_GB_TABLE_TYPES", "_DEFAULT_TABLES")
    return {n: globals()[n] for n in names}


def _restore_table_state(state: dict[str, object]) -> None:
    globals().update(state)


_TYPE_TABLE_CACHE: dict[tuple[int, str], dict[str, object]] = {}


def _tables_of_type(src: Source, decls: list[Decl], t: str) -> dict[str, object]:
    """The tables a row group rooted at a global of the structure type `t` is read under (record 0064 item 17): the run's tables with `t`'s allocation deciding the keys that two
    allocations state with two pairs (`_ONLY_ALLOC` = {t}).  Cached per unit (keyed by the identity of `src`)."""
    key = (id(src), t)
    if key not in _TYPE_TABLE_CACHE:
        global _ONLY_ALLOC
        keep_filter, keep = _ONLY_ALLOC, _table_snapshot()
        gb_fields = globals()["_GB_ARRAY_FIELDS"]
        try:
            _ONLY_ALLOC = frozenset({t})
            _load_tables(src, decls)
            _TYPE_TABLE_CACHE[key] = _table_snapshot()
        finally:
            _ONLY_ALLOC = keep_filter
            _restore_tables(keep)
            globals()["_GB_ARRAY_FIELDS"] = gb_fields
    return _TYPE_TABLE_CACHE[key]


# ---------------------------------------------------------------------------
# The type witness (record 0064 item 17, question 405; Part W)
# ---------------------------------------------------------------------------

WITNESS_TOKEN = "cerastes:struct-types"
WITNESS_ENTRY_RE = re.compile(r"^(?P<root>[A-Za-z_$][\w$']*)=(?P<type>struct_[0-9]+_[A-Za-z0-9_]+)$")


def witness_on_line(src: Source, lineno: int) -> list[str] | None:
    """The words after `cerastes:struct-types` in the comment of line `lineno` (None: the line holds no witness)."""
    comment = src.comments[lineno - 1] if 1 <= lineno <= len(src.comments) else ""
    at = comment.find(WITNESS_TOKEN)
    return None if at < 0 else comment[at + len(WITNESS_TOKEN):].split()


def struct_alloc_types(decls: list[Decl]) -> set[str]:
    """The structure types the unit's allocations declare (`alloc_struct_<n>_<tag>` declares `struct_<n>_<tag>`)."""
    return {d.name[len(ALLOC_PREFIX):] for d in decls if d.kind == "method" and d.name.startswith(ALLOC_PREFIX) and STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):])}


def witness_entries(src: Source, d: Decl) -> list[tuple[str, str]]:
    """The well-formed (root, type) entries of the head line of `d`, in order (a malformed word is left to `lint_struct_witness`)."""
    words = witness_on_line(src, d.line) or []
    return [(m.group("root"), m.group("type")) for w in words if (m := WITNESS_ENTRY_RE.match(w))]


def witness_global_types(src: Source, decls: list[Decl]) -> dict[str, str]:
    """global `GB_x` -> its structure type, from the head of `program_start`, whether or not an allocation of the file declares the type (a type with no allocation has no table: the readers
    keep the unit's tables for it, and `lint_witness_needs` refuses a group that reads a table under such an entry)."""
    out: dict[str, str] = {}
    for d in decls:
        if d.kind == "method" and d.name == PROGRAM_START:
            for root, t in witness_entries(src, d):
                if root.startswith("GB_") and root not in out:
                    out[root] = t
    return out


def witness_roots(src: Source, d: Decl) -> set[str]:
    """The names a head's witness may entitle: the `Ref` formals and results of a method (`program_start`: the `GB_` globals the unit declares)."""
    if d.name == PROGRAM_START:
        return {m.group("name") for l in src.code if (m := GB_DECL_RE.match(l))}
    out: set[str] = set()
    for part in method_formals(src, d):
        if (m := RESULT_PART_RE.match(part)) and m.group("type") == "Ref":
            out.add(m.group("name"))
    for rname, rtype in method_results(src, d):
        if rtype == "Ref":
            out.add(rname)
    return out


def lint_struct_witness(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """The witness comment is well formed (record 0064 item 17): only on a method's head line; each word `<root>=<type>`; the type is one a structure allocation of the file declares; the root is
    one the head declares (a `Ref` formal or result; `program_start`: a `GB_` global of the file); no root twice in one head.  A type that no allocation of the file declares is NOT a problem
    here: the lowering writes the entry of every pointer formal and global of a structure type, and a file that allocates none of that type holds no table for it; the entry then
    explains no group that reads a table (`lint_witness_needs` refuses such a group)."""
    head_lines = {d.line: d for d in decls if d.kind == "method"}
    for lineno in range(1, len(src.code) + 1):
        words = witness_on_line(src, lineno)
        if words is None:
            continue
        d = head_lines.get(lineno)
        if d is None:
            add(lineno, f"`// {WITNESS_TOKEN}` stands only at the end of a `method` head line (decision 0064 item 17)")
            continue
        if d.name != PROGRAM_START and not d.name.startswith("f_") and not (d.name.startswith("pg_") and d.name.endswith("__wf")):
            add(lineno, f"`// {WITNESS_TOKEN}` stands only on the head of a method built from a C function's parameters (`f_...`, its `__wf` method, a declaration, a getter's `pg_...__wf`) and on `program_start`'s, "
                        f"not on `{d.name}` (decision 0064 item 17)")
            continue
        roots = witness_roots(src, d)
        seen: set[str] = set()
        for w in words:
            m = WITNESS_ENTRY_RE.match(w)
            if m is None:
                add(lineno, f"the type witness entry `{w}` of `{d.name}` is not `<root>=struct_<id>_<tag>` (decision 0064 item 17)")
                continue
            root, t = m.group("root"), m.group("type")
            if root in seen:
                add(lineno, f"the type witness of `{d.name}` names the root `{root}` twice (decision 0064 item 17)")
            seen.add(root)
            if root not in roots:
                add(lineno, f"the type witness of `{d.name}` has an entry for `{root}`, which its head does not declare as a " +
                    ("`unique function GB_...` global" if d.name == PROGRAM_START else "`Ref` formal or result") + " (decision 0064 item 17)")


def witness_type_of(src: Source, decls: list[Decl], gb_types: dict[str, str], decl_name: str, root: str) -> str | None:
    """The structure type the witness gives the root `root` read in the method `decl_name`: a global's from `program_start`'s head, a formal's or result's from the method's own head."""
    if root.startswith("GB_"):
        return gb_types.get(root)
    for d in decls:
        if d.kind == "method" and d.name == decl_name:
            for r, t in witness_entries(src, d):
                if r == root:
                    return t
    return None


_PERTURB_BOUND = re.compile(r"(\(\w+ < )(\d+)(\))")
_PERTURB_LEN = re.compile(r"(len\(.*?\) == )(\d+)")


_ARR_STRUCT_ALLOC_PREFIXES = (ALLOC_PREFIX + "arr_struct_", ARR_ZERO_PREFIX + "struct_")  # `alloc_arr_struct_<struct>`, `zero_arr_struct_<struct>`: the array allocations of structures


def _is_type_table_source(name: str) -> bool:
    """Whether the method `name` is a trusted allocation of a structure type whose clauses state a member's length, the SOURCE of a type table (record 0064 item 17, question 432; audit round LW,
    finding 2): `alloc_struct_<id>_<tag>` and the array allocations of structures `alloc_arr_struct_...` and `zero_arr_struct_...`, which restate the element's member lengths
    (`lint_contract_length_counts` pins its counts from every `alloc_*` and `zero_arr_*` method: a count that one of these keeps under the perturbation makes the group "read no table")."""
    return (name.startswith(ALLOC_PREFIX) and bool(STRUCT_ALLOC_RE.match(name[len(ALLOC_PREFIX):]))) or name.startswith(_ARR_STRUCT_ALLOC_PREFIXES)


def _ablated_texts(text: str, decls: list[Decl]) -> list[str]:
    """The unit's text with the SOURCE of its type tables ablated, two ways, line for line (so every line keeps its number): the clause lines of every structure-typed allocation (`_is_type_table_source`: `alloc_struct_<n>_<tag>`, `alloc_arr_struct_...`,
    `zero_arr_struct_...`) replaced by comments (the tables empty), and with every count in them raised by 1000 (the tables present and wrong).  A row group that is clean as written and refused under either
    reads a type table: its verdict depends on the structure type of its root."""
    lines = text.split("\n")
    spans = [(d.line + 1, d.end_line) for d in decls if d.kind == "method" and _is_type_table_source(d.name)]
    empty, bumped = list(lines), list(lines)
    for lo, hi in spans:
        for n in range(lo, min(hi, len(lines)) + 1):
            if re.match(r"\s*(requires|ensures)\b", lines[n - 1]):
                empty[n - 1] = "  // ablated"
                t = _PERTURB_BOUND.sub(lambda m: f"{m.group(1)}{int(m.group(2)) + 1000}{m.group(3)}", lines[n - 1])
                bumped[n - 1] = _PERTURB_LEN.sub(lambda m: f"{m.group(1)}{int(m.group(2)) + 1000}", t)
    return ["\n".join(empty), "\n".join(bumped)]


def _strip_acc_calls(code: str) -> str:
    """`code` without its `acc(...)` calls (balanced), whose cell argument names a field and loads nothing."""
    out, i = [], 0
    while i < len(code):
        m = re.compile(r"(?<![\w$'.])acc\(").search(code, i)
        if m is None:
            out.append(code[i:])
            break
        out.append(code[i:m.start()])
        depth, j = 1, m.end()
        while j < len(code) and depth:
            depth += (code[j] == "(") - (code[j] == ")")
            j += 1
        i = j
    return "".join(out)


def loads_a_pointer(code: str) -> bool:
    """Whether a line uses a pointer LOADED from a field (`<term>.v_ptr_struct_<n>_<tag>` outside an `acc(...)`): the structure type the line's table rows concern is the field's suffix, not
    the type of the formal, result or global the line is grouped under (`_receiver_of_line`); such a line is not read under a root's witness."""
    stripped = _strip_acc_calls(norm_viper(code))
    # a line that also names a ghost formal `hv_...` (the value of a loaded pointer, in a `__wf` method) concerns that pointer's type as well
    return ".v_ptr_struct_" in stripped or re.search(r"(?<![\w$'.])hv_", stripped) is not None


_WITNESS_METHOD_PREFIXES = ("f_", "pf_", "pg_")
_POINTER_GLOBAL_RE = re.compile(r"loc\((GB_[\w$']+)\(\),0\)\.v_ptr_")


def witness_groups(src: Source, decls: list[Decl]) -> dict[tuple[str, str], list[int]]:
    """The row groups a type witness can entitle: (method, root) -> its lines, for the methods built from C (`f_...`, `pf_...`, `program_start`), the root being one of the head's `Ref`
    formals or results or a `GB_` global (`_receiver_of_line`); a local and a loaded pointer are not roots."""
    out: dict[tuple[str, str], list[int]] = {}
    # a global whose cell is a POINTER (`loc(GB_x(), 0).v_ptr_struct_<n>_<tag>`) is typed by the field's suffix, and the lowering writes no entry for it: its rows are those of a loaded pointer
    pointer_globals = {m.group(1) for l in src.code for m in _POINTER_GLOBAL_RE.finditer(norm_viper(l))}
    gbs = {m.group("name") for l in src.code if (m := GB_DECL_RE.match(l))} - pointer_globals
    for d in decls:
        if d.kind != "method" or not (d.name == PROGRAM_START or d.name.startswith(_WITNESS_METHOD_PREFIXES)):
            continue
        # the ghost formals `hv_...` of a `__wf` method (the values of loaded pointers) are not C parameters: the lowering writes no entry for them (record 0064 item 17), and their rows are read as the
        # rows of a loaded pointer are (`_receiver_of_line`, any table's run); listed as a gap
        roots = {r for r in witness_roots(src, d) if not r.startswith("hv_")} | gbs if d.name != PROGRAM_START else gbs
        for n in range(d.line + 1, (d.end_line or d.line) + 1):
            if not src.code[n - 1].strip():
                continue
            r = _receiver_of_line(src.code[n - 1])
            if r in roots and not loads_a_pointer(src.code[n - 1]):
                out.setdefault((d.name, r), []).append(n)
    return out


def lint_witness_needs(text: str, map_text: str | None, name: str, map_name: str | None, src: Source, decls: list[Decl],
                       problems: list[str], add: Callable[[int, str], None]) -> None:
    """A row group rooted at a formal, a result or a global whose verdict READS a structure type's table has an entry for its root, in a file with one structure type too (record 0064
    item 17: a dropped entry or a dropped comment is a refusal).  Which groups read a table is measured, not guessed: `_ablated_texts` (the tables empty; the tables wrong) is linted and a
    group that is clean as written and refused under either needs its entry.  A group already refused is reported by the lint's own rules."""
    if not struct_alloc_types(decls):
        return
    groups = witness_groups(src, decls)
    if not groups:
        return
    gb_types = witness_global_types(src, decls)
    prefix = re.compile(re.escape(name) + r":([0-9]+): ")

    def decl_of(line: int) -> str:
        return next((d.name for d in decls if d.line <= line <= (d.end_line or d.line)), "")

    refused = {int(m.group(1)) for x in problems if (m := prefix.match(x))}
    types = struct_alloc_types(decls)
    # a group with no entry, or with an entry for a type no allocation declares (a type with no table to read)
    candidates = {g: ls for g, ls in groups.items() if not any(n in refused for n in ls) and witness_type_of(src, decls, gb_types, g[0], g[1]) not in types}
    if not candidates:
        return
    for abl in _ablated_texts(text, decls):
        for x in _lint_vpr_once(abl, map_text, name, map_name):
            m = prefix.match(x)
            if m is None:
                continue
            line = int(m.group(1))
            key = (decl_of(line), _receiver_of_line(src.code[line - 1]) if 1 <= line <= len(src.code) else "")
            if key in candidates and line in candidates[key]:
                at = witness_type_of(src, decls, gb_types, key[0], key[1])
                head = "program_start" if key[1].startswith("GB_") else key[0]
                if at is None:
                    add(min(candidates.pop(key)), f"the rows of `{key[1]}` in `{key[0]}` are read under a structure type's table, and no type witness entry names `{key[1]}` "
                                                  f"(`// {WITNESS_TOKEN} {key[1]}=struct_<id>_<tag>` at the end of the head of `{head}`; decision 0064 item 17)")
                else:
                    add(min(candidates.pop(key)), f"the rows of `{key[1]}` in `{key[0]}` are read under a structure type's table, and its type witness entry names `{at}`, "
                                                  f"which no `alloc_{at}` method of the file declares (decision 0064 item 17)")


def _allocation_variants(src: Source, decls: list[Decl]) -> list[frozenset[str]]:
    """The groups of the unit's structure allocations (`struct_<n>_<tag>`) that give the same effective tables (`scalar_array_members`, `element_array_members`: a member key that two
    allocations state with two pairs is read from the selected allocation only), one group per different table.  A unit with no such collision has one group: every allocation, selected
    alone, gives the table the whole unit gives."""
    global _ONLY_ALLOC
    names = [d.name[len(ALLOC_PREFIX):] for d in decls
             if d.kind == "method" and d.name.startswith(ALLOC_PREFIX) and STRUCT_ALLOC_RE.match(d.name[len(ALLOC_PREFIX):])]
    groups: dict[str, set[str]] = {}
    try:
        for n in names:
            _ONLY_ALLOC = frozenset({n})
            sig = repr((sorted(scalar_array_members(src, decls).items()), sorted(element_array_members(src, decls)[0].items())))
            groups.setdefault(sig, set()).add(n)
    finally:
        _ONLY_ALLOC = None
    return [frozenset(g) for _sig, g in sorted(groups.items())]


_RECEIVER_CALL_RE = re.compile(r"(?<![\w$'])(?:block_of|member|offset_of|lvloc)\(|(?=GB_[\w$']+\(\))")


def _balanced_first_argument(text: str, start: int) -> str:
    """The first argument of the call whose `(` is just before `start` in `text` (up to the top-level comma or the closing parenthesis)."""
    depth = 0
    for i in range(start, len(text)):
        c = text[i]
        if c == "(":
            depth += 1
        elif c == ")":
            if depth == 0:
                return text[start:i]
            depth -= 1
        elif c == "," and depth == 0:
            return text[start:i]
    return text[start:]


def _receiver_of_line(code: str) -> str:
    """The RECEIVER a line of Viper speaks about, for `lint_vpr`'s tied groups: the first argument of the line's first `block_of(`, `member(`, `offset_of(` or `lvloc(`, reduced to its root: a
    range's element slot `loc(block_of(X), k)` and a nested structure's slot `loc(member(X, k), 0)` to X, `loc(GB_g(), 0)` and `GB_g()` to `GB_g`, a pointer LOADED through a field
    (`<term>.v_ptr_struct_<n>_<tag>`) stays whole (the field's suffix types it), a variable is itself.  A line with no such call has the empty receiver."""
    norm = norm_viper(code)
    m = _RECEIVER_CALL_RE.search(norm)
    if m is None:
        return ""
    term = _balanced_first_argument(norm, m.end()) if not norm.startswith("GB_", m.end()) else norm[m.end():].split("()", 1)[0] + "()"
    for _ in range(12):
        if (r := re.fullmatch(r"loc\(block_of\((.*)\),[^()]*(?:\([^()]*\))?[^()]*\)", term)) is not None:
            term = r.group(1)
        elif (r := re.fullmatch(r"block_of\((.*)\)", term)) is not None:
            term = r.group(1)
        elif (r := re.fullmatch(r"loc\((member\(.*\)),[^,()]*\)", term)) is not None and ".v_ptr_" not in term:
            term = _balanced_first_argument(r.group(1), len("member("))
        elif (r := re.fullmatch(r"loc\((GB_[\w$']+)\(\),[^()]*\)", term)) is not None:
            return r.group(1)
        elif (r := re.fullmatch(r"(GB_[\w$']+)\(\)", term)) is not None:
            return r.group(1)
        elif (r := re.fullmatch(r"member\((.*)", term)) is not None:
            term = _balanced_first_argument(term, len("member("))
        else:
            break
    return term


def lint_vpr(text: str, map_text: str | None, name: str = "<vpr>",
             map_name: str | None = None) -> list[str]:
    """Problems of one Viper file with its position map (None: the map is missing): the rules of `_lint_vpr_variants` and the type witness's (record 0064 item 17,
    `lint_struct_witness`: the comment is well formed; `lint_witness_needs`: every row group that reads a structure type's table has its entry)."""
    problems = _lint_vpr_variants(text, map_text, name, map_name)
    src = split_source(text)
    decls = declarations(src)
    extra: list[str] = []

    def add_witness(lineno: int, why: str) -> None:
        extra.append(f"{name}:{lineno}: {why}")

    lint_struct_witness(src, decls, add_witness)
    keep = _table_state()
    try:
        lint_witness_needs(text, map_text, name, map_name, src, decls, problems, add_witness)
    finally:
        _restore_table_state(keep)  # the ablated runs leave their tables behind; the module's tables are those of the unit's own run when this returns
    if not extra:
        return problems
    prefix = re.compile(re.escape(name) + r":([0-9]+): ")
    return sorted(set(problems) | set(extra), key=lambda x: (int(m.group(1)) if (m := prefix.match(x)) else 0, x))


def _lint_vpr_variants(text: str, map_text: str | None, name: str = "<vpr>",
                       map_name: str | None = None) -> list[str]:
    """Problems of one Viper file with its position map (None: the map is missing).  A unit whose structure allocations hold two or more
    different tables of array members (the number-keyed tables `scalar_array_members`, `element_array_members`: a member key that two allocations state with two pairs) is judged once
    per table (`_ONLY_ALLOC`), and the runs are combined by TIED GROUP, not by line (record 0064 item 17, the table keyed by type): a group is (the declaration, the RECEIVER of the line,
    `_receiver_of_line`), every line of the declaration that speaks about that receiver, its length facts, its rows and its exit rows alike; a group is explained when ONE table's run
    reports no problem on any line of it, and then none of its lines is a problem; a group that no table explains is reported as the run with the fewest problems in it reports it.  Two
    receivers of one method (p: T*, q: T9*) are two groups, each cleared by its own table; one receiver whose requires state T's count and whose ensures state T9's is one group that no
    table clears.  A group whose root the type witness names (record 0064 item 17) is explained only by the run that holds the type its entry names (`authoritative`).  A unit with no collision is one run and the problems are that run's, as before."""
    global _ONLY_ALLOC
    src = split_source(text)
    decls = declarations(src)
    variants = _allocation_variants(src, decls)
    if len(variants) < 2:
        return _lint_vpr_once(text, map_text, name, map_name)
    runs: list[list[str]] = []
    try:
        for v in variants:
            _ONLY_ALLOC = v
            runs.append(_lint_vpr_once(text, map_text, name, map_name))
    finally:
        _ONLY_ALLOC = None
    prefix = re.compile(re.escape(name) + r":([0-9]+): ")

    def decl_of(line: int) -> str:
        for d in decls:
            if d.line <= line <= (d.end_line or d.line):
                return d.name
        return ""

    def group_of(line: int) -> tuple[str, str]:
        return decl_of(line), _receiver_of_line(src.code[line - 1]) if 1 <= line <= len(src.code) else ""

    # the groups with a problem in some run, and each run's problems per group
    per_run: list[dict[tuple[str, str], list[str]]] = []
    for r in runs:
        d: dict[tuple[str, str], list[str]] = {}
        for x in r:
            m = prefix.match(x)
            d.setdefault(group_of(int(m.group(1))) if m else ("", "<no line>"), []).append(x)
        per_run.append(d)
    out: list[str] = []
    # Audit round L3, finding 1 (FAIL CLOSED): a run's silence about rows it did not READ is no explanation.  `lint_globals` reads the rows of `program_start` group by group and, at a group it cannot
    # read under the run's table, stops (`array_global_group`: "one report: the rest of the rows are not read"), so the lines of `program_start` after the first problem a run reports there are
    # UNREAD by that run.  A group of `program_start` is cleared only by a run that READ every line of it (all before the run's first problem in `program_start`) and reports no problem in it; a group
    # that no run reads and clears is reported (the problems of the run that read it with the fewest, or, when no run read it, a line that says so).
    ps_decl = next((d for d in decls if d.kind == "method" and d.name == PROGRAM_START), None)
    ps_stop: list[int] = []
    for r in runs:
        lines = [int(m.group(1)) for x in r if (m := prefix.match(x))]
        inside = [ln for ln in lines if ps_decl is not None and ps_decl.line <= ln <= (ps_decl.end_line or ps_decl.line)]
        ps_stop.append(min(inside) if inside else 1 << 60)
    ps_lines: dict[tuple[str, str], list[int]] = {}
    if ps_decl is not None:
        for ln in range(ps_decl.line, (ps_decl.end_line or ps_decl.line) + 1):
            if src.code[ln - 1].strip():
                ps_lines.setdefault(group_of(ln), []).append(ln)  # the lines with no receiver (a row that names no block, `ensures false`, the header, `decreases _`) are one group of their own
    gb_types = witness_global_types(src, decls)
    def authoritative(g: tuple[str, str]) -> list[int]:
        """The runs that may explain the group `g` (record 0064 item 17, question 433, as settled after audit rounds LW and LW2): a group whose root the type witness names is explained by the run whose
        table is its type's (the runs of the variants that hold the type), never by another table's run (no fallback), and is cleared when that run finds no problem on any line of the group.  The
        types of the pointers the group's lines load take no part (the withdrawn load clause: two colliding types never share a run, so it refused verified programs the base lint accepts; loaded pointers
        are outside Part W).  A group with no entry, or whose entry's type has no allocation (it reads no table: question 432), is explained by any run, as before.  This is never weaker than the fourth
        session's lint (one run, any run, clears the whole group) and stricter only where the entry's own type's table refuses the group."""
        t = witness_type_of(src, decls, gb_types, g[0], g[1])
        own = [i for i, v in enumerate(variants) if t is not None and t in v]
        return own or list(range(len(runs)))

    for g in sorted({g for d in per_run for g in d} | set(ps_lines)):
        counts = [len(d.get(g, [])) for d in per_run]
        allowed = authoritative(g)
        if g in ps_lines:
            last = max(ps_lines[g])
            read = [i for i in allowed if last < ps_stop[i] or (counts[i] and min(ps_lines[g]) <= ps_stop[i])]
            clear = [i for i in read if counts[i] == 0 and last < ps_stop[i]]
            if clear:
                continue  # a table's run read every line of the group and found no problem
            shown = [i for i in read if counts[i]] or [i for i in allowed if counts[i]]
            if shown:
                best = min(shown, key=lambda i: counts[i])
                out.extend(per_run[best][g])
            if not any(counts[i] for i in read) or not shown:
                out.append(f"{name}:{min(ps_lines[g])}: the rows of this `program_start` group (receiver `{g[1]}`) are read by no table's run: every run stops reading `program_start` at a group it cannot read "
                           "(`array_global_group`: the rest of the rows are not read) before this group is complete, so none explains it (audit round L3, finding 1: a silent run is not an explanation)")
            continue
        if any(counts[i] == 0 for i in allowed):
            continue  # one table explains every line of the group (the type's own, for a group with a witness entry)
        best = min(allowed, key=lambda i: counts[i])
        out.extend(per_run[best][g])
    return sorted(set(out), key=lambda x: (int(m.group(1)) if (m := prefix.match(x)) else 0, x))


def _lint_vpr_once(text: str, map_text: str | None, name: str = "<vpr>",
                   map_name: str | None = None) -> list[str]:
    """One run of `lint_vpr` over the tables that `_ONLY_ALLOC` lets the readers see."""
    src = split_source(text)
    problems: list[str] = []
    decls = declarations(src)
    _TYPE_TABLE_CACHE.clear()
    _load_tables(src, decls)
    global _GB_TABLE_TYPES, _DEFAULT_TABLES
    _GB_TABLE_TYPES = {r: t for r, t in witness_global_types(src, decls).items() if t in struct_alloc_types(decls)}  # reset for every unit (record 0064 item 17, the type witness): only a type with a table
    _DEFAULT_TABLES = _table_snapshot()

    def add(lineno: int, why: str) -> None:
        problems.append(f"{name}:{lineno}: {why}")

    for lineno, (code, comment) in enumerate(zip(src.code, src.comments), start=1):
        if m := INHALE_WORD_RE.search(code):
            tag = INHALE_TAG_RE.search(comment) if comment else None
            if tag is None:
                add(lineno, f"`{m.group(1)}` without `// cerastes:inhale-ok <reason>` "
                            "(invariant 4)")
            elif not tag.group("reason"):
                add(lineno, "`// cerastes:inhale-ok` needs a reason")
    for lineno, raw in enumerate(text.split("\n"), start=1):
        # record 0067 item 15 (h): the lexical gate on the RAW lines (G, never marked)
        if "\r" in raw:
            add(lineno, "a carriage return: Silicon's line comment ends at `\\n` only, so a `\\r` lets the lint and Silicon read different comments and hide an `inhale` (invariant 4; record 0067 item 15 (h)); the encoder writes none")
        if "/*" in raw or "*/" in raw:
            add(lineno, "`/*` or `*/`: a block comment is read differently by the lint and by Silicon (`/*/`, `*/*`, a comment that spans lines) and can hide an `inhale` or an inhale-exhale `[A, B]` "
                        "(invariant 4; record 0067 item 15 (h)); the encoder writes none")
        if STRING_OR_ANNOTATION_RE.search(raw) and not raw.lstrip(" \t").startswith("//"):
            add(lineno, "`\"` or `@`: a Viper string literal or annotation can hold `//` or `/*` and hide an `inhale` or an inhale-exhale `[A, B]` from every rule that reads the code "
                        "(invariant 4; record 0067 item 15 (h)): the encoder writes neither, so a line with one that does not start with `//` is refused")
    for lineno, code in enumerate(src.code, start=1):
        # record 0067 item 15 (a): a G rule, never marked and independent of the row rules: an inhale-exhale assertion `[A, B]` is `inhale A` where it is assumed
        # (invariant 4 by another spelling), so any `[` in the code that is not `old[<label>]` or a `forperm`'s `[r.f]` is refused
        rest = BRACKET_ALLOWED_RE.sub("", code)
        if PRED_FORPERM_ROW_RE.match(code):
            rest = PRED_FORPERM_BRACKET_RE.sub("", rest)
        if "[" in rest:
            add(lineno, "`[`: an inhale-exhale assertion `[A, B]` assumes `A` where its clause is assumed (invariant 4; record 0067 item 15); "
                        "only `old[<label>](e)` and a `forperm`'s `[r.f]` may bracket")
    for lineno, code in enumerate(src.code, start=1):
        # record 0067 item 15 (i) and (j), audit A5r3: two G rules on the code (comments taken out), never marked
        if DIGIT_GLUED_RE.search(code):
            add(lineno, "a number directly followed by a letter: `0inhale` is `0` then `inhale` to Silicon but one token to the lint's word patterns, so a keyword glued to a number is hidden "
                        "(invariant 4; record 0067 item 15): the encoder writes none")
        if DEFINE_WORD_RE.search(code):
            add(lineno, "`define`: a macro can rename a domain function (`define offset_of(p) (0)`) and so change what every row means (invariant 4; record 0067 item 15): the encoder writes none")
    ghost_domain_decls = ghost_domains(src, decls)
    for d in decls:
        if d.kind == "import":
            add(d.line, "`import`: an emitted file is self-contained (the lint reads only this "
                        "file, so an imported one would escape it)")
        elif d.kind == "domain":
            if d.name in ghost_domain_decls:
                lint_ghost_domain(src, d, add)
            elif not lint_domain(src, d, add):
                add(d.line, f"`domain {d.name}`: the prelude has no domains but the memory model's `domain Block` "
                            "with `// cerastes:domain-ok <record>` right above it (decision 0012 item 11, "
                            "decision 0028 item 2) and the ghost domains of an `f__wf` method with "
                            "`// cerastes:domain-ok 0061` (decision 0061 item 11)")
        elif d.kind == "function" and not d.has_body:
            add(d.line, f"bodyless `function {d.name}`: functions need bodies "
                        "(decision 0012 item 11)")
        elif d.kind == "method" and not d.has_body:
            tag = trusted_tag(src, d.line)
            if tag is None:
                add(d.line, f"bodyless `method {d.name}` without `// cerastes:trusted-contract "
                            "<reason>` (decision 0012 item 1)")
            elif not tag.group("reason"):
                add(d.line, "`// cerastes:trusted-contract` needs a reason")
    ok_axioms = tagged_axiom_lines(src, decls, add)
    for lineno, code in enumerate(src.code, start=1):
        if re.search(r"\baxiom\b", code) and lineno not in ok_axioms:
            add(lineno, "`axiom`: the prelude has no axioms but the ones of the memory model's Block domain, "
                        "each with `// cerastes:axiom-ok <record>` right above it (decision 0012 item 11, "
                        "decision 0028 item 2)")
        if NEW_RE.search(code):
            add(lineno, "`new(...)`: its result is not `WF` (decision 0028 item 2); objects come from the "
                        "trusted `alloc_T` methods")

    methods = {d.name for d in decls if d.kind == "method"}
    call_re = CallStatement()
    check_lines: dict[int, str] = {}
    declaration_lines = {d.line for d in decls}
    measures = decreases_measures(src)
    exempt_ensures = bit_range_ensures_lines(src, decls)
    call_word_re = re.compile(r"(?<![\w$'])(" + "|".join(map(re.escape, sorted(methods))) + r")\s*\(") \
        if methods else None
    for lineno, code in enumerate(src.code, start=1):
        # every check is on its own line (decision 0012 item 13), so that its map entry
        # is the line: a keyword that does not start its line, or a second one, hides one
        words = list(CHECK_WORD_RE.finditer(code))
        for k, w in enumerate(words):
            if k > 0 or code[:w.start()].strip():
                add(lineno, f"`{w.group(1)}` does not start its line: every check is on its "
                            "own line (decision 0012 item 13)")
        if m := CHECK_LINE_RE.match(code):
            if lineno in exempt_ensures:
                pass  # the range postcondition of a bitwise prelude function: no map entry
            elif m.group(1) == "decreases" and measures[lineno] in ("", "_"):
                pass  # an empty measure (a method outside any recursion) or `_` (trusted) is no check
            else:
                check_lines[lineno] = m.group(1)
        elif lineno not in declaration_lines and call_word_re is not None \
                and (c := call_word_re.search(code)):
            if (m := call_re.match(code)) and m.group("name") in methods:
                check_lines[lineno] = f"call of {m.group('name')}"
            else:
                add(lineno, f"the call of method `{c.group(1)}` is not alone on its line: every "
                            "call is a statement of its own (decision 0012 item 13)")

    lint_termination_clauses(src, decls, add, measures)
    lint_pure_functions(src, decls, add)
    lint_pf_applications(src, decls, add)
    lint_pg_applications(src, decls, add)
    lint_getters(src, decls, add)
    lint_inert_functions(src, decls, add)
    lint_prelude_decreases(src, decls, add)
    lint_prelude_closure(src, decls, add)
    lint_pf_wf_methods(src, decls, add)
    lint_pf_result_tags(src, decls, add)
    pf_requires = lint_pf_requires(src, decls, add)
    lint_jumps(src, decls, add)
    lint_flags(src, add)
    lint_remainders(src, decls, add)
    lint_allocations(src, decls, add)
    lint_array_allocations(src, decls, add)
    lint_array_copy_calls(src, decls, add)
    lint_scope_exits(src, decls, add)
    lint_copy_source_rows(src, decls, add)
    lint_range_length_facts(src, decls, add)
    lint_offset_calls(src, decls, add)
    lint_offset_loops(src, decls, add)
    lint_block_length_facts(src, decls, add)
    lint_index_length_facts(src, decls, add)
    lint_contract_length_counts(src, decls, add)
    lint_duplicate_quantified_clauses(src, decls, add)
    lint_integer_range_consistency(src, decls, add)
    lint_body_global_cells(src, decls, add)
    lint_body_index_rows(src, decls, add)
    has_globals, global_facts = lint_globals(src, decls, add)
    quantified = classify_quantified_lines(src, decls)
    lint_ghost_amounts(src, decls, add, quantified.wildcard_rows | frozenset(n for n, (why, wild) in pf_requires.items() if wild and why is None) | pg_wildcard_rows(src, decls))
    lint_ghost_domain_use(src, decls, ghost_domain_decls, add)
    lint_perm_locals(src, decls, add)
    lint_owner_loop_ghosts(src, decls, add)
    lint_loop_entry_ghosts(src, decls, add)
    lint_abp_ghosts(src, decls, add)
    lint_carrier_clauses(src, decls, add)
    lint_owning_global_tags(src, decls, add)
    lint_ghost_refs(src, decls, add)
    loop_rows = frozenset(e.vpr_line for e in (parse_map(map_text, "")[0] if map_text is not None else [])
                          if e.message.startswith(LOOP_LEAK_ROW_MESSAGE))
    entries_for_predicates = parse_map(map_text, "")[0] if map_text is not None else None
    predicate_lines = lint_predicates(src, decls, entries_for_predicates, add)
    forperm_lines = lint_heap_token(src, decls, add, loop_rows, predicate_lines)
    view_lines: set[int] = set()
    lint_views(src, decls, add, has_globals, global_facts, view_lines)
    lint_marked_kept_rows(src, decls, add)

    if map_text is None:
        lint_quantified_rows(src, decls, None, add, user=quantified, view_lines=view_lines)
        problems.append(f"{name}: no position map ({map_name or name + MAP_SUFFIX})")
        return problems
    entries, map_problems = parse_map(map_text, map_name or name + MAP_SUFFIX)
    problems += map_problems
    lint_quantified_rows(src, decls, entries, add, map_name or name + MAP_SUFFIX, user=quantified, view_lines=view_lines)
    lint_not_invalidating_rows(src, decls, entries, add)
    by_line: dict[int, list[MapEntry]] = {}
    for e in entries:
        by_line.setdefault(e.vpr_line, []).append(e)
    for lineno, kind in sorted(check_lines.items()):
        if lineno not in by_line:
            add(lineno, f"`{kind}` line has no entry in the position map")
            continue
        allowed = KIND_IDS["call" if kind.startswith("call of ") else kind]
        for e in by_line[lineno]:
            if e.error_id not in allowed:
                problems.append(f"{map_name or name + MAP_SUFFIX}:{e.map_line}: the entry for "
                                f"{name} line {lineno} has the Viper error id `{e.error_id}`, "
                                f"which a `{kind}` line cannot produce (expected "
                                + " or ".join(f"`{i}`" for i in sorted(allowed)) + ")")
    lint_pf_rows(src, decls, by_line, add, map_name or name + MAP_SUFFIX)
    for lineno in sorted(forperm_lines):
        for e in by_line.get(lineno, []):
            if e.category != "leak":
                problems.append(f"{map_name or name + MAP_SUFFIX}:{e.map_line}: the entry for {name} line {lineno}, a `forperm` "
                                f"assertion, has the category `{e.category}`: `forperm` is only a `leak` row (decision 0047 item 7)")
    nlines = len(src.code) - (1 if src.code and src.code[-1] == "" and text.endswith("\n") else 0)
    for lineno, group in sorted(by_line.items()):
        if lineno > nlines or not src.code[lineno - 1].strip():
            for e in group:
                problems.append(f"{map_name or name + MAP_SUFFIX}:{e.map_line}: entry for "
                                f"{name} line {lineno}, which is "
                                + ("past the end of the file" if lineno > nlines
                                   else "blank or a comment"))
        ids = [e.error_id for e in group]
        for error_id in sorted({i for i in ids if ids.count(i) > 1}):
            problems.append(f"{map_name or name + MAP_SUFFIX}: line {lineno} has two entries "
                            f"with the Viper error id `{error_id}`")
    return problems


def _top_level_items(measure: str) -> list[str]:
    """The comma-separated items of a `decreases` measure (commas inside brackets do not split)."""
    items, depth, cur = [], 0, ""
    for ch in measure:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            items.append(cur.strip())
            cur = ""
        else:
            cur += ch
    items.append(cur.strip())
    return items


def loop_body_line(src: Source, lineno: int, column: int) -> int:
    """The line of the `{` that opens the body of the `while` at (`lineno`, `column`): a `{` that follows `::` or the `}` of a
    trigger set belongs to a quantifier of an invariant (`forall k: Int :: { loc(b, k) } ...`, decision 0059 item 8), not to the body."""
    tail = ""
    for ln in range(lineno, len(src.code) + 1):
        code = src.code[ln - 1]
        for ch in (code[column:] if ln == lineno else code):
            if ch.isspace():
                continue
            if ch == "{" and not (tail.endswith("::") or tail.endswith("}")):
                return ln
            tail = (tail + ch)[-2:]
    return len(src.code)


def lint_termination_clauses(src: Source, decls: list[Decl], add: Callable[[int, str], None],
                             measures: dict[int, str] | None = None) -> None:
    """Decision 0013 item 5: Silicon checks termination only where a `decreases` clause is present, so every
    method (the `__wf` methods too, with an empty measure) and every `while` has one; and `decreases _`, which
    assumes termination (invariant 4), is allowed only on a bodyless method with the trusted-contract tag.
    A clause is read whole when it runs over several lines (`decreases_measures`)."""
    if measures is None:
        measures = decreases_measures(src)
    for d in decls:
        if d.kind != "method":
            continue
        header_end = d.body_line - 1 if d.has_body else d.end_line
        lines = range(d.line, max(d.line, header_end) + 1)
        clauses = [ln for ln in lines if DECREASES_LINE_RE.match(src.code[ln - 1])]
        if not clauses:
            add(d.line, f"`method {d.name}` has no `decreases` clause: Silicon checks termination only "
                        "where one is present (an empty `decreases` for a method outside any recursion, "
                        "decision 0013 item 5)")
    for lineno, measure in sorted(measures.items()):
        if measure == "_":
            owner = next((d for d in decls if d.line <= lineno <= d.end_line), None)
            ok = (owner is not None and owner.kind == "method" and not owner.has_body
                  and trusted_tag(src, owner.line) is not None)
            if not ok:
                add(lineno, "`decreases _` assumes termination (invariant 4): it is allowed only on a "
                            "bodyless method that carries `// cerastes:trusted-contract <reason>`")
        if "*" in _top_level_items(measure):
            add(lineno, "`decreases *` assumes termination (invariant 4, decision 0013): Silicon "
                        "does not check the termination of what carries it; the emitter produces "
                        "a measure, an empty `decreases`, or `decreases _` on a trusted bodyless method")
        if re.search(r"(?<![\w$'])if(?![\w$'])", measure):
            add(lineno, "conditional `decreases <measure> if <condition>` is not allowed (decision 0013): "
                        "termination is checked only where the condition holds, so the measure must be "
                        "unconditional")
    for lineno, code in enumerate(src.code, start=1):
        for _w in WHILE_WORD_RE.finditer(code):
            body = loop_body_line(src, lineno, _w.end())
            if not any(DECREASES_LINE_RE.match(src.code[ln - 1]) for ln in range(lineno, body)):
                add(lineno, "`while` loop without a `decreases` clause: Silicon checks termination only "
                            "where one is present (decision 0013 item 5)")


def lint_jumps(src: Source, decls: list[Decl], add: Callable[[int, str], None]) -> None:
    """Decision 0014 item 9: control flow is structured (a `while` for every cycle).  Silicon
    checks the termination of `while` loops only; a cycle made of a backward `goto`, or a loop
    that a `label ... invariant` introduces, is unchecked, so none is allowed.  Labels are
    per method: the same name in two methods is fine, in one method it is a problem."""
    tokens: list[tuple[str, int]] = []
    for lineno, line in enumerate(src.code, start=1):
        tokens += [(m.group(), lineno) for m in TOKEN_RE.finditer(line)]
    for d in decls:
        if d.kind != "method":
            continue
        labels: dict[str, int] = {}  # name -> line of its first definition
        body = [(t, ln) for t, ln in tokens if d.line <= ln <= d.end_line]
        label_blocks, goto_blocks = block_nesting(body)
        for target, lineno, k_goto, blocks in goto_blocks:
            if target not in label_blocks:
                continue  # an undefined label is Silicon's business
            k_label, inside = label_blocks[target]
            if k_label > k_goto and inside != blocks[:len(inside)]:
                add(lineno, f"`goto {target}` into a block: the label is inside a `{{ ... }}` (a `while` "
                            "body or an `if` or `else` branch) that does not enclose the `goto`; a jump "
                            "may only go outward or stay in its block (it would skip the loop's "
                            "invariant check or the branch's condition; decision 0015)")
        for k, (text, lineno) in enumerate(body):
            nxt = body[k + 1] if k + 1 < len(body) else ("", 0)
            if text == "label" and nxt[0]:
                name = nxt[0]
                if name in labels:
                    add(lineno, f"duplicate `label {name}` in `method {d.name}` (first on line "
                                f"{labels[name]}): a label is defined once per method")
                else:
                    labels[name] = lineno
                after = body[k + 2][0] if k + 2 < len(body) else ""
                if after == "invariant":
                    add(lineno, f"`label {name}` carries an `invariant`: a label with invariants "
                                "is a loop that Silicon does not check for termination "
                                "(decision 0014); loops are `while`")
            elif text == "goto" and nxt[0] in labels:
                add(lineno, f"backward `goto {nxt[0]}` (the label is on line {labels[nxt[0]]}): a "
                            "cycle that Silicon does not check for termination (decision 0014); "
                            "loops are `while`")


FLAG_ASSIGN_RE = re.compile(r"^\s*d_(?P<name>[A-Za-z_$][\w$']*)\s*:=(?P<value>.*)$")
FLAG_ANYWHERE_RE = re.compile(r"(?<![\w$'])d_[\w$']*\s*:=")
FLAG_DECL_INIT_RE = re.compile(r"(?<![\w$'])var\s+d_[\w$']*\s*:\s*Bool\s*:=")
DUMMY_VALUE_RE = re.compile(r"^\s*(?:-?\s*\d+|\(\s*-\s*\d+\s*\)|true|false|null)\s*;?\s*$")
# The flag of an address-taken cell is a field of the cell (decision 0032 item 11): `<recv>.d_<t> := <value>`.
# A global's cell is `loc(GB_<name>(), 0)` (decision 0041 item 4): the same rule, the receiver is that term.
GLOBAL_CELL_RE = r"loc\(\s*GB_[\w$']+\(\)\s*,\s*0\s*\)"
ELEMENT_FLAG_RE = re.compile(r"^\s*loc\(.*\)\s*\.\s*d_[A-Za-z_$][\w$']*\s*:=")
FIELD_FLAG_RE = re.compile(r"^\s*(?P<recv>[A-Za-z_$][\w$']*|" + GLOBAL_CELL_RE + r")\.d_(?P<name>[A-Za-z_$][\w$']*)\s*:=(?P<value>.*)$")


# The owner ghosts of an owning local (decision 0052 item 3) are assigned between its write and its flag: `held_<v> := ...` and
# `tv_<v> := ...` are writes of other variables, so a flag set after them still directly follows the write of its variable.
OWNER_GHOST_ASSIGN_RE = re.compile(r"^\s*(?:held|tv)_[\w$']*\s*:=")


def lint_flags(src: Source, add: Callable[[int, str], None]) -> None:
    """Decision 0019 item 5: the ghost flag `d_<name>` of a local without an initializer is set only by a
    write of that local, and a reset gives the local its dummy value.  A flag that could be set without
    the write would make an `uninitialized` obligation hold for a variable that has no value: the one
    place where a lowering bug turns into a wrong `verified`.  So `d_<name> := true` must follow
    `<name> := ...` directly, `d_<name> := false` must precede `<name> := <literal>` directly, and a flag
    is assigned nothing else.  Neighbours are the previous and next lines that are neither blank nor a
    comment (the emitter writes one statement per line)."""
    lines = [(ln, code) for ln, code in enumerate(src.code, start=1) if code.strip()]
    for k, (lineno, code) in enumerate(lines):
        if FIELD_FLAG_RE.match(code) is None and ELEMENT_FLAG_RE.match(code):
            add(lineno, "the flag of an array element is written through a `Ref` temporary (`t := loc(block_of(a), i)`, then "
                        "`t.v_<t> := ...` and `t.d_<t> := true`), not through `loc(...)` itself: the flag rule reads a "
                        "`<recv>.d_<t> := true` that directly follows `<recv>.v_<t> := ...` with an identifier receiver "
                        "(decision 0059 item 12)")
            continue
        if FLAG_DECL_INIT_RE.search(code):
            add(lineno, "a flag is declared without an initializer (`var d_<name>: Bool`): it holds a value only "
                        "after a reset (decision 0019 item 5)")
        fm = FIELD_FLAG_RE.match(code)
        if fm is not None and len(FLAG_ANYWHERE_RE.findall(code)) == 1:
            recv, name = fm.group("recv"), fm.group("name")
            value = fm.group("value").strip().rstrip(";").strip()
            if ";" in value:
                add(lineno, "an assignment to a flag does not stand alone on its line: the flag rule reads "
                            "one statement per line (decision 0019 item 5)")
            elif value != "true":
                add(lineno, f"`{recv}.d_{name}` is assigned `{value}`: the flag of a cell is assigned only `true`, "
                            "by the write of its value (the allocation gives `false`; decision 0032 item 11, "
                            "decision 0019 item 5)")
            else:
                prev = lines[k - 1][1] if k > 0 else ""
                if not re.match(r"^\s*" + re.escape(recv) + r"\.v_" + re.escape(name) + r"\s*:=", prev):
                    add(lineno, f"`{recv}.d_{name} := true` does not directly follow a write `{recv}.v_{name} := ...`: "
                                "a flag is set only by the write of its cell (decision 0032 item 11, "
                                "decision 0019 item 5)")
            continue
        m = FLAG_ASSIGN_RE.match(code)
        if len(FLAG_ANYWHERE_RE.findall(code)) > (1 if m else 0) or (m is None and FLAG_ANYWHERE_RE.search(code)):
            add(lineno, "an assignment to a flag does not stand alone on its line: the flag rule reads "
                        "one statement per line (decision 0019 item 5)")
            continue
        if m is None:
            continue
        name, value = m.group("name"), m.group("value").strip().rstrip(";").strip()
        if value == "true":
            j = k - 1
            while j > 0 and OWNER_GHOST_ASSIGN_RE.match(lines[j][1]):  # the owner ghosts of an owning local (decision 0052 item 3)
                j -= 1
            prev = lines[j][1] if j >= 0 else ""
            if not re.match(r"^\s*" + re.escape(name) + r"\s*:=", prev):
                add(lineno, f"`d_{name} := true` does not directly follow a write `{name} := ...`: a flag is "
                            "set only by the write of its variable (decision 0019 item 5)")
        elif value == "false":
            nxt = lines[k + 1][1] if k + 1 < len(lines) else ""
            r = re.match(r"^\s*" + re.escape(name) + r"\s*:=(?P<rest>.*)$", nxt)
            if r is None or DUMMY_VALUE_RE.match(r.group("rest")) is None:
                add(lineno, f"`d_{name} := false` is not directly followed by `{name} := <literal>`: a reset "
                            "gives the variable its dummy value (decision 0019 item 5)")
        else:
            add(lineno, f"`d_{name}` is assigned `{value}`: a flag is assigned only `true`, by the write of "
                        "its variable, or `false`, by a reset (decision 0019 item 5)")


def block_nesting(body: list[tuple[str, int]]):
    """({label: (token index, the braces that enclose its first definition)}, [(label, line, token
    index, the braces that enclose the `goto`)]) for the tokens of one method.  A brace is the
    number of its `{` (outermost first); every `{ ... }` counts, the method body, a `while` body,
    an `if` or `else` branch, and also the balanced trigger sets of quantifiers, which are closed
    before any `label` or `goto` that follows them."""
    labels: dict[str, tuple[int, tuple[int, ...]]] = {}
    gotos: list[tuple[str, int, int, tuple[int, ...]]] = []
    stack: list[int] = []
    count = 0
    for k, (text, lineno) in enumerate(body):
        nxt = body[k + 1][0] if k + 1 < len(body) else ""
        if text == "{":
            count += 1
            stack.append(count)
        elif text == "}":
            if stack:
                stack.pop()
        elif text == "label" and nxt:
            labels.setdefault(nxt, (k, tuple(stack)))
        elif text == "goto" and nxt:
            gotos.append((nxt, lineno, k, tuple(stack)))
    return labels, gotos


def trusted_tag(src: Source, line: int):
    """The `cerastes:trusted-contract` tag for the method at `line` (1-based): on
    that line, or in the run of comment-only lines right above it."""
    m = TRUSTED_TAG_RE.search(src.comments[line - 1]) if src.comments[line - 1] else None
    i = line - 2
    while m is None and i >= 0 and not src.code[i].strip() and src.comments[i]:
        m = TRUSTED_TAG_RE.search(src.comments[i])
        i -= 1
    return m


# ---------------------------------------------------------------------------
# Directories, the manifest, the command line
# ---------------------------------------------------------------------------

class LintUsageError(Exception):
    pass


def verify_tests_expect_viper(root: Path | None = None) -> bool:
    """Whether a test of the tree (tests/ and the documentation examples) runs
    `cerastes verify` and must leave Viper behind (`verified` or `error`, in C
    or C++): then an absent or empty build/vpr is a failure."""
    base = ROOT if root is None else root
    paths = [str(base / p) for p in rt.DEFAULT_PATHS if (base / p).is_dir()]
    if not paths:
        return False
    for f in rt.discover(paths).tests:
        exp = rt.read_header(f)
        if isinstance(exp, rt.Expectation) and rt.is_verify_test(f, exp) and rt.vpr_expected(exp):
            return True
    return False


RUN_ID_RE = re.compile(r"^# run-id: (?P<id>\S+)$")


def read_manifest(directory: Path) -> tuple[list[str] | None, str | None, list[str]]:
    """(the manifest's entries or None if there is no MANIFEST, its run id,
    problems).  The first line is `# run-id: <id>`; other `#` lines are comments."""
    path = directory / MANIFEST
    if not path.is_file():
        return None, None, []
    lines = [l for l in path.read_text().split("\n") if l.strip()]
    problems = []
    run_id = None
    if lines and (m := RUN_ID_RE.match(lines[0])):
        run_id = m.group("id")
        lines = lines[1:]
    else:
        problems.append(f"{path}: the first line is not `# run-id: <id>`: the files cannot be "
                        "tied to a run")
    entries = [l for l in lines if not l.startswith("#")]
    seen: set[str] = set()
    for e in entries:
        if e.startswith("/") or ".." in Path(e).parts or not e.endswith(".vpr"):
            problems.append(f"{path}: `{e}` is not a path of a .vpr file below the directory")
        if e in seen:
            problems.append(f"{path}: `{e}` is listed twice")
        seen.add(e)
    return entries, run_id, problems


def lint_directory(directory: Path, expect_viper: Callable[[], bool] | None = None
                   ) -> tuple[list[str], int, str | None, str | None]:
    """(problems, number of .vpr files linted, a note, the run id) for a directory;
    `expect_viper` (default: verify_tests_expect_viper) says whether the tree has
    a verify test that must leave Viper behind."""
    if expect_viper is None:
        expect_viper = verify_tests_expect_viper
    problems: list[str] = []
    files = sorted(p for p in directory.rglob("*.vpr") if p.is_file()) if directory.is_dir() else []
    manifest, run_id, manifest_problems = read_manifest(directory)
    problems += manifest_problems
    if manifest is None and not files:
        if expect_viper():
            return [f"{directory}: no {MANIFEST} and no .vpr file, but a verify test of the "
                    "tree expects Viper (run scripts/run_tests.py first)"], 0, None, None
        return [], 0, "no emitted Viper to lint", None
    if manifest is not None:
        if not manifest:
            problems.append(f"{directory / MANIFEST}: the manifest is empty: an empty set "
                            "must not pass")
        for e in manifest:
            if not (directory / e).is_file():
                problems.append(f"{directory / MANIFEST}: `{e}` is listed but not there "
                                f"(fewer files than the {len(manifest)} the run expects)")
    elif files:
        problems.append(f"{directory}: .vpr files but no {MANIFEST}: they cannot be tied to the "
                        "current run (a stale or partial directory)")
    if manifest is not None:
        listed = set(manifest)
        for f in files:
            if f.relative_to(directory).as_posix() not in listed:
                problems.append(f"{f}: not listed in the current {MANIFEST} (run "
                                f"{run_id or '?'}): a stale file, or one from a partial run")
    if not files:
        problems.append(f"{directory}: no .vpr file to lint")
    tokens, tokens_error = token_check_files(files)
    if tokens_error is not None:
        problems.append(f"{directory}: {tokens_error} (record 0067 item 17)")
    for f in files:
        # a tool that cannot run is reported once for the directory, not once per file
        problems += lint_file(f, tokens, tokens_error, quiet_tool_error=True)
    return problems, len(files), None, run_id


def read_raw(path: Path) -> str:
    """The text of `path` WITHOUT newline translation (`newline=""`): `read_text` turns a lone `\\r` into `\\n`, which Silicon's lexer does not (record 0067 item 15 (h), audit A5r2)."""
    with path.open(encoding="utf-8", newline="") as f:
        return f.read()


# Record 0067 item 17: the token-level check on Silicon's own parser, a G rule of `lint_file` (never marked), on in both lint
# commands of check.sh; scripts/test_lint_viper.py switches it off for its many text-only cases and scripts/test_viper_tokens.py tests it.
TOKEN_CHECK = True


def code_view(text: str) -> list[str]:
    """The lines the lint's rules match on (comments taken out): what the token-level check compares with Silicon's leaves."""
    return split_source(text).code


def token_check_files(paths: list[Path]) -> tuple[dict[str, list[str]], str | None]:
    """(the token-level problems of each file by `str(path)`, why the tool could not run or None): a tool that cannot run is a refusal."""
    if not TOKEN_CHECK or not paths:
        return {}, None
    from viper_tokens import token_check as tc  # lazy: a lint copy without the tool still imports

    try:
        return tc.check_files(paths, code_view), None
    except tc.TokenToolError as err:
        return {}, str(err)


def lint_file(path: Path, tokens: dict[str, list[str]] | None = None, tokens_error: str | None = None,
              quiet_tool_error: bool = False) -> list[str]:
    """The problems of one file.  `tokens` and `tokens_error` are `token_check_files`' answer for a batch of files
    (one JVM for the batch); without them the token-level check runs on this file alone.  A batch's caller reports
    the tool's error once and passes `quiet_tool_error`."""
    mapf = path.with_name(path.name + MAP_SUFFIX)
    try:
        text = read_raw(path)
    except (OSError, UnicodeDecodeError) as err:
        return [f"{path}: cannot read ({err})"]
    map_text = read_raw(mapf) if mapf.is_file() else None
    problems = lint_vpr(text, map_text, str(path), str(mapf))
    if TOKEN_CHECK:
        if tokens is None and tokens_error is None:
            tokens, tokens_error = token_check_files([path])
        if tokens_error is not None:
            if not quiet_tool_error:
                problems.append(f"{path}: {tokens_error} (record 0067 item 17)")
        elif tokens is not None and str(path) in tokens:
            problems += tokens[str(path)]
        else:
            problems.append(f"{path}: no token-level result for the file (record 0067 item 17)")
    return problems


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("paths", nargs="*", help="directories or .vpr files (default: build/vpr)")
    args = parser.parse_args(argv)
    paths = [Path(p) for p in args.paths] or [ROOT / DEFAULT_DIR]
    problems: list[str] = []
    linted = 0
    notes: list[str] = []
    runs: list[str] = []
    # the files named on the command line go through one JVM of the token-level check
    tokens, tokens_error = token_check_files([p for p in paths if p.is_file() and p.suffix == ".vpr"])
    if tokens_error is not None:
        problems.append(f"lint_viper: {tokens_error} (record 0067 item 17)")
    for p in paths:
        if p.is_dir() or (not p.exists() and not args.paths):
            try:
                probs, n, note, run_id = lint_directory(p)
            except rt.UsageError as err:
                print(f"lint_viper: {err}", file=sys.stderr)
                return 2
            problems += probs
            linted += n
            if note:
                notes.append(note)
            if run_id:
                runs.append(run_id)
        elif p.is_file() and p.suffix == ".vpr":
            problems += lint_file(p, tokens, tokens_error, quiet_tool_error=True)
            linted += 1
        else:
            print(f"lint_viper: {p}: not a directory or a .vpr file", file=sys.stderr)
            return 2
    for line in problems:
        print(line)
    if problems:
        print(f"lint_viper: {len(problems)} problems in {linted} files")
        return 1
    if notes and linted == 0:
        print(f"lint_viper: {notes[0]}")
    else:
        print(f"lint_viper: {linted} files clean" + (f" (run {', '.join(runs)})" if runs else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
