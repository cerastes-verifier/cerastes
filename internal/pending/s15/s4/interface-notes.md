# S15 session 4: interface notes for Parts S and P (il-analyst-v; evidence: `il-evidence.md`)

Positive identification throughout: what is not named here is refused (the tag given) or is `internal`. Line numbers are of the base `5ce420dd50`.
[R] read in code or output; [I] inferred. "Open" items need the orchestrator or counsel before code; the default is the fail-closed one.

## Part S (Commit 6): `cerastes_string(r)` on a result

### S-VIR
| node | meaning | set by | checked by (`check.cpp`, new `result_string_rules`) | lowering |
|---|---|---|---|---|
| new `Expr::Kind::StrResult` (Bool; `a` = `Result`, `b` = `Formal s`) | "the result's string is the rest of `s`'s": no permission, no row | encoder `spec_string_atom` (31432) when the operand, under one generated cast, is the result binder, instead of today's refusal | only in an `ensures` of an ordinary function (not `pure`, predicate, lemma, entry, a function-pointer contract type or dispatcher); at most one per function; in an `&&` chain that is the clause's top level or the right operand of `r == NULL \|\|` (either order of `==`, nothing else); **the same chain** holds `Le(Formal s, Result)` and `Le(Result, ElemAddr(Formal s, StrLen(Formal s), Add))`; `s` has a string atom in the `requires` and its partner in the `ensures`; `s.pointee == result.pointee`, a character type | `true` |
| new `Expr::Kind::StrRest` (type `size_t`; `a` = `Result`, `b` = `Formal s`) | `cerastes_strlen(r)` = `ghost(s) - (offset_of(a) - offset_of(b))`, not C's `r - s` | encoder `spec_strlen` (31511) for the result binder, only after a `StrResult` of the same chain | only in an `ensures`, in the chain of a `StrResult` with the same `b`, to its right; never a range atom's count or offset (M8) | the term, over the env's ghost of `s` (`env.ghost_len`, else own `sl_`; see `case StrLen` at `lower.cpp` 20850); no obligation of its own |

Why two kinds and no field: `StrLen`'s readers take `a->index` of a `Formal` (`check.cpp` 7270, 12943, 13066; `lower.cpp` 20852; `encode.cpp`
31264-31327), so reusing it with `a` = `Result` misreads silently; a `Function` field would not say where the atom stood. Switches to add a case
to (default: refuse/internal): `vir.cpp` 2553, `check.cpp` 10966, 15367, 16190, `lower.cpp` 20850, 38541, `encode.cpp` 30968, 31015, 48369, and
every walker that lists kinds (`-Wswitch`; the VIR self-test printer).

### S caller side: no VIR change
`initializer` (49640) ties `str_roots[var]`. New case in `string_shape` (31850), `declaration == true` only: after peeling `ReportAt`,
`a->kind == Call`, the callee is a function itself (not a dispatcher) whose `ensures` holds a `StrResult` with `b` = formal `j`; then the shape is
`string_shape(a->args[j], pointee, false)` (a `LiteralConst` becomes `LiteralBlock`, as for a local today). The argument being itself a call stays
refused. The local is noted "no write at all" (`str_written`, not only `str_nonstep`: the record says never assigned); the argument's local
`sh.local` enters `str_parent` as for `r = q` today. `StrArg` is unchanged, `string_call_rules` (14333) accepts any argument pointer for
`OwnParam`, `Array`, `RangeParam`, `LiteralBlock`: **no rule change**.

### Readers of a string argument's root, with a tied result local (the widened meaning)
| reader | what it does with the new value |
|---|---|
| `lower.cpp` `str_block` (21836-22060) | `OwnParam`: offset row and ghost from the root, computed from the bound pointer; the other roots: `str_fz` or literal extent over `block_of(t)`; every callee row is exhaled with that ghost, so a wrong root only fails. L to confirm: `OwnParam` asserts offsets only, so the block equality rests on the callee's permission rows over `block_of(t)` |
| `lower.cpp` `literal_rooted` (21815) | reads the kind only: right as for a tied local |
| `lower.cpp` 22069-22095 (callee holds K, pointer rooted at K) | reads `StrArg::root`: a result tied to K's string is mapped as K |
| `lower.cpp` ~22848 | returns -1 for a parameter with a `StrArg` (no own amount): as today |
| `vir.cpp` `read_only_in_expr`, `literals_in_expr` (6119) | walk `sa.root`: the holder is found through the root, as for a local |
| `check.cpp` 2155, 5820, 14046 | walk `sa.root` as an expression: no new node kind |
| `encode.cpp` `settle_string_params` (31770) | must refuse the result local under the stricter rule above |

### S open questions (fail-closed answers)
1. Must the `ensures` also hold the atom on `s`? **Yes**, the partner of the same kind (`string` or `owns_string`). `cerastes_owns_string(r)`: refused.
2. Guard: none, or `r == NULL ||` / `r == nullptr ||`. `!(..)`, `?:`, `r != NULL &&`, two chains: refused (`cerastes-string`).
3. A callee that writes the string and returns into it: no new rule (only `owns_string` can write, and its `ensures` restates the terminator and nonzero rows).
4. `const char *q = p;` with `p` a tied result: tied by record 0075 item 6 (iv)'s chain (existing); `p` never written, `q` may step. **Accept** (existing rule).
5. `p++`, `p = x`, `&p`: refused. `p = find(..)` after the declaration, `(t = find(..)) != NULL`, `c ? find(..) : s`, `strlen(find(..))`: refused (today's texts).
6. Result maybe null: no tie rule; the later call's rows fail (table T-S, il-analyst-L).
7. Both `s1` and `s2` ordered in one chain: refused (ambiguous). `cerastes_strlen(r)` without or before `cerastes_string(r)`: refused.
8. A function-pointer contract type or a call through a pointer: refused in the type, no tie (M8). A bodiless contract may state it (the spike's `find` is bodiless).
9. `cerastes_strlen(p)` on the caller's result local (in a `check` or invariant): stays refused (a parameter only).

## Part P (Commit 7): a read-only block's address as a pointer's initializer

### P-forms accepted (both (a) and (b)), by the constant and `address_as_written`
`&K` of a scalar block, `&T` of a structure block, the decay `K` of an array block (incl. `&*K`, `(K)`, a qualification cast that only adds).
All offset 0, no subobject path: `&K[0]`, `&K[i]`, `K + n`, `&T.x`, `&K` of an array (`int (*)[4]`), an integer cast, a folded `?:` keep today's refusals
(`address_as_written` refuses the folded ones: questions 1614, 2020). K = a scalar/bool named constant (`const_cell(K)` makes the block), a
`const` structure or array of static storage. A function pointer block (`T *const *`), a literal, a `const`/pointer-global `p` as K: refused.
`address_target` (23867) gets a flag "for a pointer object's own initializer", true only at 24155 and the new (a) reader; leaves (25027, 25342),
`address_constant` (24074) keep the refusals.

### (a) `const T *const p = K;` (global, `static`, `static` local, `constexpr`): **no VIR change**
The encoder keeps `named_address_[p] = K` (never `named_`, whose value is a literal and whose private-name exemption rests on "an address is
refused"). Every use of `p` the front end writes (`var p`, or the folded constant whose `expr` is `var p`) is encoded as the same use of `K`:
`GlobalAddr(K)` or `ElemAddr(GlobalAddr(K), 0)`. So `ro_site_key`, `register_ro_address`, `ro_block_of_address`, `is_const_cell_address` and
`decayed_array_variable`'s callers must take `var p` as `&K`/`K` (site registration as for `K`, so `return p`, `p == q`, `&p` are refused as
K's are). `check.cpp`'s read-only rules then apply unchanged. A header's contract that names `p` is refused by the private-name rule (default deny).

### (b) `const T *gp = K;` mutable, file scope
| VIR | meaning | set by | checked by |
|---|---|---|---|
| `Global::target` (existing) may be a `read_only` global | `program_start` states `gp == &K` | `read_global_init` 24155 | K12 (`read_only_rules` 14175) relaxed for exactly: `!g.read_only && g.owner == nullptr && g.type.is_ptr() && g.init_kind == Addr`, the pointee check of `global_value` (3849) unchanged. Leaves and elements (`ro_target` 14136): unchanged, and now also refuse a target that is itself such a pointer global |
| holders | a function that mentions `GlobalAddr(gp)` holds K's group | `held_blocks` (`vir.cpp` 6203): for a `GlobalAddr(g)` with `g->init_kind == Addr && g->target->read_only` add `g->target` | the same function serves `check.cpp` K6 and lowering |
| designation: `Binary(Eq\|Ne)` of `Deref(GlobalAddr gp)` and K's address | `gp == K` (`gp == &K` for a scalar or structure) | encoder: an operand pair read positively (the IL forms of `il-evidence.md` P3); K's side `GlobalAddr(K)`, or `ElemAddr(GlobalAddr(K), Const 0, Subscript)` for an array, as code builds the decay | new `RoAllow::Designate` in `ro_walk`'s `Binary` case (13958), code and contracts, only when the other side is that `Deref` with `gp->target == K`; `ro_use_ok` still refuses `pure`, lemma, predicate, bodiless, entry, `old`, quantifier |

No new node kind, no new field. The contract side of an array's decay is new for `ElemAddr` of a global (today refused by the encoder for every
global array): L to say in T-P2 whether lowering takes it in a contract.

### Readers of `Global::target` / read-only blocks that meet the new value
| reader | what it does |
|---|---|
| `lower.cpp` `program_start` (2302, `Init::Addr`) | `value == loc(GB_K(), 0)`: right for all three block kinds |
| `encode.cpp` `addr_init_` (24168) + `spread_unknown_globals` (25826) | **must skip read-only targets**: else a C++ external `const int *gp = A;` (unknown value) makes `A` unknown, a read-only block without values (internal error) [R code] |
| `make_unknown` (25770 area) | clears `target`: an unknown `gp` holds nothing and designates nothing (its `gp == K` stays refused, M8) |
| `lower.cpp` `is_known_leaf` (15735) | leaves only: unchanged |
| `vir.cpp` `initial` (5939) | escape walk over targets; L/V to re-read for a read-only target |
| `lower.cpp` 22069-22095 | the K-rooted-argument row peels to `GlobalAddr(K)`: a loaded `gp` passed to a callee that holds K is not mapped (internal error at the call). L: extend to `Deref(GlobalAddr gp)` with `gp->target == K`, or list the limit |
| the entry's groups (`held_blocks`) | `main` holds every read-only global already |

### P open questions (fail-closed answers)
1. `int *gp = (int *)&K;` (drops `const`): record item 3 makes such a cast the identity "in code", `address_target` says "only qualifiers may be added". Default **refuse** (M8, today's text); item 3's words may be read the other way (writes would fail by permission): orchestrator.
2. `gp == &K` for a scalar or structure in a contract: item 4 refuses `&K` in contracts, item 11 says `p == K` (which only types for an array). Default: **accept `&K` in the designation position only**; else (b) on a scalar cannot be stated in any contract.
3. `gp == &K[0]` (folded `const K` in C, unfolded in C++): refuse. `!=`: accept beside `==` (same position).
4. `const int *gq = p;` (a `const` pointer in another initializer; the constant's `expr` is `var p`): today "computed address"; default refuse, with a text that says so.
5. `pp = &p`, `&gp` as an initializer or a leaf, a `static` local mutable pointer `= K` (record says "pointer global"): refuse (M8).
6. `*p`, `*cp` in a contract on a scalar (C++ folds them to K's value with `expr *p`): refused as `*&K` is today.
7. Contract reads through `gp` (`gp[1]`, `*gp` in a `requires`): no new rule; a place through a loaded pointer needs an atom, which a block refuses. Expected refused; T-P2 reads in code only.
8. A function that names `gp` only, or reassigns it: holds K's group (extra, sound). A bodiless contract naming `gp` without K: unchanged; with `gp == K`: refused by `ro_use_ok`. A `pure` function naming `gp`: holds nothing; `*gp` asks its own permission.
9. Pointer LEAVES and ELEMENTS holding `&K` (a member, a `const` array of pointers): record items 5 and 7 and `lower.cpp` 15731 name "item 11" /
   "Part P" for them, but item 11's text and the plan's §2 row P name pointer objects only. Default: **leaves unchanged** (refused, M8), and the
   texts that say Part P reworded: orchestrator.

## Built (il-analyst-v-b; the VIR header is in, the tree compiles)
- `Expr::Kind::StrResult` (Bool) and `Expr::Kind::StrRest` (size_t), appended to the enum; builders `Builder::str_result(result, formal, loc)`, `Builder::str_rest(result, formal, size_t_type, loc)`.
  `a` = the `Result` node, `b` = the `Formal` node (NOT a `StrLen`): both of one pointer type (the builder throws otherwise). Give the `Result` its binder name (`b_.text`) BEFORE calling, then c_text is filled.
  The encoder wraps nothing: a generated cast over the binder is peeled, `a` is the `Result` itself.
- **For il-analyst-l:** `lower.cpp`, `lower_node`, has a placeholder `case Expr::Kind::StrResult: case Expr::Kind::StrRest:` (internal error, "before its rule is written") just above `case StrLen`. Replace it
  by the rows of S-VIR (StrResult: `true`; StrRest: ghost(b) - (offset_of(a) - offset_of(b))). Other switches over kinds in `lower.cpp` have `default:`; see "reader list" below when it is written.

## Built: Part S in check.cpp (`result_string_rules`, il-analyst-v-b). What check_program accepts (edg-backend: the encoder must not accept more; anything past it is an internal error)
- Node: `StrResult` `a` = Result, `b` = Formal (c_text optional). Function: not `pure`, predicate, lemma, entry `main`, not `fn_dispatch`/`fn_ext`. Result, parameter type one pointer type to an 8-bit non-enum.
- Position: in an `ensures`, a conjunct of the clause's `&&` chain, or of the chain right of `result == NULL ||` (the `==` either way round) that is a conjunct of the clause. `ReportAt` and C's `ToBool(BoolToInt(x))` are transparent everywhere.
- Before it in the SAME chain, for its `b`'s parameter: `Le|Lt(Formal s, Result)` or `Ge|Gt(Result, Formal s)`, AND `Le|Lt(Result, End)` or `Ge|Gt(End, Result)`, End = `ElemAddr(Formal s, StrLen(Formal s), Add)`.
- No OTHER parameter with a string atom has both orderings before it in that chain. `s` has a string atom in the `requires` and, with no guard, one in the `ensures`. At most one `StrResult` per contract.
- `StrRest` (same `b`, type of the atom's count): in a conjunct BEHIND the atom in its chain (for the guarded chain: the inner chain). Its nearest parent, looking through `Convert` and `ReportAt`, is a
  comparison or arithmetic `Binary`, or unary `-`/`~`; above that, any `Binary`, `Unary`, `Convert`, `ReportAt`, `ToBool`, `BoolToInt`, `Cond`. Refused: as a bool
  (`cerastes_strlen(r) ? ..`, `!cerastes_strlen(r)`), a count, an index, an argument, under `old`, in the chain before the atom or in another chain.
- Every other `StrResult`/`StrRest` (statement, `check`, invariant, measure, `requires`, pure body): error.

## Walkers of check.cpp/vir.cpp over the two kinds (both children are leaves, `Result` and `Formal`)
- `reads_heap`: false (no load; the ghost is a formal). So framing, `old` and atom-order rules see no read.
- `same_pure_expr`: equal when `b` names one parameter.
- Generic `a/b/c/args` walkers (guard_ok, mentions_*, the static-leak walk, constant folding's `unknown()`) see only the two leaves: they neither gain nor lose anything.
- `pointer_node`: false (not pointer-typed); `constants_only`, `tie_index`, `tie_place`, `same_tree`, `input`: false (conservative: never equal/never an input).
- A quantifier body, a `CERASTES_KEEPS`, a predicate value clause, a sequence position: refused by their positive lists. The sequencing walk (`Sequencer::expr`): a leaf.
- `lower.cpp`: placeholder internal error in `lower_node`; its other switches with `default:` are il-analyst-l's to read.

## Built: Part P in check.cpp / vir.cpp (il-analyst-v-b)
- K12 (`read_only_rules`): the one initial address of a read-only block is a mutable pointer GLOBAL's (`ro_pointer_object`: not `static` local, no `owning`/`ref_to_uninit`, `init_kind == Addr`, its pointer type is
  to K's type, or of an array K to K's element: a pointer to an array, the `&K` form, stays refused). Leaves and elements: as before (refused). `&gp` in another initializer: not refused here (0041 as is).
- `held_blocks`: `read_only_in_expr`/`_stmt` take `through_pointers` (default false, so the encoder's refusals are as before); with it a `GlobalAddr(gp)` of a target-bearing pointer global counts as K's.
- `ro_walk` (`Binary`, `ro_designation`): `Eq`/`Ne` of `Deref(GlobalAddr gp)` and K's address (`GlobalAddr K` for a scalar or structure, `ElemAddr(GlobalAddr K, Const 0, Subscript)` for an array), either
  order, `ReportAt` transparent; `ro_use_ok` judges the position (refused: `pure`, predicate, lemma, bodiless or entry contract, `old`, quantifier, `decreases`, `pure` application). No new `RoAllow` value.
- `Checker::binary` puts the designation's array address into `contract_elem_ok_`, so the value of a global array's element 0 is accepted in a contract in that position only.

## Readers of `Global::target`, held blocks and `Global::read_only` with a mutable `gp` whose target is read-only
| reader | what it does |
|---|---|
| `vir.cpp` `held_blocks` (through `read_only_in_expr`) | holds K for any function that names `gp` (body, contract, loop clauses) and, by closure, its callers; `main` holds all anyway |
| `check.cpp` K6 (pure/predicate/lemma call a holder), the loop-with-instance rule (~15626) | see the wider holders (intended) |
| `check.cpp` K12 / leaves (`ro_target`), `global_value`, `fn_initial` | relaxed for `gp` itself only; the pointee check is `global_value`'s; `FnRules` not reached (K is no function) |
| `check.cpp` K1/K-shape checks of K (13781..14150) | read K's own fields, not `gp`'s |
| `vir.cpp` `AddressFlow::initial` (static-local address leak) | a `static` local read-only target would be a leak source but the result drops read-only globals: no effect, unchanged (gp at file scope cannot name a local anyway) |
| `lower.cpp` `held_groups` / `held_struct_groups` / loop carry | via `read_only_holders`, so `gp`-holders carry K's group |
| `lower.cpp` `program_start` (`Init::Addr`, ~2302) | `value == loc(GB_K(), 0)` |
| `lower.cpp` `is_known_leaf`, ~15741 | leaves only: unchanged |
| `lower.cpp` ~22069 (K-rooted argument) and the contract `ElemAddr` backstop ~21107 | il-analyst-l's (a loaded `gp` passed to a holder of K; the array designation) |
| `encode.cpp` `spread_unknown_globals`, `make_unknown`, `addr_init_`, `read_only_in_expr` callers | edg-backend's (skip read-only targets; default `through_pointers = false`) |
