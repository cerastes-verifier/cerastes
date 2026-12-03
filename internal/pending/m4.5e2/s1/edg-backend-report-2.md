# edg-backend report 2 (Task 1b: Part A's encoder-half site table) — M4.5e2 session 1, 2026-12-02

Read-only. Tree: b9a35f5c (src/ identical to d3438ec6, so the plan's `E` line numbers hold; each line below was re-read).
`E` = src/backend/encode.cpp, `C` = src/vir/check.cpp. I read the plan's sections 5.1, 5.6, 8 (Part A, B) and record 0065 (draft)
items 1 to 5, and the code at each site. I ran one thing: three 4-line probes through the lane `edg` binary (results under
"Findings", item F1). Nothing under src/ was touched.

## 0. The gate

Every new form is built only where `code_position()` holds (a new predicate over `cx_`, behind a flag that is closed in every
snapshot but the composed ones):
`!cx_.contract && !cx_.annotation && cx_.forall == nullptr && !cx_.pure_body && cx_.pure_fn == nullptr && cx_.const_depth <= cx_.addr_const`.
- `cx_.annotation` is true for a `check`, a loop invariant and a loop measure (E 21486, 21516, 21551, 21573), `cx_.contract` for
  `requires`/`ensures` (E 7215), and `encode_pure_body` sets contract + annotation + `pure_body` (E 7681-7685), so the one predicate covers
  contract, check, loop clause, pure body, a quantifier's function body (`cx_.forall`, E 15409) and a folded constant.
- `const_depth > addr_const` is "an expression the compiler folded"; `const_depth == addr_const > 0` is `address_constant`'s read of the
  original expression of a folded address constant (E 10073-10102): in C `int *q = g + 1;` / `&g[1]` is read that way, and this
  is the one place a `padd` is reached with `const_depth == addr_const`. It must behave as `&g[1]` does today (named base, `GlobalAddr`;
  subscript_address's own test is `const_depth > addr_const`, E 1932, 1985, 2222).
- The windows at E 4714, 5157, 5200, 5244, 5482, 5721, 6196 that set `contract = annotation = false` only walk VIR atoms and report; none
  encodes an IL expression, so they cannot open the gate.
- A refused position keeps today's text (`describe_operation`'s default path); a closed flag also does.

## 1. The site table

"Behind" = the refusal that would still stop the construct today if the encoder built it (check.cpp is the il-analyst's; Part A
adds its own rules there at A2, which is why "none" matters: a rule that A2 relaxes is not behind anything afterwards).

| # | Site (function, line now) | What changes in Part A | Behind it today |
|---|---|---|---|
| 1 | `operation()` E 18945; default E 19147-19151 (`reject(... describe_operation(k))`); the switch's cases end at E 19129-19145 | three cases `eok_padd`, `eok_psubtract`, `eok_pdiff` before `default`; in `code_position()` build, elsewhere fall to the default | a `padd` has no VIR node today, so nothing in C. Once built as `ElemAddr(form Add/Sub)`: in a contract C 4704-4710 refuses it as a value (text already says "`p + i` ... M4.5e2's") but **`*(p + i)` in a contract is `Deref(ElemAddr)`, which C accepts as `p[e]` (`contract_elem_ok_`) and a loop-site `*(p + i)` under a quantifier is read as a class `p[i]` (C 2836-2897): none** -> flag. In loop invariant / `check` / measure (not under a quantifier) `&a[i]`-like values are accepted by every layer today, so `q == p + i` there: none -> flag. Pure body: contract rules above, none for `*(p+i)` -> flag |
| 2 | `describe_operation` E 163-198 (cases E 177-182) | text kept for the refused positions; the record wants pure-body / function-of-a-quantifier refusals to name M4.5f1 (owner, 451), annotations to name Part C; so the three texts need a position argument or two texts. They say "(M4.5e2, decision 0059 item 1)": stale in the pure-body case | (the text itself) |
| 3 | `subscript_address` E 1878-2250. Split points: (a) E 1888 contract hand-off, E 1893 annotation refusal: stay in subscript only (padd is gated out); (b) base classification E 1920-2105 (global array E 1927-1950, named local E 1951-1982, array member E 1983-2022, row E 2023-2044, decay of a non-supported array E 2045-2058, pointer value E 2059-2105 with `forall_base_ok` and `struct_element_pointee_reason` E 1795) -> the shared helper; (c) E 2106-2133 loop-clause struct rule, E 2134-2142 `char_subscripts`, E 2167-2180 quantifier index form, E 2182-2191 loop-clause index rule: subscript only (all annotation-only except `char_subscripts`; a plain `char` operand of `p + c` is NOT `char_subscripts`, record item 2); (d) E 2143-2166 the integer checks (`no_read`, `bool_to_int`, enum / non-integer refusal) -> the helper; (e) E 2192-2250 `elem_addr` and the `&name[i]` spelling -> the form argument and `p + i` / `p - i` spelling (`index_text`, user_spelling) | the helper returns `{base_expr, name, named_array, named_local, row_base, av}`, then the integer operand; the base texts that say "an element of ..." / "a subscript of ..." (E 1957, 1972, 2049, 2085, 1932/1985 messages) take a "what" string so `p + i` is not reported as an element. `p - i`: the Sub form, never `Neg` (trap 3) | the same refusals as today for the subscript (unchanged); for `padd` on an unsupported base: the new texts |
| 4 | trap 5, `a + i` over a named array | route the padd's pointer operand through (b)'s classification (it calls `decayed_array_variable(base)` / `array_member_of_decay` / `row_of_decay`, which see the `array_to_pointer` node as the subscript's base does): the first step is `ElemAddr(AddrOf a, i)`. A second step `(a + 1) + 1` has an `ElemAddr` as the pointer VALUE and goes the pointer-value branch (value rows, not named): see F1 | C 5648-5700 type rules do not know pointer add; **none** for a wrongly built `ElemAddr(ElemAddr(AddrOf a, 0), i)` |
| 5 | `array_decay` E 2203-2290 (`ElemAddr(AddrOf a, 0)` with `finish_decay`) | not on `a + i`'s path; stays used for an array used as a pointer value (`int *p = a`). Part A must NOT call it for the padd's base | - |
| 6 | `indirect_read` E 18883-18935; `*(p + i)` | no change of its own: `expr(ops[0])` is the padd's `ElemAddr`, `b_.deref` of it is `subscript_read`'s `Deref(ElemAddr)`, giving `out-of-bounds`. Its contract / folded / non-value refusals stay (E 18898-18915). The struct-pointee branch after it (E 18930-18934, "a struct value read through a pointer") still refuses `*(p + i)` of structures. The spelling "as written" (record item 3) needs the padd's `c_text` to read `*(p + i)` | contract: `contract_read` (E 18890) is reached first and calls `expr`, which refuses the padd (flag); C: none for `Deref(ElemAddr)` |
| 7 | `comparison` E 12503-12625: ordering rejection E 12606-12611; `decays` helper E 12512-12517 | ordering of two pointers of one type in `code_position()` builds `Binary(Lt..Ge, a, c)` over pointers (record item 5: both non-null, one block, offsets compared; the rows are the lowering's); an ordering with a null constant stays rejected; in annotations the old text (it names M4.5e2) | the type rule C 5686-5700 ("comparison operands ... both must be the same integer type"): stands behind it **until A2 relaxes it**, then none -> flag. `decays` does not know `a + 1`: see F2 |
| 8 | `returned_local_address` E 24821-24959 (caller E 25033; `returned_member_local` E 24758-24818) | add `eok_padd` / `eok_psubtract` cases: the pointer operand in either position, recursed (`a + 1`, `1 + a`, `&a[0] + 1`, `s.a + 1`, `m[i] + 1` through the existing array cases); a pointer VARIABLE operand is not looked through (as `return p;`) | none (today `return a + 1;` fails earlier, at the padd) |
| 9 | `detect_array_address_test` E 2589-2680 (callers: `comparison` E 12522, `truth_context` E 27775) | `p + 1 != NULL`, `if (a + 1)`: today never reached (the padd is refused); once built they pass silently (`index_address` E 2510 needs `eok_address_of`). The compiler cells decide the set; GCC 12+ has `-Waddress` for pointer-plus-integer against NULL | none |
| 10 | the quantifier's pointer-argument guard E 15287-15294 (`address_of` only; text names `&a[1]` and M4.5e2) | add `padd` / `psubtract` operands of the argument (peeled one generated cast) with the same diagnostic, **in the encoder** (trap 8) | C 2863-2875 fires only when the body reads through the argument (`forall_loop_base` accepts a `Local` pointer or a named array only, C 2790-2800), and C 2845 only for a value use: **a quantifier that does not read through `p + 1` is not stopped by C: encoder guard required** |
| 11 | the pure application's pointer arguments E 8130-8140 (guard `address_of` for an argument named by an atom), E 8226-8236 (`bare` shape check) | an argument `p + 1` / `a + 1` of a pure function in a `check` / loop clause: the `bare` check refuses it **only if the callee reads through it** (`named_by_atom`); for a pointer parameter that is not named by an atom the `ElemAddr` value would be accepted as an `Apply` argument. Needs the same refusal as 10 (padd/psubtract) in the not-`named_by_atom` path | `bare` (E 8226) for named-by-atom; none otherwise |
| 12 | `contract_element_address` E 1458-1600 (callers E 1888, 12696, 13061, 14250) | **no change in Part A.** It repeats the pointer-vs-index operand pick (E 1460-1478) that subscript_address has (E 1896-1912): the shared helper may share that pick, but this function stays byte-identical (a contract's `p + i` is Part C). The padd never reaches it: a `padd` is not `eok_subscript` | n/a; `p + i` in a contract is refused at site 1 by the gate |
| 13 | `assign_target` E 23887-23999, indirect branch E 23889-23915 | `*(p + i) = v`: `expr(lops[0])` is the padd's `ElemAddr`, stored through like `p[i] = v` (the target type from `pointee`; a struct target refused E 23909). No edit, but a case: the store's rows are the lowering's | C: Store type rules |
| 14 | `member_read` E 18669, `member_of` E 17347 for `(p + i)->x` | `points_to_field` calls `member_of(expr(ops[0]), ...)` with the padd's `ElemAddr` as the pointer. **Not named in the plan.** Must be a refusal or a case; today `p[i].x` goes `place_address` via the subscript branch (E 18500-18530), which this route does not take | none known |
| 15 | `same_pure_expr` E 27471-27560 (`default: return false` at E 27545) | `p + 1 == p + 1`, `p < p`, `a + 1 == a + 1`: `eok_padd` / `eok_psubtract` / `eok_pdiff` are not in the case list, so the identical-operand rule (R5, decision 0025) stays silent where clang's `-Wtautological-compare` fires. Cells decide; the case list is where | none |
| 16 | the pointer-value `ElemAddr` consumers: calls (a `p + i` argument), returns, `Assign`, `Store` of a pointer, compound literals | no change in the encoder; the value is an `ElemAddr` exactly as `&p[i]` is today (E 18735-18780 `address_of`, subscript branch). The call rows for a pointer that is not a parameter (question 343) are Part X's | question 343's internal error, today for `&p[n]` passed on: the same shapes are now reachable by `p + n` |
| 17 | `describe_operation`'s default for `eok_padd_assign` / `eok_psubtract_assign` (E 197) and `assignment_parts`' E 24053-24056, E 24139 | Part B, not A: they keep today's texts in the Part A snapshot | `is_encoded_assignment_kind` E 23796-23819 does not list the kinds, so `p += i` still reaches `operation()`'s default |

Callers of `Builder::elem_addr` (16: E 1754, 2171, 2241, 2253, 2290, 2321, 2814, 3135, 3436, 10733, 18029, 18035, 20646, 22362,
23011, 23109): all stay as they are if A1 gives the form a default (`Subscript`), so only sites 3 and 1 pass a form. My snapshot
needs A1's `Builder::elem_addr(..., form)` and the `ptr_diff` Builder to compile: Task 2 starts when the il-analyst's A1 snapshot exists
(or I work on a base that has a stub of the two signatures that A1 replaces).

## 2. Findings the plan does not name

F1 (probe, lane `edg`, binary of b9a35f5c, files `build/e2-probe-1b/{g,g2,h}.c` in the lane): `(&a[1])[1]` verifies and
`(&a[1])[3]` is `out-of-bounds: reads (&a[1])[3] outside the object &a[1] points into` (g2.c:4); `*(&a[1] + 1)` is the
describe_operation text ("pointer arithmetic, `p + i` (M4.5e2, decision 0059 item 1)", h.c:4). So an `ElemAddr` over an `ElemAddr`
value already exists and composes offsets: `(a + 1) + 1` will be that shape and needs a case (value rows, not named). Only the
FIRST step over a named array is "named".
F2 (sites 9, 14, 15): three detector / member sites that a built `padd` newly reaches and that the plan's trap 7 names only in part
(it names returned_local_address, detect_array_address_test and `decays`; not `member_of` for `(p + i)->x`, not `same_pure_expr`, not the pure
application's non-atom pointer arguments, site 11).
F3: `encode.cpp` has 16 `elem_addr` callers; the form must be an optional argument.
F4: `annotation_checks.cpp` (the separate IL scan) has no whitelist of operation kinds and already names the compound kinds
(`side_effect_of` E 761-762); `walker.cpp` and `expr_tree.cpp` do not enumerate arithmetic kinds. No change there.
F5: the flag must be a compile-time or `Encoder` member constant that the composed snapshots flip, since three of the sites (1, 7, 10/11)
have no refusal behind them in C; rows 1, 7, 10, 11 are the only ones where a flag is the only stop.

## 3. Rejection texts naming M4.5e2 (or "decision 0059 item 1") that Part A touches

- E 178, 180, 182 (`describe_operation`: padd, psubtract, pdiff): touched; "decision 0059 item 1" is wrong for pointer arithmetic
  (0059's item 1 is arrays); the pure-body / quantifier-function case names M4.5f1 (owner 451), the annotation case Part C of this row.
- E 12610 (the ordering of pointers): rewritten (A4); the annotation case keeps a text that names Part C.
- E 15292 (the quantifier's pointer argument): extended to `p + 1` / `a + 1` (site 10).
- E 8136, 8232, 8234 (a pure application's pointer argument, naming `p + 1`) and E 14551, 14552, 14567 (the same under a quantifier): they
  stay true in Part A (the form is refused there until Part C) and name `p + 1`; they are re-pointed by Part C, not A. C 2845, 2868, 2874,
  2875, 4710, 5998 (check.cpp, the il-analyst's) say the same of `p + 1` / `p + i` and stay true.
- E 18782 ("an element's address and `p + i`: M4.5e2", `&p[e]` in a contract) names `p + i` and stays true until Part C.
- Part B's, for completeness: E 24053-24056 ("an increment or decrement of a pointer": names no session) and the default text for
  `eok_padd_assign` / `eok_psubtract_assign` (E 197: "the operation eok_padd_assign": names no session).

## 4. Next step (also in the state file)

Task 2 waits for record 0065's revision by P86 and S51 and for the il-analyst's A1 (VIR form and `ptr_diff` Builders). First edits, in
order, each proved by `rejections.py --base` on a snapshot: (1) the flag and `code_position()`, with the gate closed, and the shared helper
split of `subscript_address` (byte-identical output); (2) the `operation()` cases behind the flag with the refusals of sites 10, 11;
(3) `comparison` and `returned_local_address`, and the detector sites 9, 14, 15 as the cells decide.
