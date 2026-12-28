# il-analyst-V report 1: table T-U1 (the VIR of the chain forms), 2026-12-27 21:05 UTC

**Outcome: `C` is computable where `list_derefs` runs. No STOP.** Every chain read sits in one finished VIR statement (or in the run of statements one `insert_unfolds` call covers); the only conditional evaluation kinds between the root and a read are `Binary LAnd`, `Binary LOr`, `Cond` and the bodies of an `If`. Two things the briefing expected differ (items 2 and 3 below).

**Evidence.** [R] A dumping copy of cerastes (HEAD `vir.cpp` plus a printer in `place_give_backs`, linked with copies of the w0-matching libraries; `$S/il-analyst-V/dump/cerastes-dump`, nothing in `$W`'s build changed), run by `$S/il-analyst-V/probes/run.sh <probe> --std=...` (`--cerastes_verify_selftest=silicon_timeout`, so exit 3 is the expected end). Probes `u1.c` (C23), `u1b.cpp` (C++20), `u1g.c` (ghost), `u2.c`, `u2r.cpp`; dumps in the `.err` files beside them, compacted `u1.compact`.

## The VIR
- [R] Flags: `int`, `char`, `short`, `unsigned`, `long`, enum, `wchar_t`, `char8_t`, object and function pointers: `ToBool(Local)`. `_Bool`/`bool`: `Local` of type Bool, no wrapper. `!a`: `BoolToInt(Unary not(ToBool a))`. C23 wraps every truth value used as an operand as `ToBool(BoolToInt(x))` (C++ does not).
- [R] `a && n->next->value > 0` = `Binary &&(ToBool a, ToBool(BoolToInt(Binary >(Deref(MemberAddr(Deref(MemberAddr(n,next)),value)), 0))))`. `?:` = `Cond(ToBool c, b, c)`. Nested `&&`/`||` nest the same way.
- [R] Comparisons: `k > 0` = `Binary >(Local, Const)`; `p != NULL` = `Binary !=(Local, Null)`; `bb == true` = `==(BoolToInt(bb), BoolToInt(Const true))`; `ch > 0`, `ch == 'x'`: `Convert:int(ch)`; C `e == F_YES`: `Convert:unsigned(e)`, `Convert:unsigned(Const 1)`; `u > 0`: `Convert:unsigned(Const 0)`; `u > k`: `Convert:unsigned(k)` (sign change); `l > k`: `Convert:long(k)`; `k > -1`: `Unary neg(Const 1)`, not a `Const`.
- [R] Statements: the inserted `Unfold`s stand first, then the statement, siblings in one list (`Assign`, `Decl`, `ExprStmt`, `Return`, `Check`, `GhostDecl`, `GhostAssign`, `Store`, `If`, `Switch`). `x = 1, y = x && chain`: `Unfold, Unfold, Assign x, Assign y` (x written in range, dropped). `int k = 1, v = k && chain;`: **`Decl k, Unfold, Unfold, Decl v`**: `k` is declared BEFORE the step. `a ? (v = chain) : (v = 0)`: one `ExprStmt Cond`; `a ? (void)(v = chain) : (void)0` and `a ? free(n->next) : (void)0`: a reader `If`; `a && (v = chain)`: `ExprStmt` of `&&` with `AssignE`. `free(a ? n->next : NULL)`: no chain unfold (item 18). `if (a) free(n->next);`: unfolds inside the user's block, no `C`.
- [R] `GhostDecl gf` is a plain Viper local `var v_gf__3: Int` (`u1g.vpr:47,69`), and a ghost condition reads it plainly: ghost locals may stand in `C`.
- [R] No volatile or reference local can exist (`unsupported_type`); a `static` local is `Deref(GlobalAddr)` (memory); an address-taken local is flagged `address_taken`.
- [R] Later passes: `scope_pure_reads` and `CellTempScope` wrap the whole run, unfolds included, in one Block (`encode.cpp` 40800, ~18405); pending decls are flushed before the unfolds' mark or inside the run. [R] `place_give_backs` (`vir.cpp` 6921) is the one pass that inserts into a list afterwards: a `GiveBack` behind a statement. [I] It can stand between two statements of a comma's run only behind the last user of a walk's cursor, so a count "the next n siblings" then ends one statement early; the statement it loses is behind every read through the cursor, and `GiveBack` writes no local: the checker loses nothing it needs for a read of the cursor's chains. `C` itself is never unsound (it only guards an exchange).

## Decisions
**1. `C` is computable in `list_derefs`** [I from the above]. Three things for edg-backend:
- **Conjunctions must be flattened**, through the `ToBool(BoolToInt(.))` wrapper: `X && Y` true gives conjuncts X and Y; `X || Y` false gives !X and !Y; `!!X` is X. Without it, `a && n->next->value > 0 && n->next->next->value > 0` drops the whole left operand `(a && n->next->value > 0)` for the longer chain's place, and `n->next` (read by that place too) gets no `C` at all: the flip's kind of false alarm stays for two-step chains.
- `if`/`switch`: the unfolds are built before the statement is, so the writes of the controlling expression must be read from the expression itself (an `if ((have = g()) && ...)` must drop `have`).
- `writes_local` (`vir.cpp` 6169) misses `GhostDecl`/`GhostAssign`; `stmt_writes` adds them.

**2. `int k = 1, v = k && chain;` keeps `k`** (table T-U1's "Expected" says both last forms drop it). Sound: `k`'s declaration is a statement of its own before the step. **Please amend the table's cell or note it**; no code follows.

**3. No conversion is needed for a `bool`, `char` or `short` FLAG** (the briefing's premise): the truth test is `ToBool(Local)` or a Bool `Local`. Conversions appear only in comparisons. **Proposed amendment of item 19's "What qualifies" list** (positive identification; the rest dropped):
- (a) truth values: `ToBool(x)` (x an integer or pointer), `ToBool(BoolToInt(c))` as `c`; `==`/`!=` with `BoolToInt(c1)`, `BoolToInt(c2)` on both sides (as `c1 == c2`; `BoolToInt` anywhere else is dropped, because the row-free text would need `?:`, which the lint refuses);
- (b) `Convert` between integer types (no function-pointer type) with `dec::value_preserving(to, from)`: every value of the source is a value of the target, the rule by which the lowering writes no `conversion` row (`lower.cpp` `convert`); explicit or implicit (`char`, `short`, `bool`-sized, enum to `int`/`unsigned`; `int` to `long`);
- (c) `Convert` of an integer `Const` whose value lies in the target's range (`u > 0`, `e == F_YES` in C);
- (d) the negation of an integer `Const` whose result lies in the node's type (`k > -1`, `k != -1`): **not in item 19's words "integer constants"**, so name it.
Never: narrowing, sign change of a non-constant, floating, any other arithmetic or bit operator, `?:`.
**For the lint (lint-owner):** an integer literal can be negative (`-1`, and an enumerator with a negative value): the head's grammar must admit `-<digits>` (I will have the lowering's shapes listed in report 2). The lowering must also write `ToBool(p)` as `p != null` and `ToBool(i)` as `i != 0`.

**Counsel calls:** none.
**I go on with step 2** with (a) to (d) built into `chain_condition`; say if the amendment is not wanted and I drop (d) or any part (each is a few lines, and dropping one only gives today's text).
