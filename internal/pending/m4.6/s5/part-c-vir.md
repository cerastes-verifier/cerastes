# Part C, the VIR side (il-analyst-c): record 0075 items 8 to 11 and 18 (C1 in detail, C2 as constraints)

Status: design, written before any code (no edit under `src/`, `include/`, `scripts/`, `tests/`; nothing built). [R] = read in code or output I
produced this session (file:line or file); [I] = inferred, not run. Line numbers are of the worktree at `1c9b5526` (m4.6) and drift.

**Evidence.** The Viper below is **hand-emitted** by `build/m4.6/s5/il-analyst-c/gen_c1.py` (and `gen_mix.py`; S61's `lib.py`/`gen_a.py` copied into
`il-analyst-c/lib/`), run through Silicon at the worktree's pins (`il-analyst-c/run.sh`: `setsid timeout`, one or two at a time; times in
`il-analyst-c/runs.log`, outputs `exact/*.out`). 30 fixtures in `il-analyst-c/exact/`: every positive verifies, every twin fails at the row it
should and at no other (section 6). They are not the tool's output (the encoder cannot print literals yet): the lines marked **NEW** in section 2
are the text the lowering must print; the call rows of a string call (`call_rows`) are S61's/Part B's, copied.
Today's emitted shapes I based them on: `il-analyst-c/probes/g1.vpr` (a global array read), `sg.vpr` (a string call on a global array, case (iii)),
`sc.vpr` (a global with an `owns` atom).

## 0. Outcome and the decisions the orchestrator must take

C1 is buildable as record 0075 items 8 to 10 say, with **seven changes to the record's text or the plan** (each justified in the section named):

1. **One literal block per source occurrence (per value site), not per distinct byte content** (section 7; the orchestrator's soundness point 1). With one
   `LIT_k` per content, `p = "abc"; q = "abc"; check(p == q)` **verifies** (`exact/c1_same_oneblock_eq.vpr`, 2.7 s [R]); with one per occurrence both
   `p == q` and `p != q` fail (`c1_same_twoblocks_eq_fail`, `_ne_fail`, each one error at the check [R]). `L` counts occurrences (blocks); the cost is
   one more group of rows per occurrence in every holder that names or reaches it. **I choose per occurrence.** Record 0075 item 8's sentence "each distinct byte content
   is one literal block" is to be amended to "each literal at a value site is one literal block".
2. **The holders are computed from the VIR, not written as atoms by the encoder** (section 1.4). The record says "through the encoder's call edges". The
   encoder's only duty is to create the blocks and the `LiteralAddr` nodes; `vir::literal_holders(const Program&)` computes, for every function, the
   literals it names plus those of every function it calls (least fixed point over `Call` nodes), once, for `check_program` and the lowering alike.
   A missed edge becomes impossible rather than a `permission` error at a call. No encoder code can get an edge wrong.
3. **Fixed `write / (L + 1)`, no ghost amount formals** (section 2.3). A literal's group is a fixed-share row group (not an `Atom` of the contract
   lists): no `Perm` formal, no site key, no partner, no "unsequenced" or separation rule is touched.
4. **No `|| lvloc(block_of(p)) == lvloc(block_of(LIT_k()))` disjunct on the liveness row of a use** (S61's fixtures had it) and **no call-site
   `assert forall ... acc(..., write / D)` rows** (S61's `main` had them): measured unnecessary (section 2.7; every positive verifies without them).
5. **A literal's value lowers to `LIT_k()`; a pointer into it at a constant offset is the existing `ElemAddr` over it** (section 1.1). Only the string
   argument gets a new shape (`StrRoot::LiteralConst`, `StrRoot::LiteralBlock`, section 1.3).
6. **A write through a pointer into a literal fails with the store's existing `permission` row** (Silicon proves no `write`): the text "writes to a
   string literal" is on the rows whose address root is a `LiteralAddr` itself; for any other pointer the existing text gets a suffix in a unit with literals
   (section 2.8). Item 8's wording "a write through any pointer into a literal" cannot name the literal for a pointer the lowering does not know.
7. **A literal returned by a callee or read back from memory fails on the liveness row (`lifetime`), not `permission`**, like every pointer no atom covers (section 2.7);
   the S61 disjunct would not change that (it only helps a pointer *provably* in a literal block, which is always in a holder). The record's "(not readable there:
   `permission`)" is to be read as "not readable there". Orchestrator: say if the owner wants `permission` (then every dereference row of a unit with literals needs a
   different row; I advise against it).

Open (needs an answer, default stated): **a size limit on one literal** (section 6.3; default none, as record 0075 S61 (b): 256 bytes 12 s; a 4 KB literal is a timeout, which is fail closed).

## 1. The VIR additions (all appended; a program with no literal lowers byte for byte as before)

### 1.1 The block, its node and the table

```cpp
// vir.h (new, after Global)
// Record 0075 items 8 to 10: ONE string literal at a value site (the encoder makes one per occurrence, section 7).  A pointer constant `LIT_<id>()` at an unknown
// offset of an unknown static block that holds at least `size()` cells.  `bytes` are the literal's content as EDG holds it (unsigned, 0 .. 255, an embedded zero
// kept, NO terminator); the terminator is added by `cells()`.  The cell values are the signed 8-bit reading (Part A's rule: a byte >= 128 is the byte minus 256),
// computed in ONE place (`literal_cell`, below), never by the encoder.
struct Literal
{
    int id {0};                  // 1-based, the Viper name `LIT_<id>`; unique in the Program; ids are consecutive from 1 (check_program)
    std::vector<int> bytes;      // 0 .. 255 each
    Type element;                // the character type of the cells: exactly `char` (Int, 8 bits, signed): `signed char`'s and plain `char`'s `schar` cell
    SrcLoc loc;                  // the first value site (the position of the `program_start` rows)
    size_t size() const { return bytes.size() + 1U; }   // the cells, terminator included
};
int literal_cell(const Literal& l, size_t i);            // i < size(): the cell value (-128 .. 127); the terminator is 0
// Program (new): `Literal* add_literal(std::vector<int> bytes, Type element, SrcLoc loc)`, `const std::deque<Literal>& literals() const`.
// Expr::Kind (appended after the last kind): `LiteralAddr` -- `literal` (new field `const Literal* literal`), type `Ptr(element)`: the value `LIT_<id>()`,
// a pointer to cell 0 of the literal.  A leaf: no children, reads no memory, no obligation, never null.  c_text: the encoder's (messages only).
// Builder (new): `const Expr* literal_addr(const Literal* l, SrcLoc loc);`
```

Nothing else about a literal's use is new: `"abc"[i]` is `Deref(ElemAddr(LiteralAddr, i, Subscript))`, `&"abc"[1]` is `ElemAddr(LiteralAddr, Const 1, Subscript)` and
`"abc" + 1` is `ElemAddr(LiteralAddr, Const 1, Add)`: **both lower to `loc(block_of(LIT_k()), offset_of(LIT_k()) + 1)`** with the existing pointer-arithmetic rows
(the orchestrator's point 2: agreed; the two forms differ only in the spelling of messages). `ElemAddr` over a pointer base is accepted by `check_program`
today and its rows are the pointer's: `!(((offset_of(a) + i) < 0) || (len(block_of(a)) <= (offset_of(a) + i)))`, then the cell's permission and flag rows
(`vir.h:596-603` [R]; S61's `s61_b_index` row). The facts give only `offset_of(LIT) + size <= len(block_of(LIT))` (a lower bound on `len`), so the bound row is
provable for `0 <= i < size` and **not** provable for `i >= size` or a negative `i` (unknown offset): the block's extent is exactly what the permissions
and the byte rows cover (`c1_index_loose_fail`: `i < 14` reads the terminator, fails on the claim `r > 0`; no row proves a read past it) [R].
A pointer local `p = "abc"` is an ordinary `Local` initialized or assigned from `LiteralAddr`; `p == NULL` is `Binary(Eq, p-or-LiteralAddr, Null)`.
**`LIT != null` verifies and `LIT == null` fails** (`c1_null_ne.vpr`, `c1_null_eq_fail.vpr`, 3.3 s each [R]): the facts row's first conjunct
`LIT_k() == loc(block_of(LIT_k()), offset_of(LIT_k()))` plus the prelude's `loc_nonnull` axiom give it (the orchestrator's point 3: confirmed, in a holder or
in `main`; a function that is no holder cannot name the literal).

### 1.2 Where a `LiteralAddr` may stand (check.cpp rule L3)

Code only: a statement's expression, a loop condition, C's `assert` (Ctx Body, LoopCond, Assert); **never** in a `requires`, `ensures`, loop invariant, measure, `check`,
ghost code, under `Old`, in a `pure` function, a predicate, a lemma or a quantifier's body. (Record 0075 item 9 says "annotations"; item 10 names code sites only,
and a literal in an annotation has no encoder site: the backstop is stricter than item 9's wording, which is fail closed.)

### 1.3 The string argument (item 6 (i) and (iv) over a literal)

`enum class StrRoot` gains two values (appended), `struct StrArg` is unchanged (`root` is the `LiteralAddr` node):
- **`LiteralConst`** (case (i)): `args[param]` is exactly `LiteralAddr(k)` or `ElemAddr(LiteralAddr(k), Const c, Subscript|Add)` with `0 <= c <= size - 1`
  (the terminator's own index is allowed: the empty string). The lowering computes the ghost as a constant from the literal's bytes: the distance from `c`
  to the first zero byte at or after `c` (an embedded zero ends it: `"ab\0cd"` has length 2 from 0, and 2 from 3). `c` is read from the argument's shape, so the
  encoder hands over **only the root**, as G2 of Part B asks. Nothing about the ghost is assumed (Part B's G1): every row of the callee's string atom is
  exhaled with it, so a ghost that was wrong could only fail (`c1_embedded_zero_fail`: ghost 13 for a literal whose byte 5 is 0 fails at the non-zero row of the call, 1 error [R]).
- **`LiteralBlock`** (case (iv): a pointer local the encoder tied to a literal, stepped or not): `root` is the `LiteralAddr`, `args[param]` any pointer
  expression of the callee's type. The lowering uses case (iii)'s form with `end = offset_of(LIT_k()) + size`: the marked wildcard read row of `[offset_of(t), end)`
  (map: `permission`, the existing text), `t__0 := str_fz_schar(block_of(t), offset_of(t), end) - offset_of(t)` with the existing `application.precondition`
  (`out-of-bounds`, "the buffer passed as a string is not shown to hold a terminator"). The zero cell is a ground term of the literal's own value row.
  `c1_block_root.vpr` (`p = "abc"; p++; strlen(p)`, ghost 2) verifies in 5.2 s [R]. `str_fz_schar` is printed (once) when a `LiteralBlock` call exists.
A string argument of a literal in any other shape is refused by the encoder (item 6); check.cpp backs it (L5).
A **read-range argument** (`memcmp("abc", ...)`, item 10) needs nothing new: the call lends half of the least of the first cell's two permissions and the
liveness (existing, `lend_amount`) of the **holder's own share**; the range rows (`offset + count <= len`, the quantified permissions) hold for `count <= size`
and fail for a larger count (no permission above the extent) [I for a non-string range; the string call rows are the same code, `c1_ok.vpr` [R]].

### 1.4 The holders (computed)

```cpp
// vir.h/vir.cpp (new): the literals a function holds, ascending ids.
//   named(f)   = the ids of the `LiteralAddr` nodes anywhere in f's body (dead code included, like calls_in_stmt)
//   holders(f) = named(f) union holders(c) for every `Call` node of f's body, c its callee   (least fixed point: recursion and mutual recursion need nothing more)
// A function with no body (a trusted declaration), a `pure` function, a predicate, a lemma and a function whose set is empty hold nothing.  The entry holds ALL of the
// program's literals (program_start gives them to it), whatever its own set is.
std::map<const Function*, std::vector<int>> literal_holders(const Program& p);
```
Built on `calls_in_stmt` (`vir.h:1533`, `vir.cpp:3851`) and a twin `literals_in_stmt/expr` written next to it so that both walk the same nodes (a call or a literal in dead
code makes the function a holder: conservative). **No `Function` field**: the encoder cannot forget a call. `Kind::Call` is the only call node of code (a lemma call is a statement whose `expr` is a `Kind::Call` node, `vir.h` Stmt comment [R]); VIR has no function pointer or indirect call [R: grep of vir.h], so "a function whose address is taken" is not a case.
A `pure` function's `Apply` is a different node and a pure function holds nothing (rule L4), so a call "through" one adds nothing and cannot lose one.

## 2. The exact emitted Viper

`L` = the number of literals in the Program (`prog.literals().size()`); `D = L + 1`; `N` = a literal's `size()` (bytes + terminator); `c_j` = `literal_cell(l, j)`.
Notation `B(k)` = `block_of(LIT_k())`, `O(k)` = `offset_of(LIT_k())`. A binary operator is parenthesized unless it is the whole line (the emitter's rule).

### 2.1 The declaration (prelude)

`domain Block` gets, after the `unique function GB_...` lines and before the first `// cerastes:axiom-ok` comment, one line per literal in id order:
```
  function LIT_1(): Ref
```
`memory_prelude_text` (`prelude.cpp:189`, `:225`) gains a `literals` count parameter next to `globals`; `LProgram` gains `size_t literals`; without literals the text is unchanged (byte for byte).
**No `unique`, no axiom, no `inhale`** (S61 (b); invariant 4): the literal's pointer is an unconstrained `Ref`. The prelude's four axioms are unchanged.
A program with a literal uses the cell type `schar`: `out_.memory = true` and the fields `v_schar`/`d_schar`/`lv` are printed (the existing cell-type bookkeeping: register `schar`).

### 2.2 The facts row (pure; **NEW**)

One row per literal, as S61 (b):
```
((LIT_k() == loc(B(k), O(k))) && (0 <= O(k))) && (((O(k) + N) <= len(B(k))) && (lvloc(B(k)) == loc(B(k), (-2))))
```
e.g. `((LIT_1() == loc(block_of(LIT_1()), offset_of(LIT_1()))) && (0 <= offset_of(LIT_1()))) && (((offset_of(LIT_1()) + 4) <= len(block_of(LIT_1()))) && (lvloc(block_of(LIT_1())) == loc(block_of(LIT_1()), (-2))))` (`exact/c1_ok.vpr` line 35 [R]).
They are hypotheses: the first `ensures` rows of `program_start` after the global facts, and the first `requires` rows of every holder after the global facts row(s)
(**before** the parameters' type ranges, the ghost bounds and the amounts), one per held literal in id order. They are true in the model (a block is long enough for its cells,
its liveness cell is `loc(b, -2)`), never axioms. **No `__wf` method gets any literal row** (a contract cannot name a literal, rule L3): `__wf` is unchanged.
Map: each is an LClause with the two internal checks (`not.wellformed`, `postcondition.violated`) for `program_start`'s ensures, and `clause_checks(facts, f.loc, false, f.c_name)` for a holder's, like the globals' facts (`lower.cpp:32420`).

### 2.3 The group (**NEW**): the rows of one literal, the same text everywhere

In this order, each its own `requires`/`ensures`/`invariant` line (the share is `write / D`):
```
forall k: Int :: { loc(B(k), k) } ((O(k) <= k) && (k < (O(k) + N))) ==> acc(loc(B(k), k).v_schar, write / D)
forall k: Int :: { loc(B(k), k) } ((O(k) <= k) && (k < (O(k) + N))) ==> acc(loc(B(k), k).d_schar, write / D)
forall k: Int :: { loc(B(k), k) } ((O(k) <= k) && (k < (O(k) + N))) ==> loc(B(k), k).d_schar
loc(B(k), O(k) + 0).v_schar == c_0
  ...                                                    (one row per cell, j = 0 .. N - 1; the last is `== 0`, the terminator)
loc(B(k), O(k) + (N-1)).v_schar == 0
acc(lvloc(B(k)).lv, write / D)
```
(the `forall` binder is `k`; `B(k)` in the text above is the literal's block, `block_of(LIT_k())`). A negative value prints `(-87)`. **Built with the existing builders of a range atom**
(`range_perm`, the flag row, `cell_value`) over the root term `low::dom("LIT_k", {})`: no new row shape. `write / D` is `low::perm_div(low::write_perm(), D)` (`lowered.h:166`).
- **Why a fixed share and why it is sound under every overlap.** Two literals may share or overlap storage (C23 6.4.5p7), so the `LIT_` blocks may be the same `Block` at
  different offsets. Every cell is covered by at most `L` groups, each `write / (L + 1)`: at most `L / (L + 1) < write`. A cell therefore **never has `write`**:
  a store's row `perm(v) == write && perm(d) == write` is not provable (`c1_write_fail.vpr`, 1 error [R]). Nobody ever hands out more: `program_start` creates the shares
  once; a holder's `requires` takes one group per held literal and its `ensures` gives the same one back; nothing inhales a literal's permission anywhere else (the lint pins this: section 4).
  A caller holds at least what it hands, so the total over all holders stays at the `program_start` total. Because each group is a *quantified* permission over a
  receiver `loc(B(k), k)` injective in `k` (axiom `loc_inv`), Silicon accepts the overlap (`c1_overlap.vpr`: `"abc"` beside `"bc"`, both read, 3.4 s [R]); it proves
  neither `p + 1 == q` nor `p + 1 != q` (`c1_overlap_eq_fail`, `_ne_fail`, 1 error each at the check [R]).
- **A literal never aliases a global or a heap block as a writer:** a `GB_` block held at `write` plus a literal share exceeds 1 (Silicon deduces the blocks differ); a read-only `GB_` block held at `write / 2` (C2) plus
  a literal share is at most `1/2 + 1/(L+1)`, which for `L = 1` is exactly `write` in the aliased model only; a write still needs `perm == write` in **every** model, so it is unprovable.
  A fresh `alloc_`/`malloc` block holds full permission: aliasing a literal's block would exceed 1, so it is a different block.
- **No type-range row in the group.** The byte rows are exact. I measured the variant with the type-range quantifier (`forall ... ==> -128 <= v <= 127`) at 64 and 256 bytes
  with a variable index and an overflow row: 5.1 s without and 5.8 s with at 64 bytes, 13.9 s and 13.6 s at 256 (`exact/c1_index64_*`, `c1_index256_*`) [R]: no gain, so none (one fewer row shape to pin).
- **One state, no old-rows.** In a loop the group is restated as it stands (a literal's cells never change), so no `old[lh]` row.

### 2.4 `program_start` (**NEW rows**; today's rows unchanged)

Emitted when `has_globals() || has_literals()` (`lower.cpp:1895`: `has_globals()` becomes `has_start()`; the call in `main` at `:32627` likewise). The trusted-reason text is the
existing one with "and literal block" added (it is a comment: one line the lint keys on is the `// cerastes:trusted-contract` prefix [I: the lint reads the method head, not the reason's words; the lint-owner confirms]).
Order of the `ensures` rows: (1) the global facts (existing, first), (2) the literal facts, one per literal (id order), (3) every global's rows (existing, declaration order),
(4) the literal groups, one per literal (id order). With no globals (1) and (3) are absent; `main` calls `program_start()` first as before (the `has_start` test; **the `prog_.globals().front().loc` used for the facts clause must become the first literal's `loc` when there are no globals**, `lower.cpp:1936`).
Each literal's rows carry the two internal checks with the message "the trusted contract of program_start for the string literal `LIT_k`".
Excerpt (`exact/c1_ok.vpr` lines 34 to 73, three literals, `D = 4`; the first group):
```
method program_start()
  ensures ((LIT_1() == loc(block_of(LIT_1()), offset_of(LIT_1()))) && (0 <= offset_of(LIT_1()))) && (((offset_of(LIT_1()) + 4) <= len(block_of(LIT_1()))) && (lvloc(block_of(LIT_1())) == loc(block_of(LIT_1()), (-2))))
  ensures ... (LIT_2, LIT_3 the same)
  ensures forall k: Int :: { loc(block_of(LIT_1()), k) } ((offset_of(LIT_1()) <= k) && (k < (offset_of(LIT_1()) + 4))) ==> acc(loc(block_of(LIT_1()), k).v_schar, write / 4)
  ensures forall k: ... acc(loc(block_of(LIT_1()), k).d_schar, write / 4)
  ensures forall k: ... loc(block_of(LIT_1()), k).d_schar
  ensures loc(block_of(LIT_1()), offset_of(LIT_1()) + 0).v_schar == 97
  ensures loc(block_of(LIT_1()), offset_of(LIT_1()) + 1).v_schar == 98
  ensures loc(block_of(LIT_1()), offset_of(LIT_1()) + 2).v_schar == 99
  ensures loc(block_of(LIT_1()), offset_of(LIT_1()) + 3).v_schar == 0
  ensures acc(lvloc(block_of(LIT_1())).lv, write / 4)
  ...
  decreases _
```
**Vacuity** of `program_start` (Audit C): `main` with `assert false` right after the call fails (`c1_start_vacuity_fail.vpr`, 3.3 s [R]), and at the end of a three-literal `main` (`c1_main_vacuity_fail`, 15 s under load [R]).
The contract is satisfiable because the facts and the groups constrain only `LIT_k()` and its block, and because the sum of shares per cell is at most `L / (L + 1)`.
It stays unsatisfiable only if the lint lets a group appear twice (two copies make `2 / (L+1)` per literal, and `L` overlapping literals could exceed `write`): rule R2 of section 4.

### 2.5 A holder (**NEW rows**)

A function `f` with `H(f) = holders(f)` non-empty (the entry excepted, below) has, in its method (not in `__wf`):
- `requires`: the global facts (existing), **then the literal facts of `H(f)`** (id order), then the existing prologue rows (parameters' ranges, the string ghost bounds, the amount rows, WF), **then
  the groups of `H(f)`** (id order), then the user's clauses and atoms (S61's order; `lower.cpp:32418ff` for the insertion points);
- `ensures`: the result's range row (existing), **then the groups of `H(f)`**, then the user's `ensures` (the result row stays first, as with S61's fixtures).
Each row is a `clause_checks(row, f.loc, is_ensures, f.c_name)` clause (internal metas). A `noreturn` function: the same (its `ensures` is vacuous, no harm).
The entry (`main`) has no literal row in its contract (it has no `requires`) and holds the groups of **all** literals from `program_start`.
Excerpt (`exact/c1_ok.vpr` line 151: `g`, a holder of `LIT_3` only by naming it; its contract is the facts row, the group, then `ensures`: result range, the group, the user's):
```
method f_g__1() returns (res: Int)
  requires ((LIT_3() == loc(block_of(LIT_3()), offset_of(LIT_3()))) && ...
  requires forall k: Int :: { loc(block_of(LIT_3()), k) } ... ==> acc(loc(block_of(LIT_3()), k).v_schar, write / 4)
  ...  (d_schar, flags, 14 byte rows, acc(lvloc(...).lv, write / 4))
  ensures ((-2147483648) <= res) && (res <= 2147483647)
  ensures <the same group>
  ensures ((res == 13) ? 1 : 0) != 0
```
**Calls.** A call of a holder needs **no new row**: the caller has the groups (its own `H` contains the callee's, rule L4) and Silicon's own precondition check never fails; the call's `call.precondition`
backstop is the existing `internal` one (`lower.cpp:18878`). (`c1_call_in_loop_nogroup_fail.vpr` shows that if a lowering bug dropped the group from a loop, the failure is that internal backstop
at the call, not a user error [R].) At the function's return there is no explicit re-assert either: the postcondition is Silicon's own (`postcondition.violated`, internal): nothing in a body can give a literal's share away.
**The string ghost, a lent range and the groups do not interact:** a call lends half of the minimum of the first cell's permissions of what the holder holds of **that** block; the holder keeps the other half, and the callee's
`ensures` returns the lent half (`c1_ok.vpr`, `strlen` on `LIT_1() + 1` and on `p`, in `f` and `g` [R]).

### 2.6 Loops (**NEW**)

A loop of a holder (or of `main`) that **touches memory by the existing test** (`stmt_touches`/`expr_touches`, `lower.cpp:23598ff`: a pointer-typed node, a deref, a store, a call of a function with a `requires` atom) carries, as `invariant` lines
right after the automatic range invariants of its assigned locals and **before the user's invariants**, **the groups of every literal the function holds** (for `main`: every literal), in id order, text identical to section 2.3.
Two changes to `expr_touches` are needed (rule: a loop must carry the groups whenever a callee needs them): `e->kind == Call && (requires_atom_count(callee) > 0 **|| !holders(callee).empty()**)` (line 23609), so a loop that only calls a holder is classified as touching memory
(**measured**: without the groups the call in the loop fails Silicon's own precondition check, `c1_call_in_loop_nogroup_fail.vpr`; with them `c1_call_in_loop.vpr` verifies, 6.3 s [R]); and a `LiteralAddr` node is pointer-typed so it already touches.
A loop with no pointer, no call of a holder and no store does not carry them (the permissions are framed around it by Viper). A loop that must carry them and does not **fails at the first read or call in it** (`c1_loop_nogroup_fail.vpr`: the liveness row of `p[j]`, 1 error [R]): fail closed.
Excerpt (`exact/c1_ok.vpr`, `f`'s loop over `"abc"`, with the groups of `LIT_1`, `LIT_2`, `LIT_3`): the three groups' lines between `invariant ((-2147483648) <= v_j__2) && ...` and the user's `invariant (((0 <= v_j__2) ? 1 : 0) != 0) && ...`.
No end-of-body re-assert rows are written for the groups (nothing in a body gives them away); the invariant's failure ids are the existing internal ones. The loop-keep `kl_` rows are for pointer parameters' liveness and do not apply.

### 2.7 A use (a read, a null test) and the liveness row

A read of `p[i]` where `p` is a local assigned `LIT_k()` is an ordinary pointer read; the rows are (`c1_ok.vpr`, `g`):
```
v_p__0 := LIT_3()
assert v_p__0 != null
assert (v_p__0 != null) ==> (perm(lvloc(block_of(v_p__0)).lv) > none)
assert !(((offset_of(v_p__0) + 1) < 0) || (len(block_of(v_p__0)) <= (offset_of(v_p__0) + 1)))
assert perm(loc(block_of(v_p__0), offset_of(v_p__0) + 1).v_schar) > none
assert loc(block_of(v_p__0), offset_of(v_p__0) + 1).d_schar
```
**No literal disjunct** on the second row (S61's `|| (lvloc(block_of(v_p__0)) == lvloc(block_of(LIT_k())))`): in a holder the liveness cell's share is held (`write / D > none`), and the disjunct would only matter for
a pointer provably in a literal's block in a function that does not hold it, which cannot exist (naming it makes a holder). Everything here verifies without it [R]. As a **value** directly, `LiteralAddr`
is `address_or_null` (`lower.cpp:7326`): no liveness row. Category consequences: a pointer **returned by a callee or loaded from memory** that is a literal in fact fails the liveness row (`lifetime`) like any such pointer (deviation 7 above).

### 2.8 A write through a pointer into a literal

`p[0] = 'x'` with `p = "abc"` emits the store's existing rows; `assert !((perm(t.v_schar) != write) || (perm(t.d_schar) != write))` is the failing row (`permission`, `c1_write_fail.vpr`: 1 error at it, 4.1 s [R]).
Message (`lower.cpp:7995ff`): when the store's address root is a `LiteralAddr` or an `ElemAddr` over one (`"abc"[0] = 'x'`, `*"abc" = 'x'`): `writes to a string literal: no program may write one (record 0075 item 8)`; for any other pointer in a unit that has
literals, the existing text gets the suffix `, or is a string literal, which no program may write`. (Units with no literal print the existing text: the maps of existing tests do not change.) The same holds for `memset`/`memcpy` whose range atom is owned: the callee's `owns` row fails with the
existing call message, no literal text (they need `write` of every cell). A `free` of a literal pointer fails at `free`'s own rows (existing).

### 2.9 A string literal as a string argument: the emitted call (**NEW ghost lines**; the rest is Part B's)

`LiteralConst`, `strlen("abc" + 1)` (`c1_ok.vpr`, `f`):
```
assert !(((offset_of(LIT_1()) + 1) < 0) || (len(block_of(LIT_1())) < (offset_of(LIT_1()) + 1)))      [the existing ElemAddr row of a one-past-allowed address]
t__1 := loc(block_of(LIT_1()), offset_of(LIT_1()) + 1)
t__2 := 2                                                                                           [NEW: the constant ghost, no str_fz, no marked row]
<the existing rows: bound row, range rows over (t__1, t__2 + 1), lend, the two value rows>
t__4 := f_strlen__0(t__1, t__2, t__3)
```
`LiteralBlock`: section 1.3 (`c1_block_root.vpr`, the text there with `end = (offset_of(LIT_1()) + 4)`). The map ids and categories are Part B's (`out-of-bounds`, `permission`); none new.

## 3. check.cpp: the backstops and the self-test cases

All errors of `check_program` (`check.cpp`, in the style of rules S1 to S12 at `:8599-8890`); messages name "record 0075 item N (M4.6)" and are not user diagnostics (the encoder reports first).
- **L1 table:** `literals()` ids are `1 .. L` consecutive; each byte 0 .. 255; `element` is exactly the 8-bit signed `char` Int type (not an enumeration, not unsigned: C1 builds only `schar`; `signed char`'s and plain `char`'s cell);
  `loc` known. Duplicate contents are **allowed** (per-occurrence blocks, deviation 1).
- **L2 node:** a `LiteralAddr` has a non-null `literal` that belongs to this Program (pointer into `literals()`), `type == Ptr(literal->element)`, no children, and (`pointer_node`, `check.cpp:255`) counts as a pointer node.
- **L3 position:** only in code (section 1.2); in a `requires`/`ensures`/invariant/measure/`check`/ghost/`Old`, in a `pure` function, a predicate, a lemma or a quantifier body: error.
- **L4 holders:** `literal_holders(prog)` (the lowering's own function) is empty for every `pure` function, predicate, lemma and body-less function ("names or reaches a string literal"); for the entry it is not tested (the entry holds all). A lemma that calls a holder is the same error.
  There is **no** "encoder's set versus ours" check: the encoder gives none.
- **L5 string arguments:** for a callee string parameter, `StrArg.kind` `LiteralConst`: `root` is a `LiteralAddr`, `args[param]` is exactly the root or `ElemAddr(root, Const c, Subscript|Add)` (the same root node), `0 <= c <= size - 1`, the parameter's pointee is `char`
  (cell field `schar`); `LiteralBlock`: `root` is a `LiteralAddr`, same pointee test, `args[param]` any pointer of the parameter's type.
- **L6 writes:** nothing (no rule can name a literal through a pointer); the lowering's rows are the proof.
- **L7 share:** the lowering takes `D = L + 1` from the table, so there is no field a program can set above it; the backstop for "a share above `write / (L+1)`" is that no VIR node can name a share (the emitter prints the group from the table only) and the lint's R1 to R3.
- **L8 `program_start`:** a program with literals and no entry still emits `program_start` (a trusted method nobody calls), as with globals.

**Self-test cases** (new file **`src/viper/selftest_cases68.inc`**, included after `selftest_cases67.inc` at `selftest.cpp:1593`; lowering cases `lc(...)`, which emit `.vpr` + map and run Silicon; rejection cases `rc(...)` in-process; `Raw` cases for the lowering's internal errors). Each rule has a verifies case and a fails case (invariant 2):

| rule | must verify (`lc`) | must fail (`lc`, the row) |
|---|---|---|
| block, facts, group, `program_start`, holders, calls | `lit_chain` (main -> f -> g over one literal), `lit_three` (`c1_ok`'s shape), `lit_holder_by_edge` (a holder only by calling one) | `lit_start_vacuity` (`assert false` after `program_start`), `lit_wrongbyte` (a check of the wrong byte), (a row that differs from `program_start`'s is a lint case, section 4) |
| overlap / per-occurrence | `lit_overlap` (`"abc"`, `"bc"`), `lit_two_sites` (two equal literals, both read) | `lit_overlap_eq`, `lit_overlap_ne`, `lit_same_eq`, `lit_same_ne` (each one error at the check) |
| write | (the reads above) | `lit_write` (`permission`), `lit_write_direct` (a store through `ElemAddr(LiteralAddr)`: the literal text) |
| subscript | `lit_index` (variable index, `ensures r > 0`) | `lit_index_loose` (`i < size`) |
| loops | `lit_loop_read` (`while (p[j] != 0)`), `lit_loop_call` (a loop that only calls a holder) | the lowering's own twin is a Raw case: a loop that omits the groups fails the internal backstop (`lit_raw_loop_nogroup`) |
| string call | `lit_strlen_const` (`LiteralConst`, offset 0 and 1 and the terminator), `lit_strlen_block` (`LiteralBlock`), `lit_highbyte` (bytes >= 128: cells `b - 256`) | `lit_strlen_embedded_zero` (ghost forced past an embedded zero: the non-zero row), `lit_strlen_block_wrongroot` (the root literal not the pointer's: the wildcard row) |
| null | `lit_null_ne` | `lit_null_eq` |
| globals together | `lit_global_mix` (`GB_cnt` with an `owns` atom and a literal) | -- |
| no literal | an existing case's text is unchanged (the whole suite is the evidence) | -- |

Rejections (`rc`, `Where::Check`): `lit_rej_in_requires`, `_in_invariant`, `_in_check`, `_in_pure`, `_in_predicate`, `_in_lemma`, `_lemma_calls_holder`, `_foreign_literal` (a node whose `literal` is not the table's),
`_bad_ids`, `_byte_256`, `_unsigned_element`, `_type_mismatch`, `_strarg_const_shape` (an argument that is not the root nor `root + c`), `_strarg_const_offset_past_terminator`, `_strarg_block_root_not_literal`. `Raw`: `lit_raw_holder_missing` (a lowering with `literal_holders` forced to drop a callee: the internal backstop).

## 4. The lint (record 0067, item 18): rows to pin, row by row, as positive identification

Every rule below is a mutation battery for the lint-owner; each is stated so that the Viper of Audit CL (hand-written, passing the existing rules) is refused.
- **R1 declaration:** `function LIT_<k>(): Ref` inside `domain Block`, **not** `unique`, no `axiom` mentions it, `k = 1, 2, ...` consecutive and in order, after the `GB_` lines; `LIT_` anywhere else (another domain, a `function`/`predicate` text, a `pure` function, `str_fz`, `__wf`, a bodyless method other than `program_start`) is an error. `L` = the number of such declarations.
- **R2 `program_start`:** the `ensures` rows, in this order after today's rows: for each declared literal (id order) its facts row (exact text, `N` = a number), then, after every global's rows, for each literal exactly **one** group (the five row kinds of 2.3, in order, each once): the two quantifiers' bounds `O(k) <= k < O(k) + N` with the facts' `N`; the share `write / D` with `D = L + 1` **in all three permission rows** (a literal, and the same number everywhere; `D` must equal the number of declared `LIT_`s plus one); the flags row; exactly `N` value rows `loc(B(k), O(k) + j).v_schar == c_j` for `j = 0 .. N-1` in order, `c_j` an integer literal in `-128 .. 127`, the last `0`; exactly one liveness row. **A second group, a missing row, a different `N` between the facts and the rows, a share other than `write / (L + 1)`, `D` not matching `L`, a value row for a `LIT_` not declared: errors** (two groups would hand out `2 / (L + 1)` and make `main` vacuous; the same reason as 0041's "a duplicate row would hold two full permissions").
- **R3 holders:** any `requires`/`ensures`/`invariant` row that names `LIT_k` must be **byte for byte a row of `program_start`'s group or facts of the same literal**; in a method's `requires` they stand in id order after the global facts (facts) and before the user's clauses (groups); the same set of literals in its `ensures` (groups, in the same order, once each); in a loop's invariants a whole group or none per literal, only literals the method's `requires` holds. A method that is `main` has none in its contract. A holder's set is **closed under calls**: for every call `f_x(...)` in its body, the callee's literal set is a subset of the caller's (the lint's version of L4; the entry is exempt).
- **R4 no other assumption:** no `inhale`/`assume` mentions `LIT_` (invariant 4 already), no bodyless method but `program_start` has a `LIT_` row, no `LIT_` in a predicate, a `pure` function's Viper function or a `__wf` method.
- **R5 code:** `LIT_k()` appears in a method body only as the operand of an assignment (`v := LIT_k()`), of `loc(block_of(LIT_k()), offset_of(LIT_k()) + c)`, as a call argument or in a comparison with `null`, and in the `str_fz_schar` call's `end` argument `(offset_of(LIT_k()) + N)` (the `LiteralBlock` form, `N` the facts' number); the string ghost `t := <int literal>` of `LiteralConst` is a Part B ghost row (the existing rule "the ghost passed at a call is the temporary bound immediately above it": a literal constant is a new admitted form of the temporary's definition: **the lint-owner extends B's rule: an integer literal, only when the argument temporary is bound to a `LIT_k()` expression above it**).
- **Not pinned (stated, it cannot be):** the byte values of a group against the C source. They are trusted facts of the encoder exactly as a global's initial value is (decision 0041 item 3's trust text); the tests' goldens and `c1_wrongbyte`-style checks are the evidence. A hand-written file with a consistently wrong `LIT_` fact passes the lint by design.
- The mutation battery: each of R1 to R5 above is one mutant family (a second group, a share of `write / 2`, a missing terminator row, `unique` on `LIT_`, a `LIT_` row in a `__wf`, a holder `ensures` with a second copy, a wrong denominator, a literal's facts `N` larger than its rows, a `LIT_` row in a loop that the method does not hold, a call to a holder from a method that does not hold the callee's literal).
  `c1_share_above_fail.vpr` and `c1_row_mismatch_fail.vpr` are the Silicon-level counterparts (a holder requiring `write / 2`, or a byte that differs from `program_start`'s: main's call fails at the precondition, 1 error each [R]); they do **not** replace the lint rules (a consistently wrong `program_start` verifies).

## 5. C2's constraints (`const` arrays: record 0075 item 11 (b))

What C2 **reuses unchanged** from C1: `literal_holders`'s fixed-point structure (generalized to "read-only blocks": a `Global` with a new `read_only` flag, named by a `GlobalAddr`, plus the literals), the fixed-share group at holders, loops and `main` (item 9's implicit read atom: a holder's group of the `GB_` block, **no ghost amount**), the check-and-lint structure (R2 to R4 with a block kind), `expr_touches`' `holders` clause, the `StrRoot::Array` call for a `GlobalAddr` of a `const` char array (existing), and the position/message conventions.
What C2 **adds**:
- `Global::read_only` (set by the encoder for a `const` global or `static` local array of integers or characters with an initializer): `check_program` refuses `Store` or `ArrayZero`/`ArrayCopy` destination whose root is a `GlobalAddr` of a read-only global, an `Atom` naming one (`owns`, `reads`: **no ghost atom exists for it**: item 9's atom is implicit), and `AddrOf`-style escapes.
- `program_start`'s row group for it is today's array row group (`array_start_rows`, `lower.cpp:2045`: the two quantifiers over `[0, N)`, the flags, **one value row per listed element and a quantifier for a zero rest**, the liveness cell) with **`write / 2`** in place of the full permission on the three permission rows (the liveness cell too) — the facts row stays today's `len(GB_g()) == N && lvloc(GB_g()) == loc(GB_g(), -2)`, in the global-facts clause as now. `GB_` blocks are `unique`, so they never overlap (`write / 2` is enough). S61's `s61_b_table` (`GB_T__0`, 8 ints at `write / 2`, 2.5 s) is the fixture [R: report §(b)].
- Holders carry the same rows in `requires`/`ensures`/loops; the rows are the `program_start` rows (the lint's R3 with a `GB_` block: byte-for-byte).
- The aliasing argument: a literal group (`write / (L+1)`) and a read-only `GB_` group (`write / 2`) never sum to `write` for distinct blocks; if Silicon takes them to be one block the sum is `1/2 + 1/(L+1) <= write` only for `L = 1`, and a write is unprovable in every model (section 2.3).
- **A decay to a pointer to `const`** for a read range or a string parameter: `StrRoot::Array` over the global, with Part B's rows (`end` = the array's own count): the call machinery already handles a `GlobalAddr` array root; the held share is `write / 2` (the lend takes half of it: `write / 4` to the callee).
- A `const` local array stays an ordinary local array (no VIR); a `static const` scalar is S15.
- Cost: the same per-byte row cost as a literal (section 6), plus the quantifier of a zero rest when the initializer is shorter than the array.

## 6. Performance (Silicon at the pins, this machine, one or two runs at once; `runs.log`)

### 6.1 Measurements [R] (wall times include about 2.3 s of JVM start; two full passes, the second under a load of 4 to 5 from other agents, so the second figure is the upper bound)

| fixture | what | first / second pass |
|---|---|---|
| `c1_ok` | 3 literals (4 + 3 + 14 cells), 4 holders (`g`, `f` with a loop and two `strlen` calls, `h`, `main`), `strlen` | 10.8 s / 14.5 s |
| `c1_perf` | 4 literals (31 + 25 + 29 + 21 cells), 4 holders `main -> a -> b -> c, d`, loops in `a` and `b`, 3 `strlen` calls | 34.9 s / 48.9 s |
| `c1_perf_noloops` | the same without the two loops | 20.9 s / 28.4 s |
| `c1_chain`-like single literal | S61 `s61_b_chain` (13 bytes, main -> f -> g) | 4.1 s |
| `c1_index64_*`, `c1_index256_*` | 64 / 256 cells, variable index, overflow row | 5.1 s / 13.9 s |
| `c1_overlap`, `c1_same_twoblocks_*`, `c1_null_*`, `c1_global_mix` | small | 3.1 to 3.9 s |
| `c1_block_root`, `c1_call_in_loop` | `LiteralBlock` strlen; a call of a holder in a loop | 5.2 s, 6.3 s |
| twins (each exactly one error) | `c1_wrongbyte` 9.3 s, `c1_embedded_zero` 15.6 s, `c1_index_loose` 17 s, `c1_main_vacuity` 15 s, the rest 3 to 6 s | |

Per literal per holder the cost is about 0.5 to 1.5 s for 20 to 30 cells (the byte rows dominate: about 0.02 s per cell per holder, `c1_index256` against `c1_index64`); a loop adds the groups of every held literal (two loops cost 14 s in `c1_perf`: about 3.5 s per literal-loop pair at 25 cells).
Merging the three quantifiers of a group into one made no difference (21.0 s against 20.9 s, `variants/`). **A unit with several literals in several holders costs tens of seconds**; that is the price of the fixed-share design, and it scales
with `(holders x literal cells)`. Two measures keep it down without changing soundness (not built): a loop that has **no pointer dereference** (only a pointer passed on) could carry only the literals its own body names or calls; and a program's tests keep literals short.

### 6.2 What `L` counts, and the per-occurrence cost
`L` is the number of literal blocks = the number of value-site occurrences (orchestrator's point 1). A literal used 5 times in a program is five blocks and five groups in every holder that reaches them: **the cost is linear in occurrences**. `c1_same_twoblocks_eq_fail` (two blocks of "abc", `D = 3`): 3.4 s against 2.9 s for one block (second pass; 4.1 s against 3.2 s in the first) [R].

### 6.3 A size limit (open)
No row count is limited by the design: a 4 KB literal is 4096 rows in each of the `program_start`, every holder's `requires` and `ensures`, and the loops; Silicon would not finish (a timeout, fail closed), and the `.vpr` grows by 100 bytes a cell per holder. The measured points are 16.6 s (S61, 256 cells, 3 holders) and 13.9 s (`c1_index256`, 2). **Recommendation:** none in VIR; the encoder may refuse a literal of more than 1024 bytes with a diagnostic (M8). Decision for the orchestrator.

## 7. The orchestrator's three points

1. **Equal literals, soundness.** Confirmed as a real hole of the record's text: `"abc"` at two sites with one `LIT_1` makes `p == q` provable (`exact/c1_same_oneblock_eq.vpr`, verifies [R]). Design: one `Literal` per occurrence (the encoder's choice, not VIR's); both `p == q` and `p != q` fail on two blocks of equal content (`c1_same_twoblocks_eq_fail`, `_ne_fail`, each 1 error at the check [R]); `L` counts occurrences; shares `write / (L + 1)` count them. Equal contents force nothing about addresses, and the contents are still known (a `strcmp("abc", "abc")` is decided by the byte rows, not by the address).
   What an "occurrence" is is the encoder's rule to state in `part-c-encoder.md` (my reading: each `enk_constant` of a ck_string at a value site that the encoder walks; the same node reached twice, e.g. in a macro that expands twice, is two occurrences: two source positions; a literal in a loop body is one).
2. **`&"abc"[1]` and `"abc" + 1`:** both lower to `loc(block_of(LIT_k()), offset_of(LIT_k()) + 1)` (section 1.1) and both are `LiteralConst` with `c = 1` (L5: `ElemAddr` over the `LiteralAddr`, form `Subscript` or `Add`). Agreed from my side; edg-backend-c states which forms each test uses.
3. **`LIT != null`:** confirmed by `c1_null_ne.vpr` (verifies) and `c1_null_eq_fail.vpr` (fails at the assert) [R], section 1.1.

## 8. Integration points for the lowering owner (the sites that classify the new node), and not-built

- `vir.h`/`vir.cpp`: `Literal`, `Program::literals/add_literal`, `Expr::Kind::LiteralAddr` + `literal` field + `Builder::literal_addr`, `StrRoot::{LiteralConst, LiteralBlock}`, `literal_cell`, `literal_holders`, `literals_in_stmt/expr`. Treat `LiteralAddr` like `Null` at every site that classifies a leaf: 4 in `vir.cpp` (`:951, :1178, :3713, :3717` [R: grep `Kind::Null`]), 13 in `check.cpp` and 21 in `lower.cpp`; and where `GlobalAddr` is classified as a *pointer value* (`pointer_node` `check.cpp:255`, `address_or_null` `lower.cpp:7326`, the value `case` `lower.cpp:16419`): each is a decision I will list at the go file with the line.
- `lower.cpp`: `has_globals()` -> `has_start()` (`:1895`, `:13283`, `:32627`); program_start rows (`:1893ff`); holder rows in `function()` (`:32418ff`); loop invariants in `loop()` (`:26598ff`); `expr_touches` (`:23609`); the string call (`:17418-17540`, one `else if` per new kind); the store text (`:7995`); the prelude (`prelude.cpp:189`); `LProgram`.
- **Programs without literals print the same Viper and the same maps** (every new emission is under `!prog_.literals().empty()`), which the full suite checks as it does for Part B.
- **Not built (refused, with their homes, for the encoder's table):** a `LiteralAddr` in an annotation (backstop L3; M8); a literal in a pure function, predicate or lemma (M8, item 9); a pointer to a literal stored in memory or returned (liveness row; M8); `wchar_t`/UTF literals (never reach VIR: `element` must be `char`); a literal over 1024 bytes if the orchestrator takes 6.3.
