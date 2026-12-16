# Part B, the VIR side (il-analyst-b): record 0075 items 3 to 7 and 18

Status: design, written before any code (no edit under `src/` or `include/`). [R] = read in code or produced by a tool
this session (file:line or command); [I] = inferred, not run. Line numbers are of the tree at base `7246a705` plus
Part A's uncommitted edits, so they drift.

The Viper below is **hand-emitted from the real emitter's text** and run through Silicon at the pins (3 runs, one at a
time): `build/m4.6/s2/il-analyst-b/exact/b_ok1.vpr` (strlen; (ii) pass-through; (ii) at an offset; (iii) named local
array; (iii) range parameter at an offset): **verified, 9.9 s**; `b_ok2.vpr` (owned `upcase`; a caller that learns the
length from the restated rows): **verified, 9.2 s**; `b_fail.vpr` (eight failing methods): **8 errors, each at the
intended line, no other** (13.6 s) [R: `exact/*.out`, `il-analyst-b/runs.log`; the generator is
`il-analyst-b/gen/gen_b.py`, which patches S61's `lib.py`/`gen_a.py`/`gen_a2.py`]. They are hand-emitted: the lines that
the existing range-call machinery writes (count temp, shape row, lend expression, flag and range rows) are the S61
style, not the emitter's byte for byte; **only the lines marked NEW in section 3 are the text the lowering must print.**
`unsigned char` (`str_fz_uchar`, `v_uchar`) and a global or `static` array root were not run [I].

## 0. The two guarantees (the orchestrator's points 1 and 2; I agree with both)

**G1. Nothing about the ghost is assumed.** Every conjunct of the callee's string atom is *exhaled* at the call with
whatever ghost is supplied: the ghost's range, the shape row, the share and liveness rows, the terminator row and the
"no zero below" row (the last two as explicit `assert`s in the call's row list, because Silicon's check of the callee's
precondition would otherwise be the only check). In case (iii) `str_fz`'s precondition (`0 <= i < hi <= len(B)`, a
wildcard read of `[i, hi)`, a zero in it) is checked at its application, and its result is, by its postcondition, the
least zero at or after `i` below `hi`. Nothing is inhaled about a ghost except through the callee's `ensures`. So a root
the encoder identified wrongly, an alias written between the argument's evaluation and the call, a zero before the
offset, an array holding two strings, can only make a correct program fail at a row; none can make a wrong program
verify. The VIR therefore does **not** check that `args[k]` and the `StringArg` root correspond (check.cpp checks that
the root is *a valid root*, section 2): the rows are the check. [R for `b_fail.vpr`: a wrong ghost (`t := 2`), an
offset past the end, no terminator, `m >= 1`, a stale string after a write: each fails at its row.]

**G2. One state.** The encoder hands over a shape and a root, **never an index, an offset or a length**. The lowering
binds the argument `args[k]` once to a temporary `t` (the base temporary 0060 item 8 already binds) and derives the
ghost from only: `t` (`offset_of(t)`, `block_of(t)`), the caller's immutable Viper formals (`sl_p`, `offset_of(p)`, the
range atom's count), the array's type constant, and the heap at the call. The one heap-dependent term, `str_fz`, is
applied in the statement that follows the argument's binding, with no statement of the call's row list in between, and
its value is used by the rows that follow in the same straight-line sequence. The binding is an obligation with the
EXACT dependence set `pre.ex` of the call (0021/0026), like the base binding in `call()` [R: lower.cpp `call()`,
`bound_args`, `obl(full, ..., &pre.ex)`], so it is emitted after every argument's effects and before the call.

## 1. VIR additions (what the edg-backend builds)

All additions are **appended** (enum values, struct fields); no existing node, field or default changes, and a program
with none of them lowers byte for byte as before.

```cpp
// vir.h, Expr::Kind: append after SeqEq
// `cerastes_strlen(p)` (record 0075 item 4): `a` is a `Formal` (the ENTRY value of the pointer parameter p, in every position, a contract and
// a body annotation alike: the ghost length is the entry string's, and p is never assigned); `type` is size_t's integer type; reads no memory;
// carries size_t's range by the atom's bound row (no `conversion` row anywhere).  c_text: "cerastes_strlen(p)" (messages).
StrLen,

// Expr: new fields (appended)
bool string_atom {false};          // Atom of kind OwnsRange/ReadsRange only: `cerastes_owns_string(p)` / `cerastes_string(p)`
std::vector<StrArg> str_args;      // Call only: one per parameter of the callee that holds a string atom in its `requires`, in parameter order

// new types
enum class StrRoot { OwnParam, Array, RangeParam };
struct StrArg
{
    int param {-1};                // the callee's parameter index (its string atom's)
    StrRoot kind {StrRoot::OwnParam};
    const Expr* root {nullptr};    // OwnParam: `Formal(j)` of the CALLER's own string parameter j
                                   // Array: `AddrOf(var)` of an array Var, or `GlobalAddr(g)` of an array Global (a `static` local's included)
                                   // RangeParam: the caller's `requires` atom node (Kind::Atom, ReadsRange/OwnsRange, !string_atom, no offset `c`)
};

// Builder (appended)
const Expr* str_len(const Expr* formal, Type size_t_type, SrcLoc loc);     // StrLen; the encoder sets c_text
const Expr* string_atom(AtomKind kind /*OwnsRange or ReadsRange*/, const Expr* formal, Type size_t_type, int amount, SrcLoc loc);
                                   // builds a range atom with string_atom = true, `a` = formal, `b` = Binary(Add, StrLen(formal), Const "1") of
                                   // size_t, `c` = null; `amount` numbered as range_atom() (requires atoms 0, 1, ...; an ensures atom carries the
                                   // number of the requires atom it returns).  c_text "cerastes_string(p)" / "cerastes_owns_string(p)".
const Expr* call(const Function* callee, std::vector<const Expr*> args, SrcLoc loc, std::vector<StrArg> str_args);   // overload

// free functions (vir.h / vir.cpp), for the encoder, check.cpp and the lowering
bool is_string_atom(const Expr& e);                              // e.kind == Atom && e.string_atom
const Expr* string_atom_of(const Function& f, int param);        // the `requires` string atom on parameter `param`, or null
std::vector<int> string_params(const Function& f);               // parameters with a requires string atom, ascending
std::set<int> assigned_vars(const Function& f);                  // ids of the Vars written by Assign/AssignE/Decl-less updates (exports `scan_assigned`)
```

- **N1 (answer):** `StrLen` has `a` = a `Formal` and is a pure leaf for every walker (`reads_heap` false, no `Local`, no
  `Result`, no `Old`, so `mentions_kind`, `same_pure_expr`, clone/substitute treat it by `index` of `a`). The encoder's
  `count_expr_ok` may accept it (it is only legal through the forms of section 2, rule S6).
- **N2 (answer):** a **flag on the Atom node** (`string_atom`), kind `ReadsRange`/`OwnsRange`: every site keyed on
  `is_range_atom`/`ReadsRange`/`OwnsRange` (about 40 lines in lower.cpp, about 16 in check.cpp [R: grep], `contract_atoms`, partner matching with structurally equal
  counts, the unsequenced and separation rows, loop places over the entry range, `cerastes_old` under a binder) applies
  unchanged, which is what item 5 means by "inside the body the atom is the range `(s, sl + 1)`". Two string atoms never
  partner a plain range atom and the reverse (partner rule compares `string_atom`). `string_atom_of` is the accessor.
- **N3 (answer):** the per-parameter record is `StrArg` above with the three kinds. I agree the lowering takes the offset
  from the bound argument; **I do not need `ix`**. The root of `RangeParam` is the atom node (the lowering reads its `a`
  and count `b`; `c` must be null, so the end is `offset_of(p) + count`).
- **N4 (answer):** I export `vir::assigned_vars(const Function&)` (a set of Var ids; today `scan_assigned` in vir.cpp feeds
  `assigned_params`). I do **not** write a "step of itself" classifier: nothing in VIR depends on whether a pointer local
  is assigned (G1: the rows check the ghost at the call), so item 6 (iv) in either form, a local never assigned or a
  walking copy, needs **no backstop** in check.cpp and no helper from me. The encoder keeps its own walk for the
  positive identification (its decision (b): the walking copy built last, only if 0065 item 13's tie gives the root).
- **N6 (answer):** a string parameter counts wherever a range atom does (it is one). `restrict` on it: refused by rule
  S3 (backstop) through `Param::is_restrict`.
- **N7 (answer):** the lowering never assumes the ghost, the root, the block or the end (G1).

## 2. check.cpp: what is checked of each (the backstop of every refusal of items 3, 4 and 6 that VIR can see)

Every message names "record 0075 item N (M4.6)"; none is a user diagnostic (the encoder reports first with tag
`string`). All are errors of `check_program`, so a program that reaches lowering with one is an internal error.

**The string atom** (`Atom`, `string_atom` set):
- S1 shape: `atom` is `OwnsRange` or `ReadsRange`; `a` a `Formal` of pointer type whose pointee is an integer type of 8
  bits, not an enumeration, signed or unsigned (the three character types); `b` is structurally exactly
  `Binary(Add, StrLen(Formal index of a), Const "1")` of one unsigned integer type, with `c` null; `string_atom` on any
  other node kind or atom kind is an error. (`owns_string` on a pointer to `const` is the encoder's: VIR types have no
  `const`.)
- S2 position: in a `requires` or an `ensures` of an ordinary function, as a **top-level conjunct** (no guard: the
  `AtomSite` has no guards, not under `||`, `?:`, `!`, `==>`); never in a loop invariant (already: range atoms stand in
  `requires`/`ensures` only), a measure, a `check`, under `old`; never in a `pure` function, a predicate, a lemma, the
  entry (`main` takes no `requires`). Decision (c).
- S3 alone on its parameter: no other atom (`Owns`, `Reads`, `Live`, a range atom, `OwnsBlock`, an implicit atom) has `a`
  = the same `Formal` in either list; the `Param` has `init == None`, `!not_invalidating`, `!is_restrict`; the parameter
  is not in `assigned_params(f)` and its copy `f.param_var(k)` is not `address_taken` (item 3: "never assigns"; the
  entry string is what the ghost names). At most one string atom per parameter per list.
- S4 partner: an `ensures` string atom has a `requires` string atom of the **same kind** on the same parameter, its
  `amount` the requires atom's number (the existing partner rule plus `string_atom` equality). A `requires` atom with no
  `ensures` partner is accepted (decision (d)). A read atom's `ensures` is the read atom (never owned, never the
  reverse).
- S5 ghost formal: `string_params(f)` is the only source of ghost formals; two string atoms never share a parameter.

**The term** (`StrLen`):
- S6 operand and position: `a` is a `Formal` (checked here directly, not through the `Formal` rule that refuses a formal
  outside a contract: exactly as the argument of `OldValue` is, a flag `in_strlen_` set around the operand) naming a
  parameter in `string_params(f)`; the type is an unsigned integer type that equals the atom's `b` type; not under
  `Old`/`OldValue`; in a `Requires` clause only **after** its parameter's string atom (clause order, then left to right
  inside the clause: a per-function set of string atoms already walked); in `Ensures`, `Annot` (a loop invariant, a
  `check`, a ghost statement's expression), a measure; **never** in `Body`, `LoopCond` or `Assert` (code: a ghost term,
  "a spec call in code" is the encoder's), in a `pure` function, a predicate, a lemma, a quantifier's function body.
  Decision (a): wherever an annotation expression may stand in those clauses it is an ordinary `size_t` term: an
  operand of a comparison or arithmetic, an element index, an argument of an `Apply`.
- S7 counts (item 4, decision (a)): where it stands inside a range atom's count `b`, a `Forall` node's `args`, or
  anything marked `in_count_`, it is exactly `StrLen`, `StrLen + x`, `x + StrLen` or `StrLen - x` with `x` an integer
  constant or a `Formal` of an integer parameter (each through `Convert`s that preserve the value: `value_preserving`),
  and nothing else (`2 * StrLen`, `StrLen * n`, `StrLen / 2`, a sum of two terms: error). As the offset `c` of a range
  atom, as an element index, or in a position `reads_heap`-free by the same rule as the count: **an offset `c` is an
  error** (M8, decision (a)); an element index is accepted.
- S8 `pure` function bodies and contracts, a quantifier's function body, a predicate's: error.

**A call** (`str_args`):
- S9 shape: for a callee, `str_args` has exactly one entry per `string_params(callee)` in parameter order and none other;
  `args[param]` has pointer type with the same pointee type (cell field) as the root's element; none on a call of a
  function with no string atom.
- S10 roots, by kind (checking the root is a valid root, not that `args[param]` points into it; G1):
  `OwnParam`: `root` is a `Formal(j)` with `j` in `string_params(*fn_)`, `j` not in `assigned_params`, the copy not
  address-taken; `Array`: `root` is `AddrOf(v)` with `v->type.is_array()`, or `GlobalAddr(g)` with `g->type.is_array()`,
  whose element is a character type (an 8-bit integer, not an array of arrays, not a struct member, not a compound
  literal), element type equal to the callee parameter's pointee; `RangeParam`: `root` is a node of `fn_->requires_`
  of `Kind::Atom`, `ReadsRange` or `OwnsRange`, `!string_atom`, a top-level conjunct, no offset (`c` null), `a` a
  `Formal` of a pointer to the same element type as the callee's pointee.
- S11 where: only in a verified function's body or a lemma-free ordinary code call; in a `pure` body or a contract: error.
- S12 the owned atom needs `write`: not a check (the lowering's `owns` rows demand it and Silicon fails at the row).

Backstops that need none: (iv) in both forms (nothing to check, G1); `char8_t`/`wchar_t` (S1's 8-bit integer test; a
`wchar_t` is 32 bits, `char8_t` is not an accepted type today); item 3's "never assigned" is S3.

## 3. The emitted Viper (the lowering): every NEW line, with map ids

Notation: `P` the pointer formal `p_<name>__<k>`, `SL` its ghost formal `sl_<name>__<k>` (the same stem and index as `P`),
`F` the cell field suffix (`schar` for `char` and `signed char`, `uchar` for `unsigned char`: `use_cell_type`),
`MAX` the type's maximum (`18446744073709551615` for size_t on LP64). Text is the emitter's (a binary operator is
parenthesized unless it is the whole line or a function argument).

### 3.1 The ghost formal and its row (method, `__wf`, bodyless trusted method)

- **Formal**: one `SL: Int` per `string_params(f)`, in parameter order, **after every ordinary formal and before the
  ghost amounts**: `method f_s__0(p_s__0: Ref, p_n__1: Int, sl_s__0: Int, amt_0: Perm)`. The same order in the
  `f__wf` method (`p_*..., sl_*..., amt_*..., res, ghosts`) and at every call (`t..., t_ghost..., t_amount...`) [R:
  `exact/b_ok1.vpr:198`, `f_tail__2(p_s__0, p_i__2, sl_s__0, amt_0)`].
- **Row NEW-L1** (the prologue; one per `SL`), `requires` in the method, in the `__wf` method and (bodyless) as a trusted
  contract's `requires`:
  `requires (0 <= sl_s__0) && ((sl_s__0 + 1) <= 18446744073709551615)`.
  Method order: global facts, the parameters' type ranges, **NEW-L1 rows**, the ghost amounts' bounds, WF of the pointer
  parameters, the user's clauses. `__wf` order: amounts' bounds, per parameter (WF, range), **NEW-L1 rows**, the result's
  range, the ghosts. No ensures row. Map: none (a `requires` row has no entry).
- **Why in the prologue and not in the atom's group** (the S61 fixtures put it in the group): `cerastes_strlen(s)` is then
  well formed in every clause and the count's overflow row (`sl + 1`) is provable in `__wf` with no order rule between
  the atom and a use; the call and the entry rows are one place.

### 3.2 The atom's rows (`requires` and `ensures`) [R: `exact/b_ok1.vpr:54-90`, `exact/b_ok2.vpr:132-170`]

A string atom is lowered exactly as `reads_range(p, sl + 1)` / `owns_range(p, sl + 1)` (the range atom's rows, in the
same order, the count `(sl_s__0 + 1)`, `amount` `amt_k`; the owned atom's cells at full permission and its liveness at
`amt_k`: the existing rule), **followed in the `requires` of both atoms, and in the `ensures` of the owned atom only**,
by two NEW rows:

- **NEW-L2a** (terminator): `requires loc(block_of(p_s__0), offset_of(p_s__0) + sl_s__0).v_schar == 0`
- **NEW-L2b** (nothing below it is 0), `{ loc(block_of(p_s__0), k) }` the trigger:
  `requires forall k: Int :: { loc(block_of(p_s__0), k) } ((offset_of(p_s__0) <= k) && (k < (offset_of(p_s__0) + sl_s__0))) ==> (loc(block_of(p_s__0), k).v_schar != 0)`

The read atom's `ensures` stops at its liveness row (item 5: no value rows; sound: weaker, and the caller keeps a share
of every cell). In `__wf` (mode Wf) the value rows are not lowered at all (they read cells; `__wf` holds no
permission): only the count's overflow row is asserted, as for any range atom: `assert !(((sl_s__0 + 1) < 0) ||
(18446744073709551615 < (sl_s__0 + 1)))` [I: the existing text of a count `n + 1`, read in `p/r1.vpr:` the `__wf` of
`my_strlen`, with `sl_s__0` for `p_n__1`].
In the lowering this is `range_atom_value`: the two rows are appended after `r = and_(r, acc(live_cell(root), "lv", amount))`
in the modes Method (requires, and ensures of an owned atom); mode Call and Ret return `true` and the rows are
asserted one by one by the call and return code below, as every other atom row is.

Inside the body the atom is the range: loop frames, value frames (`old[lh](...)`), element reads and writes, loop places,
quantifiers, a range lent to a callee are the range atom's rules with count `sl + 1`; `cerastes_strlen(s)` lowers to the
variable `sl_s__0` (an immutable Viper formal: no frame, no snapshot) [R: `b_ok1.vpr:54` the loop invariant `i <= sl`,
the measure `decreases sl_s__0 - v_i__1`].

### 3.3 A call of a function with a string parameter (record 0075 item 6)

The order of the rows of one string argument, in the call's row list (the `t__a` base temporary is the one 0060 item 8
binds, `t__g` a new `Int` temporary allocated **before** the count temporary, `t__n` the count temporary):

```
 t__a := <the argument, as bound today>
 [OwnParam]   NEW-Q   assert !((offset_of(t__a) < offset_of(p_s__0)) || ((offset_of(p_s__0) + sl_s__0) < offset_of(t__a)))
              NEW-GO  t__g := (offset_of(p_s__0) + sl_s__0) - offset_of(t__a)
 [Array]      NEW-P   assert forall k: Int :: { loc(block_of(t__a), k) } ((offset_of(t__a) <= k) && (k < END)) ==> acc(loc(block_of(t__a), k).v_schar, wildcard)
              NEW-GF  t__g := str_fz_schar(block_of(t__a), offset_of(t__a), END) - offset_of(t__a)
 [RangeParam] the same two lines with the other END
 NEW-B        assert !((t__g < 0) || (18446744073709551615 < (t__g + 1)))
 t__n := t__g + 1                                            (the existing count temporary)
 ... the existing range-call rows, unchanged (shape row, first-cell permission, liveness, lend, share rows, flags, range) ...
 assert perm(lvloc(block_of(t__a)).lv) >= t__amt             (the existing last row of the atom)
 NEW-T        assert loc(block_of(t__a), offset_of(t__a) + t__g).v_schar == 0
 NEW-N        assert forall k: Int :: { loc(block_of(t__a), k) } ((offset_of(t__a) <= k) && (k < (offset_of(t__a) + t__g))) ==> (loc(block_of(t__a), k).v_schar != 0)
 t := f_callee(..., t__g, ..., t__amt)                        (ghost lengths after the ordinary arguments, before the amounts)
```

`END` by root: `Array` local: `offset_of(<array var>) + N` (e.g. `offset_of(v_buf__0) + 4`, N the array type's count);
`Array` global or `static` local: the literal `N` (`off_of` folds the first slot of an array global to 0) [I: not run];
`RangeParam`: `offset_of(<formal copy of the atom's a>) + <the atom's count lowered over the entry formals>`, e.g.
`offset_of(p_buf__0) + p_m__1` [R: `b_ok1.vpr:403`]. (`END` is the `hi` argument, printed as a function argument, with no
parentheses; the fixtures print it with them because the generator wrote them.)

`F` and the function name come from the **callee parameter's pointee type** (`char`, `signed char`: `str_fz_schar`;
`unsigned char`: `str_fz_uchar`); S10 makes the root's element the same.

Per row, the map entry (id; category; message; note):

| row | id | category | message (the encoder-side wording may refine it; id and category are fixed) | note |
|---|---|---|---|---|
| NEW-Q | `assert.failed` | `out-of-bounds` | `passes <arg> as a string, but it points outside the string "<p>" this function was given (past its terminator or before its start)` | none |
| NEW-P | `assert.failed[insufficient.permission]` | `permission` | `searches <arg> for the terminator of the string passed to "<callee>" without holding every element up to the end of its buffer: a callee may have kept them` | none |
| NEW-GF | `application.precondition` | `out-of-bounds` | `the buffer passed as a string is not shown to hold a terminator` (record 0075 item 6, verbatim) | none |
| NEW-GO | none (an assignment) | | | |
| NEW-B | `assert.failed` | `internal` | `internal check: the length passed for "<param>" of "<callee>" is in range` | none |
| NEW-T | `assert.failed` | `precondition` | `passes <arg> as a string, but the element at the end of its length may no longer be 0` | `this is the requirement of "<callee>"` at the callee's atom |
| NEW-N | `assert.failed` | `precondition` | `passes <arg> as a string, but an element before its terminator may have been set to 0` | the same note |

- NEW-GF needs one emitter change: `LStmt::Kind::Assign` gets the `check` that `Assert` and `Call` have, printed only
  when `check.viper_id` is non-empty (`emit.cpp` `stmt`, `case K::Assign`: `p.line(indent, ..., has ? {s.check} : {})`);
  every other assignment prints as before. The driver already maps the message `Precondition of function \S+ might
  not hold.` to `application.precondition` (category `precondition`) and the map row gives the user category
  [R: `src/driver/silicon_output.cpp:24`, `src/driver/report.cpp:120-215`: a row's `viper_id` and line must match; the
  reason must be `assertion.false` unless the row is marked].
- **Why row NEW-P exists** (not in the record's item 6): `str_fz` also needs a wildcard read of `[i, hi)`; if the caller
  does not hold the cells (an array handed to a callee that keeps it, a range parameter whose atom is smaller than `END`)
  Silicon's failure at the application has reason `insufficient.permission`, which the driver does not accept for an
  unmarked row (`report.cpp`: "not a failed assertion": an unmapped failure, not a user error). Row P is the existing
  marked wildcard row (0061's `fq_check_rows` form, `assert.failed[insufficient.permission]`, category `permission`)
  over the exact range `str_fz` reads, **before** the application, so the application's own failures are the
  assertion-false ones (`i < hi`, a zero in the range) [R: `b_fail.vpr`: `giveaway` fails at row P with "insufficient
  permission", `noterm` and `m1` at the application line]. Cost: one quantified assert per case (iii) call. I recommend
  building it (the only way a must-fail twin "string after its array was handed away" gets `permission`); if the
  orchestrator declines, drop the line: nothing else changes and that twin is an unmapped failure.
- **Why NEW-Q is over the bound value, not the record's `0 <= i && i <= sl_p`:** the record's text re-lowers the index
  `i` of `p + i`, so `f(p + i, i++)` or an `i` written by another argument would make the row and the ghost use another
  `i` than the argument did (G2). The row is the same fact over the evaluated pointer (`offset_of(t) = offset_of(p) + i`
  by the loc axiom). The ghost is the same number as `sl_p - i`.
- **NEW-B** is an `internal` backstop (the callee's first `requires` row would otherwise fail as the generic `call.precondition`
  backstop). **NEW-T / NEW-N** are asserted explicitly because the callee's string atom is a `requires` that the call
  exhales; they fail for a real user error in case (ii) with an owned atom that wrote its own characters (`b_fail.vpr`,
  `stale` fails NEW-N); in case (iii) they follow from `str_fz`'s postcondition.

After the call nothing is added: the callee's `ensures` (the read atom's: none; the owned atom's: both value rows, for
`sl` = `t__g`) is inhaled by Viper.

### 3.4 A function with an owned string atom: the return rows

In `range_returns` (the `ensures` range atoms' rows at a return), after the liveness row
(`assert perm(lvloc(block_of(p_s__0)).lv) >= amt_0`), for an **owned** string atom, two NEW rows, each `postcondition`
with the note "this is the postcondition" at the `ensures` atom [R: `b_ok2.vpr`, `upcase`'s return; `b_fail.vpr:550`
fails NEW-RT]:
- **NEW-RT** `assert loc(block_of(p_s__0), offset_of(p_s__0) + sl_s__0).v_schar == 0`; `assert.failed`; `postcondition`;
  `returns without "<p>" ending at "cerastes_strlen(<p>)" in a 0, which "cerastes_owns_string" promises`.
- **NEW-RN** `assert forall k: Int :: { loc(block_of(p_s__0), k) } ((offset_of(p_s__0) <= k) && (k < (offset_of(p_s__0) + sl_s__0))) ==> (loc(block_of(p_s__0), k).v_schar != 0)`;
  `assert.failed`; `postcondition`; `returns after setting an element of "<p>" before its terminator to 0, which
  "cerastes_owns_string" promises not to do`.
Both are guarded like the other rows of the atom (`g[k]`). A read atom has none. Every way out of the function is a
return (the existing `range_returns` call sites), so every way to change the length is checked at every exit.

### 3.5 `str_fz` (item 7): the prelude blocks

`prelude.cpp`: `used` gets the names `str_fz_schar` and `str_fz_uchar` (as `sq_` stands for its block); `prelude_text`
appends, after the `sq_` block, `str_fz_schar_text()` and then `str_fz_uchar_text()` for each name in `all`. No comment
line, no blank line; the text of S61's `str_fz.vpr` with the renamed function, byte for byte [R: `exact/b_ok1.vpr:41-51`,
verified]:

```
function str_fz_schar(B: Block, i: Int, hi: Int): Int
  requires (0 <= i) && (i < hi) && (hi <= len(B))
  requires forall k: Int :: { loc(B, k) } ((i <= k) && (k < hi)) ==> acc(loc(B, k).v_schar, wildcard)
  requires exists k: Int :: { loc(B, k) } (i <= k) && (k < hi) && (loc(B, k).v_schar == 0)
  ensures (i <= result) && (result < hi)
  ensures loc(B, result).v_schar == 0
  ensures forall k: Int :: { loc(B, k) } ((i <= k) && (k < result)) ==> (loc(B, k).v_schar != 0)
  decreases hi - i
{
  (loc(B, i).v_schar == 0) ? i : str_fz_schar(B, i + 1, hi)
}
```
and the same with `schar` -> `uchar` and the name `str_fz_uchar` [I: not run]. The lowering calls `use("str_fz_schar")`
(or uchar) when it prints a NEW-GF line. It prints on the line after the memory prelude and the `c_*`/`sq_`
functions; `empty_decreases` does not touch it (its own measure). A program with no case (iii) call prints none.

## 4. The map ids this adds (none new in the driver)

`assert.failed` (categories `out-of-bounds`, `permission` with `[insufficient.permission]`, `internal`, `precondition`,
`postcondition`: all existing); `application.precondition` (existing in the driver's table; a map row now carries it,
category `out-of-bounds`: the lint's `MAP_ERROR_IDS` must admit it on exactly the NEW-GF line kind); no new category, no
new Silicon error kind. [R: `silicon_output.cpp:24`, `report.cpp`.]

## 5. Where my text differs from S61's fixtures and the lint-owner's B1 to B7, and why

| | S61 / lint plan | here | why |
|---|---|---|---|
| ghost formal position | right after its pointer (`f_tail__2(p_s, sl_s, p_i, amt)`) | after all ordinary formals, before the amounts | one loop in the lowering and one at the call; the same position in `__wf` |
| bound row | first row of the atom's group, repeated in the call's rows (B5) | a prologue row (NEW-L1), once; the call asserts it as NEW-B (`internal`, atomic) | the term is well formed in every clause; the count's overflow row in `__wf` is provable |
| nonzero row | `... ==> loc(...).v_schar != 0` | `... ==> (loc(...).v_schar != 0)` | the emitter parenthesizes a binary operator that is an operand (the `!=` is the consequent of `==>`) |
| `str_fz` name | `str_fz` and `str_fz_uchar` | `str_fz_schar` and `str_fz_uchar`; no comment line in the block | record 0075 item 7 (one block per cell field, named for it); B1 says no comment |
| (ii) ghost and row | `sl_p - i`, row `0 <= i && i <= sl_p` (record item 6) | `(offset_of(p) + sl_p) - offset_of(t)`, row NEW-Q over the bound value | G2: no second lowering of the index; same number; see 3.3 |
| (iii) | a separate `assert exists ...` row, then the binding | NEW-P (permission) then the binding alone | the record: the row is `str_fz`'s precondition, no `exists` outside the block (item 18) |
| count | inline `(sl + 1)` in the fixtures | the existing count temporary `t__n := t__g + 1` | what the range call machinery already writes |
| B3 (lint) | the application is on a line of its own, `^\s*<local> := str_fz...` | the same: NEW-GF is one `Assign` statement with a map row `application.precondition` | Q4 of the lint plan: the entry is on the binding line, not on an assert |
| B6 | the ghost argument of a call is `sl_<q>`, `sl_<q> - x`, an integer literal or a `t__k` | always a `t__g` bound by NEW-GO or NEW-GF | (i) literals are Part C |
| B7 | no row for (ii) | NEW-Q is a plain atomic `assert` with a map row (`out-of-bounds`); never assumed | G1 |

New line kinds for the lint (item 18): NEW-L1; NEW-L2a/b (in the atom's group, requires of both atoms and ensures of the
owned atom); NEW-Q; NEW-P (the existing marked wildcard row shape over `[offset_of(t), END)`); NEW-GO; NEW-GF; NEW-B;
NEW-T, NEW-N; NEW-RT, NEW-RN; the two prelude blocks.

## 6. Decisions of the orchestrator (a) to (d): how they land here

- (a) `StrLen` is an ordinary `size_t` term in the listed positions, a count only in the forms of S7, never an offset:
  S6, S7. The term's operand is a `Formal` of a parameter whose string atom the `requires` holds (before it, in the
  `requires`): S6.
- (b) (iv): no VIR rule at all (3.3, N4). The root rule is the encoder's.
- (c) guarded atom / not a top-level conjunct / beside another atom or marker: S2, S3.
- (d) a `requires` atom with no partner: accepted (S4).

## 7. The lowering's work list (for Part 2, after Commit 1) and the self-test plan

Files (mine): `src/vir/vir.h`, `vir.cpp`, `check.cpp`, `lower.cpp`, `lowered.h`, `src/viper/emit.cpp`, `prelude.cpp`,
`prelude.h`, a new `src/viper/selftest_cases66.inc` (the next number; I will ask the orchestrator for the `git add -N`).
1. `Env` gets `std::vector<E> ghost_len` (indexed by parameter): own env (contract and body) leaves it empty and
   `StrLen` lowers to `low::var("sl_" + stem)`; the call's `cenv` fills it with `t__g` for every string parameter; in
   mode Call a `StrLen` whose entry is null is an internal error (fail closed: a call env never falls back to the
   callee's own formal name).
2. `function()` and `wf`: the formals and NEW-L1 (3.1); bodyless trusted methods print them too.
3. `range_atom_value`: NEW-L2a/b (3.2). `call()` / `call_atoms`: the string argument block (3.3), the `str_args`
   lookup by parameter, `use("str_fz_...")`. `range_returns`: NEW-RT/RN (3.4). `LStmt::Assign` + `emit.cpp` (3.3).
4. `prelude.cpp`: the blocks (3.5). `vir.cpp`/`check.cpp`: sections 1 and 2.
5. Self-test cases (each rule a must-verify and a must-fail; vacuity of each atom; each refusal a rejection case), in
   `selftest_cases66.inc`: lowering: strlen read atom, owned atom (`upcase`), (ii) own and at an offset, (iii) local
   array, global array, `static` array, range parameter, `unsigned char` of each, two string parameters in one call,
   `StrLen` as a loop-invariant term, a measure, a `check`, an ensures, a range count (`strlen(s) + 1`), a quantifier
   count, an `Apply` argument, an element index; twins: no terminator, wrong ghost, offset past the end, array handed
   away (row P), stale string (NEW-N), terminator overwritten (NEW-T and NEW-RT), zero stored below (NEW-RN), vacuity.
   Rejections: S1 to S11 each once. The pre-existing outputs stay byte-identical (`diff -rq` against
   `build/m4.6/s2/base/selftest`).
6. Silicon on the new lowering cases within my 3-run share, one at a time.

## 8. Open points for the orchestrator

1. **Row NEW-P** (3.3): build it (my recommendation) or not.
2. **NEW-Q over the bound value** instead of the record's text (3.3): same number, same fact; needs your word because
   the record says `sl_p - i` with `0 <= i && i <= sl_p`.
3. **The ghost formal's position and the bound row in the prologue** (section 5): both change the lint plan's B5/B6.
4. The map message wording of the NEW rows is mine; the encoder may refine it. Tests pin category and line only.
5. `__wf` text of a string function, `unsigned char`, and a global/`static` array root are [I] (not run).
