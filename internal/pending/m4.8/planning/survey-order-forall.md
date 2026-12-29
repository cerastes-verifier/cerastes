# Question 529 (pointer ordering) and `cerastes_forall` outside a positive position (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

W = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8`; `lower`, `check` = `W/src/vir/*.cpp`, `encode` = `W/src/backend/encode.cpp`, `lint` = `W/scripts/lint_viper.py`, N = `W/tests/memory/negative/`. Nothing was run.

## 1. Question 529

**Finding for the owner: 1710 (a), read literally, flips more than the one pin.** Today an ordering in an annotation also says "one block", and two documented idioms use that.
- `p <= q && q - p == k`: `&s.x <= &s.y` is true in C but `&s.y - &s.x` is undefined, so the difference's row (lower:8771) loses its premise.
- `p <= r && r <= p + n`: `p + n` may equal the next member's address, so `r` may lie outside `p`'s array.

**Today**
- Dispatch is at lower:22388-22397.
  - Code: `ptr_order` (8792-8819) emits the `pointer-comparison` row, then compares offsets. The old 7684-7702 is stale.
  - Annotations: `ptr_order_statement` (8825-8842).
- Both use `one_object` (8844): non-null and equal `block_of`. There is no prelude order function.
- Member k is its own block, `loc(member(base,k),0)` (4366). The same holds for locals, globals, heap blocks and parameters.
- The encoder refuses `&gs.x < &gs.y` on a global, written directly or folded (encode:2703, 3864, 3886, 33735). Locals reach the lowering.

**What C's reading needs**
- *Same complete object:* `lvloc(block_of(p)) == lvloc(block_of(q))`. `member_lv` passes it down (prelude.cpp:222), and roots state `lvloc(b) == loc(b,-2)` (lower:1336, 2211, 16139). That it separates two locals in Silicon is inferred.
- *Order of siblings:* equal `parent_of`, then `index_of` (`member_inv`, prelude.cpp:220). No new axiom.
- *Nested structures, elements of arrays of structures, matrix rows:* a path comparison at unequal depths. Cheaper is to leave these undecided through a new uninterpreted `rank(Block): Int`, never false.

**Tests** (heuristic scan: 129 files order pointers, 119 of them in annotations)

| Family | Files | Could change? |
|---|---|---|
| `str_result_*` | 58 | no, if the terminator trap below is respected (inferred) |
| `ptr_spec_*` | 29 | the rows below |
| `*trusted_ptr_cmp_*` | 12 | no (inferred) |
| `const_conv_*` | 9 | the rows below |
| page examples | 9 | one |
| `fnptr_tab_*` | 2 | no |
| code only | 10 | one |

- *By design, two pins and not one:*
  - `N/ptr_spec_order_members_wrong.c`: `error check @ L19` becomes verified.
  - `N/ptr_arith_order_two_objects.c`: the `pointer-comparison @ L28` line goes, if code is included.
- *Verified becomes `pointer-comparison`:* `ptr_spec_diff_compare.c`, `ptr_spec_result_order.c`, `const_conv_compare.c`, and the page example `pointer_arithmetic_contract.c`.
- *Negatives that probably gain an error:* `ptr_spec_diff_compare_wrong`, `ptr_spec_diff_unsigned_wrong`, `ptr_spec_diff_value_wrong`, `ptr_spec_mut_diff_value_below_wrong`, `const_conv_compare_wrong`, `const_conv_compare_diff_wrong`.
- *Must stay:* `ptr_spec_order_do_once.c` and `pointer_order_statement_error.c` (`!(p < q)` over two arrays holds).
- 44 self-test Viper files hold the statement's text (S15's base dump).

**A way out to offer:** a positive occurrence in a contract or invariant keeps "one block"; a negated one denies C's wider order; `check` and code use C's order. This keeps both idioms (by reasoning, not tried).

**Lint:** no rule reads the ordering rows. A new domain function needs the closed list changed (lint:32623, 32785-32822). A fifth axiom would need `BLOCK_AXIOMS` (1052) and a record. Emit `rank` only where used, as `ARGV_LIVE` is, so other programs keep their Viper.

**Traps**
- *One past the end:* `&s.x + 1 < &s.y` may be false at run time. Where the lower pointer is at its block's end and the other at offset 0, `<` must stay undecided.
- *Strings (soundness):* check:14349-14422 and `cerastes_strlen(r)` (lower:21844, a term with no row) trust that `s <= r && r <= s + strlen(s)` means one block. That survives only if a terminator strictly inside the block excludes later members.
- *Different objects* stay reported in code. In annotations, never use `parent_of` without the `lvloc` test: it is unconstrained on roots.
- *Already refused, so no issue:* bit-fields (encode:65257), anonymous members (65262), unions (66141), `[[no_unique_address]]` (65275), non-public members (65285), base classes (65178). C and C++ therefore do not differ on access control. Padding matters only for the one-past case.

**Size (inferred):** siblings decided and the rest undecided is M, a full session rather than half: about 100-150 lines of lowering, amendments to 0028 items 3 and 16 and 0065 items 5 and 7, and three page passages (annotations.adoc:945, memory.adoc:1708 and 1811). Full depth is L.

## 2. `cerastes_forall` positions

**Pins.** Of 76 `forall_reject_*`, 14 pin positions:

| Position | Pins |
|---|---|
| `\|\|` right side, `check` / invariant | 2 |
| `?:` arm, `check` / invariant | 2 |
| left of `\|\|` | 1 |
| `do … while (0)` invariant | 1 |
| `!` | 1 |
| nested | 1 |
| `==` | 1 |
| arithmetic | 1 |
| `?:` condition | 1 |
| atom's guard | 1 |
| measures (loop, function) | 2 |

- The other 62 pin forms, arguments, indices and spellings.
- 31 more, `forall_not_reject_*`, pin `!` outside record 0075's one position.
- I found no pin for a quantifier under `cerastes_old`. `exists` has no declaration (cerastes.h:109-162) and no pin.

**Refusal sites**
- Encoder: `mark_forall_positions` (encode:37932-37986) and `forall_site_read` (39038-39083, 39310). All these messages name M4.8.
- Checker: check:8622-8680 (left of `||` at 8654) and `forall_node` (9505-9532).

**Lowering today**
- The value and rows come from `forall_expr` (lower:18441).
- Contracts split through `push_clauses` and `split_conjuncts` (40534-40575). Invariants use `split_invariant` (17774, 36535). `check` uses 28147-28170 with `fq_check_rows` (19290).
- *Negative position:* assumed, Z3 skolemizes a witness. Asserted, Z3 needs a ground term for the witness cell, else a false alarm. Framing is owed for every index, as in the positive form (0075:695).
- *Reusable from 0075:* `negated_forall` (vir.cpp:2550), the `||` rule (lower:22452), and dropping the clause from `__wf`'s prior (43645). The lint admits `!(forall` only on a `pf_` `ensures` (19174, 24898).

**Groups.** None changes existing programs' Viper, since every position is refused today. Every lifted pin changes an `expect:` line.

| Group | Positions | Change | Size |
|---|---|---|---|
| i | 262's four; 255; `do … while (0)` | Both `mark_forall_positions`; lower:22505 also for `check` (`annotation()`); split `?:` arms in `check` and invariants; for 255 stop putting the left quantifier in the right side's guard (22431), a stricter row; `do_once` (39929). The lint already takes one guard per line (19093). | S to M, 6 pins |
| ii | `!`; then `r == forall(…)` as two clauses; `exists` as a negated quantifier | `negated_forall_context` (encode:37905), check:11195, `unary` (lower:22285), `binary`, call and return rows, lint. `exists` also needs a declaration and `cerastes_run.h`. | M; `exists` S to M more; about 30 pins |
| iii | nested; arithmetic; `?:` condition; atom's guard; measure; `old` | Nested needs a stack for `fq_` and several binders. A condition or guard puts a quantifier in every row's guard. A measure has doubtful meaning. `old` is probably M. | L |

**Consumers: none found.** `verifast/memcmp.c:18-19` and vlibc use only the position already built, no tutorial example or vlibc contract needs a refused one, and the triage agrees (m4.8-triage.md:119). The page to change is annotations.adoc:1671-1679.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/check.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/viper/prelude.cpp
