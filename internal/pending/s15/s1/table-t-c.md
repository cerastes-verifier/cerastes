# Table T-C (il-analyst-v, 2026-12-25): what in `src/vir` leans on `const` before Part C

All [R] = read in the worktree's files (`cac04e8c37` + this session's Commit 1 edits); [I] = inferred. Nothing here was run through the verifier (Part C is not built). Line numbers: `src/vir/check.cpp` of the current worktree.

## Answer in one line
`TrustedPointerEq`, `pure_compares` and `may_write_through` do not lean on `const`. **One rule group does: the read-only block rules (record 0075 item 11, `ro_walk`/`ro_stmt`)** assume that no write to a read-only block and no `owns` of one reaches the VIR. They fail closed, but with `unsupported_expression`, not `permission`.

## Why nothing else can
VIR types carry no qualifier [R: check.cpp `table_parameter`'s comment ~1572; `predicate_rules` ~4354; lower.cpp ~35353]. A rule of `src/vir` can lean on `const` only through what the encoder refuses to build.

## The rows
| Rule | Where | Leans on `const`? | Across `const` after Part C |
|---|---|---|---|
| `TrustedPointerEq` (0037 item 12; every bodiless, trusted contract) | 287 to 1200, run from `function()` | No: it reads `Binary` `==`/`!=`/ordering over two `Ptr` operands, and places of atoms | Refuses exactly the forms it refuses at equal qualification |
| `may_write_through` / `read_is_input` | ~671 | No: counts `owns`, `owns_range`, `owns_block` atoms of the `requires` by root | Once `owns` over a pointer to `const` is accepted it is counted: the read stops being an input (more conservative) |
| `pure_compares` | ~601 | No: any pointer comparison in an applied `pure` body | unchanged |
| pointer difference in a contract (`new_pointer_form`, `new_form_rules`) | ~11990 | No. `TrustedPointerEq` does not look at a `PtrDiff` (not a `Binary` of two pointers), at any qualification | the encoder's `pointer_difference` is the only `const` gate |
| `table_parameter` (0076 item 21) | ~1572 | No: a shape rule; `K2 **` and `K2 *const **` are one VIR type already, and `owns` over `K **` is accepted today | unchanged |
| read-only blocks: "a write to a read-only block" | ~12980 (`StoreE`), ~13070 (`Store`, `ArrayZero`, `ArrayCopy`) | **Yes** | `((int *)K)[0] = 1` with `K` a static `const` array reaches it [I]: `rejected unsupported_expression`, not `permission` |
| read-only blocks: "... passed to `g`, which owns what it is passed" (`ro_owns_param`) | ~13000 | **Yes** | `owns` lent a `const` array of static storage, and `free((void *)K)`, stop here [I]: `unsupported_expression`, not `permission` |
| read-only blocks: the other positions (K2: read, call argument, pointer local's value) | ~12900 | No (a whitelist of positions) | a cast value in another position (stored, returned, a cell) stays refused here |
| `owning` on a `Var` or `Global` | `function()`, `global()` | No rule reads a qualifier (none can) | the four `owning` gates are all the encoder's. The comments at vir.h ~982 and ~1103 say `check_program` refuses `owning` over `const`: **stale**, to be reworded in Commit 2 |
| `free`'s view (`deallocates`), allocation views, markers, string atoms | | No | gates are the encoder's |

## 0037 item 12 across `const` (bodiless contracts)
Nothing special: the same rows as for two `int *`. Refused stays: an equality of two arguments in an `ensures` (`cp == p`); two results; an operand of no accepted form (a `?:` whose condition holds a result or a read the function may change); an ordering without an atom on the input.

## Predictions for listed pins [I, from reading]
- `reject_contract_qualifier_cond.c` (L9) and `_cond_cell.c` (L10): **still rejected `unsupported_expression` at the same line**, now by `TrustedPointerEq` ("an operand of no accepted form": the `?:` condition `r != NULL` holds the result, `*pp != NULL` reads an owned cell, so `clean` is false). The text changes. Agrees with cold-read finding 5.
- `_cast_cell.c`: `(const int *)*pp == v` under `owns(*pp)` is Output against Input: accepted; `_result.c` `r == v`: accepted. Consistent with their known flips.
- `const_array_reject_free_cast.c`: stays at `check_program`'s "which owns what it is passed": same tag and line, another text.
- A test twin "`owns` lent a `const` array": `permission` only for a frozen LOCAL array; for a static one it is the read-only rule's `unsupported_expression`.

## For the orchestrator (a choice for Part C, nothing to build now)
The two read-only rules against §2's "`permission` at any write to a `const` object, through whatever pointer":
(a) keep them (fail closed; no code, no Viper change; pin both texts and say so in record 0078) or (b) delete them for the cast forms so the lowering's write rows report `permission` (needs a check that the lowering has a row for a store rooted at `GlobalAddr` of a read-only block: not checked). I would take (a).
Counsel: not asked (no call used).
